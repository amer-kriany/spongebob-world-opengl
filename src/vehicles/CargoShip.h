#pragma once
#include <cmath>
#include "vehicles/ShipPainter.h"
#include "vehicles/ShipShapes.h"

// big cargo ship: bridge at the back, containers in front
class CargoShip {
public:
    void draw(const ShipPainter& p, float time, float night) const {
        glm::vec3 blue(0.08f, 0.16f, 0.33f), red(0.55f, 0.1f, 0.08f), white(0.9f), dark(0.08f, 0.09f, 0.11f);
        glm::vec3 deck(0.36f, 0.22f, 0.17f), metal(0.55f, 0.57f, 0.6f), orange(0.95f, 0.4f, 0.05f);
        glm::vec3 warm = glm::mix(glm::vec3(0.15f, 0.22f, 0.3f), glm::vec3(1.0f, 0.85f, 0.45f), night);

        // ----- hull: steel plates and rust -----
        p.shader.setInt("detail", 2);
        p.part(bottom, {2.5f, 0, 0}, {45, 5, 10},          red);
        p.part(top,    {2.5f, 0, 0}, {45, 5, 10},          blue);
        p.part(stripe, {2.5f, 0, 0}, {45.1f, 5, 10.05f},   white);       // waterline stripe
        p.part(deckTop, {2.5f, 0, 0}, {44.8f, 5, 9.9f},    deck);
        p.shader.setInt("detail", 0);

        // ----- railings, anchors, portholes -----
        for (float z : {-4.7f, 4.7f}) {
            p.rail({-18, 2.6f, z}, {17, 2.6f, z}, white);
            p.rail({17, 2.6f, z}, {24.8f, 2.6f, 0}, white);
            float out = z * 0.77f;                                       // hull is narrower here
            p.line({20, 2.2f, z * 0.8f}, {20, 0.3f, out + z * 0.05f}, 0.12f, dark);   // chain
            p.line({19.3f, 0.3f, out}, {20.7f, 0.3f, out}, 0.3f, dark);               // anchor
            p.line({20, 1.0f, out}, {20, -0.3f, out}, 0.3f, dark);
            for (int i = 0; i < 9; i++)
                p.shine(p.ball, {-17 + 2.6f * i, 0.9f, z * 1.06f}, {0.45f, 0.45f, 0.15f}, warm);
        }

        // ----- bridge: two floors, lit windows, balcony -----
        p.part(p.cube, {-14, 5.5f, 0}, {8, 6, 8},       white);
        p.part(p.cube, {-14, 8.6f, 0}, {8.6f, 0.2f, 9}, metal);
        p.part(p.cube, {-14, 9.4f, 0}, {7, 1.6f, 7},    white);
        p.part(p.cube, {-14, 10.3f, 0}, {7.4f, 0.2f, 7.4f}, dark);
        for (int i = 0; i < 7; i++) {
            float z = -3 + 1.0f * i;
            p.shine(p.cube, {-9.95f, 5.0f, z}, {0.1f, 0.7f, 0.6f}, warm);
            p.shine(p.cube, {-9.95f, 7.0f, z}, {0.1f, 0.7f, 0.6f}, warm);
            p.shine(p.cube, {-10.45f, 9.5f, z}, {0.1f, 0.9f, 0.85f}, warm);
        }
        p.rail({-9.8f, 8.7f, -4.4f}, {-9.8f, 8.7f, 4.4f}, white);

        // ----- orange lifeboats on their arms -----
        for (float z : {-4.6f, 4.6f}) {
            p.part(p.ball, {-14, 4.3f, z}, {4.2f, 1.3f, 1.4f}, orange);
            for (float x : {-15.5f, -12.5f}) p.line({x, 2.6f, z * 0.9f}, {x, 5.3f, z}, 0.2f, metal);
        }

        // ----- funnel, mast, cables, spinning radar -----
        p.part(p.cyl, {-16.5f, 12.4f, 0}, {2.6f, 4, 2.6f},    red);
        p.part(p.cyl, {-16.5f, 13.4f, 0}, {2.65f, 0.7f, 2.65f}, white);
        p.part(p.cyl, {-16.5f, 14.6f, 0}, {2.7f, 0.5f, 2.7f}, dark);
        p.line({-12, 10.4f, 0}, {-12, 15, 0}, 0.25f, white);
        for (float z : {-3.5f, 3.5f}) p.line({-12, 15, 0}, {-13, 10.4f, z}, 0.04f, dark);
        p.line({-12, 15, 0}, {24, 3.6f, 0}, 0.04f, dark);
        p.part(p.cube, {-12, 14.1f, 0}, {0.3f, 0.2f, 3.0f}, dark, time * 90);

        // ----- searchlight -----
        p.part(p.cyl, {-11, 10.8f, 2.5f}, {0.9f, 0.8f, 0.9f}, dark);
        p.shine(p.ball, {-10.6f, 11.1f, 2.5f}, {0.7f, 0.7f, 0.7f}, {1.0f, 1.0f, 0.9f});

        // ----- ribbed containers -----
        p.shader.setInt("detail", 3);
        glm::vec3 colors[] = {{0.65f, 0.18f, 0.12f}, {0.12f, 0.32f, 0.55f}, {0.8f, 0.55f, 0.1f}, {0.18f, 0.45f, 0.26f}};
        for (int row = 0; row < 5; row++)
            for (int col = -1; col <= 1; col++)
                for (int layer = 0; layer < 2; layer++) {
                    if (layer == 1 && (row + col + 4) % 2 == 0) continue;
                    p.part(p.cube, {-5 + 4.7f * row, 3.75f + 2.25f * layer, 3.0f * col}, {4.5f, 2.2f, 2.8f},
                           colors[(row + col * 2 + layer + 8) % 4]);
                }
        p.shader.setInt("detail", 0);

        // ----- navigation lights: red = left, green = right (like real ships) -----
        p.shine(p.ball, {-10, 9.0f, -4.5f}, glm::vec3(0.45f), {1.0f, 0.05f, 0.05f});
        p.shine(p.ball, {-10, 9.0f,  4.5f}, glm::vec3(0.45f), {0.05f, 1.0f, 0.2f});
        if (std::fmod(time, 1.5f) < 0.2f)                               // blinking mast light
            p.shine(p.ball, {-12, 15.2f, 0}, glm::vec3(0.5f), {1.0f, 0.2f, 0.1f});
    }

