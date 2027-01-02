#pragma once
#include <cmath>
#include <glm/glm.hpp>

// Every dimension of the pineapple house. Local space: floor centre at the origin, front door faces -Z.
namespace house {

constexpr float kPi = 3.14159265f;

// pineapple body: an ellipsoid cut at the floor and at the top
constexpr float kRadius = 8.0f, kBellyY = 4.2f, kHalfHeight = 7.0f, kShellTop = 10.5f;
constexpr float kInnerScale = 0.975f;                       // inner wall = outer skin shrunk in x/z
constexpr float kWallInner = 6.25f, kWallOuter = 8.05f;     // collision ring

constexpr float kWindowY = 3.0f, kWindowR = 0.95f;
constexpr int kWindowCount = 5;
constexpr float kWindowAngles[kWindowCount] = {0.785f, -0.785f, 1.92f, -1.92f, kPi};   // from the front
constexpr float kDoorHalfWidth = 1.35f, kDoorTop = 3.3f;    // hole in the skin

inline float shellRadius(float y) {
    const float t = (y - kBellyY) / kHalfHeight;
    return kRadius * std::sqrt(1.0f - t * t);
}

// point at `angle` around the house (0 = front), `radius` from the axis, height y
inline glm::vec3 around(float angle, float radius, float y) {
    return {radius * std::sin(angle), y, -radius * std::cos(angle)};
}

} // namespace house
