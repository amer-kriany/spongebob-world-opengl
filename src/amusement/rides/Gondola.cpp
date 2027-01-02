#include "amusement/rides/Gondola.h"

#include "amusement/engine/Math.h"
#include "amusement/engine/PartBuilder.h"
#include "amusement/structures/GlassDoor.h"

namespace amusement {
namespace {
    // cabin-local metres
    constexpr float kHalfW = 0.85f;                 // along X: the door end is +X
    constexpr float kHalfD = 0.75f;                 // along Z: between the two rims of the wheel
    constexpr float kFloorTop = -2.05f;
    constexpr float kWallBottom = kFloorTop - 0.02f;    // walls start inside the floor
    constexpr float kPanelTop = -1.55f;             // solid panel up to here, glass above
    constexpr float kWallTop = -0.75f;              // = underside of the roof
    constexpr float kPostTop = kWallTop + 0.05f;    // posts end inside the roof

    constexpr float kDoorHalf = 0.37f;              // half width of the doorway
    constexpr float kDoorOffset = -0.12f;           // slight shift right when viewed from outside
    constexpr float kDoorLeafWidth = 0.72f;
    constexpr float kDoorLeafHeight = kWallTop + 0.03f - kFloorTop;   // reaches 3 cm into the roof
    constexpr float kDoorHandleHeight = 0.78f;

    // (Parts that meet are pushed a little into each other: faces at exactly the same height flicker.)

    const Material kGlass = glass({0.75f, 0.90f, 1.00f}, 0.22f);
    const Material kSteel = solid({0.80f, 0.83f, 0.90f});
    const Material kLamp = light({1.00f, 0.95f, 0.70f});

    struct Look {
        Material body;       // lower panels
        Material frame;      // rails, posts, jambs
        Material roof;
        Material seat;       // same colour as the cabin
        Material seatBase;
        Material floor;
    };

    // One wall: solid lower panel, glass band, top rail.
    // alongX: the wall runs along X at z = `at`; otherwise it runs along Z at x = `at`. `from`..`to` is its extent.
    void addWall(SceneObject& parent, const ShapeLibrary& lib, const Look& look,
                 bool alongX, float at, float from, float to)
    {
        const float length = to - from;
        const float mid = (from + to) * 0.5f;
        const auto position = [&](float y) { return alongX ? glm::vec3(mid, y, at) : glm::vec3(at, y, mid); };
        const auto size = [&](float height, float thickness) {
            return alongX ? glm::vec3(length, height, thickness) : glm::vec3(thickness, height, length);
        };

        addPart(parent, lib.cube, look.body, position((kWallBottom + kPanelTop) * 0.5f),
                size(kPanelTop - kWallBottom, 0.05f));

        const float glassBottom = kPanelTop - 0.02f;
        const float glassTop = kWallTop - 0.03f;
        addPart(parent, lib.cube, kGlass, position((glassBottom + glassTop) * 0.5f),
                size(glassTop - glassBottom, 0.03f));

        addPart(parent, lib.cube, look.frame, position(kWallTop - 0.01f), size(0.08f, 0.07f));
    }

    // A bench with its back against the wall at z = side * kHalfD.
    void addBench(SceneObject& parent, const ShapeLibrary& lib, const Look& look, float side)
    {
        const float z = side * 0.5f;
        addPart(parent, lib.cube, look.seatBase, {0.0f, kFloorTop + 0.15f, z}, {1.35f, 0.3f, 0.4f});
        addPart(parent, lib.cube, look.seat, {0.0f, kFloorTop + 0.35f, z}, {1.35f, 0.1f, 0.44f});          // cushion
        addPart(parent, lib.cube, look.seat, {0.0f, kFloorTop + 0.65f, side * 0.70f}, {1.35f, 0.5f, 0.08f}); // backrest
    }
}

Gondola::Gondola(const ShapeLibrary& lib, const glm::vec3& color)
{
    const Look look{solid(color), solid(color * 0.8f), solid(color * 0.65f),
                    solid(color), solid(color * 0.7f), solid(color * 0.55f)};

    // hanger: a cross bar between the two rims, and two rods down into the roof
    addBeam(*this, lib.cylinder, kSteel, {0.0f, 0.0f, -0.95f}, {0.0f, 0.0f, 0.95f}, 0.14f);
    for (float z : {-0.55f, 0.55f})
        addBeam(*this, lib.cylinder, kSteel, {0.0f, 0.0f, z}, {0.0f, kPostTop, z}, 0.08f);

    auto& body = addChild<SceneObject>();
    m_body = &body;

    // floor and corner posts
    addPart(body, lib.cube, look.floor, {0.0f, kFloorTop - 0.05f, 0.0f}, {2.0f * kHalfW + 0.1f, 0.1f, 2.0f * kHalfD + 0.1f});
    for (float sx : {-1.0f, 1.0f})
        for (float sz : {-1.0f, 1.0f})
            addPart(body, lib.cylinder, look.frame, {sx * kHalfW, (kWallBottom + kPostTop) * 0.5f, sz * kHalfD},
                    {0.1f, kPostTop - kWallBottom, 0.1f});

    // walls: both long sides, the back end, and the door end with a doorway in the middle
    for (float side : {-1.0f, 1.0f})
        addWall(body, lib, look, true, side * kHalfD, -kHalfW, kHalfW);
    addWall(body, lib, look, false, -kHalfW, -kHalfD, kHalfD);
    addWall(body, lib, look, false, kHalfW, kDoorOffset + kDoorHalf, kHalfD);
    addWall(body, lib, look, false, kHalfW, -kHalfD, kDoorOffset - kDoorHalf);
    for (float side : {-1.0f, 1.0f})
        addPart(body, lib.cube, look.frame,
                {kHalfW, (kWallBottom + kPostTop) * 0.5f, kDoorOffset + side * kDoorHalf},
                {0.08f, kPostTop - kWallBottom, 0.06f});   // door jambs

    // the door: a closed glass door (like the ones of the ticket rooms), hinged at +Z, opening the cabin's end.
    // The door is built facing +Z, so a parent node turns it 90 degrees to face +X.
    auto& hinge = body.addChild<SceneObject>();
    hinge.transform().position = {kHalfW, kFloorTop, kDoorOffset + kDoorHalf};
    hinge.transform().rotation.y = math::kHalfPi;
    hinge.addChild<GlassDoor>(lib, -1.0f, kDoorLeafWidth, kDoorLeafHeight, kDoorHandleHeight);

    // two benches facing each other, the aisle between them leads to the door
    for (float side : {-1.0f, 1.0f})
        addBench(body, lib, look, side);

    // roof: slab plus a flat dome, and a lamp hanging from it
    addPart(body, lib.cube, look.roof, {0.0f, kWallTop + 0.04f, 0.0f}, {2.0f, 0.08f, 1.8f});
    addPart(body, lib.cone, look.roof, {0.0f, kWallTop + 0.21f, 0.0f}, {1.9f, 0.28f, 1.7f});
    addPart(body, lib.cylinder, kSteel, {0.0f, kWallTop - 0.05f, 0.0f}, {0.03f, 0.2f, 0.03f});
    addPart(body, lib.sphere, kLamp, {0.0f, kWallTop - 0.2f, 0.0f}, glm::vec3(0.16f));
}

void Gondola::setFacing(float radians)
{
    m_body->transform().rotation.y = radians;
}

} // namespace amusement
