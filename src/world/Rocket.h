#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include "core/Camera.h"   // Box
#include "core/Mesh.h"
#include "core/Shader.h"
#include "core/Terrain.h"   // SURFACE

// Launch pad with a rocket. Red button -> 3s countdown -> lift off on a sine wave path.
class Rocket {
public:
    explicit Rocket(glm::vec3 place) : base(place), button(place + glm::vec3(0, 0, -11.0f)) {}

    // called when the player presses F
    void press(glm::vec3 player) {
        if (canLaunch(player)) timer = 0.0f;
    }

    // close to the button and not launched yet
    bool canLaunch(glm::vec3 player) const {
        bool close = glm::distance(glm::vec2(player.x, player.z), glm::vec2(button.x, button.z)) < 5.0f;
        return close && timer < 0.0f;
    }

    void update(float dt) {
        if (timer >= 0.0f) timer += dt;   // -1 = waiting for the button
    }

    bool gone() const { return flightTime() > 16.0f; }     // left the world, never comes back
    // seconds since the rocket hit the water surface, negative = not yet
    float splashTime() const {
        float hitAt = std::sqrt(std::max(SURFACE - base.y - 12.0f, 0.0f) / 3.0f);   // solve 3t² = height
        return flightTime() - hitAt;
    }

    float soundTime() const { return gone() ? -1.0f : timer; }
    bool firing() const { return timer >= 0.0f && !gone(); }

    // where the fire is (used as a light)
    glm::vec3 flamePosition() const { return path(flightTime()) + glm::vec3(0, 0.5f, 0); }

    // things that never move: pad, tower, button (tall, so you cannot fly through)
    std::vector<Box> solids() const {
        return {box(base, 8.0f, 1.2f), box(base + glm::vec3(-5.5f, 0, 0), 1.4f, 20.0f), box(button, 1.1f, 5.0f)};
    }

    // the rocket itself: solid only while it stands on the pad
    std::vector<Box> movers() const {
        if (flightTime() > 0.5f) return {};
        return {box(base, 2.8f, 23.0f)};
    }

    void draw(const Shader& shader, const Mesh& cube, const Mesh& cyl, const Mesh& ball, float time) const {
        shader.setInt("useTex", 0);
        Painter p{shader};
        drawPad(p, cube);
        drawTower(p, cube, ball, time);
        drawButton(p, cube, cyl, ball);
        if (!gone()) drawRocket(p, cube, cyl, ball, time);
        if (firing()) drawSmoke(p, ball, time);
        float s = splashTime();
        if (s > 0.0f && s < 5.0f) drawSplash(p, cube, ball, s);
    }

private:
    static constexpr float COUNTDOWN = 3.0f;
    glm::vec3 base, button;
    float timer = -1.0f;

    // a square collision box standing at a point
    static Box box(glm::vec3 at, float half, float height) {
        return {{-half, 0, -half}, {half, height, half}, glm::inverse(glm::translate(glm::mat4(1), at))};
    }

    float flightTime() const { return std::max(timer - COUNTDOWN, 0.0f); }

    // THE SINE WAVE: height grows with acceleration, x swings as sin(height)
    glm::vec3 path(float t) const {
        float h = 3.0f * t * t;
        float swing = 2.0f * std::min(h / 30.0f, 1.0f);   // starts straight, then waves
        return base + glm::vec3(swing * std::sin(h * 0.08f), 2.2f + h, 0.0f);
    }

    struct Painter {
        const Shader& shader;
        void operator()(const Mesh& mesh, const glm::mat4& m, glm::vec3 at, glm::vec3 size,
                        glm::vec3 color, bool glowing = false) const {
            shader.set("model", glm::scale(glm::translate(m, at), size));
            shader.set("color", color);
            shader.setInt("glow", glowing);
            mesh.draw();
            shader.setInt("glow", 0);
        }
    };

    void drawPad(const Painter& p, const Mesh& cube) const {
        glm::mat4 m = glm::translate(glm::mat4(1), base);
        p(cube, m, {0, 0.4f, 0}, {16, 0.8f, 16}, {0.45f, 0.46f, 0.48f});          // concrete
        p(cube, m, {0, 0.85f, 0}, {6, 0.1f, 6}, {0.06f, 0.06f, 0.07f});           // burnt flame pit
        for (int i = 0; i < 16; i++) {                                           // warning stripes
            float s = -7.5f + i;
            glm::vec3 c = i % 2 ? glm::vec3(0.95f, 0.75f, 0.05f) : glm::vec3(0.08f);
            for (float e : {-7.7f, 7.7f}) {
                p(cube, m, {s, 0.83f, e}, {1, 0.06f, 0.6f}, c);
                p(cube, m, {e, 0.83f, s}, {0.6f, 0.06f, 1}, c);
            }
        }
    }

