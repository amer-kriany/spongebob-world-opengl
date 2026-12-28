#pragma once
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include "core/Mesh.h"
#include "core/Shader.h"

// plankton: tiny specks drifting around the camera, so the water feels full
inline float speck(int i, int salt) {
    float s = std::sin(i * 12.9898f + salt * 78.233f) * 43758.5453f;
    return s - std::floor(s);
}

inline void drawParticles(const Shader& shader, const Mesh& cube, glm::vec3 camera, float time) {
    const float box = 40.0f;   // specks live in a 40m cube around you
    glDepthMask(GL_FALSE);
    shader.setInt("useTex", 0);
    shader.set("alpha", 0.5f);
    shader.set("color", glm::vec3(0.7f, 0.9f, 1.0f));

    for (int i = 0; i < 250; i++) {
        glm::vec3 drift = glm::vec3(0.3f, -0.15f, 0.2f) * time;   // slow sinking drift
        glm::vec3 p = glm::vec3(speck(i, 1), speck(i, 2), speck(i, 3)) * box + drift - camera;
        p -= box * glm::floor(p / box);                           // wrap around the box
        glm::vec3 pos = camera + p - box / 2.0f;
        shader.set("model", glm::scale(glm::translate(glm::mat4(1.0f), pos), glm::vec3(0.07f)));
        cube.draw();
    }
    shader.set("alpha", 1.0f);
    glDepthMask(GL_TRUE);
}
