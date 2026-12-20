#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include "core/Mesh.h"
#include "core/Shader.h"

class Puffer {
public:
    void draw(const Shader& shader, const Mesh& cube, const Mesh& ball,
              const glm::mat4& place, float time) const {
        auto part = [&](const Mesh& mesh, glm::mat4 m, glm::vec3 pos, glm::vec3 size, glm::vec3 color) {
            shader.set("model", glm::scale(glm::translate(m, pos), size));
            shader.set("color", color);
            mesh.draw();
        };
        glm::vec3 skin(0.95f, 0.7f, 0.25f), spike(0.6f, 0.35f, 0.1f), white(1.0f), black(0.05f);

        part(ball, place, {0, 0, 0}, {3, 2.6f, 2.6f}, skin);          // body

        for (int i = 1; i < 6; i++)                                   // spikes
            for (int j = 0; j < 10; j++) {
                float a = i * 0.52f, b = j * 0.628f;
                glm::vec3 p(1.5f * sin(a) * cos(b), 1.3f * cos(a), 1.3f * sin(a) * sin(b));
                if (p.x < 1.0f) part(cube, place, p, glm::vec3(0.18f), spike);  // keep face clean
            }

        for (float z : {-0.6f, 0.6f}) {                               // eyes
            part(ball, place, {1.25f, 0.4f, z}, glm::vec3(0.6f), white);
            part(ball, place, {1.55f, 0.4f, z}, glm::vec3(0.25f), black);
        }
        part(ball, place, {1.5f, -0.35f, 0}, {0.3f, 0.3f, 0.6f}, spike);  // mouth

        // tail wags
        glm::mat4 tail = glm::translate(place, glm::vec3(-1.5f, 0, 0));
        tail = glm::rotate(tail, 0.5f * std::sin(time * 6), glm::vec3(0, 1, 0));
        part(cube, tail, {-0.45f, 0, 0}, {0.9f, 1.0f, 0.12f}, spike);
    }
};
