#include "amusement/structures/LampPost.h"

#include <cmath>
#include "amusement/engine/PartBuilder.h"

namespace amusement {
namespace {
    constexpr float kLanternZ = 0.48f;
    constexpr float kLanternWidth = 0.46f;
    constexpr float kLanternGlassHeight = 0.50f;
    constexpr float kLanternCenterOffset = -0.32f;

    const Material kPole = metal({0.16f, 0.20f, 0.27f}, 0.5f, 64.0f);
    const Material kFixture = metal({0.34f, 0.39f, 0.46f}, 0.38f, 48.0f);
    const Material kGlass = glass({0.68f, 0.82f, 0.92f}, 0.18f);
    const Material kBulb = light({1.0f, 0.74f, 0.36f});
}

LampPost::LampPost(const ShapeLibrary& lib, float height)
    : m_height(height)
{
    addPart(*this, lib.cylinder, kFixture, {0.0f, 0.12f, 0.0f}, {0.38f, 0.24f, 0.38f});
    addPart(*this, lib.cylinder, kPole, {0.0f, height * 0.5f, 0.0f}, {0.14f, height, 0.14f});
    addPart(*this, lib.cylinder, kFixture, {0.0f, height - 0.08f, 0.0f}, {0.24f, 0.12f, 0.24f});
    addBeam(*this, lib.cylinder, kPole,
            {0.0f, height - 0.02f, 0.0f}, {0.0f, height + 0.20f, kLanternZ}, 0.06f);
    addBeam(*this, lib.cylinder, kPole,
            {0.0f, height + 0.20f, kLanternZ}, {0.0f, height - 0.02f, kLanternZ}, 0.045f);

    const float lanternX = kLanternWidth * 0.5f;
    const float lanternY = height + kLanternCenterOffset;
    addPart(*this, lib.cube, kFixture, {0.0f, height - 0.61f, kLanternZ},
            {kLanternWidth, 0.08f, kLanternWidth});
    addPart(*this, lib.cube, kFixture, {0.0f, height - 0.03f, kLanternZ},
            {kLanternWidth, 0.08f, kLanternWidth});

    for (float x : {-1.0f, 1.0f})
        for (float z : {-1.0f, 1.0f})
            addPart(*this, lib.cube, kPole,
                    {x * (lanternX - 0.025f), lanternY, kLanternZ + z * (lanternX - 0.025f)},
                    {0.04f, kLanternGlassHeight, 0.04f});

    addPart(*this, lib.cube, kGlass, {0.0f, lanternY, kLanternZ + lanternX - 0.0125f},
            {kLanternWidth - 0.08f, kLanternGlassHeight, 0.025f});
    addPart(*this, lib.cube, kGlass, {0.0f, lanternY, kLanternZ - lanternX + 0.0125f},
            {kLanternWidth - 0.08f, kLanternGlassHeight, 0.025f});
    addPart(*this, lib.cube, kGlass, {lanternX - 0.0125f, lanternY, kLanternZ},
            {0.025f, kLanternGlassHeight, kLanternWidth - 0.08f});
    addPart(*this, lib.cube, kGlass, {-lanternX + 0.0125f, lanternY, kLanternZ},
            {0.025f, kLanternGlassHeight, kLanternWidth - 0.08f});

    addPart(*this, lib.cylinder, kBulb, {0.0f, lanternY, kLanternZ}, {0.10f, 0.26f, 0.10f});
    addPart(*this, lib.sphere, kBulb, {0.0f, lanternY, kLanternZ}, glm::vec3(0.16f));
}

glm::vec3 LampPost::lightPosition() const
{
    const float yaw = transform().rotation.y;
    const float c = std::cos(yaw), s = std::sin(yaw);
    const glm::vec3 offset(0.0f, m_height + kLanternCenterOffset, kLanternZ);
    return transform().position + glm::vec3(offset.x * c + offset.z * s, offset.y,
                                             -offset.x * s + offset.z * c);
}

std::vector<Collider> LampPost::colliders() const
{
    return {
        Collider{{0.0f, m_height * 0.5f, 0.0f}, {0.5f, m_height, 0.5f}},
        Collider{{0.0f, m_height - 0.1f, kLanternZ * 0.5f}, {0.52f, 0.85f, 0.85f}},
    };
}

} // namespace amusement
