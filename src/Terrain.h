#pragma once
#include <cmath>
#include <glm/glm.hpp>

// ---- numbers you can tweak ----
constexpr float GROUND_Y     = 2.0f;    // sand level = dock level, everywhere
constexpr float LAGOON_Y     = 1.85f;   // inner sea surface (just under the sand level)
constexpr float LAGOON_FLOOR = -6.0f;   // inner sea bottom
constexpr float SURFACE      = 40.0f;   // outer sea surface
constexpr float WORLD        = 200.0f;  // half the world size (world = 1200 x 1200 m)
constexpr float BEACH        = 40.0f;   // how wide the sloping beach is (bigger = gentler)

// the lagoon rectangle: sand basin AND water use the same numbers
constexpr float LAGOON_X0 = -200.0f, LAGOON_X1 = 200.0f;
constexpr float LAGOON_Z0 = -200.0f, LAGOON_Z1 = 0.0f;

// ground height at (x, z)
inline float seabedHeight(float x, float z) {
    // harbor side (next to the dock): steep quay
    float harbor = glm::smoothstep(0.0f, 8.0f, LAGOON_Z1 - z);
    // the other three sides: long gentle beach
    float edge  = glm::min(z - LAGOON_Z0, glm::min(x - LAGOON_X0, LAGOON_X1 - x));
    float beach = glm::smoothstep(0.0f, BEACH, edge);

    float basin = glm::min(harbor, beach);      // 0 = sand level, 1 = full depth
    return glm::mix(GROUND_Y, LAGOON_FLOOR, basin);
}
