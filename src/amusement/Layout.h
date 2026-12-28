#pragma once
#include <cmath>
#include <glm/glm.hpp>

// Single source of truth for where things are (zone-local metres, +Z = towards the entrance).
//
//                    north (-Z)
//             +--------------------------+
//             |       coral garden       |
//             |            |             |
//             |  ferris -- O -- carousel |    O = roundabout with the fountain
//             |  wheel     |             |
//             |            |             |
//             +-----------[gate]---------+    fence all around, gate on the +Z side
//                    south (+Z)
namespace amusement::layout {

    constexpr unsigned kSeed = 2027;

    // ---- boundary ----
    constexpr float kHalfSize = 28.0f;          // the fence stands at +-28 m
    constexpr float kGroundMargin = 3.0f;       // grass continues a little outside the fence
    constexpr float kGroundTop = 0.05f;
    constexpr float kGatePillarX = 5.4f;
    constexpr float kGateLampHeight = 10.425f;

    // ---- paving ----
    constexpr float kPavedTop = 0.15f;
    constexpr float kRoundaboutRadius = 6.5f;
    constexpr float kPathHalfWidth = 2.0f;
    constexpr float kOverlap = 0.8f;            // paths reach this far into what they connect

    // ---- rides, each at the end of its own path ----
    constexpr float kWheelX = -20.0f;
    constexpr float kWheelPadDepth = 8.0f;      // along X
    constexpr float kWheelPadWidth = 18.0f;     // along Z
    constexpr float kCarouselX = 20.0f;
    constexpr float kCarouselPadRadius = 6.5f;
    constexpr float kGardenZ = -19.0f;
    constexpr float kGardenWidth = 18.0f;
    constexpr float kGardenDepth = 8.0f;

    // ---- entrance ----
    constexpr float kBoothX = 7.4f;             // walk-in ticket rooms either side of the avenue
    constexpr float kBoothZ = 23.5f;

    inline const glm::vec3 kWheelPosition{kWheelX, kPavedTop, 0.0f};
    inline const glm::vec3 kCarouselPosition{kCarouselX, kPavedTop, 0.0f};

    // centre + half sizes of an axis-aligned rectangle on the ground
    struct Rect { float cx, cz, hx, hz; };

    constexpr Rect rectBetween(float x0, float x1, float z0, float z1)
    {
        return Rect{(x0 + x1) * 0.5f, (z0 + z1) * 0.5f,
                    (x1 > x0 ? x1 - x0 : x0 - x1) * 0.5f, (z1 > z0 ? z1 - z0 : z0 - z1) * 0.5f};
    }

    // the four paths leaving the roundabout
    inline constexpr Rect kPaths[4] = {
        // south: to the gate
        rectBetween(-kPathHalfWidth, kPathHalfWidth, kRoundaboutRadius - kOverlap, kHalfSize + 1.0f),
        // west: to the Ferris wheel
        rectBetween(kWheelX + kWheelPadDepth * 0.5f - kOverlap, -(kRoundaboutRadius - kOverlap), -kPathHalfWidth, kPathHalfWidth),
        // east: to the carousel
        rectBetween(kRoundaboutRadius - kOverlap, kCarouselX - kCarouselPadRadius + kOverlap, -kPathHalfWidth, kPathHalfWidth),
        // north: to the coral garden
        rectBetween(-kPathHalfWidth, kPathHalfWidth, -(kRoundaboutRadius - kOverlap), kGardenZ + kGardenDepth * 0.5f + 0.5f),
    };

    inline constexpr Rect kWheelPad{kWheelX, 0.0f, kWheelPadDepth * 0.5f, kWheelPadWidth * 0.5f};
    inline constexpr Rect kGardenBed{0.0f, kGardenZ, kGardenWidth * 0.5f, kGardenDepth * 0.5f};

    inline bool inRect(float x, float z, const Rect& r, float margin)
    {
        return std::fabs(x - r.cx) < r.hx + margin && std::fabs(z - r.cz) < r.hz + margin;
    }

    // True where something stands or is paved (used to keep grass tufts out of the way).
    inline bool isOccupied(float x, float z, float margin = 0.5f)
    {
        const float r = kRoundaboutRadius + margin;
        if (x * x + z * z < r * r) return true;

        const float pad = kCarouselPadRadius + margin;
        if ((x - kCarouselX) * (x - kCarouselX) + z * z < pad * pad) return true;

        for (const Rect& path : kPaths)
            if (inRect(x, z, path, margin)) return true;
        if (inRect(x, z, kWheelPad, margin)) return true;
        if (inRect(x, z, kGardenBed, margin + 0.6f)) return true;

        for (float side : {-1.0f, 1.0f})
            if (inRect(x, z, Rect{side * kBoothX, kBoothZ, 2.8f, 3.0f}, margin)) return true;
        return inRect(x, z, Rect{0.0f, kHalfSize, kGatePillarX + 1.5f, 2.0f}, margin);   // gate
    }

} // namespace amusement::layout
