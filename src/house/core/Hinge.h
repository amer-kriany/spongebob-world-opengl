#pragma once
#include <glm/glm.hpp>
#include <glad/glad.h>   // must come before Camera.h (GLFW pulls in OpenGL)
#include "core/Camera.h"   // Box

namespace house {

// A leaf that swings around a vertical axis. It is modelled along +X from the pivot.
class Hinge {
public:
    Hinge(glm::vec3 pivot, float width, float height, float openAngle)
        : m_pivot(pivot), m_width(width), m_height(height), m_openAngle(openAngle) {}

    void toggle() { m_open = !m_open; }
    bool isOpen() const { return m_open; }
    glm::vec3 pivot() const { return m_pivot; }

    void update(float dt, glm::vec3 eye);                 // waits if it would sweep into the player
    glm::mat4 matrix(const glm::mat4& place) const;
    Box collider(const glm::mat4& place) const;

private:
    glm::vec3 m_pivot;
    float m_width, m_height, m_openAngle;
    float m_angle = 0.0f;
    bool m_open = false;
};

} // namespace house
