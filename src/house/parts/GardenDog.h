#pragma once
#include <glm/glm.hpp>
#include <glad/glad.h>   // must come before Camera.h (GLFW pulls in OpenGL)
#include "core/Camera.h"   // Box
#include "house/core/HouseCanvas.h"

namespace house {

// A dog that walks an oval in the left side of the yard, well clear of the wall and the fence.
class GardenDog {
public:
    void update(float dt, glm::vec3 eye);          // stops and wags when the player is in the way
    void draw(HouseCanvas& canvas, float time) const;
    Box collider(const glm::mat4& place) const;

private:
    float m_phase = 0.0f;     // position on the oval
    float m_stride = 0.0f;    // leg cycle, advances with the distance walked
    bool m_walking = true;

    glm::vec3 position() const;
    float heading() const;    // yaw that turns +X toward the walking direction
};

} // namespace house