    void drawTower(const Painter& p, const Mesh& cube, const Mesh& ball, float time) const {
        glm::mat4 m = glm::translate(glm::mat4(1), base + glm::vec3(-5.5f, 0.8f, 0));
        const glm::vec3 red(0.70f, 0.16f, 0.08f);
        for (float x : {-1.0f, 1.0f})
            for (float z : {-1.0f, 1.0f})
                p(cube, m, {x, 9, z}, {0.25f, 18, 0.25f}, red);                   // 4 legs
        for (float y = 1.5f; y <= 18.0f; y += 1.5f) {                            // floors + X braces
            for (float s : {-1.0f, 1.0f}) {
                p(cube, m, {0, y, s}, {2.2f, 0.15f, 0.15f}, red);
                p(cube, m, {s, y, 0}, {0.15f, 0.15f, 2.2f}, red);
                for (float tilt : {-0.64f, 0.64f}) {
                    glm::mat4 d = glm::rotate(glm::translate(m, {0, y - 0.75f, s}), tilt, {0, 0, 1});
                    p(cube, d, {0, 0, 0}, {2.5f, 0.08f, 0.08f}, red);
                }
            }
        }

        // arms hold the rocket, and swing away during the countdown
        float open = glm::clamp(timer / COUNTDOWN, 0.0f, 1.0f) * 1.6f;
        for (float y : {6.0f, 12.0f}) {
            glm::mat4 arm = glm::rotate(glm::translate(m, {1.0f, y, 0}), open, {0, 1, 0});
            p(cube, arm, {1.6f, 0, 0}, {3.2f, 0.35f, 0.5f}, {0.75f, 0.75f, 0.78f});
        }

        bool blink = std::fmod(time, 1.0f) < 0.5f;
        p(ball, m, {0, 18.5f, 0}, glm::vec3(0.7f), blink ? glm::vec3(1, 0.1f, 0.05f) : glm::vec3(0.3f, 0, 0), blink);
    }

    void drawButton(const Painter& p, const Mesh& cube, const Mesh& cyl, const Mesh& ball) const {
        glm::mat4 m = glm::translate(glm::mat4(1), button);
        p(cube, m, {0, 0.6f, 0}, {1.8f, 1.2f, 1.8f}, {0.20f, 0.22f, 0.25f});      // console
        p(cube, m, {0, 1.25f, 0}, {1.9f, 0.1f, 1.9f}, {0.95f, 0.75f, 0.05f});
        float y = timer >= 0.0f ? 1.35f : 1.5f;                                        // pushed in
        p(cyl, m, {0, y, 0}, {1.0f, 0.35f, 1.0f}, {0.95f, 0.04f, 0.04f}, true);   // RED BUTTON

        for (int i = 0; i < 3; i++) {   // countdown lamps: one per second
            bool on = timer > i;
            p(ball, m, {-0.5f + i * 0.5f, 1.45f, 0.75f}, glm::vec3(0.28f),
              on ? glm::vec3(0.1f, 1, 0.2f) : glm::vec3(0.1f, 0.2f, 0.1f), on);
        }
    }

    void drawRocket(const Painter& p, const Mesh& cube, const Mesh& cyl, const Mesh& ball, float time) const {
        float t = flightTime();
        glm::vec3 at = path(t);
        glm::vec3 dir = path(t + 0.02f) - at;                  // direction of flight
        float lean = t > 0.0f ? std::atan2(dir.x, dir.y) : 0.0f;
        if (timer >= 0.0f && t < 1.0f) at.x += 0.08f * std::sin(time * 60.0f);   // engine shake

        glm::mat4 m = glm::rotate(glm::translate(glm::mat4(1), at), -lean, {0, 0, 1});
        const glm::vec3 white(0.92f, 0.93f, 0.95f), black(0.07f), red(0.85f, 0.10f, 0.07f), steel(0.35f, 0.36f, 0.40f);

        p(cyl, m, {0, 5.0f, 0}, {3.0f, 10, 3.0f}, white);      // first stage
        p(cyl, m, {0, 10.4f, 0}, {3.05f, 0.8f, 3.05f}, black); // black ring
        p(cyl, m, {0, 13.0f, 0}, {2.6f, 4.4f, 2.6f}, white);   // second stage
        p(cyl, m, {0, 2.0f, 0}, {3.05f, 0.4f, 3.05f}, red);
        p(cyl, m, {0, 8.5f, 0}, {3.05f, 0.4f, 3.05f}, red);

        for (int i = 0; i < 20; i++) {                         // smooth nose cone
            float k = i / 20.0f, w = 2.6f * std::sqrt(1.0f - k * k);
            p(cyl, m, {0, 15.35f + i * 0.2f, 0}, {w, 0.22f, w}, red);
        }
        p(ball, m, {0, 19.4f, 0}, glm::vec3(0.35f), steel);

        for (float y : {12.2f, 13.8f}) {                       // round windows
            p(ball, m, {0, y, -1.25f}, {0.9f, 0.9f, 0.3f}, steel);
            p(ball, m, {0, y, -1.38f}, {0.65f, 0.65f, 0.2f}, {0.35f, 0.75f, 1.0f}, true);
        }

        for (int side = 0; side < 4; side++) {
            glm::mat4 r = glm::rotate(m, side * 1.5708f, {0, 1, 0});
            glm::mat4 fin = glm::rotate(glm::translate(r, {2.0f, 1.2f, 0}), 0.5f, {0, 0, 1});
            p(cube, fin, {0, 0, 0}, {0.9f, 2.8f, 0.18f}, red);
        }
        for (float x : {-2.1f, 2.1f}) {                        // two boosters
            p(cyl, m, {x, 4.0f, 0}, {1.1f, 7.5f, 1.1f}, white);
            p(ball, m, {x, 7.75f, 0}, {1.1f, 1.8f, 1.1f}, red);
            p(cyl, m, {x, 0.0f, 0}, {0.8f, 0.6f, 0.8f}, steel);
            if (firing()) drawFlame(p, ball, m, {x, -0.3f, 0}, 0.7f, time);
        }
        p(cyl, m, {0, -0.3f, 0}, {1.9f, 0.7f, 1.9f}, steel);   // main engine
        if (firing()) drawFlame(p, ball, m, {0, -0.6f, 0}, 1.4f, time);
    }

