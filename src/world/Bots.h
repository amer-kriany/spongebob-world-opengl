#pragma once
#include <cmath>
#include <vector>
#include "core/Camera.h"   // Box
#include "core/Mesh.h"
#include "core/Shader.h"

// Fish people: walking, at the restaurant, in the park, on the dock. They fear the rocket.
class Bots {
public:
    // scared = the rocket is launching
    void update(float time, float dt, glm::vec3 player, bool scared) {
        bots.clear();
        clock = time;
        fear = glm::clamp(fear + (scared ? dt : -dt) / 3.0f, 0.0f, 1.0f);   // 3 seconds to run away / come back
        if (fear == 0.0f) walked += dt * 2.0f;                              // 2 = walking speed

        for (int i = 0; i < 6; i++) {   // walkers on the sidewalk
            glm::vec2 at, dir;
            walk(walked + i * 38.0f, at, dir);
            add(at, GROUND_Y + 0.1f, dir, std::sin(time * 7.0f + i), true);
        }

        const glm::vec2 outside[] = {{15.0f, 73.0f}, {15.0f, 87.0f}, {19.0f, 84.0f}};   // restaurant plaza
        for (glm::vec2 at : outside) watch(at, GROUND_Y + 0.1f, player, {-1, 0}, true);

        const glm::vec2 inside[] = {{31.0f, 80.0f}, {33.0f, 78.0f}, {32.5f, 82.5f}};    // restaurant hall
        for (glm::vec2 at : inside) watch(at, GROUND_Y + 0.2f, player, {-1, 0}, false);

        const glm::vec2 dock[] = {{-4.5f, -6.5f}, {-4.5f, -3.5f}, {1.0f, -0.8f}};        // watching the sea
        for (glm::vec2 at : dock) add(at, 2.2f, {0, -1}, 0.0f, false);

        const glm::vec2 park[] = {{-66.0f, 72.0f}, {-66.0f, 92.0f}, {-86.0f, 72.0f}, {-86.0f, 92.0f}};
        for (int i = 0; i < 4; i++) {   // playing: run in circles and jump
            float a = time * 1.5f + i * 2.0f;
            glm::vec2 at = park[i] + 2.5f * glm::vec2(std::cos(a), std::sin(a));
            float jump = (1.0f - fear) * std::fabs(std::sin(time * 4.0f + i));
            add(at, GROUND_Y + 0.15f + jump, {-std::sin(a), std::cos(a)}, std::sin(time * 12.0f + i), true);
        }
    }

    std::vector<Box> solids() const {
        std::vector<Box> boxes;
        for (const Bot& b : bots)
            boxes.push_back({{-0.6f, 0.0f, -0.8f}, {0.6f, 5.0f, 0.8f}, glm::inverse(b.model)});
        return boxes;
    }

    void draw(const Shader& shader, const Mesh& cube, const Mesh& ball) const {
        shader.setInt("useTex", 0);
        const glm::vec3 skins[] = {{0.95f, 0.55f, 0.20f}, {0.35f, 0.75f, 0.45f}, {0.75f, 0.45f, 0.80f}};
        const glm::vec3 shirts[] = {{0.85f, 0.15f, 0.15f}, {0.15f, 0.35f, 0.75f}, {0.95f, 0.80f, 0.15f}};

        for (int i = 0; i < (int)bots.size(); i++) {
            const Bot& b = bots[i];
            glm::vec3 skin = skins[i % 3], shirt = shirts[(i + 1) % 3], dark(0.12f, 0.14f, 0.22f);

            for (float z : {-0.3f, 0.3f}) {                 // legs swing from the hip
                glm::mat4 leg = swing(b.model, {0, 1.1f, z}, b.step * (z > 0 ? 0.5f : -0.5f), {0, 0, 1});
                part(shader, cube, leg, {0, -0.55f, 0}, {0.3f, 1.1f, 0.3f}, dark);
            }
            part(shader, cube, b.model, {0, 1.75f, 0}, {0.7f, 1.3f, 1.0f}, shirt);
            part(shader, ball, b.model, {0, 3.0f, 0}, {1.2f, 1.4f, 1.1f}, skin);          // head
            part(shader, cube, b.model, {-0.1f, 3.8f, 0}, {0.6f, 0.4f, 0.12f}, skin);     // top fin
            part(shader, cube, b.model, {0.56f, 2.75f, 0}, {0.1f, 0.12f, 0.5f}, dark);    // mouth
            for (float z : {-0.27f, 0.27f}) {
                part(shader, ball, b.model, {0.5f, 3.2f, z}, {0.25f, 0.4f, 0.4f}, glm::vec3(1.0f));
                part(shader, ball, b.model, {0.65f, 3.2f, z}, {0.1f, 0.18f, 0.18f}, dark);
            }

            // left arm hangs, right arm goes up and waves when you are close
            glm::mat4 left = swing(b.model, {0, 2.3f, -0.65f}, -b.step * 0.5f, {0, 0, 1});
            part(shader, cube, left, {0, -0.5f, 0}, {0.22f, 1.0f, 0.22f}, skin);
            float angle = b.waving ? -2.5f + 0.4f * std::sin(clock * 9.0f) : 0.0f;
            glm::mat4 right = swing(b.model, {0, 2.3f, 0.65f}, angle, {1, 0, 0});
            if (!b.waving) right = swing(b.model, {0, 2.3f, 0.65f}, b.step * 0.5f, {0, 0, 1});
            part(shader, cube, right, {0, -0.5f, 0}, {0.22f, 1.0f, 0.22f}, skin);
        }
    }

private:
    struct Bot { glm::mat4 model; float step; bool waving; };
    std::vector<Bot> bots;
    float clock = 0.0f, fear = 0.0f, walked = 0.0f;

