
#include "house/PineappleHouse.h"

#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include "house/core/HouseConfig.h"
#include "house/core/Layout.h"
#include "house/parts/Bedroom.h"
#include "house/parts/Decor.h"
#include "house/parts/Exterior.h"
#include "house/parts/Garden.h"
#include "house/parts/Mirror.h"
#include "physics/Solids.h"   // localBox()

using house::kPi;
using house::kWallInner;
using house::kWallOuter;

PineappleHouse::PineappleHouse(glm::vec3 origin)
    : m_origin(origin),
      m_canvas(origin),
      m_renderer({"E OPEN DOOR", "E CLOSE DOOR", "E OPEN GATE", "E CLOSE GATE", "E GRAB", "E RELEASE",
                  "E TURN TV ON", "E TURN TV OFF", "E OPEN FRIDGE", "E CLOSE FRIDGE",
                  "E OPEN CABINETS", "E CLOSE CABINETS"}) {
    compose(0.0f);
}

// ---------- behaviour ----------

void PineappleHouse::update(float dt, float time, glm::vec3 eye, glm::vec3 forward) {
    const glm::vec3 local = glm::vec3(glm::inverse(m_canvas.place()) * glm::vec4(eye, 1.0f));
    const glm::vec3 look = glm::transpose(glm::mat3(m_canvas.place())) * forward;
    m_doors.update(dt, local);
    m_kitchen.update(dt, local);
    m_furniture.update(local, look);
    m_dog.update(dt, local);
    chooseAction(local, look);
    compose(time);
}

void PineappleHouse::chooseAction(glm::vec3 eye, glm::vec3 forward) {
    m_target = -1;
    if (m_furniture.holding()) {
        m_action = Action::Release;
        return;
    }

    m_action = Action::None;
    float best = 3.5f;

    const float doorDist = glm::distance(
        eye, glm::vec3(0.0f, 1.5f, m_doors.front.pivot().z)
    );

    if (doorDist < best) {
        best = doorDist;
        m_action = m_doors.front.isOpen()
            ? Action::CloseDoor
            : Action::OpenDoor;
    }

    const float gateDist = glm::distance(
        eye, glm::vec3(0.0f, 1.0f, m_doors.gate.pivot().z)
    );

    if (gateDist < best) {
        best = gateDist;
        m_action = m_doors.gate.isOpen()
            ? Action::CloseGate
            : Action::OpenGate;
    }

    auto consider = [&](glm::vec3 point, float range, Action active) {
        const glm::vec3 to = point - eye;
        const float d = glm::length(to);

        if (d < range && d > 0.001f &&
            glm::dot(to / glm::vec3(d), forward) > 0.35f &&
            d < best) {
            best = d;
            m_action = active;
        }
    };

    consider(
        {3.0f, 1.45f, -2.2f},
        2.8f,
        m_livingRoom.tvOn() ? Action::TurnOffTV : Action::TurnOnTV
    );

    consider(
        {3.5f, 1.2f, 1.35f},
        2.7f,
        m_kitchen.fridgeOpen() ? Action::CloseFridge : Action::OpenFridge
    );

    consider(
        {2.3f, 0.65f, 2.75f},
        2.7f,
        m_kitchen.cabinetsOpen() ? Action::CloseCabinets : Action::OpenCabinets
    );

    m_target = m_furniture.aimedAt(eye, forward, best);

    if (m_target >= 0) {
        m_action = Action::Grab;
    }
}

void PineappleHouse::interact() {
    switch (m_action) {
        case Action::OpenDoor:
        case Action::CloseDoor:
            m_doors.front.toggle();
            break;

        case Action::OpenGate:
        case Action::CloseGate:
            m_doors.gate.toggle();
            break;

        case Action::TurnOnTV:
        case Action::TurnOffTV:
            m_livingRoom.toggleTv();
            break;

        case Action::OpenFridge:
        case Action::CloseFridge:
            m_kitchen.toggleFridge();
            break;

        case Action::OpenCabinets:
        case Action::CloseCabinets:
            m_kitchen.toggleCabinets();
            break;

        case Action::Grab:
            m_furniture.grab(m_target);
            break;

        case Action::Release:
            m_furniture.release();
            break;

        case Action::None:
            break;
    }

    m_action = Action::None;
}

// ---------- collision ----------

