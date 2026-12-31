#include "house/parts/MovableFurniture.h"
#include <algorithm>
#include <cmath>
#include "house/core/HouseConfig.h"
#include "house/core/Layout.h"
#include "house/core/Materials.h"
#include "physics/Solids.h"

using amusement::Material;
using amusement::TextureId;

namespace house {

// may piece `index` stand at p? (circle against walls, blocks, other pieces, player)
bool MovableFurniture::fits(int index, glm::vec3 p, glm::vec3 eye) const {
    const float r = m_items[index].radius;
    if (std::hypot(p.x, p.z) + r > kWallInner - 0.1f) return false;
    for (const layout::Block& b : layout::solidBlocks()) {
        const float dx = std::max(std::fabs(p.x - b.center.x) - b.size.x * 0.5f, 0.0f);
        const float dz = std::max(std::fabs(p.z - b.center.z) - b.size.z * 0.5f, 0.0f);
        if (dx * dx + dz * dz < r * r) return false;
    }
    for (int i = 0; i < static_cast<int>(m_items.size()); ++i)
        if (i != index && std::hypot(p.x - m_items[i].pos.x, p.z - m_items[i].pos.z) < r + m_items[i].radius)
            return false;
    const glm::vec3& old = m_items[index].pos;
    const float now = std::hypot(p.x - eye.x, p.z - eye.z);
    return now >= r + 0.5f || now >= std::hypot(old.x - eye.x, old.z - eye.z);
}

// drag the held piece toward a point in front of the player, in small steps, one axis at a time
void MovableFurniture::update(glm::vec3 eye, glm::vec3 forward) {
    if (m_held < 0) return;
    glm::vec3 flat(forward.x, 0.0f, forward.z);
    if (glm::length(flat) < 0.01f) return;
    Item& item = m_items[m_held];
    const glm::vec3 target = glm::vec3(eye.x, 0.0f, eye.z) + glm::normalize(flat) * (item.radius + 1.3f);
    const glm::vec3 delta = target - item.pos;
    const int steps = std::max(1, static_cast<int>(std::ceil(glm::length(delta) / 0.1f)));
    for (int n = 0; n < steps; ++n) {
        glm::vec3 test = item.pos;
        test.x += delta.x / steps;
        if (fits(m_held, test, eye)) item.pos = test;
        test = item.pos;
        test.z += delta.z / steps;
        if (fits(m_held, test, eye)) item.pos = test;
    }
}

int MovableFurniture::aimedAt(glm::vec3 eye, glm::vec3 forward, float& best) const {
    int target = -1;
    for (int i = 0; i < static_cast<int>(m_items.size()); ++i) {
        const glm::vec3 to = m_items[i].pos + glm::vec3(0.0f, 0.6f, 0.0f) - eye;
        const float d = glm::length(to);
        if (d < best && d > 0.001f && glm::dot(to / glm::vec3(d), forward) > 0.5f) {
            best = d;
            target = i;
        }
    }
    return target;
}

void MovableFurniture::draw(HouseCanvas& canvas) const {
    for (int i = 0; i < static_cast<int>(m_items.size()); ++i)
        drawItem(canvas, m_items[i], i == m_held ? 0.25f : 0.0f);
}

void MovableFurniture::addColliders(std::vector<Box>& out, const glm::mat4& place) const {
    for (int i = 0; i < static_cast<int>(m_items.size()); ++i) {
        if (i == m_held) continue;
        const Item& m = m_items[i];
        out.push_back(localBox(place, m.pos + glm::vec3(0, 0.45f, 0), {m.radius * 1.4f, 0.9f, m.radius * 1.4f}));
    }
}

void MovableFurniture::drawItem(HouseCanvas& canvas, const Item& item, float lift) const {
    const glm::vec3 p = item.pos + glm::vec3(0, lift, 0);
    const Material wood = amusement::texturedLocal({0.68f, 0.42f, 0.24f}, TextureId::Wood);
    const Material upholstery = amusement::texturedLocal({0.78f, 0.34f, 0.23f}, TextureId::Leather);
    auto legs = [&](float half, float height) {
        for (float x : {-half, half})
            for (float z : {-half, half}) canvas.box(p + glm::vec3(x, height * 0.5f, z), {0.08f, height, 0.08f}, wood);
    };
    switch (item.kind) {
        case Kind::Table:
            legs(0.35f, 0.6f);
            canvas.shape(canvas.lib().cylinder, p + glm::vec3(0, 0.65f, 0), {1.25f, 0.1f, 1.25f}, wood);
            break;
        case Kind::Chair:
            legs(0.25f, 0.55f);
            canvas.box(p + glm::vec3(0, 0.6f, 0), {0.65f, 0.1f, 0.65f}, upholstery);
            canvas.box(p + glm::vec3(0, 1.0f, -0.28f), {0.65f, 0.7f, 0.08f}, upholstery);
            break;
        case Kind::Stool:
            legs(0.18f, 0.6f);
            canvas.shape(canvas.lib().cylinder, p + glm::vec3(0, 0.65f, 0), {0.6f, 0.12f, 0.6f},
                  amusement::texturedLocal({0.88f, 0.38f, 0.42f}, TextureId::Fabric));
            break;
    }
}

} // namespace house
