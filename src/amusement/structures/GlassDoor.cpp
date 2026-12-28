#include "amusement/structures/GlassDoor.h"

#include <algorithm>
#include "amusement/Palette.h"
#include "amusement/engine/PartBuilder.h"

namespace amusement {
namespace {
    constexpr float kOpenAngle = 1.75f;     // about 100 degrees
    constexpr float kSpeed = 2.2f;          // radians per second

    const Material kFrame = metal({0.55f, 0.63f, 0.70f}, 0.82f, 92.0f);
    const Material kGlass = glass({0.75f, 0.90f, 1.00f}, 0.22f);
}

GlassDoor::GlassDoor(const ShapeLibrary& lib, float doorSide, float width, float height, float handleHeight)
    : m_doorSide(doorSide), m_width(width), m_height(height)
{
    const float leafDir = -doorSide;          // the leaf extends from the hinge towards the middle of the opening
    const float cx = leafDir * width * 0.5f;

    addPart(*this, lib.cube, kGlass, {cx, height * 0.5f, 0.0f}, {width - 0.1f, height - 0.1f, 0.03f});

    // frame: top, bottom, hinge side, latch side
    addPart(*this, lib.cube, kFrame, {cx, height - 0.04f, 0.0f}, {width, 0.08f, 0.06f});
    addPart(*this, lib.cube, kFrame, {cx, 0.04f, 0.0f}, {width, 0.08f, 0.06f});
    addPart(*this, lib.cube, kFrame, {0.0f, height * 0.5f, 0.0f}, {0.08f, height, 0.06f});
    addPart(*this, lib.cube, kFrame, {leafDir * width, height * 0.5f, 0.0f}, {0.08f, height, 0.06f});

    // kick plate and a push bar on both sides
    addPart(*this, lib.cube, kFrame, {cx, 0.2f, 0.0f}, {width - 0.1f, 0.3f, 0.05f});
    for (float z : {-0.06f, 0.06f})
        addPart(*this, lib.cylinder, palette::gold, {leafDir * (width - 0.18f), handleHeight, z}, {0.04f, 0.5f, 0.04f});
}

void GlassDoor::onUpdate(float deltaTime)
{
    const float target = m_open ? kOpenAngle : 0.0f;
    const float step = kSpeed * deltaTime;
    m_angle = (m_angle < target) ? std::min(m_angle + step, target) : std::max(m_angle - step, target);

    // mirrored doors swing the other way round Y so both open outwards
    transform().rotation.y = m_doorSide * m_angle;
}

// The leaf is always a solid box in the door's own frame (hinge at the origin). TicketBooth turns it by the
// door's rotation, so an opening or closing door pushes the player out of its way instead of sweeping through.
std::vector<Collider> GlassDoor::dynamicColliders() const
{
    const float cx = -m_doorSide * m_width * 0.5f;
    return {Collider{{cx, m_height * 0.5f, 0.0f}, {m_width, m_height, 0.2f}}};
}

} // namespace amusement
