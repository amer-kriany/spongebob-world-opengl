#pragma once
#include <glm/glm.hpp>

// Unified vertex layout used by every shader:
// location 0 = position, 1 = normal, 2 = uv
struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 uv;
};
