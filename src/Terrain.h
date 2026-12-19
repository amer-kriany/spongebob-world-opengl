#pragma once
#include <cmath>
#include <glm/glm.hpp>

// ground height at (x, z): wavy sand, plus a flat raised beach in front of the harbor
inline float seabedHeight(float x, float z) {
    float wavy = 0.6f * std::sin(x * 0.3f) * std::cos(z * 0.25f);

    // 0 = normal sand, 1 = flat beach at dock level. Starts at the dock, fades out ~14-24 m away.
    float beach = glm::smoothstep(-4.0f, 0.0f, z) * (1.0f - glm::smoothstep(14.0f, 24.0f, z));
    return glm::mix(wavy, 2.0f, beach);
}
