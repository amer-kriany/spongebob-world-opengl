#include "amusement/nature/CoralReef.h"

#include <algorithm>
#include <cmath>
#include "amusement/engine/Behaviors.h"
#include "amusement/engine/Math.h"
#include "amusement/engine/PartBuilder.h"
#include "amusement/engine/Random.h"

namespace amusement {
namespace {
    const glm::vec3 kCoralColors[] = {
        {1.00f, 0.45f, 0.50f}, {1.00f, 0.60f, 0.25f}, {0.70f, 0.40f, 0.90f},
        {0.95f, 0.85f, 0.30f}, {0.30f, 0.80f, 0.80f}, {0.95f, 0.40f, 0.70f}};
    constexpr int kCoralColorCount = 6;

    glm::vec3 pickColor(Random& rng) { return kCoralColors[rng.index(kCoralColorCount)]; }

    // ---------- branching coral (recursive tree of nodes) ----------
    void growBranch(SceneObject& node, const ShapeLibrary& lib, const Material& mat, const Material& tip,
                    int depth, float length, float thickness, Random& rng)
    {
        addPart(node, lib.cylinder, mat, {0.0f, length * 0.5f, 0.0f}, {thickness, length, thickness});

        if (depth == 0) {
            addPart(node, lib.sphere, tip, {0.0f, length, 0.0f}, glm::vec3(thickness * 1.7f));
            return;
        }
        const int children = 2 + rng.index(2);   // 2 or 3
        for (int i = 0; i < children; ++i) {
            auto& child = node.addChild<SceneObject>();
            child.transform().position = {0.0f, length * 0.95f, 0.0f};

            const float tilt = rng.range(0.4f, 0.8f);
            const float azimuth = rng.range(0.0f, math::kTwoPi);
            child.transform().rotation = {tilt * std::sin(azimuth), 0.0f, -tilt * std::cos(azimuth)};

            growBranch(child, lib, mat, tip, depth - 1, length * 0.75f, thickness * 0.72f, rng);
        }
    }

    void addBranchingCoral(SceneObject& node, const ShapeLibrary& lib, Random& rng)
    {
        const glm::vec3 color = pickColor(rng);
        const Material mat = solid(color);
        const Material tip = solid(glm::min(color * 1.25f, glm::vec3(1.0f)));
        growBranch(node, lib, mat, tip, 2, rng.range(1.2f, 1.8f), 0.30f, rng);
    }

    // ---------- tube coral ----------
    void addTubeCoral(SceneObject& node, const ShapeLibrary& lib, Random& rng)
    {
        const glm::vec3 color = pickColor(rng);
        const Material tube = solid(color);
        const Material hole = solid(color * 0.2f);

        const int count = 4 + rng.index(3);
        for (int i = 0; i < count; ++i) {
            const float ox = rng.range(-0.6f, 0.6f), oz = rng.range(-0.6f, 0.6f);
            const float h = rng.range(0.6f, 1.7f);
            const float d = rng.range(0.22f, 0.38f);
            addPart(node, lib.cylinder, tube, {ox, h * 0.5f, oz}, {d, h, d});
            addPart(node, lib.cylinder, hole, {ox, h + 0.005f, oz}, {d * 0.75f, 0.02f, d * 0.75f});
        }
    }

    // ---------- brain coral ----------
    void addBrainCoral(SceneObject& node, const ShapeLibrary& lib, Random& rng)
    {
        const glm::vec3 color = pickColor(rng);
        const float s = rng.range(0.9f, 1.6f);
        const Material dome = solid(color);
        const Material groove = solid(color * 0.55f);

        addPart(node, lib.sphere, dome, {0.0f, 0.1f * s, 0.0f}, {1.4f * s, 0.9f * s, 1.4f * s});
        addPart(node, lib.torus, groove, {0.0f, 0.3f * s, 0.0f}, glm::vec3(0.63f * s));
        addPart(node, lib.torus, groove, {0.0f, 0.4f * s, 0.0f}, glm::vec3(0.52f * s));
    }

    // ---------- sea fan ----------
    void addSeaFan(SceneObject& node, const ShapeLibrary& lib, Random& rng)
    {
        const glm::vec3 color = pickColor(rng);
        const float s = rng.range(1.0f, 1.8f);
        const Material fan = solid(color);
        const Material vein = solid(color * 0.6f);

        addPart(node, lib.cylinder, vein, {0.0f, 0.3f * s, 0.0f}, {0.12f * s, 0.6f * s, 0.12f * s});
        addPart(node, lib.sphere, fan, {0.0f, 1.5f * s, 0.0f}, {1.6f * s, 1.9f * s, 0.10f * s});
        for (int i = -2; i <= 2; ++i) {
            const float x = 0.35f * s * i;
            addBeam(node, lib.cylinder, vein, {0.0f, 0.6f * s, 0.06f * s}, {x, 2.3f * s, 0.06f * s}, 0.04f * s);
        }
    }

