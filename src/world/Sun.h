#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include "core/Mesh.h"
#include "core/Shader.h"

// the sun: a glowing ball far away that follows the camera (so it never gets closer)
inline void drawSun(const Shader& shader, const Mesh& ball, glm::vec3 camera) {
    glm::vec3 pos = camera + glm::normalize(glm::vec3(0.6f, 0.5f, 0.5f)) * 150.0f;

    shader.setInt("useTex", 0);
    shader.setInt("glow", 1);
    glDepthMask(GL_FALSE);

    shader.set("model", glm::scale(glm::translate(glm::mat4(1.0f), pos), glm::vec3(26.0f)));
    shader.set("color", glm::vec3(1.0f, 0.55f, 0.2f));      // outer glow
    shader.set("alpha", 0.25f);
    ball.draw();

    shader.set("model", glm::scale(glm::translate(glm::mat4(1.0f), pos), glm::vec3(16.0f)));
    shader.set("color", glm::vec3(1.0f, 0.9f, 0.5f));       // core
    shader.set("alpha", 1.0f);
    ball.draw();

    glDepthMask(GL_TRUE);
    shader.setInt("glow", 0);
}
