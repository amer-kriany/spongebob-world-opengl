#pragma once

// Measurements shared by the ticket booth, its door and its interior (booth-local metres).
// The booth is built facing +Z: the glass front wall is at z = +kDepth / 2.
// "doorSide" (+1 / -1) mirrors the front wall: the door goes on that side, the sales window opposite.
namespace amusement::booth {

    constexpr float kWidth = 4.4f;            // along the front wall
    constexpr float kDepth = 3.8f;
    constexpr float kHeight = 3.0f;           // top of the glass walls
    constexpr float kLampSourceDrop = 0.44f;  // diffuser drop below the ceiling
    constexpr float kPlinthHeight = 0.2f;
    constexpr float kFloorTop = 0.24f;

    constexpr float kCounterTop = 1.19f;      // = sill of the sales window
    constexpr float kWindowTop = 2.3f;
    constexpr float kWindowCenterX = 0.9f;
    constexpr float kWindowWidth = 1.5f;

    constexpr float kDoorCenterX = 1.3f;
    constexpr float kDoorOpeningWidth = 1.1f;
    constexpr float kDoorLeafWidth = 1.0f;
    constexpr float kDoorLeafHeight = 2.55f;

} // namespace amusement::booth
