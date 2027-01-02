#include "amusement/structures/Walkways.h"

#include <cmath>
#include "amusement/Palette.h"
#include "amusement/engine/Math.h"
#include "amusement/engine/PartBuilder.h"
#include "amusement/structures/LampPost.h"

namespace amusement {
namespace {
    using namespace layout;

    const Material kPaving = textured({1.0f, 1.0f, 1.0f}, TextureId::Paving);

    // Overlapping pieces sit at slightly different heights so their tops never fight each other:
    // roundabout (highest) > paths > ride pads.
    constexpr float kPathHeight = kPavedTop - 0.01f;
    constexpr float kPadHeight = kPavedTop - 0.02f;
}

Walkways::Walkways(const ShapeLibrary& lib)
{
    // roundabout
    const float d = 2.0f * kRoundaboutRadius;
    addPart(*this, lib.disc, kPaving, {0.0f, kPavedTop * 0.5f, 0.0f}, {d, kPavedTop, d});

    // paths and ride pads
    for (const Rect& path : kPaths)
        addSlab(lib, path, kPathHeight);
    addSlab(lib, kWheelPad, kPadHeight);

    const float pad = 2.0f * kCarouselPadRadius;
    addPart(*this, lib.disc, kPaving, {kCarouselX, kPadHeight * 0.5f, 0.0f}, {pad, kPadHeight, pad});

    // Two lamps along each path keep the park lit without crowding the walkways.
    for (float side : {-1.0f, 1.0f}) {
        addLamp(lib, side * (kPathHalfWidth + 1.0f), 18.0f, -side, 0.0f);   // face into the entrance path
        addLamp(lib, -12.0f, side * (kPathHalfWidth + 1.0f), 0.0f, -side); // face into the west path
        addLamp(lib, 12.0f, side * (kPathHalfWidth + 1.0f), 0.0f, -side);  // face into the east path
        addLamp(lib, side * (kPathHalfWidth + 1.0f), -12.0f, -side, 0.0f); // face into the north path
    }
}

void Walkways::addSlab(const ShapeLibrary& lib, const Rect& area, float height)
{
    addPart(*this, lib.cube, kPaving, {area.cx, height * 0.5f, area.cz}, {2.0f * area.hx, height, 2.0f * area.hz});
}

void Walkways::addLamp(const ShapeLibrary& lib, float x, float z, float facingX, float facingZ)
{
    auto& lamp = addChild<LampPost>(lib);
    lamp.transform().position = {x, kPavedTop, z};
    lamp.transform().rotation.y = std::atan2(facingX, facingZ);
    m_lamps.push_back(&lamp);
}

std::vector<glm::vec3> Walkways::lightPositions() const
{
    std::vector<glm::vec3> out;
    out.reserve(m_lamps.size());
    for (const LampPost* lamp : m_lamps)
        out.push_back(lamp->lightPosition());
    return out;
}

std::vector<Collider> Walkways::colliders() const
{
    std::vector<Collider> out;
    for (const LampPost* lamp : m_lamps)
        appendColliders(out, *lamp, lamp->transform().position, lamp->transform().rotation.y);
    return out;
}

} // namespace amusement
