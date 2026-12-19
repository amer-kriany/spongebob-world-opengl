#pragma once
#include "Camera.h"
#include "DockFence.h"

// a box fixed to a moving object: center and size are in the object's own space
inline Box localBox(const glm::mat4& place, glm::vec3 center, glm::vec3 size) {
    return {center - size / 2.0f, center + size / 2.0f, glm::inverse(place)};
}

// ---------- things that never move ----------
inline std::vector<Box> harborSolids() {
    std::vector<Box> solids = {
        {{-6.0f, 1.8f, -1.5f},  {6.0f, 2.2f, 1.5f}},    // main deck
        {{-6.0f, 1.8f, -7.5f},  {-3.0f, 2.2f, -1.5f}},  // left arm
        {{3.0f, 1.8f, -7.5f},   {6.0f, 2.2f, -1.5f}},   // right arm
        {{-4.0f, 2.0f, -1.5f},  {-1.6f, 6.0f, 1.9f}},   // kiosk
        {{-5.7f, 2.0f, 0.8f},   {-5.3f, 7.0f, 1.2f}},   // left lamp post
        {{5.3f, 2.0f, 0.8f},    {5.7f, 7.0f, 1.2f}},    // right lamp post
        {{4.8f, 2.0f, -3.2f},   {5.2f, 7.0f, -2.8f}},   // crane post
        {{-0.5f, 3.9f, 1.6f},   {4.1f, 5.3f, 2.0f}},    // HARBOR sign
        {{7.0f, 0.9f, -6.0f},   {10.0f, 4.1f, 0.0f}},   // barge + crates
    };

    // fence walls: one thin box per fence piece
    for (const Piece& f : dockFence()) {
        glm::vec2 low = glm::min(f.a, f.b) - 0.15f, high = glm::max(f.a, f.b) + 0.15f;
        solids.push_back({{low.x, 0.0f, low.y}, {high.x, 3.0f, high.y}});
    }


    // dock piles
    for (glm::vec2 p : dockPiles())
        solids.push_back({{p.x - 0.3f, -8.0f, p.y - 0.3f}, {p.x + 0.3f, 2.0f, p.y + 0.3f}});

    return solids;
}

// ---------- moving things (call every frame with the same matrix used to draw them) ----------

// submarine: hull shell + hatch frame. The hole on top stays open so you can fly in;
// the lid blocks it while it is closed.
inline std::vector<Box> submarineSolids(const glm::mat4& place, float hatch) {
    std::vector<Box> s = {
        localBox(place, {0, -1.0f, 0},     {4.0f, 0.4f, 2.2f}),    // bottom
        localBox(place, {0, 0, 1.05f},     {4.6f, 1.9f, 0.2f}),    // side wall
        localBox(place, {0, 0, -1.05f},    {4.6f, 1.9f, 0.2f}),    // side wall
        localBox(place, {2.3f, 0, 0},      {0.4f, 1.8f, 2.0f}),    // front
        localBox(place, {-2.3f, 0, 0},     {0.4f, 1.8f, 2.0f}),    // back
        localBox(place, {1.5f, 1.0f, 0},   {1.0f, 0.4f, 1.8f}),    // roof, in front of the hole
        localBox(place, {-1.5f, 1.0f, 0},  {1.0f, 0.4f, 1.8f}),    // roof, behind the hole
        localBox(place, {0, 1.0f, 0.8f},   {2.0f, 0.4f, 0.5f}),    // roof, beside the hole
        localBox(place, {0, 1.0f, -0.8f},  {2.0f, 0.4f, 0.5f}),
        localBox(place, {1.0f, 1.45f, 0},  {0.1f, 0.8f, 1.1f}),    // hatch frame
        localBox(place, {-1.0f, 1.45f, 0}, {0.1f, 0.8f, 1.1f}),
        localBox(place, {0, 1.45f, 0.5f},  {2.1f, 0.8f, 0.1f}),
        localBox(place, {0, 1.45f, -0.5f}, {2.1f, 0.8f, 0.1f}),
        localBox(place, {-1.5f, 1.4f, 0},  {0.5f, 1.2f, 0.4f}),    // periscope
        localBox(place, {-2.7f, 0, 0},     {0.4f, 1.7f, 1.7f}),    // propeller
    };
    if (hatch < 20.0f)                                             // closed lid
        s.push_back(localBox(place, {0, 1.85f, 0}, {2.1f, 0.15f, 1.1f}));
    return s;
}

inline std::vector<Box> pufferSolids(const glm::mat4& place) {
    return { localBox(place, {0, 0, 0}, {3.4f, 2.9f, 2.9f}) };
}

inline std::vector<Box> shellSolids(const glm::mat4& place) {
    return {
        localBox(place, {0, -0.4f, 0},    {4.0f, 0.5f, 1.8f}),   // hull
        localBox(place, {-0.3f, 1.0f, 0}, {4.6f, 2.6f, 2.4f}),   // shell
    };
}

inline std::vector<Box> cargoSolids(const glm::mat4& place) {
    return {
        localBox(place, {0, 0, 0},       {41, 5, 10}),        // hull
        localBox(place, {22, 0, 0},      {6, 5, 6}),          // bow
        localBox(place, {-14.5f, 8, 0},  {9, 12, 8.4f}),      // bridge + funnel
        localBox(place, {6, 5, 0},       {22, 4.6f, 10}),     // containers
    };
}

inline std::vector<Box> galleonSolids(const glm::mat4& place) {
    std::vector<Box> s = {
        localBox(place, {0, 0, 0},     {26, 4.2f, 7.2f}),     // hull
        localBox(place, {14, 0, 0},    {4, 4, 4.5f}),         // bow
        localBox(place, {-10, 4, 0},   {7.4f, 5, 7.4f}),      // stern castle
    };
    const float mx[3] = {-5, 3, 10}, mh[3] = {17, 21, 14};
    for (int i = 0; i < 3; i++) {
        s.push_back(localBox(place, {mx[i], 2 + mh[i] / 2, 0},          {1, mh[i], 1}));            // mast
        s.push_back(localBox(place, {mx[i] + 0.7f, 2 + mh[i] * 0.45f, 0}, {1.2f, mh[i] * 0.5f, 8})); // sail
    }
    return s;
}
