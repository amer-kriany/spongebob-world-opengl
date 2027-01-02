#include "house/geometry/ProceduralMeshes.h"
#include <vector>
#include "house/core/HouseConfig.h"

namespace house::geometry {

namespace {
    // point on a window circle drawn ON the curved wall (same formula as the shader's cut-out)
    glm::vec3 windowPoint(float window, float t, float radius, float scale) {
        const float y = kWindowY + radius * std::sin(t);
        const float angle = window + radius * std::cos(t) / shellRadius(y);
        return around(angle, shellRadius(y) * scale, y);
    }
    void quad(std::vector<glm::vec3>& out, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d) {
        out.insert(out.end(), {a, b, c, c, b, d});
    }
    constexpr int kRound = 96;
}

Mesh makeShell() {
    const int around_ = 144, up = 56;
    std::vector<glm::vec3> out;
    // The wall used to stop at kShellTop and left a round hole (radius ~3.5) in the roof.
    // Continue the same ellipsoid up to its apex so the dome is closed.
    // Rows are spaced by elevation angle, which keeps the top smooth.
    const float bottom = std::asin(-kBellyY / kHalfHeight);   // floor, y = 0
    const float apex = kPi * 0.5f;
    auto point = [&](int i, int j) {
        const float phi = bottom + (apex - bottom) * j / up;
        return around(2.0f * kPi * i / around_, kRadius * std::cos(phi), kBellyY + kHalfHeight * std::sin(phi));
    };
    for (int i = 0; i < around_; ++i)
        for (int j = 0; j < up; ++j) quad(out, point(i, j), point(i, j + 1), point(i + 1, j), point(i + 1, j + 1));
    return Mesh(out);
}

Mesh makeWindowReveal(float angle) {
    std::vector<glm::vec3> out;
    for (int i = 0; i < kRound; ++i) {
        const float a = 2.0f * kPi * i / kRound, b = 2.0f * kPi * (i + 1) / kRound;
        quad(out, windowPoint(angle, a, kWindowR, 1.0f), windowPoint(angle, a, kWindowR, kInnerScale),
             windowPoint(angle, b, kWindowR, 1.0f), windowPoint(angle, b, kWindowR, kInnerScale));
    }
    return Mesh(out);
}

Mesh makeWindowTrim(float angle, float scale, float thickness) {
    const int sides = 16;
    auto point = [&](int i, int j) {
        const float t = 2.0f * kPi * i / kRound, v = 2.0f * kPi * j / sides;
        const glm::vec3 c = windowPoint(angle, t, kWindowR, scale);
        const glm::vec3 tangent = glm::normalize(windowPoint(angle, t + 0.01f, kWindowR, scale) - c);
        const glm::vec3 out = glm::normalize(glm::vec3(c.x, 0.0f, c.z));
        const glm::vec3 side = glm::normalize(glm::cross(tangent, out));
        return c + (out * glm::vec3(std::cos(v)) + side * glm::vec3(std::sin(v))) * glm::vec3(thickness);
    };
    std::vector<glm::vec3> mesh;
    for (int i = 0; i < kRound; ++i)
        for (int j = 0; j < sides; ++j) quad(mesh, point(i, j), point(i, j + 1), point(i + 1, j), point(i + 1, j + 1));
    return Mesh(mesh);
}

Mesh makeWindowPane(float angle) {
    std::vector<glm::vec3> out;
    const float mid = (1.0f + kInnerScale) * 0.5f;
    const int rings = 6;
    auto point = [&](int i, int k) {
        return windowPoint(angle, 2.0f * kPi * i / kRound, kWindowR * k / rings, mid);
    };
    for (int i = 0; i < kRound; ++i)
        for (int k = 0; k < rings; ++k) quad(out, point(i, k), point(i, k + 1), point(i + 1, k), point(i + 1, k + 1));
    return Mesh(out);
}

} // namespace house::geometry
