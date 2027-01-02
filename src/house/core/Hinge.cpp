#include "house/core/Hinge.h"
#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include "physics/Solids.h"   // localBox()

namespace house {

namespace { constexpr float kSwingSpeed = 2.2f; }

void Hinge::update(float dt, glm::vec3 eye) {
    const float target = m_open ? m_openAngle : 0.0f;
    const float step = kSwingSpeed * std::min(dt, 0.05f);
    const float next = m_angle < target ? std::min(m_angle + step, target) : std::max(m_angle - step, target);
    if (next == m_angle) return;

    const glm::mat4 turned = glm::rotate(glm::translate(glm::mat4(1.0f), m_pivot), next, glm::vec3(0, 1, 0));
    const glm::vec3 p = glm::vec3(glm::inverse(turned) * glm::vec4(eye, 1.0f));
    if (p.x > -0.4f && p.x < m_width + 0.4f && std::fabs(p.z) < 0.5f && p.y < m_height + 0.4f) return;
    m_angle = next;
}

glm::mat4 Hinge::matrix(const glm::mat4& place) const {
    return glm::rotate(glm::translate(place, m_pivot), m_angle, glm::vec3(0, 1, 0));
}

Box Hinge::collider(const glm::mat4& place) const {
    return localBox(matrix(place), {m_width * 0.5f, m_height * 0.5f, 0.0f}, {m_width, m_height, 0.2f});
}

} // namespace house
