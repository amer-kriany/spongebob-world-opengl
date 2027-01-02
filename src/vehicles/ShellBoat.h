#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include "core/Mesh.h"
#include "core/Shader.h"

// a boat shaped like a pink spiral shell
class ShellBoat {
public:
    void draw(const Shader& shader, const Mesh& cube, const Mesh& ball,
              const glm::mat4& place, float time) const {
        auto part = [&](const Mesh& mesh, glm::vec3 pos, glm::vec3 size, glm::vec3 color) {
            shader.set("model", glm::scale(glm::translate(place, pos), size));
            shader.set("color", color);
            mesh.draw();
        };
        glm::vec3 pink(0.95f, 0.65f, 0.6f), cream(0.98f, 0.85f, 0.7f), wood(0.45f, 0.25f, 0.1f);

        part(cube, {0, -0.4f, 0}, {4, 0.5f, 1.8f}, wood);                    // hull
        part(ball, {0, 0.8f, 0}, {3.6f, 2.4f, 2.4f}, pink);                  // shell body

        // spiral: balls get smaller and wind upward
        for (int i = 1; i < 7; i++) {
            float size = 2.4f * pow(0.78f, i);
            part(ball, {-0.5f * i, 0.8f + 0.3f * i, 0.3f * sin(i * 1.4f)}, glm::vec3(size), i % 2 ? cream : pink);
        }
        part(ball, {1.5f, 0.8f, 0}, {0.8f, 1.4f, 1.6f}, glm::vec3(0.3f, 0.15f, 0.1f));  // opening
    }
};
