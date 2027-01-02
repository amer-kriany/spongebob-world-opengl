#include "amusement/rides/Carousel.h"

#include <cmath>
#include "amusement/engine/Behaviors.h"
#include "amusement/engine/Math.h"
#include "amusement/engine/PartBuilder.h"
#include "amusement/nature/SeaLife.h"

namespace amusement {
namespace {
    constexpr float kSpinSpeed = 0.5f;       // rad/s
    constexpr float kPlatformHeight = 0.5f;

    const Material kStone = textured({0.95f, 0.97f, 1.00f}, TextureId::Stone);   // static base only: textures do not follow rotation
    const Material kWood = texturedLocal({1.0f, 0.94f, 0.82f}, TextureId::Wood);
    const Material kGold = metal({0.78f, 0.56f, 0.16f}, 0.42f, 56.0f);
    const Material kPoleGold = metal({0.84f, 0.64f, 0.24f}, 0.62f, 72.0f);
    const Material kCanopy = solid({0.85f, 0.18f, 0.28f});
    const Material kGlow = light({1.0f, 0.95f, 0.7f});

    const glm::vec3 kRiderColors[] = {
        {1.00f, 0.55f, 0.15f}, {0.25f, 0.55f, 1.00f}, {0.95f, 0.30f, 0.60f},
        {0.30f, 0.90f, 0.60f}, {1.00f, 0.85f, 0.20f}};
    constexpr int kRiderColorCount = 5;
}

Carousel::Carousel(const ShapeLibrary& lib, float radius, int mountCount)
    : m_canopyHeight(4.6f),
      m_outerRadius(radius + 0.7f)
{
    const float h = m_canopyHeight;
    const float canopyRadius = m_outerRadius;

    // static base
    addPart(*this, lib.cylinder, kStone, {0.0f, 0.25f, 0.0f},
            {2.0f * (radius + 0.6f), kPlatformHeight, 2.0f * (radius + 0.6f)});

    // everything that spins
    auto& spin = addChild<Rotator>(glm::vec3(0.0f, kSpinSpeed, 0.0f));
    spin.transform().position = {0.0f, kPlatformHeight, 0.0f};

    addPart(spin, lib.cylinder, kWood, {0.0f, 0.12f, 0.0f}, {2.0f * radius, 0.25f, 2.0f * radius});
    addPart(spin, lib.torus, kGold, {0.0f, 0.25f, 0.0f}, glm::vec3(radius));
    addPart(spin, lib.cylinder, kPoleGold, {0.0f, h * 0.5f, 0.0f}, {1.1f, h, 1.1f});

    addPart(spin, lib.cone, kCanopy, {0.0f, h + 1.0f, 0.0f}, {2.0f * canopyRadius, 2.0f, 2.0f * canopyRadius});
    addPart(spin, lib.torus, kGold, {0.0f, h, 0.0f}, glm::vec3(canopyRadius));
    addPart(spin, lib.sphere, kGlow, {0.0f, h + 2.1f, 0.0f}, glm::vec3(0.5f));

    // riders: fish on poles
    const float mountRadius = radius * 0.7f;
    for (int i = 0; i < mountCount; ++i) {
        const float a = math::kTwoPi * i / mountCount;
        const float x = mountRadius * std::cos(a);
        const float z = -mountRadius * std::sin(a);

        addBeam(spin, lib.cylinder, kPoleGold, {x, 0.3f, z}, {x, h, z}, 0.12f);

        auto& bob = spin.addChild<Bobber>(0.35f, 2.2f, 0.8f * i);
        bob.transform().position = {x, 1.7f, z};
        bob.transform().rotation.y = a + math::kHalfPi;   // nose follows the direction of rotation
        SeaLife::addFish(bob, lib, kRiderColors[i % kRiderColorCount], 1.5f);
    }
}

std::vector<Collider> Carousel::colliders() const
{
    const float diameter = 2.0f * m_outerRadius;
    return {Collider{{0.0f, 3.9f, 0.0f}, {diameter, 7.8f, diameter}}};
}

} // namespace amusement
