#include "amusement/nature/Grassland.h"

#include "amusement/Layout.h"
#include "amusement/engine/Behaviors.h"
#include "amusement/engine/Math.h"
#include "amusement/engine/PartBuilder.h"
#include "amusement/engine/Random.h"

namespace amusement {
namespace {
    using namespace layout;

    const Material kGrass = textured({1.0f, 1.0f, 1.0f}, TextureId::Grass);
    constexpr int kTuftCount = 160;
}

Grassland::Grassland(const ShapeLibrary& lib)
{
    buildGround(lib);
    buildTufts(lib);
}

void Grassland::buildGround(const ShapeLibrary& lib)
{
    const float size = 2.0f * (kHalfSize + kGroundMargin);
    addPart(*this, lib.cube, kGrass, {0.0f, kGroundTop * 0.5f, 0.0f}, {size, kGroundTop, size});
}

// Two crossed blades that sway in the current.
void Grassland::buildTufts(const ShapeLibrary& lib)
{
    Random rng(kSeed + 3);
    const float limit = kHalfSize - 1.5f;

    for (int placed = 0; placed < kTuftCount;) {
        const float x = rng.range(-limit, limit);
        const float z = rng.range(-limit, limit);
        if (isOccupied(x, z, 0.8f)) continue;
        ++placed;

        auto& tuft = addChild<SceneObject>();
        tuft.transform().position = {x, kGroundTop, z};
        tuft.transform().rotation.y = rng.range(0.0f, math::kPi);

        auto& sway = tuft.addChild<Swayer>(glm::vec3(0.12f, 0.0f, 0.12f), rng.range(1.0f, 1.8f),
                                           rng.range(0.0f, math::kTwoPi));
        const float h = rng.range(0.55f, 1.05f);
        const glm::vec3 green(rng.range(0.10f, 0.22f), rng.range(0.55f, 0.82f),
                              rng.range(0.16f, 0.30f));

        if (rng.index(4) == 0) {
            const int leaves = 3 + rng.index(3);
            for (int i = 0; i < leaves; ++i) {
                const float angle = math::kTwoPi * i / leaves;
                const float leafHeight = h * rng.range(0.65f, 1.0f);
                const glm::vec3 leafColor = glm::mix(green, glm::vec3(0.32f, 0.82f, 0.34f),
                                                      rng.range(0.0f, 0.35f));
                addPart(sway, lib.sphere, solid(leafColor),
                        {0.12f * std::cos(angle), leafHeight * 0.52f,
                         0.12f * std::sin(angle)},
                        {0.20f, leafHeight * 0.62f, 0.15f},
                        {0.25f * std::sin(angle), 0.0f, -0.32f * std::cos(angle)});
            }
        } else {
            const Material blade = solid(green);
            const int blades = 4 + rng.index(3);
            for (int i = 0; i < blades; ++i) {
                const float angle = math::kTwoPi * i / blades;
                const float bladeHeight = h * rng.range(0.65f, 1.0f);
                const float tilt = rng.range(0.18f, 0.42f);
                addPart(sway, lib.cone, blade,
                        {0.08f * std::cos(angle), bladeHeight * 0.5f,
                         0.08f * std::sin(angle)},
                        {rng.range(0.14f, 0.22f), bladeHeight, 0.10f},
                        {tilt * std::sin(angle), 0.0f, -tilt * std::cos(angle)});
            }
        }
    }
}

} // namespace amusement
