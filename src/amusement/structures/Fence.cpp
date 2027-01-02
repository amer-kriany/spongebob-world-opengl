#include "amusement/structures/Fence.h"

#include <algorithm>
#include <cmath>
#include "amusement/Layout.h"
#include "amusement/Palette.h"
#include "amusement/engine/PartBuilder.h"

namespace amusement {
namespace {
    constexpr float kPostSpacing = 3.5f;
    constexpr float kPlinthHeight = 0.5f;
    constexpr float kPostHeight = 1.9f;
    constexpr float kColliderHeight = 3.0f;

    const Material kWood = textured({1.0f, 0.88f, 0.68f}, TextureId::Wood);
    const Material kPost = metal({0.10f, 0.34f, 0.40f}, 0.40f, 44.0f);
    const Material kHardware = metal({0.88f, 0.62f, 0.20f}, 0.52f, 60.0f);
}

Fence::Fence(const ShapeLibrary& lib)
{
    using namespace layout;
    const float h = kHalfSize;
    const float gate = kGatePillarX + 1.0f;   // the south side stops at the gate's pillar bases

    addRun(lib, {-h, h}, {-gate, h});    // south, left of the gate
    addRun(lib, {gate, h}, {h, h});      // south, right of the gate
    addRun(lib, {-h, -h}, {h, -h});      // north
    addRun(lib, {-h, -h}, {-h, h});      // west
    addRun(lib, {h, -h}, {h, h});        // east
}

void Fence::addRun(const ShapeLibrary& lib, const glm::vec2& from, const glm::vec2& to)
{
    const bool alongX = from.y == to.y;
    const glm::vec2 mid = (from + to) * 0.5f;
    const float length = glm::length(to - from);

    // stone base and two wooden rails
    addPart(*this, lib.cube, palette::stone, {mid.x, kPlinthHeight * 0.5f, mid.y},
            alongX ? glm::vec3(length, kPlinthHeight, 0.5f) : glm::vec3(0.5f, kPlinthHeight, length));
    for (float y : {0.95f, 1.50f, 2.05f})
        addPart(*this, lib.cube, kWood, {mid.x, y, mid.y},
                alongX ? glm::vec3(length, 0.18f, 0.16f) : glm::vec3(0.16f, 0.18f, length));

    // posts
    const int spans = std::max(1, static_cast<int>(std::round(length / kPostSpacing)));
    for (int i = 0; i <= spans; ++i)
        addPost(lib, glm::mix(from, to, static_cast<float>(i) / spans));

    m_colliders.push_back(Collider{{mid.x, kColliderHeight * 0.5f, mid.y},
                                   alongX ? glm::vec3(length + 0.4f, kColliderHeight, 0.8f)
                                          : glm::vec3(0.8f, kColliderHeight, length + 0.4f)});
}

void Fence::addPost(const ShapeLibrary& lib, const glm::vec2& position)
{
    for (const glm::vec2& existing : m_posts)
        if (glm::distance(existing, position) < 0.1f) return;
    m_posts.push_back(position);

    addPart(*this, lib.cylinder, kPost, {position.x, kPlinthHeight + kPostHeight * 0.5f, position.y},
            {0.3f, kPostHeight, 0.3f});
    addPart(*this, lib.cylinder, kHardware, {position.x, kPlinthHeight + 0.16f, position.y},
            {0.38f, 0.12f, 0.38f});
    addPart(*this, lib.cylinder, kHardware, {position.x, kPlinthHeight + kPostHeight - 0.08f, position.y},
            {0.38f, 0.12f, 0.38f});
    addPart(*this, lib.sphere, kHardware, {position.x, kPlinthHeight + kPostHeight + 0.13f, position.y},
            glm::vec3(0.26f));
}

} // namespace amusement
