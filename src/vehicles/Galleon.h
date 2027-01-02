#pragma once
#include <cmath>
#include "vehicles/ShipPainter.h"
#include "vehicles/ShipShapes.h"

// old pirate galleon: wooden hull, 3 masts, sails full of wind
class Galleon {
public:
    void draw(const ShipPainter& p, float time, float night) const {
        glm::vec3 wood(0.33f, 0.18f, 0.09f), darkWood(0.2f, 0.11f, 0.06f), plank(0.55f, 0.37f, 0.2f);
        glm::vec3 gold(0.85f, 0.63f, 0.18f), cloth(0.9f, 0.84f, 0.68f), rope(0.14f, 0.1f, 0.07f), black(0.05f);
        glm::vec3 warm = glm::mix(glm::vec3(0.55f, 0.4f, 0.2f), glm::vec3(1.0f, 0.75f, 0.3f), night);
        float flicker = 0.9f + 0.1f * std::sin(time * 13) * std::sin(time * 7);    // candle flame

        // ----- hull and deck made of planks -----
        p.shader.setInt("detail", 1);
        p.part(bottom,  {1.75f, 0, 0}, {29.5f, 4, 7},        darkWood);
        p.part(top,     {1.75f, 0, 0}, {29.5f, 4, 7},        wood);
        p.part(stripe,  {1.75f, 0, 0}, {29.6f, 4, 7.05f},    gold);
        p.part(deckTop, {1.75f, 0, 0}, {29.4f, 4, 6.95f},    plank);

        // ----- stern castle -----
        p.part(p.cube, {-9.5f, 3.6f, 0}, {6, 3, 5.8f},       wood);
        p.part(p.cube, {-9.5f, 5.2f, 0}, {6.6f, 0.25f, 6.4f}, plank);
        p.shader.setInt("detail", 0);
        for (float y : {2.3f, 4.9f}) p.part(p.cube, {-9.5f, y, 0}, {6.2f, 0.18f, 6.0f}, gold);
        for (int i = -2; i <= 2; i++) {                      // captain's windows
            p.shine(p.cube, {-12.52f, 3.6f, i * 1.0f}, {0.1f, 1.1f, 0.7f}, warm * flicker);
            p.line({-12.6f, 3.05f, i * 1.0f}, {-12.6f, 4.15f, i * 1.0f}, 0.07f, black);
        }
        p.rail({-12.6f, 5.3f, -3.1f}, {-12.6f, 5.3f, 3.1f}, gold);
        for (float z : {-3.1f, 3.1f}) p.rail({-12.6f, 5.3f, z}, {-6.4f, 5.3f, z}, gold);
        p.part(p.cyl, {-7.5f, 6.0f, 0}, {0.25f, 1.4f, 0.25f}, darkWood);          // steering wheel stand
        for (int i = 0; i < 4; i++)
            p.part(p.cube, {-7.3f, 6.7f, 0}, {0.1f, 0.1f, 1.4f}, darkWood, 90, i * 45.0f);

        // ----- railings, cannons, barrels -----
        for (float z : {-3.3f, 3.3f}) {
            p.rail({-6, 2.1f, z}, {9, 2.1f, z}, darkWood);
            p.rail({9, 2.1f, z}, {16, 2.1f, 0}, darkWood);
            for (int i = 0; i < 6; i++) {
                float x = -5 + 2.6f * i;
                p.part(p.cube, {x, 0.6f, z * 1.05f}, {0.9f, 0.8f, 0.15f}, black);
                p.line({x, 0.6f, z * 0.9f}, {x, 0.6f, z * 1.3f}, 0.35f, {0.12f, 0.12f, 0.13f});
            }
        }
        for (float x : {0.0f, 1.0f, 6.5f}) p.part(p.cyl, {x, 2.6f, 2.0f}, {0.85f, 1.1f, 0.85f}, plank);

        // ----- bowsprit and golden figurehead -----
        p.line({14, 2.5f, 0}, {20, 4.3f, 0}, 0.35f, wood);
        p.part(p.ball, {16.6f, 1.6f, 0}, {1.1f, 0.6f, 0.5f}, gold, 0, 30);

        // ----- 3 masts with 2 sails each, ropes, flag -----
        const float mx[3] = {-5, 3, 10}, mh[3] = {17, 21, 14};
        for (int i = 0; i < 3; i++) {
            float x = mx[i], h = mh[i], peak = 2 + h;
            float wind = 1.3f + 0.35f * std::sin(time * 1.1f + i * 1.7f);
            p.line({x, 2, 0}, {x, peak, 0}, 0.45f, wood);
            for (float at : {0.55f, 0.9f}) p.line({x, 2 + h * at, -4.3f}, {x, 2 + h * at, 4.3f}, 0.22f, wood);

            p.shader.setInt("detail", 4);                    // cloth seams
            p.part(sail, {x + 0.2f, 2 + h * 0.37f, 0}, {wind, h * 0.34f, 8.2f},        cloth);
            p.part(sail, {x + 0.2f, 2 + h * 0.73f, 0}, {wind * 0.8f, h * 0.32f, 7.6f}, cloth);
            p.shader.setInt("detail", 0);

            p.part(p.cyl, {x, 2 + h * 0.92f, 0}, {1.5f, 0.5f, 1.5f}, darkWood);     // crow's nest
            for (float z : {-3.3f, 3.3f})                                            // side ropes
                for (float back : {-1.6f, -0.6f})
                    p.line({x + back, 2.2f, z}, {x, 2 + h * 0.9f, 0}, 0.05f, rope);

            float nextX = i < 2 ? mx[i + 1] : 20, nextY = i < 2 ? 2 + mh[i + 1] * 0.9f : 4.3f;
            p.line({x, peak, 0}, {nextX, nextY, 0}, 0.05f, rope);                    // front rope

            float backX = x;                                 // waving flag, piece by piece
            for (int k = 0; k < 6; k++) {
                float wave = 0.25f * std::sin(time * 5 - k * 0.9f) * k / 5.0f;
                p.part(p.cube, {backX + 0.2f + 0.4f * k, peak + 0.6f, wave}, {0.42f, 1.1f, 0.06f}, black);
            }
            p.part(p.ball, {x + 1.0f, peak + 0.7f, 0}, {0.45f, 0.45f, 0.3f}, glm::vec3(0.92f));   // skull
        }

        // ----- hanging lanterns -----
        for (glm::vec3 at : lanterns) {
            p.line(at + glm::vec3(0, 0.8f, 0), at, 0.05f, black);
            p.part(p.cube, at + glm::vec3(0, 0.3f, 0), {0.55f, 0.12f, 0.55f}, black);
            p.part(p.cube, at - glm::vec3(0, 0.3f, 0), {0.45f, 0.1f, 0.45f}, black);
            p.shine(p.ball, at, glm::vec3(0.45f), glm::vec3(1.0f, 0.7f, 0.25f) * flicker);
        }
    }

