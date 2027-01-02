#pragma once
#include <cmath>
#include <vector>
#include <glm/glm.hpp>
#include "core/Mesh.h"

// add a 4-corner face (two triangles)
inline void quad(std::vector<glm::vec3>& p, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d) {
    p.insert(p.end(), {a, b, c, a, c, d});
}

// a horizontal slice of a ship hull, from height y0 to y1. Size 1x1x1, bow = +x
inline Mesh makeHullSlice(float y0, float y1) {
    // how wide the hull is at length s (0 = back, 1 = front) and height y
    auto point = [](float s, float y, float side) {
        float wide = 1.0f;
        if (s < 0.2f) wide = 0.75f + 1.25f * s;                                  // narrower back
        if (s > 0.65f) wide = std::cos((s - 0.65f) / 0.35f * 1.5708f);           // pointed bow
        float belly = 1.0f - 0.55f * std::pow(0.5f - y, 3.0f);                   // round bottom
        float rake  = s > 0.65f ? 0.07f * (0.5f - y) * (s - 0.65f) / 0.35f : 0;  // slanted bow
        return glm::vec3(s - 0.5f - rake, y, side * 0.5f * wide * belly);
    };

    std::vector<glm::vec3> p;
    const int parts = 32, rows = 4;
    for (int i = 0; i < parts; i++) {
        float a = i / float(parts), b = (i + 1) / float(parts);
        for (int r = 0; r < rows; r++) {
            float low = y0 + (y1 - y0) * r / rows, high = y0 + (y1 - y0) * (r + 1) / rows;
            for (float side : {-1.0f, 1.0f})
                quad(p, point(a, low, side), point(b, low, side), point(b, high, side), point(a, high, side));
        }
        for (float y : {y0, y1})                                                 // floor and top
            quad(p, point(a, y, -1), point(b, y, -1), point(b, y, 1), point(a, y, 1));
    }
    quad(p, point(0, y0, -1), point(0, y0, 1), point(0, y1, 1), point(0, y1, -1));  // back wall
    return Mesh(p);
}

// a sail full of wind: size 1x1, it bulges toward +x
inline Mesh makeSail() {
    auto point = [](float u, float v) {                 // u = across, v = bottom to top
        float bulge = std::sin(u * 3.14159f) * std::sin(v * 2.6f + 0.25f);
        float narrow = 1.0f - 0.2f * v;                 // top edge is shorter
        return glm::vec3(bulge, v - 0.5f, (u - 0.5f) * narrow);
    };
    std::vector<glm::vec3> p;
    const int n = 12;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            float u = i / float(n), v = j / float(n), d = 1.0f / n;
            quad(p, point(u, v), point(u + d, v), point(u + d, v + d), point(u, v + d));
        }
    return Mesh(p);
}

// a cone with its tip at x = 0, opening toward +x (used for the searchlight beam)
inline Mesh makeCone() {
    std::vector<glm::vec3> p;
    for (int i = 0; i < 24; i++) {
        float a = i * 6.28318f / 24, b = (i + 1) * 6.28318f / 24;
        p.insert(p.end(), {glm::vec3(0), {1, 0.5f * std::cos(a), 0.5f * std::sin(a)},
                                         {1, 0.5f * std::cos(b), 0.5f * std::sin(b)}});
    }
    return Mesh(p);
}
