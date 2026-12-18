#pragma once
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

// an invisible box the camera cannot enter
struct Box { glm::vec3 min, max; };

// free camera: WASD to move, mouse to look
class Camera {
public:
    glm::vec3 position{0.0f, 4.0f, 10.0f};
    std::vector<Box> solids;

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
        float step = 8.0f * dt;
        glm::vec3 right = glm::normalize(glm::cross(front(), glm::vec3(0, 1, 0)));

        glm::vec3 delta(0.0f);
        if (pressed(GLFW_KEY_W)) delta += front() * step;
        if (pressed(GLFW_KEY_S)) delta -= front() * step;
        if (pressed(GLFW_KEY_D)) delta += right * step;
        if (pressed(GLFW_KEY_A)) delta -= right * step;

        // move one axis at a time, so we slide along walls instead of sticking
        for (int axis = 0; axis < 3; axis++) {
            glm::vec3 test = position;
            test[axis] += delta[axis];
            if (!blocked(test)) position = test;
        }
        position.y = glm::max(position.y, 1.2f);   // stay above the sand
    }

    bool blocked(glm::vec3 p) const {
        const float r = 0.4f;   // camera size
        for (const Box& b : solids)
            if (p.x > b.min.x - r && p.x < b.max.x + r &&
                p.y > b.min.y - r && p.y < b.max.y + r &&
                p.z > b.min.z - r && p.z < b.max.z + r)
                return true;
        return false;
    }
};