std::vector<Box> PineappleHouse::solids() const {
    const glm::mat4& place = m_canvas.place();
    std::vector<Box> s;

    auto add = [&](glm::vec3 c, glm::vec3 size) {
        s.push_back(localBox(place, c, size));
    };

    // Round wall: 32 turned boxes, leaving the front doorway open.
    for (int k = 0; k < 32; ++k) {
        const float angle = (k + 0.5f) * 2.0f * kPi / 32;

        if (std::fabs(std::remainder(angle, 2.0f * kPi)) < 0.19f) {
            continue;
        }

        const glm::mat4 turned = glm::rotate(
            place, -angle, glm::vec3(0, 1, 0)
        );

        s.push_back(localBox(
            turned,
            {0.0f, 4.2f, -(kWallInner + kWallOuter) * 0.5f},
            {1.6f, 8.4f, kWallOuter - kWallInner}
        ));
    }

    // Porch side walls.
    for (float x : {-1.7f, 1.7f}) {
        add({x, 1.7f, -7.05f}, {1.0f, 3.4f, 2.1f});
    }

    // Ceiling and roof.
    add({0.0f, 8.25f, 0.0f}, {11.6f, 4.5f, 11.6f});

    for (const house::layout::Block& b : house::layout::solidBlocks()) {
        add(b.center, b.size);
    }

    // Bed collision.
    add({-3.3f, 0.95f, 3.6f}, {1.7f, 1.9f, 2.8f});

    // Garden fence.
    for (float x : {-7.15f, 7.15f}) {
        add({x, 0.6f, -17.0f}, {11.7f, 1.2f, 0.2f});
    }

    for (float x : {-13.0f, 13.0f}) {
        add({x, 0.6f, -2.25f}, {0.2f, 1.2f, 29.5f});
    }

    add({0.0f, 0.6f, 12.5f}, {26.0f, 1.2f, 0.2f});

    return s;
}

std::vector<Box> PineappleHouse::movers() const {
    std::vector<Box> s;

    m_doors.addColliders(s, m_canvas.place());
    m_kitchen.addColliders(s, m_canvas.place());
    m_furniture.addColliders(s, m_canvas.place());

    s.push_back(m_dog.collider(m_canvas.place()));

    return s;
}

// ---------- drawing ----------

void PineappleHouse::compose(float time) {
    m_canvas.clear();

    house::drawExterior(m_canvas);
    house::drawGarden(m_canvas, time);
    house::drawDecor(m_canvas);
    house::drawBedroom(m_canvas);

    m_livingRoom.draw(m_canvas);
    m_kitchen.draw(m_canvas);
    m_windows.draw(m_canvas);
    m_doors.draw(m_canvas);
    m_furniture.draw(m_canvas);
    m_lights.draw(m_canvas);
    m_dog.draw(m_canvas, time);

    // Bubbles rising from the chimney.
    for (int i = 0; i < 10; ++i) {
        const float u = std::fmod(time * 0.25f + i * 0.1f, 1.0f);

        m_canvas.shape(
            m_canvas.lib().sphere,
            {
                2.6f + 0.22f * std::sin(time + i),
                12.55f + 6.0f * u,
                0.8f
            },
            glm::vec3(0.2f + 0.3f * u),
            amusement::glass({0.8f, 0.95f, 1.0f}, 0.35f)
        );
    }
}

void PineappleHouse::drawSolid(const Shader& shader) const {
    shader.set("houseCenter", m_origin);
    m_lights.upload(shader, m_origin);
    m_renderer.drawSolid(shader, m_canvas);
}

void PineappleHouse::drawTransparent(const Shader& shader, glm::vec3 eye) const {
    m_renderer.drawTransparent(shader, m_canvas, eye);
}

void PineappleHouse::drawMirror(const Shader& shader) const {
    const glm::vec4 center = m_canvas.place() * glm::vec4(house::kMirrorX, 1.6f, 4.2f, 1.0f);
    m_renderer.drawMirror(shader, glm::vec3(center));
}

void PineappleHouse::drawHint(const Shader& shader, float aspect) const {
    if (m_action != Action::None) {
        m_renderer.drawHint(shader, aspect, static_cast<int>(m_action) - 1);
    }
}

bool PineappleHouse::mirrorVisible(glm::vec3 eye) const {
    const glm::vec3 p = glm::vec3(glm::inverse(m_canvas.place()) * glm::vec4(eye, 1.0f));
    return p.x < house::kMirrorX - 0.05f && p.y < 6.0f && std::hypot(p.x, p.z) < kWallInner;
}

float PineappleHouse::mirrorPlaneX() const {   // now a Z position in the world
    return m_origin.z - house::kMirrorX;
}
