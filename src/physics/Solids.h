#pragma once
#include "core/Camera.h"
#include "harbor/DockFence.h"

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





// big ships: hull boxes go down to the sea floor (y = -10), so you can't swim under them
inline std::vector<Box> cargoSolids(const glm::mat4& place) {
    return {
        localBox(place, {0, -3.65f, 0},     {40.4f, 12.7f, 10.4f}),   // hull, down to the floor
        localBox(place, {21.25f, -3.65f, 0}, {2.5f, 12.7f, 10.4f}),   // bow, wide part
        localBox(place, {23.85f, -3.65f, 0}, {2.7f, 12.7f, 5.4f}),    // bow, tip
        localBox(place, {-14, 5.5f, 0},     {8.4f, 6.2f, 8.4f}),      // bridge
        localBox(place, {-14, 9.2f, 0},     {7.4f, 1.8f, 7.4f}),      // upper bridge
        localBox(place, {-16, 11.8f, 0},    {3.2f, 4.8f, 3.2f}),      // funnel
        localBox(place, {-12, 12.5f, 0},    {3.4f, 4.6f, 3.4f}),      // mast + radar
        localBox(place, {4.4f, 4.95f, 0},   {23.4f, 4.6f, 9.2f}),     // all the containers
    };
}

inline std::vector<Box> galleonSolids(const glm::mat4& place) {
    std::vector<Box> s = {
        localBox(place, {0, -3.9f, 0},      {26.2f, 12.2f, 7.4f}),    // hull, down to the floor
        localBox(place, {13.9f, -3.9f, 0},  {1.8f, 12.2f, 7.2f}),     // bow, wide part
        localBox(place, {15.7f, -3.9f, 0},  {1.8f, 12.2f, 3.6f}),     // bow, tip
        localBox(place, {-10, 3.7f, 0},     {7.6f, 3.6f, 7.8f}),      // stern castle
        localBox(place, {-13, 5.9f, 0},     {1.0f, 1.0f, 1.0f}),      // lantern
        localBox(place, {16.5f, 3.5f, 0},   {7.4f, 1.8f, 0.8f}),      // bowsprit
    };
    const float mx[3] = {-5, 3, 10}, mh[3] = {17, 21, 14};
    for (int i = 0; i < 3; i++) {
        s.push_back(localBox(place, {mx[i],        2 + mh[i] / 2,       0}, {0.9f, mh[i], 0.9f}));              // mast
        s.push_back(localBox(place, {mx[i],        2 + mh[i] * 0.7f,    0}, {0.9f, 0.6f, 9.4f}));               // yard
        s.push_back(localBox(place, {mx[i] + 0.7f, 2 + mh[i] * 0.45f,   0}, {1.8f, mh[i] * 0.5f + 0.5f, 8.4f})); // sail
        s.push_back(localBox(place, {mx[i] + 1.0f, 2 + mh[i] + 0.5f,    0}, {2.4f, 1.4f, 0.5f}));               // flag
    }
    return s;
}