    // lights that really brighten things around them
    void addLamps(const ShipPainter& p, ShipLamp* out) const {
        out[0] = {p.world({-10, 9, -5}),  {1.0f, 0.1f, 0.1f}};
        out[1] = {p.world({-10, 9,  5}),  {0.1f, 1.0f, 0.3f}};
        out[2] = {p.world({-8, 7, 0}),    {1.0f, 0.8f, 0.5f}};
        out[3] = {p.world({18, 6, 0}),    {0.8f, 0.85f, 1.0f}};
    }

    // the searchlight sweeps left and right
    glm::vec3 spotPos(const ShipPainter& p) const { return p.world({-10.3f, 11.1f, 2.5f}); }
    glm::vec3 spotDir(const ShipPainter& p, float time) const {
        float a = 0.9f * std::sin(time * 0.4f);
        glm::vec3 local(std::cos(a), -0.3f, std::sin(a));
        return glm::normalize(glm::vec3(p.place * glm::vec4(local, 0.0f)));
    }

    // see-through things: smoke, foam, light beam
    void drawEffects(const ShipPainter& p, float time, float night) const {
        for (int i = 0; i < 12; i++) {                                  // smoke
            float t = std::fmod(time * 0.15f + i / 12.0f, 1.0f);
            p.shader.set("alpha", 0.45f * (1 - t));
            p.part(p.ball, {-16.5f - 11 * t, 15 + 6 * t, std::sin(i * 2.0f) * t}, glm::vec3(1.2f + 3 * t), glm::vec3(0.45f));
        }
        for (int i = 0; i < 14; i++) {                                  // foam behind the ship
            float t = std::fmod(time * 0.3f + i / 14.0f, 1.0f);
            p.shader.set("alpha", 0.55f * (1 - t));
            for (float side : {-1.0f, 1.0f})
                p.part(p.ball, {-20 - 14 * t, -1.15f, side * (2 + 6 * t)}, {2 + 2 * t, 0.12f, 1.2f}, glm::vec3(0.9f));
        }
        if (night > 0.5f) {                                             // visible searchlight beam
            float a = glm::degrees(0.9f * std::sin(time * 0.4f));
            p.shader.set("alpha", 0.12f);
            p.shader.setInt("glow", 1);
            p.part(beam, {-10.3f, 11.1f, 2.5f}, {32, 7, 7}, {1.0f, 1.0f, 0.8f}, -a, -16.7f);
            p.shader.setInt("glow", 0);
        }
        p.shader.set("alpha", 1.0f);
    }

private:
    Mesh bottom = makeHullSlice(-0.5f, -0.2f), top = makeHullSlice(-0.2f, 0.5f);
    Mesh stripe = makeHullSlice(-0.22f, -0.17f), deckTop = makeHullSlice(0.49f, 0.52f);
    Mesh beam = makeCone();
};
