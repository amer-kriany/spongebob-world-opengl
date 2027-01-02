#pragma once

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <vector>
#include "core/Terrain.h"

// An invisible box the camera cannot enter.
// toLocal turns world positions into the box's own space.
struct Box {
    glm::vec3 min, max;
    glm::mat4 toLocal{1.0f};
};

// Free camera: WASD to move, mouse to look, Shift to go fast.
// O = orbit mode: mouse circles around a point, W/S zooms.
class Camera {
public:
    glm::vec3 position{0.0f, 4.0f, 10.0f};

    std::vector<Box> solids;
    std::vector<Box> movers;

    void update(GLFWwindow* window, float dt, bool allowMove = true) {
        look(window);

        // O turns orbit mode on and off (not while sitting)
        bool oDown = glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS;
        if (oDown && !oWasDown && allowMove) {
            orbiting = !orbiting;
            distance = 15.0f;
            center = position + front() * distance;   // the point we look at now
        }
        oWasDown = oDown;

        if (!allowMove) orbiting = false;             // sitting ends orbit mode
        else if (orbiting) orbit(window, dt);
        else move(window, dt);
    }

    // Sitting: stay at the seat, and turn together with the vehicle.
    void sit(glm::vec3 seat, float turnedDegrees) {
        position = seat;
        yaw += turnedDegrees;
    }

    // Look in a direction (degrees).
    void lookAt(float newYaw, float newPitch) {
        yaw = newYaw;
        pitch = newPitch;
    }

    // Public camera direction, needed by PineappleHouse.
    glm::vec3 forward() const {
        return front();
    }

    glm::mat4 view() const {
        return glm::lookAt(
            position,
            position + front(),
            glm::vec3(0, 1, 0)
        );
    }

private:
    static constexpr float R = 0.4f;

    float yaw = -90.0f;
    float pitch = -15.0f;

    double lastX = 0;
    double lastY = 0;
    bool first = true;

    // orbit mode
    bool orbiting = false;
    bool oWasDown = false;
    glm::vec3 center{0.0f};
    float distance = 15.0f;

    glm::vec3 front() const {
        float y = glm::radians(yaw);
        float p = glm::radians(pitch);

        return {
            cos(y) * cos(p),
            sin(p),
            sin(y) * cos(p)
        };
    }

    void look(GLFWwindow* window) {
        double x, y;
        glfwGetCursorPos(window, &x, &y);

        if (first) {
            lastX = x;
            lastY = y;
            first = false;
        }

        yaw += (x - lastX) * 0.1f;
        pitch = glm::clamp(
            pitch + float(lastY - y) * 0.1f,
            -89.0f,
            89.0f
        );

        lastX = x;
        lastY = y;
    }

    // stay 'distance' away from the center, always facing it
    void orbit(GLFWwindow* window, float dt) {
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) distance -= 15.0f * dt;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) distance += 15.0f * dt;
        distance = glm::clamp(distance, 3.0f, 60.0f);

        position = center - front() * distance;

        // never go under the sand
        position.y = glm::max(position.y, seabedHeight(position.x, position.z) + 0.8f);
    }

    void move(GLFWwindow* window, float dt) {
        auto pressed = [&](int key) {
            return glfwGetKey(window, key) == GLFW_PRESS;
        };

        float step =
            (pressed(GLFW_KEY_LEFT_SHIFT) ? 40.0f : 8.0f) * dt;

        glm::vec3 right =
            glm::normalize(glm::cross(front(), glm::vec3(0, 1, 0)));

        glm::vec3 delta(0.0f);

        if (pressed(GLFW_KEY_W)) delta += front() * step;
        if (pressed(GLFW_KEY_S)) delta -= front() * step;
        if (pressed(GLFW_KEY_D)) delta += right * step;
        if (pressed(GLFW_KEY_A)) delta -= right * step;

        pushOut();

        // Walk in tiny pieces so fast movement cannot jump over walls.
        int pieces = glm::max(
            1,
            (int)std::ceil(glm::length(delta) / 0.2f)
        );

        glm::vec3 piece = delta / (float)pieces;

        for (int n = 0; n < pieces; n++) {
            for (int axis = 0; axis < 3; axis++) {
                glm::vec3 test = position;
                test[axis] += piece[axis];

                if (!blocked(test)) {
                    position = test;
                }
            }
        }

        pushOut();

        position.x = glm::clamp(
            position.x,
            -WORLD + 2.0f,
            WORLD - 2.0f
        );

        position.z = glm::clamp(
            position.z,
            -WORLD + 2.0f,
            WORLD - 2.0f
        );

        position.y = glm::max(
            position.y,
            seabedHeight(position.x, position.z) + 0.8f
        );
    }

    bool inside(const Box& b, glm::vec3 p) const {
        glm::vec3 q =
            glm::vec3(b.toLocal * glm::vec4(p, 1.0f));

        return
            q.x > b.min.x - R && q.x < b.max.x + R &&
            q.y > b.min.y - R && q.y < b.max.y + R &&
            q.z > b.min.z - R && q.z < b.max.z + R;
    }

    bool blocked(glm::vec3 p) const {
        for (const Box& b : solids) {
            if (inside(b, p)) return true;
        }

        for (const Box& b : movers) {
            if (inside(b, p)) return true;
        }

        return false;
    }

    // If we are inside a box, leave it through the closest face.
    void pushOut() {
        for (int pass = 0; pass < 4; pass++) {
            bool moved = false;

            for (const std::vector<Box>* list : {&solids, &movers}) {
                for (const Box& b : *list) {
                    if (!inside(b, position)) continue;

                    glm::vec3 q =
                        glm::vec3(b.toLocal * glm::vec4(position, 1.0f));

                    int bestAxis = 0;
                    int bestSide = 0;
                    float best = 1e9f;

                    for (int axis = 0; axis < 3; axis++) {
                        float toMin =
                            q[axis] - (b.min[axis] - R);

                        float toMax =
                            (b.max[axis] + R) - q[axis];

                        if (toMin < best) {
                            best = toMin;
                            bestAxis = axis;
                            bestSide = -1;
                        }

                        if (toMax < best) {
                            best = toMax;
                            bestAxis = axis;
                            bestSide = +1;
                        }
                    }

                    q[bestAxis] = bestSide < 0
                        ? b.min[bestAxis] - R - 0.02f
                        : b.max[bestAxis] + R + 0.02f;

                    position = glm::vec3(
                        glm::inverse(b.toLocal) * glm::vec4(q, 1.0f)
                    );

                    moved = true;
                }
            }

            if (!moved) break;
        }
    }
};