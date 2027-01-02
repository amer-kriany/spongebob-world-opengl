#include "amusement/structures/Fountain.h"

#include <cmath>
#include <vector>
#include "amusement/Palette.h"
#include "amusement/engine/Behaviors.h"
#include "amusement/engine/Math.h"
#include "amusement/engine/PartBuilder.h"

namespace amusement {
namespace {
    const Material kWater = [] {
        Material material = glass({0.12f, 0.39f, 0.48f}, 0.50f);
        material.specular = 0.68f;
        material.shininess = 88.0f;
        return material;
    }();
    const Material kJet = [] {
        Material material = glass({0.34f, 0.68f, 0.76f}, 0.38f);
        material.specular = 0.24f;
        material.shininess = 64.0f;
        return material;
    }();
    const Material kNozzle = metal({0.34f, 0.38f, 0.42f}, 0.28f, 36.0f);
    const Material kBasinFloor = solid({0.31f, 0.37f, 0.42f});

    Mesh makeBasinShell()
    {
        constexpr int segments = 64;
        constexpr float outerRadius = 3.5f;
        constexpr float innerRadius = 3.12f;
        constexpr float height = 0.5f;
        std::vector<glm::vec3> points;
        points.reserve(segments * 18);

        for (int i = 0; i < segments; ++i) {
            const float a = math::kTwoPi * i / segments;
            const float b = math::kTwoPi * (i + 1) / segments;
            const glm::vec3 outerBottomA(outerRadius * std::cos(a), 0.0f, outerRadius * std::sin(a));
            const glm::vec3 outerBottomB(outerRadius * std::cos(b), 0.0f, outerRadius * std::sin(b));
            const glm::vec3 outerTopA(outerBottomA.x, height, outerBottomA.z);
            const glm::vec3 outerTopB(outerBottomB.x, height, outerBottomB.z);
            const glm::vec3 innerBottomA(innerRadius * std::cos(a), 0.0f, innerRadius * std::sin(a));
            const glm::vec3 innerBottomB(innerRadius * std::cos(b), 0.0f, innerRadius * std::sin(b));
            const glm::vec3 innerTopA(innerBottomA.x, height, innerBottomA.z);
            const glm::vec3 innerTopB(innerBottomB.x, height, innerBottomB.z);

            points.insert(points.end(), {outerBottomA, outerBottomB, outerTopA,
                                         outerBottomB, outerTopB, outerTopA});
            points.insert(points.end(), {innerBottomA, innerTopA, innerBottomB,
                                         innerBottomB, innerTopA, innerTopB});
            points.insert(points.end(), {outerTopA, innerTopA, outerTopB,
                                         outerTopB, innerTopA, innerTopB});
        }
        return Mesh(points);
    }

    Mesh makeWaterJet(float angle)
    {
        constexpr int steps = 20;
        constexpr int sides = 8;
        std::vector<glm::vec3> points;
        points.reserve(steps * sides * 6);
        const glm::vec3 radial(std::cos(angle), 0.0f, std::sin(angle));
        std::vector<std::vector<glm::vec3>> rings(steps + 1, std::vector<glm::vec3>(sides));

        for (int step = 0; step <= steps; ++step) {
            const float t = static_cast<float>(step) / steps;
            const float radius = 0.06f + 1.36f * t;
            const float y = 3.8f * t - 5.25f * t * t;
            const float dy = 3.8f - 10.5f * t;
            const glm::vec3 center = radial * radius + glm::vec3(0.0f, y, 0.0f);
            const glm::vec3 tangent = glm::normalize(radial * 1.36f + glm::vec3(0.0f, dy, 0.0f));
            const glm::vec3 side = glm::normalize(glm::cross(tangent, radial));
            const glm::vec3 up = glm::normalize(glm::cross(tangent, side));
            const float tubeRadius = 0.027f * (1.0f - 0.35f * t);

            for (int i = 0; i < sides; ++i) {
                const float around = math::kTwoPi * i / sides;
                rings[step][i] = center + tubeRadius *
                    (std::cos(around) * side + std::sin(around) * up);
            }
        }

        for (int step = 0; step < steps; ++step) {
            for (int i = 0; i < sides; ++i) {
                const int next = (i + 1) % sides;
                const glm::vec3& a = rings[step][i];
                const glm::vec3& b = rings[step][next];
                const glm::vec3& c = rings[step + 1][i];
                const glm::vec3& d = rings[step + 1][next];
                points.insert(points.end(), {a, b, c, b, d, c});
            }
        }
        return Mesh(points);
    }
}

Fountain::Fountain(const ShapeLibrary& lib)
{
    // Low hollow stone basin with a dry, recessed floor and a broad coping.
    const MeshPtr basin = std::make_shared<Mesh>(makeBasinShell());
    addPart(*this, basin, palette::stone, {0.0f, 0.0f, 0.0f});
    addPart(*this, lib.cylinder, kBasinFloor, {0.0f, 0.11f, 0.0f}, {6.24f, 0.18f, 6.24f});
    addPart(*this, lib.cylinder, kWater, {0.0f, 0.30f, 0.0f}, {6.22f, 0.015f, 6.22f});

    // Compact, stepped stone pedestal with no colored trim rings.
    addPart(*this, lib.cylinder, palette::stone, {0.0f, 0.59f, 0.0f}, {2.35f, 0.76f, 2.35f});
    addPart(*this, lib.cylinder, palette::stone, {0.0f, 1.20f, 0.0f}, {1.42f, 0.48f, 1.42f});
    addPart(*this, lib.cylinder, kNozzle, {0.0f, 1.59f, 0.0f}, {0.42f, 0.28f, 0.42f});

    // Each narrow stream sways independently as it arcs from the nozzle into the basin.
    addPart(*this, lib.cylinder, kNozzle, {0.0f, 1.73f, 0.0f}, {0.18f, 0.20f, 0.18f});
    constexpr int kJetCount = 6;
    for (int i = 0; i < kJetCount; ++i) {
        const float angle = math::kTwoPi * i / kJetCount;
        auto& motion = addChild<Swayer>(
            glm::vec3(0.035f * std::cos(angle), 0.0f, 0.035f * std::sin(angle)),
            3.4f, math::kTwoPi * i / kJetCount);
        motion.transform().position = {0.0f, 1.70f, 0.0f};
        const MeshPtr jet = std::make_shared<Mesh>(makeWaterJet(angle));
        addPart(motion, jet, kJet, {0.0f, 0.0f, 0.0f});
    }
}

std::vector<Collider> Fountain::colliders() const
{
    return {Collider{{0.0f, 1.55f, 0.0f}, {7.2f, 3.1f, 7.2f}}};
}

} // namespace amusement
