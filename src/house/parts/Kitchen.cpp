#include "house/parts/Kitchen.h"
#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>
#include "physics/Solids.h"
#include "house/core/HouseConfig.h"
#include "house/core/Layout.h"
#include "house/core/Materials.h"

using amusement::Material;
using amusement::TextureId;

namespace house {

namespace {
// Turn the refrigerator toward the centre of the kitchen (front faces -X).
glm::mat4 fridgeTurn() {
    const glm::vec3 c(4.5f, 1.2f, 2.4f);
    return glm::translate(glm::mat4(1.0f), c) *
           glm::rotate(glm::mat4(1.0f), 1.57079632679f, glm::vec3(0, 1, 0)) *
           glm::translate(glm::mat4(1.0f), -c);
}
}

void Kitchen::update(float dt, glm::vec3 eye) {
    const glm::vec3 fridgeEye = glm::vec3(glm::inverse(fridgeTurn()) * glm::vec4(eye, 1.0f));
    m_fridgeDoor.update(dt, fridgeEye);
    const float target = m_cabinetsOpen ? 1.25f : 0.0f, step = 2.8f * std::min(dt, 0.05f);
    m_cabinetAngle = m_cabinetAngle < target ? std::min(m_cabinetAngle + step, target)
                                             : std::max(m_cabinetAngle - step, target);
}

glm::mat4 Kitchen::cabinetHinge(const glm::mat4& place, bool left) const {
    const glm::mat4 at = glm::translate(place, glm::vec3(left ? 1.15f : 3.45f, 0.05f, 4.22f));
    return glm::rotate(at, left ? m_cabinetAngle : -m_cabinetAngle, glm::vec3(0, 1, 0));
}

void Kitchen::addColliders(std::vector<Box>& out, const glm::mat4& place) const {
    out.push_back(localBox(place * fridgeTurn() * m_fridgeDoor.matrix(glm::mat4(1.0f)), {0.5f, 1.2f, 0.0f}, {0.96f, 2.30f, 0.2f}));
    for (bool left : {true, false})
        out.push_back(localBox(cabinetHinge(place, left), {left ? 0.575f : -0.575f, 0.43f, 0.0f}, {1.15f, 0.82f, 0.12f}));
}

void Kitchen::draw(HouseCanvas& canvas) const {
    const Material wood = materials::wood(), darkWood = materials::darkWood(), gold = materials::gold();
    const Material ceramic = materials::ceramic(), plastic = materials::plastic(), steel = materials::steel();
    canvas.box(layout::kKitchenCounter.center, layout::kKitchenCounter.size, ceramic);

    // Kitchen counter: ceramic worktop, textured wooden cabinet faces and separate fittings.
    canvas.box({2.3f, 1.13f, 4.7f}, {2.5f, 0.08f, 0.9f}, ceramic);
    canvas.box({2.3f, 0.45f, 4.7f}, {2.35f, 0.9f, 0.72f}, darkWood);
    canvas.box({2.3f, 0.45f, 4.27f}, {2.25f, 0.82f, 0.06f}, amusement::solid({0.10f,0.075f,0.055f})); // dark cabinet recess
    canvas.box({2.3f, 0.48f, 4.68f}, {2.18f, 0.055f, 0.62f}, wood); // inner shelf
    for (float x : {1.55f, 2.3f, 3.05f}) {
        canvas.shape(canvas.lib().sphere, {x, 0.48f, 4.61f}, glm::vec3(0.12f), ceramic); // bowls / dishes
        canvas.shape(canvas.lib().cylinder, {x, 1.19f, 4.7f}, {0.42f, 0.035f, 0.42f}, amusement::metal({0.18f,0.20f,0.22f}));
    }

    // Two animated cabinet leaves. They swing away from the opening to reveal shelves and dishes.
    auto cabinetPart = [&](const glm::mat4& hinge, glm::vec3 center, glm::vec3 size, const Material& material) {
        canvas.submit(*canvas.lib().cube, material, glm::scale(glm::translate(hinge, center), size));
    };
    const glm::mat4 leftCabinet = cabinetHinge(canvas.place(), true);
    const glm::mat4 rightCabinet = cabinetHinge(canvas.place(), false);
    cabinetPart(leftCabinet, {0.575f,0.43f,0}, {1.15f,0.82f,0.09f}, darkWood);
    cabinetPart(rightCabinet, {-0.575f,0.43f,0}, {1.15f,0.82f,0.09f}, darkWood);
    cabinetPart(leftCabinet, {1.02f,0.43f,-0.07f}, {0.045f,0.20f,0.07f}, gold);
    cabinetPart(rightCabinet, {-1.02f,0.43f,-0.07f}, {0.045f,0.20f,0.07f}, gold);
    // Small visible crockery inside the cabinet.
    canvas.shape(canvas.lib().cylinder, {1.55f,0.62f,4.54f}, {0.36f,0.10f,0.36f}, ceramic);
    canvas.shape(canvas.lib().cylinder, {2.30f,0.62f,4.54f}, {0.36f,0.10f,0.36f}, ceramic);
    canvas.shape(canvas.lib().cylinder, {3.00f,0.62f,4.54f}, {0.36f,0.10f,0.36f}, plastic);

    // Hollow refrigerator body, rotated as one assembly to face the kitchen.
    const glm::mat4 fridgeBase = fridgeTurn();
    auto fridgeBox = [&](glm::vec3 center, glm::vec3 size, const Material& material) {
        const glm::vec3 turned = glm::vec3(fridgeBase * glm::vec4(center, 1.0f));
        canvas.box(turned, {size.z, size.y, size.x}, material);
    };
    auto fridgeShape = [&](const amusement::MeshPtr& mesh, glm::vec3 center, glm::vec3 size, const Material& material) {
        const glm::vec3 turned = glm::vec3(fridgeBase * glm::vec4(center, 1.0f));
        canvas.shape(mesh, turned, size, material);
    };
    const Material fridgeInterior = amusement::solid({0.055f,0.075f,0.09f});
    fridgeBox({4.5f,1.2f,2.43f}, {0.82f,2.20f,0.82f}, fridgeInterior);
    fridgeBox({4.05f,1.2f,2.4f}, {0.10f,2.4f,1.0f}, steel);
    fridgeBox({4.95f,1.2f,2.4f}, {0.10f,2.4f,1.0f}, steel);
    fridgeBox({4.5f,2.35f,2.4f}, {1.0f,0.10f,1.0f}, steel);
    fridgeBox({4.5f,0.05f,2.4f}, {1.0f,0.10f,1.0f}, steel);
    fridgeBox({4.5f,1.2f,2.88f}, {0.9f,2.3f,0.08f}, steel);
    for (float y : {0.72f,1.35f,1.95f})
        fridgeBox({4.5f,y,2.40f}, {0.82f,0.045f,0.76f}, ceramic);
    fridgeShape(canvas.lib().sphere, {4.27f,0.92f,2.42f}, {0.22f,0.25f,0.22f}, amusement::texturedLocal({0.9f,0.18f,0.12f}, TextureId::Plastic));
    fridgeShape(canvas.lib().sphere, {4.68f,0.92f,2.42f}, {0.22f,0.25f,0.22f}, amusement::texturedLocal({0.95f,0.62f,0.12f}, TextureId::Plastic));
    fridgeShape(canvas.lib().cylinder, {4.28f,1.62f,2.43f}, {0.22f,0.34f,0.22f}, amusement::texturedLocal({0.28f,0.62f,0.36f}, TextureId::Plastic));
    fridgeShape(canvas.lib().cylinder, {4.68f,1.62f,2.43f}, {0.22f,0.34f,0.22f}, amusement::texturedLocal({0.25f,0.48f,0.82f}, TextureId::Plastic));
    fridgeShape(canvas.lib().sphere, {4.48f,2.12f,2.42f}, {0.18f,0.18f,0.18f}, amusement::texturedLocal({0.9f,0.25f,0.18f}, TextureId::Plastic));

    // Refrigerator door and its inner storage bins follow the same rotated hinge.
    const glm::mat4 fridgeDoor = canvas.place() * fridgeBase * m_fridgeDoor.matrix(glm::mat4(1.0f));
    auto fridgePart = [&](glm::vec3 center, glm::vec3 size, const Material& material) {
        canvas.submit(*canvas.lib().cube, material, glm::scale(glm::translate(fridgeDoor, center), size));
    };
    fridgePart({0.5f,1.2f,0.0f}, {0.96f,2.30f,0.10f}, steel);
    fridgePart({0.5f,1.2f,-0.065f}, {0.78f,2.08f,0.025f}, plastic);
    fridgePart({0.86f,1.25f,-0.11f}, {0.055f,0.72f,0.08f}, gold);
    fridgePart({0.5f,0.48f,0.09f}, {0.82f,0.28f,0.18f}, plastic);
    fridgePart({0.5f,0.92f,0.09f}, {0.82f,0.20f,0.18f}, plastic);
    fridgePart({0.5f,1.72f,0.09f}, {0.82f,0.22f,0.18f}, plastic);
}

} // namespace house
