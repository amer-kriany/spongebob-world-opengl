#include "house/core/Hinge.h"

#include <algorithm>
#include <cmath>

#include <glm/gtc/matrix_transform.hpp>

#include "physics/Solids.h"

namespace house {

namespace {
constexpr float kSwingSpeed = 2.2f;
}

void Hinge::update(float dt, glm::vec3 eye) {
    (void)eye;

    const float target = m_open ? m_openAngle : 0.0f;
    const float step = kSwingSpeed * std::min(dt, 0.05f);

    if (m_angle < target) {
        m_angle = std::min(m_angle + step, target);
    } else if (m_angle > target) {
        m_angle = std::max(m_angle - step, target);
    }
}

glm::mat4 Hinge::matrix(const glm::mat4& place) const {
    return glm::rotate(
        glm::translate(place, m_pivot),
        m_angle,
        glm::vec3(0.0f, 1.0f, 0.0f)
    );
}

Box Hinge::collider(const glm::mat4& place) const {
    return localBox(
        matrix(place),
        {
            m_width * 0.5f,
            m_height * 0.5f,
            0.0f
        },
        {
            m_width,
            m_height,
            0.2f
        }
    );
}

} // namespace house