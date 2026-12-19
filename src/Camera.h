#pragma once
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include "Terrain.h"

// an invisible box the camera cannot enter.
// toLocal turns world positions into the box's own space (identity = box doesn't move/turn)
struct Box { glm::vec3 min, max; glm::mat4 toLocal{1.0f}; };

// free camera: WASD to move, mouse to look
class Camera {
public:
    glm::vec3 position{0.0f, 4.0f, 10.0f};
    std::vector<Box> solids;   // things that never move
    std::vector<Box> movers;   // moving things, refilled every frame

    void update(GLFWwindow* window, float dt) {
        look(window);
        move(window, dt);
    }

    glm::mat4 view() const {
        return glm::lookAt(position, position + front(), glm::vec3(0, 1, 0));
    }

private:
    float yaw = -90.0f, pitch = -15.0f;
    double lastX = 0, lastY = 0;
    bool first = true;

    glm::vec3 front() const {
        float y = glm::radians(yaw), p = glm::radians(pitch);
        return {cos(y) * cos(p), sin(p), sin(y) * cos(p)};
    }

    void look(GLFWwindow* window) {
        double x, y;
        glfwGetCursorPos(window, &x, &y);
        if (first) { lastX = x; lastY = y; first = false; }
        yaw += (x - lastX) * 0.1f;
        pitch = glm::clamp(pitch + float(lastY - y) * 0.1f, -89.0f, 89.0f);
        lastX = x;
        lastY = y;
    }

    void move(GLFWwindow* window, float dt) {
        auto pressed = [&](int key) { return glfwGetKey(window, key) == GLFW_PRESS; };
        float step = (pressed(GLFW_KEY_LEFT_SHIFT) ? 40.0f : 8.0f) * dt;
        glm::vec3 right = glm::normalize(glm::cross(front(), glm::vec3(0, 1, 0)));

        glm::vec3 delta(0.0f);
        if (pressed(GLFW_KEY_W)) delta += front() * step;
        if (pressed(GLFW_KEY_S)) delta -= front() * step;
        if (pressed(GLFW_KEY_D)) delta += right * step;
        if (pressed(GLFW_KEY_A)) delta -= right * step;

        if (blocked(position)) {
            position += delta;       // a boat sailed over us: let us walk out
        } else {
            // move one axis at a time, so we slide along walls instead of sticking
            for (int axis = 0; axis < 3; axis++) {
                glm::vec3 test = position;
                test[axis] += delta[axis];
                if (!blocked(test)) position = test;
            }
        }
        position.x = glm::clamp(position.x, -WORLD + 2.0f, WORLD - 2.0f);
        position.z = glm::clamp(position.z, -WORLD + 2.0f, WORLD - 2.0f);
        position.y = glm::max(position.y, seabedHeight(position.x, position.z) + 0.8f);   // stay above the sand
    }

    bool inside(const Box& b, glm::vec3 p) const {
        const float r = 0.4f;   // camera size
        glm::vec3 q = glm::vec3(b.toLocal * glm::vec4(p, 1.0f));   // into the box's own space
        return q.x > b.min.x - r && q.x < b.max.x + r &&
               q.y > b.min.y - r && q.y < b.max.y + r &&
               q.z > b.min.z - r && q.z < b.max.z + r;
    }

    bool blocked(glm::vec3 p) const {
        for (const Box& b : solids) if (inside(b, p)) return true;
        for (const Box& b : movers) if (inside(b, p)) return true;
        return false;
    }
};