    // glowing blobs: white-yellow near the engine, then orange and red
    void drawFlame(const Painter& p, const Mesh& ball, const glm::mat4& m, glm::vec3 from,
                   float width, float time) const {
        float power = flightTime() > 0.0f ? 1.0f : timer / COUNTDOWN * 0.4f;
        for (int i = 0; i < 12; i++) {
            float k = i / 12.0f;
            float flicker = 1.0f + 0.25f * std::sin(time * 40.0f + i * 2.3f);
            float w = width * (1.0f - k * 0.8f) * flicker;
            glm::vec3 color = glm::mix(glm::vec3(1.0f, 0.95f, 0.6f), glm::vec3(1.0f, 0.2f, 0.0f), k);
            p(ball, m, from + glm::vec3(0, -k * 8.0f * power, 0), {w, w * 2.0f, w}, color, true);
        }
    }

    // waves, a water column and flying drops where the rocket broke the surface
    void drawSplash(const Painter& p, const Mesh& cube, const Mesh& ball, float s) const {
        glm::vec3 hit = path(flightTime() - s);
        glm::mat4 m = glm::translate(glm::mat4(1), {hit.x, SURFACE, hit.z});
        float fade = 1.0f - s / 5.0f;
        const glm::vec3 foam(0.88f, 0.97f, 1.0f);

        for (int ring = 0; ring < 3; ring++) {   // circles growing on the surface
            float r = (s - ring * 0.5f) * 10.0f;
            if (r <= 0.0f) continue;
            for (int i = 0; i < 48; i++) {
                float a = i * 6.28318f / 48;
                glm::mat4 piece = glm::rotate(glm::translate(m, {r * std::cos(a), 0, r * std::sin(a)}), -a, {0, 1, 0});
                p(cube, piece, {0, 0, 0}, {1.2f * fade, 0.5f * fade, r * 0.14f}, foam, true);
            }
        }

        for (int i = 0; i < 120; i++) {          // drops: thrown up, then gravity pulls them down
            float a = i * 2.4f, side = 2.0f + (i % 7), up = 10.0f + (i % 11) * 1.4f;
            float y = up * s - 6.0f * s * s;
            if (y < 0.0f) continue;
            p(ball, m, {std::cos(a) * side * s, y, std::sin(a) * side * s}, glm::vec3(0.8f * fade), foam, true);
        }

        float column = 14.0f * std::max(0.0f, std::sin(s * 2.0f)) * (s < 1.57f);   // water jumps up
        p(ball, m, {0, column * 0.5f, 0}, {4.0f * fade, column, 4.0f * fade}, foam, true);
    }

    // puffs that roll out from the pad and grow
    void drawSmoke(const Painter& p, const Mesh& ball, float time) const {
        float fade = glm::clamp(1.0f - (flightTime() - 3.0f) / 5.0f, 0.0f, 1.0f);
        glm::mat4 m = glm::translate(glm::mat4(1), base);
        for (int i = 0; i < 60; i++) {
            float age = std::fmod(time * 0.6f + i * 0.137f, 1.0f);
            float a = i * 2.4f, far = 1.0f + age * 10.0f;
            float size = (0.8f + age * 2.8f) * fade * std::min(timer, 1.0f);
            p(ball, m, {std::cos(a) * far, 1.0f + age * 2.5f, std::sin(a) * far}, glm::vec3(size),
              glm::vec3(0.85f - 0.25f * age));
        }
    }
};