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

// the moon: same trick as the sun, with a soft halo and a few craters
inline void drawMoon(const Shader& shader, const Mesh& ball, glm::vec3 camera) {
    glm::vec3 pos = camera + glm::normalize(glm::vec3(0.6f, 0.5f, 0.5f)) * 150.0f;

    shader.setInt("useTex", 0);
    shader.setInt("glow", 1);
    glDepthMask(GL_FALSE);

    auto blob = [&](glm::vec3 at, float size, glm::vec3 color, float alpha) {
        shader.set("model", glm::scale(glm::translate(glm::mat4(1.0f), at), glm::vec3(size)));
        shader.set("color", color);
        shader.set("alpha", alpha);
        ball.draw();
    };

    blob(pos, 22.0f, {0.45f, 0.60f, 1.0f}, 0.18f);     // halo
    blob(pos, 13.0f, {0.90f, 0.93f, 1.0f}, 1.0f);      // moon

    // craters: small grey dots on the side that faces us
    glm::vec3 front = glm::normalize(camera - pos);
    glm::vec3 right = glm::normalize(glm::cross(glm::vec3(0, 1, 0), front));
    glm::vec3 up = glm::cross(front, right);
    for (glm::vec3 c : {glm::vec3(-2.5f, 2.0f, 2.6f), glm::vec3(2.2f, -1.0f, 2.0f), glm::vec3(-0.5f, -3.0f, 1.6f)})
        blob(pos + front * 6.0f + right * c.x + up * c.y, c.z, {0.62f, 0.66f, 0.76f}, 1.0f);

    glDepthMask(GL_TRUE);
    shader.setInt("glow", 0);
}