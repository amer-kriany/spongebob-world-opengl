#include "amusement/structures/TicketBooth.h"

#include <algorithm>
#include <cmath>
#include <memory>
#include "amusement/Palette.h"
#include "amusement/engine/PartBuilder.h"
#include "amusement/engine/PixelText.h"
#include "amusement/structures/BoothDimensions.h"
#include "amusement/structures/BoothInterior.h"
#include "amusement/structures/GlassDoor.h"

namespace amusement {
namespace {
    using namespace booth;

    constexpr float kHalfW = kWidth * 0.5f;
    constexpr float kHalfD = kDepth * 0.5f;
    constexpr float kMaxPane = 1.5f;           // longer glass walls get a mullion about every 1.5 m
    // Two faces at exactly the same height flicker (z-fighting), so parts that meet are pushed
    // a little INTO each other: walls start inside the plinth, posts and top rails end inside the roof.
    constexpr float kWallBottom = kPlinthHeight - 0.02f;
    constexpr float kPostTop = kHeight + 0.05f;
    constexpr float kStandOffset = 0.8f;       // the interaction point is this far in front of the door

    const Material kFrame = metal({0.55f, 0.63f, 0.70f}, 0.82f, 92.0f);
    const Material kGlass = glass({0.75f, 0.90f, 1.00f}, 0.22f);
    const Material kFloor = textured({1.0f, 0.95f, 0.88f}, TextureId::Wood);
    const Material kApron = solid({0.20f, 0.60f, 0.70f});
    const Material kLedge = solid({0.96f, 0.93f, 0.85f});
    const Material kRoof = metal({0.62f, 0.08f, 0.15f}, 0.88f, 96.0f);
    const Material kRoofInterior = metal({0.48f, 0.07f, 0.12f}, 0.55f, 18.0f);
    const Material kRoofTrim = metal({0.55f, 0.63f, 0.70f}, 0.82f, 92.0f);
    const Material kSign = light({1.00f, 0.85f, 0.35f});
    const Material kSignPost = solid({0.25f, 0.27f, 0.32f});
    const Material kSignText = solid({0.10f, 0.12f, 0.22f});

    // Glass wall along X (at depth z), from x0 to x1, split into panes with mullions.
    // The wall reaches 3 cm above y1 (into the roof) so nothing shares the roof's underside.
    void addWallX(SceneObject& parent, const ShapeLibrary& lib, float x0, float x1, float y0, float y1, float z)
    {
        const int panes = std::max(1, static_cast<int>(std::ceil((x1 - x0) / kMaxPane)));
        const float w = (x1 - x0) / panes;
        const float paneTop = y1 - 0.03f;                      // the glass ends inside the top rail
        for (int i = 0; i < panes; ++i) {
            const float a = x0 + w * i, mid = a + w * 0.5f;
            addPart(parent, lib.cube, kGlass, {mid, (y0 + paneTop) * 0.5f, z}, {w, paneTop - y0, 0.03f});
            addPart(parent, lib.cube, kFrame, {mid, y0 + 0.04f, z}, {w, 0.08f, 0.07f});
            addPart(parent, lib.cube, kFrame, {mid, y1 - 0.025f, z}, {w, 0.11f, 0.07f});
            if (i > 0) addPart(parent, lib.cube, kFrame, {a, (y0 + y1 + 0.03f) * 0.5f, z}, {0.07f, y1 - y0 + 0.03f, 0.07f});
        }
    }

