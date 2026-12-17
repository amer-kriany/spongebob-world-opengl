#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include "Mesh.h"
#include "Shader.h"

// a ship built from boxes
class Ship {
public:
    void draw(const Shader& shader, const Mesh& cube, const glm::mat4& place) const {
        auto box = [&](glm::vec3 pos, glm::vec3 size, glm::vec3 color, float angle = 0.0f) {
            glm::mat4 m = glm::translate(place, pos);
            m = glm::rotate(m, glm::radians(angle), glm::vec3(0, 1, 0));
            shader.set("model", glm::scale(m, size));
            shader.set("color", color);
            cube.draw();
        };
        glm::vec3 wood(0.45f, 0.25f, 0.10f), white(0.9f), red(0.8f, 0.15f, 0.1f);

        box({0, 0, 0},     {6, 1, 2},           wood);        // hull
        box({3, 0, 0},     {1.41f, 0.98f, 1.41f}, wood, 45);  // pointed front
        box({-1, 1, 0},    {2, 1, 1.4f},        white);       // cabin
        box({1, 2, 0},     {0.15f, 3, 0.15f},   wood);        // mast
        box({1.6f, 3, 0},  {1.1f, 0.7f, 0.05f}, red);         // flag
    }
};
