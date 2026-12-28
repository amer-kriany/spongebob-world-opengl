#pragma once
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include "core/Mesh.h"
#include "core/Shader.h"
#include "world/Particles.h"   // for speck(): a repeatable "random" number from 0 to 1
#include "core/Terrain.h"

// friendly jellyfish with faces, drifting around the whole outer ocean
class Jellyfish {
public:
    void draw(const Shader& shader, const Mesh& ball, float time) const {
        shader.setInt("useTex", 0);
        shader.set("waves", 0.0f);
        for (int i = 0; i < COUNT; i++) drawOne(shader, ball, i, time);
        shader.set("alpha", 1.0f);
        glDepthMask(GL_TRUE);
    }

private:
    static constexpr int COUNT = 8;

    void drawOne(const Shader& shader, const Mesh& ball, int i, float time) const {
        // 1. each jellyfish gets its own size, speed, color and route
        float phase = speck(i, 1) * 6.28f;
        float speed = 0.05f + 0.04f * speck(i, 2);
        float cx = (speck(i, 3) - 0.5f) * 2 * (WORLD - 40.0f);
        float cz = (speck(i, 4) - 0.5f) * 2 * (WORLD - 40.0f);
        float cy = 14.0f + 18.0f * speck(i, 5);
        float size = 0.45f + 0.3f * speck(i, 6);

        glm::vec3 pastel[] = {{1.0f, 0.65f, 0.85f}, {0.75f, 0.65f, 1.0f}, {0.55f, 0.9f, 1.0f}, {1.0f, 0.9f, 0.6f}};
        glm::vec3 color = pastel[i % 4];

        // 2. position on a slow wandering loop, and the direction it is swimming
        float a1 = time * speed + phase, a2 = time * speed * 0.8f + phase * 2;
        glm::vec3 pos(cx + 35.0f * std::sin(a1), cy + 3.0f * std::sin(time * 0.3f + phase), cz + 35.0f * std::cos(a2));
        float dx = 35.0f * speed * std::cos(a1), dz = -35.0f * speed * 0.8f * std::sin(a2);

        float pulse = std::sin(time * 2.2f + phase);
        glm::mat4 m = glm::translate(glm::mat4(1.0f), pos);
        m = glm::rotate(m, (float)std::atan2(-dz, dx), glm::vec3(0, 1, 0));             // face the way it swims
        m = glm::rotate(m, 0.1f * std::sin(time * 0.5f + phase), glm::vec3(0, 0, 1));   // gentle lean
        m = glm::scale(m, size * glm::vec3(1 - 0.05f * pulse, 1 + 0.1f * pulse, 1 - 0.05f * pulse)); // squeeze

        auto part = [&](glm::vec3 at, glm::vec3 scale, glm::vec3 c, float alpha) {
            shader.set("model", glm::scale(glm::translate(m, at), scale));
            shader.set("color", c);
            shader.set("alpha", alpha);
            ball.draw();
        };
        // front of the bell at height y, sideways z (the bell is a 3 x 2.2 x 3 ball)
        auto frontX = [](float y, float z) {
            float v = 1 - (y / 1.1f) * (y / 1.1f) - (z / 1.5f) * (z / 1.5f);
            return 1.5f * std::sqrt(std::max(0.0f, v));
        };

        // ---------- FACE (solid, drawn first) ----------
        glDepthMask(GL_TRUE);
        for (float side : {-1.0f, 1.0f}) {
            float z = 0.55f * side, y = 0.12f, x = frontX(y, z);
            part({x - 0.02f, y, z},         {0.5f, 0.55f, 0.5f},   glm::vec3(1.0f), 1.0f);             // eye white
            part({x + 0.10f, y - 0.02f, z}, glm::vec3(0.3f),       glm::vec3(0.05f, 0.05f, 0.1f), 1.0f); // pupil
            part({x + 0.17f, y + 0.07f, z - 0.04f * side}, glm::vec3(0.1f), glm::vec3(1.0f), 1.0f);    // shine

            float cz = 1.0f * side, cyy = -0.2f;
            part({frontX(cyy, cz) - 0.03f, cyy, cz}, {0.14f, 0.2f, 0.3f}, {1.0f, 0.5f, 0.6f}, 1.0f);   // blush cheek
        }
        for (int s = -2; s <= 2; s++) {                                                                  // smile
            float z = 0.14f * s, y = -0.36f + 0.03f * s * s;
            part({frontX(y, z), y, z}, glm::vec3(0.09f), {0.35f, 0.1f, 0.15f}, 1.0f);
        }

        // ---------- BODY (see-through, drawn after) ----------
        glDepthMask(GL_FALSE);
        part({0, 0, 0},     {3.0f, 2.2f, 3.0f}, color, 0.6f);                 // bell
        part({0, 0.05f, 0}, {1.9f, 1.3f, 1.9f}, color * 1.25f, 0.5f);         // glowing middle

        for (int k = 0; k < 10; k++) {                                        // frilly skirt
            float ang = k * 0.628f;
            part({1.2f * std::cos(ang), -0.65f, 1.2f * std::sin(ang)}, glm::vec3(0.32f), color * 1.2f, 0.8f);
        }

        for (int k = 0; k < 4; k++) {                                         // 4 long wavy tentacles
            float ang = k * 1.571f + 0.4f;
            for (int s = 0; s < 8; s++) {
                float sway = 0.12f * s * std::sin(time * 2.2f + k * 1.7f + s * 0.7f + phase);
                float sway2 = 0.12f * s * std::cos(time * 1.8f + k + s * 0.6f + phase);
                part({0.7f * std::cos(ang) + sway, -0.8f - 0.42f * s, 0.7f * std::sin(ang) + sway2},
                     glm::vec3(0.22f - 0.018f * s), color * 1.1f, 0.75f);
            }
        }
        for (int k = 0; k < 3; k++) {                                         // 3 short ruffled arms
            float ang = k * 2.09f + phase;
            for (int s = 0; s < 4; s++) {
                float sway = 0.1f * s * std::sin(time * 2.6f + k * 2 + s);
                part({0.25f * std::cos(ang) + sway, -0.7f - 0.33f * s, 0.25f * std::sin(ang) + sway},
                     glm::vec3(0.3f - 0.03f * s), {1.0f, 0.9f, 0.95f}, 0.6f);
            }
        }
        glDepthMask(GL_TRUE);
    }
};
