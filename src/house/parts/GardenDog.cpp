#include "house/parts/GardenDog.h"
#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include "amusement/engine/Material.h"
#include "physics/Solids.h"

namespace house {

namespace {
    // oval path: x in [-11.8, -10.0] (wall ends at -8, fence at -13)
    constexpr float kCenterX = -10.9f, kRadiusX = 0.9f, kRadiusZ = 5.5f;
    constexpr float kWalkSpeed = 1.1f;   // metres per second
}

glm::vec3 GardenDog::position() const {
    return {kCenterX + kRadiusX * std::cos(m_phase), 0.0f, kRadiusZ * std::sin(m_phase)};
}

float GardenDog::heading() const {
    return std::atan2(-kRadiusZ * std::cos(m_phase), -kRadiusX * std::sin(m_phase));
}

void GardenDog::update(float dt, glm::vec3 eye) {
    const glm::vec3 p = position();
    m_walking = std::hypot(eye.x - p.x, eye.z - p.z) > 1.8f;
    if (!m_walking) return;
    const float step = kWalkSpeed * std::min(dt, 0.05f);
    // convert metres to phase, so the speed is the same on the whole oval
    m_phase += step / std::hypot(kRadiusX * std::sin(m_phase), kRadiusZ * std::cos(m_phase));
    m_stride += step * 6.5f;
}

Box GardenDog::collider(const glm::mat4& place) const {
    const glm::mat4 body = glm::rotate(glm::translate(place, position()), heading(), glm::vec3(0, 1, 0));
    return localBox(body, {0.15f, 0.65f, 0.0f}, {1.7f, 1.3f, 0.6f});
}

void GardenDog::draw(HouseCanvas& canvas, float time) const {
    const amusement::Material fur = amusement::textured({0.72f, 0.48f, 0.25f}, amusement::TextureId::Fabric);
    const amusement::Material dark = amusement::solid({0.24f, 0.15f, 0.10f});
    const amusement::Material muzzle = amusement::solid({0.90f, 0.76f, 0.60f});
    const amusement::Material black = amusement::solid({0.04f, 0.035f, 0.03f});

    // every part is placed relative to the body, so the whole dog turns together
    const glm::mat4 body = glm::rotate(glm::translate(canvas.place(), position()), heading(), glm::vec3(0, 1, 0));
    const auto& lib = canvas.lib();
    auto part = [&](const glm::mat4& base, const amusement::MeshPtr& mesh, glm::vec3 c, glm::vec3 size,
                    const amusement::Material& m) {
        canvas.submit(*mesh, m, glm::scale(glm::translate(base, c), size));
    };

    part(body, lib.sphere, {0.0f, 0.68f, 0.0f}, {1.20f, 0.60f, 0.55f}, fur);
    part(body, lib.sphere, {0.46f, 0.84f, 0.0f}, {0.45f, 0.55f, 0.40f}, fur);        // neck
    part(body, lib.sphere, {0.68f, 1.06f, 0.0f}, {0.55f, 0.52f, 0.50f}, fur);        // head
    part(body, lib.sphere, {0.95f, 0.97f, 0.0f}, {0.36f, 0.24f, 0.30f}, muzzle);
    part(body, lib.sphere, {1.13f, 1.01f, 0.0f}, glm::vec3(0.10f), black);
    for (float side : {-1.0f, 1.0f}) {
        part(body, lib.sphere, {0.58f, 1.22f, side * 0.25f}, {0.18f, 0.36f, 0.12f}, dark);
        part(body, lib.sphere, {0.91f, 1.14f, side * 0.13f}, glm::vec3(0.075f), black);
    }

    // legs swing from the hip; diagonal pairs move together
    for (float x : {-0.36f, 0.36f})
        for (float z : {-0.19f, 0.19f}) {
            const float swing = m_walking ? 0.45f * std::sin(m_stride + (x * z > 0 ? 0.0f : 3.14159f)) : 0.0f;
            const glm::mat4 hip = glm::rotate(glm::translate(body, glm::vec3(x, 0.55f, z)), swing, glm::vec3(0, 0, 1));
            part(hip, lib.cylinder, {0.0f, -0.25f, 0.0f}, {0.16f, 0.52f, 0.16f}, dark);
            part(hip, lib.sphere, {0.05f, -0.49f, 0.0f}, {0.24f, 0.12f, 0.18f}, dark);
        }

    glm::mat4 tail = glm::translate(body, glm::vec3(-0.55f, 0.80f, 0.0f));
    tail = glm::rotate(tail, 0.45f * std::sin(time * 8.0f), glm::vec3(0, 1, 0));
    tail = glm::rotate(tail, 0.85f, glm::vec3(0, 0, 1));
    part(tail, lib.cylinder, {0.0f, 0.3f, 0.0f}, {0.12f, 0.62f, 0.12f}, fur);
}

} // namespace house
