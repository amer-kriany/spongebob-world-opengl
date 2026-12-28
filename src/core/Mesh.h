#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <cmath>
#include <vector>
#include "core/Terrain.h"

// a list of triangles stored on the GPU
class Mesh {
public:
    Mesh(const std::vector<glm::vec3>& points) : count(points.size()) {
        GLuint vbo;
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, count * sizeof(glm::vec3), points.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), nullptr);
        glEnableVertexAttribArray(0);
    }

    void draw() const {
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, count);
    }

private:
    GLuint vao;
    GLsizei count;
};

// grid of squares covering the whole world; height(x, z) decides how high each corner is
template <typename Height>
Mesh makeGrid(Height height, float cell) {
    auto point = [&](float x, float z) { return glm::vec3(x, height(x, z), z); };
    std::vector<glm::vec3> p;
    for (float x = -WORLD; x < WORLD; x += cell)
        for (float z = -WORLD; z < WORLD; z += cell)
            p.insert(p.end(), {point(x, z), point(x, z + cell), point(x + cell, z),
                               point(x + cell, z), point(x, z + cell), point(x + cell, z + cell)});
    return Mesh(p);
}

inline Mesh makeGround() { return makeGrid(seabedHeight, 2.0f); }                        // sand
inline Mesh makeSea()    { return makeGrid([](float, float) { return 0.0f; }, 4.0f); }   // flat water

// flat water covering the lagoon rectangle (+1 m hidden under the sand)
inline Mesh makeLagoonWater() {
    const float step = 4.0f;
    auto v = [](float x, float z) { return glm::vec3(x, 0.0f, z); };
    std::vector<glm::vec3> p;
    for (float x = LAGOON_X0 - 1; x < LAGOON_X1 + 1; x += step)
        for (float z = LAGOON_Z0 - 1; z < LAGOON_Z1 + 1; z += step)
            p.insert(p.end(), {v(x, z), v(x, z + step), v(x + step, z),
                               v(x + step, z), v(x, z + step), v(x + step, z + step)});
    return Mesh(p);
}

// 1x1x1 box
inline Mesh makeCube() {
    int order[] = {0,1,3, 0,3,2, 4,6,7, 4,7,5, 0,2,6, 0,6,4,
                   1,5,7, 1,7,3, 0,4,5, 0,5,1, 2,3,7, 2,7,6};
    std::vector<glm::vec3> p;
    for (int i : order)
        p.push_back({(i & 1) - 0.5f, ((i >> 1) & 1) - 0.5f, ((i >> 2) & 1) - 0.5f});
    return Mesh(p);
}

// ball with diameter 1 (skipTop = leave a round hole on top)
inline Mesh makeSphere(int skipTop = 0) {
    auto point = [](int i, int j) {
        float a = i * 3.14159f / 16, b = j * 3.14159f / 16;
        return 0.5f * glm::vec3(std::sin(a) * std::cos(b), std::cos(a), std::sin(a) * std::sin(b));
    };
    std::vector<glm::vec3> p;
    for (int i = skipTop; i < 16; i++)
        for (int j = 0; j < 32; j++)
            p.insert(p.end(), {point(i, j), point(i + 1, j), point(i, j + 1),
                               point(i, j + 1), point(i + 1, j), point(i + 1, j + 1)});
    return Mesh(p);
}

// round pillar, diameter 1, height 1, standing on Y
inline Mesh makeCylinder(int segments = 64) {
    std::vector<glm::vec3> p;
    for (int i = 0; i < segments; i++) {
        float a = i * 6.28318f / segments, b = (i + 1) * 6.28318f / segments;
        glm::vec3 a0(0.5f * cos(a), -0.5f, 0.5f * sin(a)), a1(0.5f * cos(a), 0.5f, 0.5f * sin(a));
        glm::vec3 b0(0.5f * cos(b), -0.5f, 0.5f * sin(b)), b1(0.5f * cos(b), 0.5f, 0.5f * sin(b));
        p.insert(p.end(), {a0, b0, a1, a1, b0, b1});
        p.insert(p.end(), {glm::vec3(0, 0.5f, 0), a1, b1});
    }
    return Mesh(p);
}
