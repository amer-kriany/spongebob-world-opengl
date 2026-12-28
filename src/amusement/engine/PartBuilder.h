#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include "amusement/engine/MeshObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

// Adds one mesh as a child of `parent` with the given local transform.
inline MeshObject& addPart(SceneObject& parent, const MeshPtr& mesh, const Material& material,
                           const glm::vec3& position,
                           const glm::vec3& scale = glm::vec3(1.0f),
                           const glm::vec3& rotation = glm::vec3(0.0f))
{
    auto& part = parent.addChild<MeshObject>(mesh, material);
    part.transform().position = position;
    part.transform().scale = scale;
    part.transform().rotation = rotation;
    return part;
}

// Stretches the unit cylinder (axis Y) so it spans exactly from -> to.
inline MeshObject& addBeam(SceneObject& parent, const MeshPtr& cylinder, const Material& material,
                           const glm::vec3& from, const glm::vec3& to, float thickness)
{
    const glm::vec3 d = to - from;
    const float length = glm::length(d);
    const glm::vec3 dir = d / length;
    const glm::vec3 up(0.0f, 1.0f, 0.0f);
    const float c = glm::dot(up, dir);

    glm::quat q(1.0f, 0.0f, 0.0f, 0.0f);
    if (c < -0.9999f) {
        q = glm::angleAxis(3.14159265f, glm::vec3(1.0f, 0.0f, 0.0f));
    } else {
        const glm::vec3 a = glm::cross(up, dir);
        q = glm::normalize(glm::quat(1.0f + c, a.x, a.y, a.z));
    }
    return addPart(parent, cylinder, material, (from + to) * 0.5f,
                   glm::vec3(thickness, length, thickness), glm::eulerAngles(q));
}

} // namespace amusement
