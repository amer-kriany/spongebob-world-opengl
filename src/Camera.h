#pragma once
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// free camera: WASD to move, mouse to look
class Camera {
public:
    glm::vec3 position{0.0f, 4.0f, 10.0f};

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

        if (pressed(GLFW_KEY_W)) position += front() * step;
        if (pressed(GLFW_KEY_S)) position -= front() * step;
        if (pressed(GLFW_KEY_D)) position += right * step;
        if (pressed(GLFW_KEY_A)) position -= right * step;
    }
};
