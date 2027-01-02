#include "amusement/rides/FerrisWheel.h"

#include <cmath>
#include "amusement/engine/Behaviors.h"
#include "amusement/engine/Material.h"
#include "amusement/engine/Math.h"
#include "amusement/engine/PartBuilder.h"
#include "amusement/rides/Gondola.h"

namespace amusement {
namespace {
    constexpr float kRotationSpeed = 0.06f;   // rad/s, one revolution takes about 105 seconds
    constexpr float kFrameOffset = 1.1f;      // distance of each side frame from the centre plane
    constexpr float kRimOffset = 0.95f;       // distance of each rim from the centre plane
    constexpr float kHubClearance = 2.7f;     // cabin bodies hang ~2.2 below the rim: keeps them off the ground

    const Material kSteel = metal({0.68f, 0.72f, 0.78f}, 0.42f, 56.0f);
    const Material kHubMetal = metal({0.38f, 0.43f, 0.50f}, 0.55f, 64.0f);
    const Material kBoltMetal = metal({0.62f, 0.67f, 0.74f}, 0.62f, 80.0f);
    const Material kRed = solid({0.85f, 0.18f, 0.25f});
    const Material kConcrete = textured({0.95f, 0.97f, 1.00f}, TextureId::Stone);
    const Material kRimWhite = metal({0.88f, 0.91f, 0.96f}, 0.22f, 32.0f);
    const Material kBulbWarm = light({1.0f, 0.9f, 0.6f});
    const Material kBulbPink = light({1.0f, 0.6f, 0.8f});

