#include "house/parts/HouseLights.h"
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include "house/core/HouseConfig.h"
#include "house/core/Materials.h"

using amusement::Material;
using amusement::TextureId;

namespace house {

void HouseLights::upload(const Shader& shader, glm::vec3 origin) const {
    auto send = [&](const char* name, const std::vector<glm::vec3>& local) {
        std::vector<glm::vec3> world;
       for (const glm::vec3& p : local) world.push_back(origin + glm::vec3(p.z, p.y, -p.x));
        shader.setArray(name, world.data(), static_cast<int>(world.size()));
    };
    send("houseLightPos", m_room);
    send("houseProjectorPos", m_projectors);
    send("houseLanternPos", m_lanterns);
}

void HouseLights::draw(HouseCanvas& canvas) const {
    const Material gold = materials::gold();
    const Material brass = amusement::metal({0.92f, 0.70f, 0.30f}, 0.8f, 80.0f);
    const Material wood = amusement::texturedLocal({0.50f, 0.30f, 0.16f}, TextureId::Wood);
    const Material warm = amusement::light({1.0f, 0.80f, 0.45f});

    // Warm ceiling and wall lamps with layered sockets, shades and trim.
    for (const glm::vec3& p : m_room) {
        const float end = p.y > 4.0f ? 6.0f : 0.0f;
        canvas.shape(canvas.lib().cylinder, {p.x, (p.y + end) * 0.5f, p.z}, {0.035f, std::fabs(end - p.y), 0.035f}, gold);
        canvas.shape(canvas.lib().sphere, p, glm::vec3(0.22f), amusement::light({1.0f, 0.82f, 0.43f}));
        canvas.shape(canvas.lib().cylinder, p + glm::vec3(0,-0.16f,0), {0.28f,0.10f,0.28f}, amusement::metal({0.34f,0.29f,0.20f},0.75f,80.0f));
        glm::vec3 shadePos = p + glm::vec3(0, p.y > 4.0f ? -0.38f : 0.35f, 0);
        canvas.shape(canvas.lib().cone, shadePos, {0.72f,0.52f,0.72f}, amusement::solid({0.88f,0.72f,0.42f}), {kPi,0,0});
        canvas.shape(canvas.lib().torus, shadePos + glm::vec3(0,-0.24f,0), glm::vec3(0.36f), amusement::metal({0.72f,0.58f,0.32f}));
    }

    // fence projectors, lenses turned toward the house
    const Material projectorBody = amusement::metal({0.16f, 0.20f, 0.23f}, 0.72f, 70.0f);
    const Material projectorLens = amusement::light({1.0f, 0.82f, 0.52f});
    for (const glm::vec3& source : m_projectors) {
        const glm::vec2 corner(source.x, source.z);
        const float yaw = std::atan2(-corner.x, -corner.y);
        glm::mat4 fixture = glm::translate(canvas.place(), source);
        fixture = glm::rotate(fixture, yaw, glm::vec3(0, 1, 0));
        canvas.submit(*canvas.lib().cube, projectorBody,
                       glm::scale(glm::translate(fixture, glm::vec3(0.0f, 0.12f, 0.0f)),
                                  glm::vec3(0.62f, 0.30f, 0.42f)));
        canvas.submit(*canvas.lib().cube, projectorLens,
                       glm::scale(glm::translate(fixture, glm::vec3(0.0f, 0.12f, 0.225f)),
                                  glm::vec3(0.48f, 0.19f, 0.025f)));
    }

    // lanterns (door, gate) and low path lights
    for (std::size_t i = 0; i < m_lanterns.size(); ++i) {
        const glm::vec3 p = m_lanterns[i];
        if (i >= 4) {
            canvas.box({p.x, 0.28f, p.z}, {0.08f, 0.5f, 0.08f}, brass);
            canvas.shape(canvas.lib().sphere, p, glm::vec3(0.18f), warm);
            continue;
        }
        canvas.shape(canvas.lib().sphere, p, {0.24f, 0.34f, 0.24f}, warm);
        canvas.box(p + glm::vec3(0, 0.22f, 0), {0.36f, 0.08f, 0.36f}, brass);
        canvas.box(p + glm::vec3(0, -0.22f, 0), {0.28f, 0.07f, 0.28f}, brass);
        canvas.shape(canvas.lib().sphere, p, glm::vec3(0.55f), amusement::glass({1.0f, 0.75f, 0.35f}, 0.16f));
    }
    for (float x : {-1.7f, 1.7f}) canvas.box({x, 2.5f, -8.0f}, {0.12f, 0.12f, 0.5f}, brass);   // door brackets
    for (float x : {-1.5f, 1.5f}) canvas.box({x, 0.9f, -17.0f}, {0.3f, 1.8f, 0.3f}, wood);      // gate posts
}

} // namespace house
