#pragma once
#include <glm/glm.hpp>
#include <vector>

// one straight piece of fence: from point a to point b (x, z)
struct Piece { glm::vec2 a, b; };

// the dock fence outline. Right side has a gap (z from -1 to -6) for loading the barge.
// Dock.h draws it, Solids.h makes it solid.
inline std::vector<Piece> dockFence() {
    return {
        {{-6, 1.5f},  {6, 1.5f}},
        {{6, 1.5f},   {6, -1.0f}},     // ---- gap here ----
        {{6, -6.0f},  {6, -7.5f}},
        {{6, -7.5f},  {3, -7.5f}},
        {{3, -7.5f},  {3, -1.5f}},
        {{3, -1.5f},  {-3, -1.5f}},
        {{-3, -1.5f}, {-3, -7.5f}},
        {{-3, -7.5f}, {-6, -7.5f}},
        {{-6, -7.5f}, {-6, 1.5f}},
    };
}