    // ---------- sea anemone with swaying glowing tentacles ----------
    void addAnemone(SceneObject& node, const ShapeLibrary& lib, Random& rng)
    {
        const glm::vec3 color = pickColor(rng);
        const Material base = solid(color * 0.6f);
        const Material tentacle = solid(color);
        const Material tip = light(glm::mix(color, glm::vec3(1.0f), 0.5f));

        addPart(node, lib.cylinder, base, {0.0f, 0.2f, 0.0f}, {0.9f, 0.4f, 0.9f});

        constexpr int kTentacles = 10;
        const float phase = rng.range(0.0f, math::kTwoPi);
        for (int i = 0; i < kTentacles; ++i) {
            const float a = math::kTwoPi * i / kTentacles;
            const float tilt = 0.35f;

            auto& mount = node.addChild<SceneObject>();
            mount.transform().position = {0.3f * std::cos(a), 0.4f, 0.3f * std::sin(a)};
            mount.transform().rotation = {tilt * std::sin(a), 0.0f, -tilt * std::cos(a)};

            auto& sway = mount.addChild<Swayer>(glm::vec3(0.22f, 0.0f, 0.22f), 1.8f, phase + a);
            addPart(sway, lib.cylinder, tentacle, {0.0f, 0.5f, 0.0f}, {0.08f, 1.0f, 0.08f});
            addPart(sway, lib.sphere, tip, {0.0f, 1.0f, 0.0f}, glm::vec3(0.17f));
        }
    }

    // ---------- seaweed: chain of swaying segments, motion accumulates up the stalk ----------
    void addSeaweed(SceneObject& parent, const ShapeLibrary& lib, const glm::vec3& position, Random& rng)
    {
        constexpr int kSegments = 5;
        const float segLength = rng.range(0.7f, 1.0f);
        const float baseThickness = rng.range(0.18f, 0.26f);
        const float r = rng.range(0.10f, 0.25f);
        const float g = rng.range(0.55f, 0.80f);
        const float b = rng.range(0.20f, 0.35f);
        const glm::vec3 green(r, g, b);
        const float phase = rng.range(0.0f, math::kTwoPi);
        const float frequency = rng.range(0.9f, 1.4f);

        SceneObject* current = &parent.addChild<SceneObject>();
        current->transform().position = position;

        for (int s = 0; s < kSegments; ++s) {
            auto& sway = current->addChild<Swayer>(glm::vec3(0.16f, 0.0f, 0.16f), frequency, phase + 0.6f * s);
            if (s > 0) sway.transform().position = {0.0f, segLength, 0.0f};

            const float t = baseThickness * (1.0f - 0.14f * s);
            addPart(sway, lib.cylinder, solid(green * (0.75f + 0.1f * s)),
                    {0.0f, segLength * 0.5f, 0.0f}, {t, segLength, t});
            current = &sway;
        }
    }
}

CoralReef::CoralReef(const ShapeLibrary& lib, const std::vector<Area>& areas, unsigned seed, float density)
{
    Random rng(seed);

    for (const Area& area : areas) {
        const float size = (area.max.x - area.min.x) * (area.max.y - area.min.y);
        const int clusters = std::max(1, static_cast<int>(size * density));

        for (int i = 0; i < clusters; ++i) {
            auto& node = addChild<SceneObject>();
            node.transform().position = {rng.range(area.min.x, area.max.x), 0.0f, rng.range(area.min.y, area.max.y)};
            node.transform().rotation.y = rng.range(0.0f, math::kTwoPi);

            switch (rng.index(10)) {
                case 0: case 1: case 2: addBranchingCoral(node, lib, rng); break;
                case 3: case 4:         addTubeCoral(node, lib, rng); break;
                case 5:                 addBrainCoral(node, lib, rng); break;
                case 6:                 addSeaFan(node, lib, rng); break;
                case 7:                 addAnemone(node, lib, rng); break;
                default:                addSeaweed(node, lib, glm::vec3(0.0f), rng); break;
            }
        }
    }
}

} // namespace amusement
