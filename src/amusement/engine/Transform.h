#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

namespace amusement {

// Position / rotation (Euler angles, radians) / scale -> model matrix.
struct Transform {
    glm::vec3 position{0.0f};
    glm::vec3 rotation{0.0f};
    glm::vec3 scale{1.0f};

    glm::mat4 matrix() const
    {
        glm::mat4 m = glm::translate(glm::mat4(1.0f), position);
        if (rotation.x != 0.0f || rotation.y != 0.0f || rotation.z != 0.0f)
            m *= glm::mat4_cast(glm::quat(rotation));
        return glm::scale(m, scale);
    }
};

} // namespace amusement
