#include "amusement/structures/EntranceGate.h"

#include <cmath>
#include <memory>
#include "amusement/Layout.h"
#include "amusement/Palette.h"
#include "amusement/engine/Math.h"
#include "amusement/engine/PartBuilder.h"
#include "amusement/engine/PixelText.h"

namespace amusement {
namespace {
    constexpr float kPillarX = layout::kGatePillarX;
    constexpr float kPillarTop = 7.6f;
    constexpr float kArchHeight = 4.2f;
    constexpr int kArchSegments = 32;
    constexpr float kArchJointOverlap = 0.06f;

    const Material kPillar = metal({0.13f, 0.43f, 0.50f}, 0.40f, 38.0f);
    const Material kArch = metal({0.17f, 0.56f, 0.63f}, 0.48f, 50.0f);
    const Material kGold = metal({0.88f, 0.62f, 0.20f}, 0.48f, 56.0f);
    const Material kSignFrame = metal({0.68f, 0.38f, 0.10f}, 0.92f, 100.0f);
    const Material kSignMetal = metal({0.88f, 0.58f, 0.18f}, 0.90f, 96.0f);
    const Material kLampHousing = metal({0.08f, 0.24f, 0.30f}, 0.55f, 64.0f);
    const Material kLampGlow = light({1.0f, 0.82f, 0.56f});
    const Material kBanner = solid({0.035f, 0.19f, 0.27f});
    const Material kSignText = solid({1.0f, 0.80f, 0.34f});

