#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include "Mesh.h"
#include "Shader.h"

// yellow submarine: see-through hull so you can see (and enter) the inside
class Submarine {
public:
    void draw(const Shader& shader, const Mesh& cube, const Mesh& ball, const Mesh& cyl,
              const glm::mat4& place, float time) const {
        auto part = [&](const Mesh& mesh, glm::mat4 m, glm::vec3 pos, glm::vec3 size, glm::vec3 color) {
            shader.set("model", glm::scale(glm::translate(m, pos), size));
            shader.set("color", color);
            mesh.draw();
        };
        glm::vec3 yellow(1.0f, 0.8f, 0.1f), orange(0.9f, 0.5f, 0.1f), glass(0.3f, 0.7f, 1.0f);
        glm::vec3 grey(0.35f, 0.37f, 0.4f), red(0.7f, 0.1f, 0.1f), green(0.2f, 0.9f, 0.3f);

        // ---------- INSIDE ----------
        part(cube, place, {0, -0.8f, 0}, {2.8f, 0.1f, 1.4f}, grey);                    // floor

        for (float z : {-0.55f, 0.55f}) {                                              // 2 seats
            part(cube, place, {0.3f, -0.5f, z},  {0.6f, 0.4f, 0.5f}, red);
            part(cube, place, {0.05f, -0.1f, z}, {0.15f, 0.7f, 0.5f}, red);
        }

        part(cube, place, {1.4f, -0.3f, 0}, {0.4f, 0.9f, 1.4f}, grey * 0.6f);          // control panel
        for (int i = 0; i < 5; i++)                                                    // buttons
            part(ball, place, {1.18f, -0.1f, -0.55f + 0.275f * i}, glm::vec3(0.15f), i % 2 ? green : red);

        glm::mat4 wheel = glm::rotate(glm::translate(place, glm::vec3(1.0f, 0.1f, 0)),
                                      glm::radians(90.0f), glm::vec3(0, 0, 1));
        part(cyl, wheel, {0, 0, 0}, {0.5f, 0.08f, 0.5f}, orange);                      // steering wheel

        glm::mat4 pipe = glm::rotate(glm::translate(place, glm::vec3(0, 0.85f, 0.5f)),
                                     glm::radians(90.0f), glm::vec3(0, 0, 1));
        part(cyl, pipe, {0, 0, 0}, {0.12f, 3.2f, 0.12f}, orange);                      // ceiling pipe

        part(ball, place, {0, 0.9f, 0}, glm::vec3(0.25f), glm::vec3(1.0f, 0.95f, 0.6f)); // lamp bulb

        // ---------- OUTSIDE (solid parts) ----------
        part(cube, place, {0, 1.4f, 0},    {1.4f, 0.8f, 1},     yellow);               // tower
        part(cube, place, {0, 2.2f, 0},    {0.15f, 1, 0.15f},   orange);               // periscope
        part(cube, place, {0.2f, 2.7f, 0}, {0.55f, 0.2f, 0.2f}, orange);

        glm::mat4 spin = glm::translate(place, glm::vec3(-2.7f, 0, 0));                // propeller
        spin = glm::rotate(spin, time * 8.0f, glm::vec3(1, 0, 0));
        part(cube, spin, {0, 0, 0}, {0.15f, 1.6f, 0.25f}, orange);
        part(cube, spin, {0, 0, 0}, {0.15f, 0.25f, 1.6f}, orange);

        // ---------- OUTSIDE (see-through, drawn last) ----------
        glDepthMask(GL_FALSE);
        shader.set("alpha", 0.3f);
        part(ball, place, {0, 0, 0}, {5, 2.4f, 2.4f}, yellow);                         // hull
        shader.set("alpha", 0.6f);
        for (float x : {-1.0f, 0.0f, 1.0f})                                            // windows
            for (float z : {-1.13f, 1.13f})
                part(ball, place, {x, 0.1f, z}, {0.6f, 0.6f, 0.2f}, glass);
        shader.set("alpha", 1.0f);
        glDepthMask(GL_TRUE);
    }
};