    const glm::vec3 kCabinColors[] = {
        {0.90f, 0.30f, 0.30f}, {0.95f, 0.80f, 0.30f}, {0.40f, 0.85f, 0.50f}, {0.30f, 0.70f, 0.95f},
        {0.70f, 0.50f, 0.95f}, {0.95f, 0.55f, 0.75f}, {0.30f, 0.85f, 0.85f}, {0.95f, 0.60f, 0.25f}};
    constexpr int kCabinColorCount = 8;
}

FerrisWheel::FerrisWheel(const ShapeLibrary& lib, float radius, int cabinCount)
    : m_hubHeight(radius + kHubClearance),
      m_halfSpan(radius * 0.75f + 0.9f)
{
    const float hubY = m_hubHeight;
    const float legSpread = radius * 0.75f;
    const MeshPtr boltHead = std::make_shared<Mesh>(makeCylinder(6));

    // ---- static support frame (two A-frames, one per side) ----
    for (float side : {-kFrameOffset, kFrameOffset}) {
        addPart(*this, lib.cube, kConcrete, {-legSpread, 0.15f, side}, {1.8f, 0.3f, 1.0f});
        addPart(*this, lib.cube, kConcrete, {legSpread, 0.15f, side}, {1.8f, 0.3f, 1.0f});
        addBeam(*this, lib.cylinder, kRed, {-legSpread, 0.3f, side}, {0.0f, hubY, side}, 0.45f);
        addBeam(*this, lib.cylinder, kRed, {legSpread, 0.3f, side}, {0.0f, hubY, side}, 0.45f);

        const float t = 0.4f;   // cross brace at 40% of the leg height
        const float bx = legSpread * (1.0f - t);
        const float by = 0.3f + (hubY - 0.3f) * t;
        addBeam(*this, lib.cylinder, kSteel, {-bx, by, side}, {bx, by, side}, 0.2f);
    }
    addBeam(*this, lib.cylinder, kSteel, {0.0f, hubY, -kFrameOffset - 0.6f}, {0.0f, hubY, kFrameOffset + 0.6f}, 0.5f);

    // ---- rotating part ----
    auto& wheel = addChild<Rotator>(glm::vec3(0.0f, 0.0f, kRotationSpeed));
    wheel.transform().position = {0.0f, hubY, 0.0f};
    m_wheel = &wheel;

    addPart(wheel, lib.cylinder, kRed, {0.0f, 0.0f, 0.0f}, {1.4f, 2.0f, 1.4f}, {math::kHalfPi, 0.0f, 0.0f});

    // Axle flanges and retaining bolts make the hub-to-spoke connection visible.
    for (float side : {-1.0f, 1.0f}) {
        const float z = side * 1.04f;
        addPart(wheel, lib.cylinder, kHubMetal, {0.0f, 0.0f, z}, {1.0f, 0.16f, 1.0f},
                {math::kHalfPi, 0.0f, 0.0f});
        addPart(wheel, lib.cylinder, kSteel, {0.0f, 0.0f, side * 1.15f}, {0.42f, 0.12f, 0.42f},
                {math::kHalfPi, 0.0f, 0.0f});

        for (int bolt = 0; bolt < 8; ++bolt) {
            const float angle = math::kTwoPi * bolt / 8;
            const glm::vec3 boltPosition(0.40f * std::cos(angle), 0.40f * std::sin(angle), side * 1.18f);
            addPart(wheel, lib.cylinder, kHubMetal, {boltPosition.x, boltPosition.y, side * 1.14f},
                    {0.15f, 0.025f, 0.15f}, {math::kHalfPi, 0.0f, 0.0f});
            addPart(wheel, boltHead, kBoltMetal, boltPosition, {0.11f, 0.055f, 0.11f},
                    {math::kHalfPi, 0.0f, 0.0f});
        }
    }

    for (float z : {-kRimOffset, kRimOffset}) {
        // torus axis is Y, rotating by 90 degrees about X turns it into the XY plane
        addPart(wheel, lib.torus, kRimWhite, {0.0f, 0.0f, z}, glm::vec3(radius), {math::kHalfPi, 0.0f, 0.0f});
        addPart(wheel, lib.torus, kSteel, {0.0f, 0.0f, z}, glm::vec3(radius * 0.45f), {math::kHalfPi, 0.0f, 0.0f});
    }

    const int bulbCount = cabinCount * 2;
    for (int i = 0; i < cabinCount; ++i) {
        const float angle = math::kTwoPi * i / cabinCount;
        const float c = std::cos(angle), s = std::sin(angle);

        for (float z : {-kRimOffset, kRimOffset})
            addBeam(wheel, lib.cylinder, kSteel, {0.0f, 0.0f, z}, {radius * c, radius * s, z}, 0.12f);

        auto& cabin = wheel.addChild<Gondola>(lib, kCabinColors[i % kCabinColorCount]);
        cabin.transform().position = {radius * c, radius * s, 0.0f};
        cabin.setFacing(-math::kHalfPi);   // face the cabin doors toward the fountain
        m_cabinPivots.push_back(&cabin);
    }

    for (int i = 0; i < bulbCount; ++i) {
        const float angle = math::kTwoPi * (i + 0.5f) / bulbCount;
        const Material& bulb = (i % 2 == 0) ? kBulbWarm : kBulbPink;
        for (float z : {-kRimOffset, kRimOffset})
            addPart(wheel, lib.sphere, bulb, {radius * std::cos(angle), radius * std::sin(angle), z}, glm::vec3(0.28f));
    }
}

std::vector<Collider> FerrisWheel::colliders() const
{
    // the support frame, from the ground up to the hub (the spinning rim above stays free)
    return {Collider{{0.0f, m_hubHeight * 0.5f, 0.0f}, {2.0f * m_halfSpan, m_hubHeight, 3.8f}}};
}

void FerrisWheel::onUpdate(float deltaTime)
{
    // The rotator child updates after this method, so compensate for its upcoming frame as well.
    const float angle = m_wheel->transform().rotation.z + kRotationSpeed * deltaTime;
    for (SceneObject* pivot : m_cabinPivots)
        pivot->transform().rotation.z = -angle;
}

} // namespace amusement