    SceneObject& addFishStatue(SceneObject& parent, const ShapeLibrary& lib, const glm::vec3& color)
    {
        auto& fish = parent.addChild<SceneObject>();
        const Material body = metal(color, 0.30f, 38.0f);
        const Material fin = metal(color * 0.78f, 0.24f, 30.0f);
        const Material eye = solid({1.0f, 0.97f, 0.88f});
        const Material pupil = solid({0.035f, 0.055f, 0.07f});

        addPart(fish, lib.sphere, body, {0.0f, 0.0f, 0.0f}, {1.95f, 1.05f, 0.82f});
        addPart(fish, lib.sphere, fin, {-1.0f, 0.0f, 0.0f}, {0.62f, 0.90f, 0.16f});
        addPart(fish, lib.sphere, fin, {-0.20f, 0.48f, 0.0f}, {0.42f, 0.36f, 0.18f});
        addPart(fish, lib.sphere, fin, {-0.20f, -0.46f, 0.0f}, {0.38f, 0.30f, 0.16f});

        for (float side : {-1.0f, 1.0f}) {
            addPart(fish, lib.sphere, eye, {0.55f, 0.12f, side * 0.25f}, glm::vec3(0.23f));
            addPart(fish, lib.sphere, pupil, {0.64f, 0.12f, side * 0.31f}, glm::vec3(0.11f));
        }
        return fish;
    }
}

EntranceGate::EntranceGate(const ShapeLibrary& lib)
{
    // pillars, each with a fish statue on top
    const glm::vec3 statueColors[2] = {{1.0f, 0.55f, 0.15f}, {0.25f, 0.65f, 1.0f}};
    int statue = 0;
    for (float side : {-1.0f, 1.0f}) {
        const float x = side * kPillarX;
        addPart(*this, lib.cube, palette::stone, {x, 0.3f, 0.0f}, {2.0f, 0.6f, 2.0f});
        addPart(*this, lib.cylinder, kPillar, {x, 4.1f, 0.0f}, {1.2f, 7.0f, 1.2f});
        addPart(*this, lib.cylinder, kGold, {x, 1.2f, 0.0f}, {1.5f, 0.3f, 1.5f});
        addPart(*this, lib.cylinder, kGold, {x, 6.6f, 0.0f}, {1.5f, 0.3f, 1.5f});
        addPart(*this, lib.cube, palette::stone, {x, kPillarTop + 0.2f, 0.0f}, {1.9f, 0.4f, 1.9f});

        auto& fish = addFishStatue(*this, lib, statueColors[statue++]);
        fish.transform().position = {x, 9.3f, 0.0f};
        // nose up, looking towards the centre of the gate
        fish.transform().rotation = {0.0f, side < 0.0f ? 0.0f : math::kPi, side < 0.0f ? 0.55f : -0.55f};
    }

    // Smooth elliptical arch in polished teal metal.
    glm::vec3 previous(0.0f);
    for (int k = 0; k <= kArchSegments; ++k) {
        const float t = math::kPi * k / kArchSegments;
        const glm::vec3 p(kPillarX * std::cos(t), kPillarTop + kArchHeight * std::sin(t), 0.0f);
        if (k > 0) {
            const glm::vec3 direction = glm::normalize(p - previous);
            addBeam(*this, lib.cylinder, kArch,
                    previous - direction * kArchJointOverlap,
                    p + direction * kArchJointOverlap, 0.46f);
        }
        previous = p;
    }

    // Framed entrance sign with a readable park name on the front (+Z).
    constexpr float signY = 9.3f;
    addPart(*this, lib.cube, kSignFrame, {0.0f, signY, 0.0f}, {6.8f, 1.8f, 0.3f});
    addPart(*this, lib.cube, kBanner, {0.0f, signY, 0.035f}, {6.35f, 1.35f, 0.34f});
    for (float side : {-1.0f, 1.0f}) {
        addPart(*this, lib.cube, kSignMetal, {0.0f, signY + side * 0.69f, 0.245f},
                {6.55f, 0.10f, 0.08f});
        addPart(*this, lib.cube, kSignMetal, {side * 3.22f, signY, 0.245f},
                {0.10f, 1.30f, 0.08f});
        for (float vertical : {-0.57f, 0.57f})
            addPart(*this, lib.cylinder, kSignMetal, {side * 3.22f, signY + vertical, 0.30f},
                    {0.12f, 0.055f, 0.12f}, {math::kHalfPi, 0.0f, 0.0f});
    }
    const MeshPtr name = std::make_shared<Mesh>(makeTextMesh("OCEAN PARK", 0.08f, 0.035f));
    addPart(*this, name, kSignText, {0.0f, signY, 0.23f});
    for (float x : {-2.0f, 2.0f}) {
        const float archY = kPillarTop + kArchHeight *
            std::sqrt(1.0f - (x * x) / (kPillarX * kPillarX));
        addBeam(*this, lib.cylinder, kGold, {x, signY + 0.82f, 0.0f},
                {x, archY - 0.17f, 0.0f}, 0.14f);
        addPart(*this, lib.cylinder, kSignMetal, {x, signY + 0.78f, 0.0f}, {0.22f, 0.10f, 0.22f});
    }

    // Slim downlights sit just above the sign and wash the entrance path.
    for (float x : {-2.0f, 2.0f}) {
        addBeam(*this, lib.cylinder, kGold, {x, signY + 1.20f, 0.0f},
                {x, signY + 1.20f, 0.58f}, 0.10f);
        addPart(*this, lib.cube, kLampHousing, {x, signY + 1.20f, 0.65f},
                {0.60f, 0.12f, 0.34f});
        addPart(*this, lib.cube, kLampGlow, {x, signY + 1.125f, 0.65f},
                {0.48f, 0.02f, 0.24f});
    }
}

std::vector<Collider> EntranceGate::colliders() const
{
    std::vector<Collider> out;
    for (float side : {-1.0f, 1.0f})
        out.push_back(Collider{{side * kPillarX, 5.5f, 0.0f}, {2.2f, 11.0f, 2.2f}});
    out.push_back(Collider{{0.0f, 9.7f, 0.0f}, {11.8f, 4.2f, 1.2f}});   // arch and sign; the opening below stays free
    return out;
}

} // namespace amusement