    // canRun: run away from the rocket. Others (indoors, dock) just duck where they are.
    void add(glm::vec2 at, float y, glm::vec2 dir, float step, bool canRun, bool waving = false) {
        if (canRun && fear > 0.0f) {
            glm::vec2 away = glm::normalize(at - glm::vec2(-20.0f, 58.0f));   // from the launch pad
            at += away * (25.0f * fear);
            bool running = fear < 1.0f;
            dir = running ? away : -away;                                     // hidden: peek back
            step = running ? std::sin(clock * 14.0f) : 0.0f;
        }
        float crouch = fear == 1.0f || (!canRun && fear > 0.0f) ? 0.6f : 1.0f;
        glm::mat4 m = glm::scale(place(at, y, dir), glm::vec3(0.55f, 0.55f * crouch, 0.55f));   // bot size
        bots.push_back({m, step, waving && fear == 0.0f});
    }

    // stand still, and wave at the player when close
    void watch(glm::vec2 at, float y, glm::vec3 player, glm::vec2 dir, bool wave) {
        glm::vec2 toPlayer(player.x - at.x, player.z - at.y);
        bool close = wave && glm::length(toPlayer) < 9.0f;
        add(at, y, close ? glm::normalize(toPlayer) : dir, 0.0f, wave, close);
    }

    // walk around the sidewalk inside the block
    static void walk(float d, glm::vec2& at, glm::vec2& dir) {
        const glm::vec2 p[] = {{-35.8f, 18.2f}, {-4.2f, 18.2f}, {-4.2f, 97.8f}, {-35.8f, 97.8f}};
        float total = 0.0f;
        for (int k = 0; k < 4; k++) total += glm::distance(p[k], p[(k + 1) % 4]);
        d = std::fmod(d, total);

        int k = 0;
        while (d > glm::distance(p[k], p[(k + 1) % 4])) {
            d -= glm::distance(p[k], p[(k + 1) % 4]);
            k = (k + 1) % 4;
        }
        dir = glm::normalize(p[(k + 1) % 4] - p[k]);
        at = p[k] + dir * d;
    }

    static glm::mat4 place(glm::vec2 at, float y, glm::vec2 dir) {
        glm::mat4 m = glm::translate(glm::mat4(1), glm::vec3(at.x, y, at.y));
        return glm::rotate(m, std::atan2(-dir.y, dir.x), glm::vec3(0, 1, 0));   // front = +X
    }

    // rotate around a joint (hip or shoulder)
    static glm::mat4 swing(const glm::mat4& body, glm::vec3 joint, float angle, glm::vec3 axis) {
        return glm::rotate(glm::translate(body, joint), angle, axis);
    }

    static void part(const Shader& shader, const Mesh& mesh, const glm::mat4& base,
                     glm::vec3 at, glm::vec3 size, glm::vec3 color) {
        shader.set("model", glm::scale(glm::translate(base, at), size));
        shader.set("color", color);
        mesh.draw();
    }
};