    // Glass wall along Z (at x), from z0 to z1.
    void addWallZ(SceneObject& parent, const ShapeLibrary& lib, float z0, float z1, float y0, float y1, float x)
    {
        const int panes = std::max(1, static_cast<int>(std::ceil((z1 - z0) / kMaxPane)));
        const float w = (z1 - z0) / panes;
        const float paneTop = y1 - 0.03f;
        for (int i = 0; i < panes; ++i) {
            const float a = z0 + w * i, mid = a + w * 0.5f;
            addPart(parent, lib.cube, kGlass, {x, (y0 + paneTop) * 0.5f, mid}, {0.03f, paneTop - y0, w});
            addPart(parent, lib.cube, kFrame, {x, y0 + 0.04f, mid}, {0.07f, 0.08f, w});
            addPart(parent, lib.cube, kFrame, {x, y1 - 0.025f, mid}, {0.07f, 0.11f, w});
            if (i > 0) addPart(parent, lib.cube, kFrame, {x, (y0 + y1 + 0.03f) * 0.5f, a}, {0.07f, y1 - y0 + 0.03f, 0.07f});
        }
    }
}

TicketBooth::TicketBooth(const ShapeLibrary& lib, float doorSide)
    : m_doorSide(doorSide)
{
    buildBase(lib);
    buildGlassWalls(lib);
    buildFront(lib);
    buildRoof(lib);

    m_interior = &addChild<BoothInterior>(lib, doorSide);

    m_door = &addChild<GlassDoor>(lib, doorSide, kDoorLeafWidth, kDoorLeafHeight);
    const float hingeX = doorSide * (kDoorCenterX + kDoorOpeningWidth * 0.5f);   // hinge on the outer edge
    m_door->transform().position = {hingeX, kFloorTop, kHalfD};
}

void TicketBooth::buildBase(const ShapeLibrary& lib)
{
    addPart(*this, lib.cube, palette::stone, {0.0f, kPlinthHeight * 0.5f, 0.0f},
            {kWidth + 0.4f, kPlinthHeight, kDepth + 0.4f});
    addPart(*this, lib.cube, kFloor, {0.0f, kFloorTop - 0.02f, 0.0f}, {kWidth - 0.1f, 0.04f, kDepth - 0.1f});

    // corner posts
    for (float sx : {-1.0f, 1.0f})
        for (float sz : {-1.0f, 1.0f})
            addPart(*this, lib.cylinder, kFrame, {sx * kHalfW, (kWallBottom + kPostTop) * 0.5f, sz * kHalfD},
                    {0.16f, kPostTop - kWallBottom, 0.16f});
}

void TicketBooth::buildGlassWalls(const ShapeLibrary& lib)
{
    addWallX(*this, lib, -kHalfW, kHalfW, kWallBottom, kHeight, -kHalfD);        // back
    for (float side : {-1.0f, 1.0f})
        addWallZ(*this, lib, -kHalfD, kHalfD, kWallBottom, kHeight, side * kHalfW);   // sides
}

// Front wall: fixed glass, the sales window (counter apron + ledge + glass above) and the door frame.
void TicketBooth::buildFront(const ShapeLibrary& lib)
{
    const float s = m_doorSide;
    const float doorLeft = kDoorCenterX - kDoorOpeningWidth * 0.5f;     // door opening, measured for s = +1
    const float doorRight = kDoorCenterX + kDoorOpeningWidth * 0.5f;
    const float windowLeft = kWindowCenterX - kWindowWidth * 0.5f;      // window, measured for s = -1 side
    const float windowRight = kWindowCenterX + kWindowWidth * 0.5f;

    // fixed glass between the corners, the window and the door
    auto fixedPane = [&](float a, float b) {
        addWallX(*this, lib, std::min(s * a, s * b), std::max(s * a, s * b), kWallBottom, kHeight, kHalfD);
    };
    fixedPane(-kHalfW, -windowRight);
    fixedPane(-windowLeft, doorLeft);
    fixedPane(doorRight, kHalfW);

    // sales window (on the opposite side of the door)
    const float xw = -s * kWindowCenterX;
    addPart(*this, lib.cube, kApron, {xw, (kWallBottom + kCounterTop) * 0.5f, kHalfD},
            {kWindowWidth, kCounterTop - kWallBottom, 0.1f});
    addWallX(*this, lib, xw - kWindowWidth * 0.5f, xw + kWindowWidth * 0.5f, kWindowTop, kHeight, kHalfD);
    for (float side : {-1.0f, 1.0f})
        addPart(*this, lib.cube, kFrame, {xw + side * kWindowWidth * 0.5f, (kCounterTop + kWindowTop) * 0.5f, kHalfD},
                {0.07f, kWindowTop - kCounterTop, 0.1f});
    addPart(*this, lib.cube, kFrame, {xw, kWindowTop, kHalfD}, {kWindowWidth, 0.08f, 0.1f});
    addPart(*this, lib.cube, kLedge, {xw, kCounterTop + 0.03f, kHalfD + 0.3f}, {kWindowWidth + 0.3f, 0.06f, 0.6f});

    // door frame: header and the two jambs
    const float xd = s * kDoorCenterX;
    addPart(*this, lib.cube, kFrame, {xd, kFloorTop + kDoorLeafHeight + 0.12f, kHalfD},
            {kDoorOpeningWidth + 0.1f, 0.24f, 0.1f});
    for (float side : {-1.0f, 1.0f})
        addPart(*this, lib.cube, kFrame, {xd + side * kDoorOpeningWidth * 0.5f, (kWallBottom + kPostTop) * 0.5f, kHalfD},
                {0.07f, kPostTop - kWallBottom, 0.1f});
}

void TicketBooth::buildRoof(const ShapeLibrary& lib)
{
    addPart(*this, lib.cube, kRoof, {0.0f, kHeight + 0.11f, 0.0f}, {kWidth + 0.8f, 0.22f, kDepth + 0.8f});
    addPart(*this, lib.cube, kRoofInterior, {0.0f, kHeight + 0.015f, 0.0f},
            {kWidth + 0.6f, 0.02f, kDepth + 0.6f});

    // metal trim: four strips around the roof edge, hanging 3 cm below it. (A full slab here would
    // share its underside with the roof and flicker.)
    const float trimW = kWidth + 0.9f, trimD = kDepth + 0.9f;
    const float trimY = kHeight + 0.025f;
    for (float side : {-1.0f, 1.0f}) {
        addPart(*this, lib.cube, kRoofTrim, {0.0f, trimY, side * (trimD * 0.5f - 0.05f)}, {trimW, 0.11f, 0.1f});
        addPart(*this, lib.cube, kRoofTrim, {side * (trimW * 0.5f - 0.05f), trimY, 0.0f}, {0.1f, 0.11f, trimD - 0.2f});
    }

    // glowing sign above the front
    const float signZ = kHalfD + 0.2f;
    for (float side : {-1.0f, 1.0f})
        addPart(*this, lib.cylinder, kSignPost, {side * 1.3f, kHeight + 0.55f, signZ}, {0.08f, 0.7f, 0.08f});
    addPart(*this, lib.cube, kSignPost, {0.0f, kHeight + 0.92f, signZ}, {3.0f, 0.55f, 0.12f});
    addPart(*this, lib.cube, kSign, {0.0f, kHeight + 0.92f, signZ + 0.07f}, {2.7f, 0.4f, 0.04f});

    // the word on the sign: one mesh made from pixel letters, set 1 cm in front of the panel
    const MeshPtr label = std::make_shared<Mesh>(makeTextMesh("TICKETS", 0.062f, 0.04f));
    addPart(*this, label, kSignText, {0.0f, kHeight + 0.92f, signZ + 0.12f});
}

std::vector<Collider> TicketBooth::colliders() const
{
    const float s = m_doorSide;
    constexpr float h = kHeight + 0.2f;
    constexpr float thickness = 0.3f;
    const float doorLeft = kDoorCenterX - kDoorOpeningWidth * 0.5f;
    const float doorRight = kDoorCenterX + kDoorOpeningWidth * 0.5f;

    std::vector<Collider> out;
    out.push_back(Collider{{0.0f, h * 0.5f, -kHalfD}, {kWidth + 0.2f, h, thickness}});                  // back wall
    for (float side : {-1.0f, 1.0f})
        out.push_back(Collider{{side * kHalfW, h * 0.5f, 0.0f}, {thickness, h, kDepth + 0.2f}});         // side walls

    // front wall: both pieces beside the doorway, and the part above the door
    auto frontPiece = [&](float a, float b) {
        const float x0 = std::min(s * a, s * b), x1 = std::max(s * a, s * b);
        out.push_back(Collider{{(x0 + x1) * 0.5f, h * 0.5f, kHalfD}, {x1 - x0, h, thickness}});
    };
    frontPiece(-kHalfW, doorLeft);
    frontPiece(doorRight, kHalfW);
    out.push_back(Collider{{s * kDoorCenterX, kFloorTop + kDoorLeafHeight + 0.2f, kHalfD},
                           {kDoorOpeningWidth, 0.4f, thickness}});

    out.push_back(Collider{{0.0f, kHeight + 0.2f, 0.0f}, {kWidth + 0.8f, 0.5f, kDepth + 0.8f}});         // roof

    appendColliders(out, *m_interior, m_interior->transform().position);
    return out;
}

std::vector<Collider> TicketBooth::dynamicColliders() const
{
    std::vector<Collider> out;
    // the leaf box is turned by the door's rotation, so it pushes the player out of its swing
    appendDynamicColliders(out, *m_door, m_door->transform().position, m_door->transform().rotation.y);
    return out;
}

glm::vec3 TicketBooth::interactionPoint() const
{
    // a spot just outside the door, mapped from booth space into the parent's space
    const glm::vec3 local(m_doorSide * kDoorCenterX, 1.3f, kHalfD + kStandOffset);
    const float yaw = transform().rotation.y;
    const float c = std::cos(yaw), s = std::sin(yaw);
    const glm::vec3 turned(local.x * c + local.z * s, local.y, -local.x * s + local.z * c);
    return transform().position + turned;
}

void TicketBooth::interact()
{
    m_door->toggle();
}

} // namespace amusement
