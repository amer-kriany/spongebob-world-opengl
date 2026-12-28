#include "amusement/nature/SeaLife.h"

#include <cmath>
#include "amusement/engine/Behaviors.h"
#include "amusement/engine/Math.h"
#include "amusement/engine/PartBuilder.h"

namespace {
    const glm::vec3 kFishColors[] = {
        {1.00f, 0.55f, 0.15f}, {1.00f, 0.85f, 0.20f}, {0.25f, 0.55f, 1.00f},
        {0.95f, 0.25f, 0.30f}, {0.20f, 0.85f, 0.80f}};
    constexpr int kFishColorCount = 5;
}

namespace amusement::SeaLife {

SceneObject& addFish(SceneObject& parent, const ShapeLibrary& lib, const glm::vec3& color, float size)
{
    auto& root = parent.addChild<SceneObject>();

    const Material body = solid(color);
    const Material fin = solid(color * 0.8f);
    const Material white = solid(glm::vec3(1.0f));
    const Material black = solid(glm::vec3(0.02f, 0.02f, 0.04f));

    addPart(root, lib.sphere, body, {0.0f, 0.0f, 0.0f}, {1.0f * size, 0.55f * size, 0.4f * size});

    // Tail: pivot at the rear of the body, wags around Y
    auto& tail = root.addChild<Swayer>(glm::vec3(0.0f, 0.45f, 0.0f), 6.0f);
    tail.transform().position = {-0.45f * size, 0.0f, 0.0f};
    addPart(tail, lib.cone, fin, {-0.3f * size, 0.0f, 0.0f},
            {0.7f * size, 0.6f * size, 0.12f * size}, {0.0f, 0.0f, -math::kHalfPi});

    // Dorsal fin
    addPart(root, lib.cone, fin, {0.0f, 0.3f * size, 0.0f}, {0.25f * size, 0.3f * size, 0.06f * size});

    // Eyes
    for (float side : {-1.0f, 1.0f}) {
        addPart(root, lib.sphere, white, {0.3f * size, 0.08f * size, 0.14f * size * side}, glm::vec3(0.16f * size));
        addPart(root, lib.sphere, black, {0.36f * size, 0.08f * size, 0.19f * size * side}, glm::vec3(0.08f * size));
    }
    return root;
}

void addFishSchool(SceneObject& parent, const ShapeLibrary& lib, int count, float orbitRadius,
                   float minHeight, float maxHeight, Random& rng)
{
    for (int i = 0; i < count; ++i) {
        const float direction = (i % 2 == 0) ? 1.0f : -1.0f;
        const float speed = rng.range(0.25f, 0.5f);

        auto& orbit = parent.addChild<Rotator>(glm::vec3(0.0f, direction * speed, 0.0f));
        orbit.transform().rotation.y = rng.range(0.0f, math::kTwoPi);

        // Fish nose is +X; +/-90 degrees makes it follow the circle tangent.
        auto& bob = orbit.addChild<Bobber>(rng.range(0.3f, 0.7f), rng.range(0.8f, 1.6f), rng.range(0.0f, math::kTwoPi));
        bob.transform().position = {orbitRadius + rng.range(-1.5f, 1.5f), rng.range(minHeight, maxHeight), 0.0f};
        bob.transform().rotation.y = direction * math::kHalfPi;

        addFish(bob, lib, kFishColors[rng.index(kFishColorCount)], rng.range(1.0f, 1.8f));
    }
}

void addJellyfish(SceneObject& parent, const ShapeLibrary& lib, const glm::vec3& position,
                  float size, const glm::vec3& color)
{
    auto& drift = parent.addChild<Bobber>(0.8f, 0.7f, position.x);
    drift.transform().position = position;
    drift.transform().rotation.y = position.x + position.z;   // each one faces a different way

    auto& pulse = drift.addChild<Pulser>(0.08f, 2.0f, position.z);

    const Material bell = glass(color, 0.6f);
    const Material core = glass(glm::min(color * 1.25f, glm::vec3(1.0f)), 0.5f);
    const Material tentacle = glass(glm::min(color * 1.1f, glm::vec3(1.0f)), 0.75f);
    const Material white = solid(glm::vec3(1.0f));
    const Material pupil = solid(glm::vec3(0.05f, 0.05f, 0.1f));

    addPart(pulse, lib.sphere, bell, {0.0f, 0.0f, 0.0f}, {1.4f * size, 1.0f * size, 1.4f * size});
    addPart(pulse, lib.sphere, core, {0.0f, -0.05f * size, 0.0f}, glm::vec3(0.55f * size));

    // face on the +X side of the bell
    for (float side : {-1.0f, 1.0f}) {
        addPart(pulse, lib.sphere, white, {0.60f * size, 0.10f * size, 0.28f * size * side}, glm::vec3(0.28f * size));
        addPart(pulse, lib.sphere, pupil, {0.72f * size, 0.10f * size, 0.28f * size * side}, glm::vec3(0.14f * size));
    }

    constexpr int kTentacles = 8;
    for (int i = 0; i < kTentacles; ++i) {
        const float angle = math::kTwoPi * i / kTentacles;
        const float length = (1.4f + 0.5f * (i % 3)) * size;

        auto& sway = pulse.addChild<Swayer>(glm::vec3(0.3f, 0.0f, 0.3f), 1.6f, angle);
        sway.transform().position = {0.45f * size * std::cos(angle), -0.25f * size, 0.45f * size * std::sin(angle)};
        addPart(sway, lib.cylinder, tentacle, {0.0f, -0.5f * length, 0.0f}, {0.1f * size, length, 0.1f * size});
    }
}

} // namespace amusement::SeaLife
