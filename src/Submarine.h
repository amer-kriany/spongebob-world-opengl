#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include "Mesh.h"
#include "Shader.h"

class Submarine {
public:
    void draw(const Shader& shader, const Mesh& cube, const Mesh& ball,
              const glm::mat4& place, float time) const {
        auto part = [&](const Mesh& mesh, glm::mat4 m, glm::vec3 pos, glm::vec3 size, glm::vec3 color) {
            shader.set("model", glm::scale(glm::translate(m, pos), size));
            shader.set("color", color);
            mesh.draw();
        };
        glm::vec3 yellow(1.0f, 0.8f, 0.1f), orange(0.9f, 0.5f, 0.1f), glass(0.3f, 0.7f, 1.0f);

        part(ball, place, {0, 0, 0},       {5, 2.4f, 2.4f},       yellow);  // body
        part(cube, place, {0, 1.4f, 0},    {1.4f, 0.8f, 1},       yellow);  // tower
        part(cube, place, {0, 2.2f, 0},    {0.15f, 1, 0.15f},     orange);  // periscope
        part(cube, place, {0.2f, 2.7f, 0}, {0.55f, 0.2f, 0.2f},   orange);

        for (float x : {-1.0f, 0.0f, 1.0f})                                 // windows
            for (float z : {-1.13f, 1.13f})
                part(ball, place, {x, 0.1f, z}, {0.6f, 0.6f, 0.2f}, glass);

        // propeller spins around the back
        glm::mat4 spin = glm::translate(place, glm::vec3(-2.7f, 0, 0));
        spin = glm::rotate(spin, time * 8.0f, glm::vec3(1, 0, 0));
        part(cube, spin, {0, 0, 0}, {0.15f, 1.6f, 0.25f}, orange);
        part(cube, spin, {0, 0, 0}, {0.15f, 0.25f, 1.6f}, orange);
    }
};