    void addLamps(const ShipPainter& p, ShipLamp* out, float time) const {
        float flicker = 0.9f + 0.1f * std::sin(time * 13) * std::sin(time * 7);
        for (int i = 0; i < 4; i++) out[i] = {p.world(lanterns[i]), glm::vec3(1.0f, 0.55f, 0.2f) * flicker};
    }

    // see-through things: soft glow around the lanterns, foam
    void drawEffects(const ShipPainter& p, float time, float night) const {
        p.shader.setInt("glow", 1);
        p.shader.set("alpha", 0.08f + 0.14f * night);
        for (glm::vec3 at : lanterns) p.part(p.ball, at, glm::vec3(1.8f), {1.0f, 0.6f, 0.2f});
        p.shader.setInt("glow", 0);
        for (int i = 0; i < 10; i++) {
            float t = std::fmod(time * 0.35f + i / 10.0f, 1.0f);
            p.shader.set("alpha", 0.5f * (1 - t));
            for (float side : {-1.0f, 1.0f})
                p.part(p.ball, {-13 - 10 * t, -0.95f, side * (1.5f + 4 * t)}, {1.5f + t, 0.1f, 0.9f}, glm::vec3(0.9f));
        }
        p.shader.set("alpha", 1.0f);
    }

private:
    const glm::vec3 lanterns[4] = {{-13.1f, 4.9f, -2.6f}, {-13.1f, 4.9f, 2.6f}, {3.6f, 6.0f, 2.2f}, {15.5f, 3.3f, 0}};
    Mesh bottom = makeHullSlice(-0.5f, -0.2f), top = makeHullSlice(-0.2f, 0.5f);
    Mesh stripe = makeHullSlice(0.2f, 0.27f), deckTop = makeHullSlice(0.49f, 0.52f);
    Mesh sail = makeSail();
};
