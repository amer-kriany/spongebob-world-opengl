#pragma once
#include <cmath>
#include "core/Mesh.h"
#include "core/ObjLoader.h"
#include "core/Shader.h"

// a glowing manta ray: swims in a circle and flaps its wings
class Manta {
public:
    Manta() : wing(loadObj(ROOT "assets/manta_wing.obj")) {}

    void draw(const Shader& shader, const Mesh& cube, const Mesh& ball, float time) const {
        shader.setInt("useTex", 0);

        // 1. where is it? a circle, going a bit up and down
        float a = time * 0.35f;
        glm::vec3 pos(12.0f * std::cos(a), 8.0f + std::sin(time), -12.0f + 12.0f * std::sin(a));

        // 2. turn the nose (+X) forward, and lean into the turn
        glm::mat4 body = glm::translate(glm::mat4(1.0f), pos);
        body = glm::rotate(body, -a - 1.5708f, glm::vec3(0, 1, 0));
        body = glm::rotate(body, 0.25f, glm::vec3(1, 0, 0));

        const glm::vec3 blue(0.10f, 0.16f, 0.35f), cyan(0.2f, 1.0f, 0.9f), white(1.0f);

        part(shader, ball, body, {0, 0, 0}, {2.4f, 0.65f, 1.2f}, blue);          // body
        part(shader, cube, body, {-2.4f, 0, 0}, {2.8f, 0.08f, 0.08f}, blue);     // tail

        for (float side : {-1.0f, 1.0f}) {
            part(shader, ball, body, {1.0f, 0.15f, side * 0.4f}, glm::vec3(0.2f), white, true);   // eye

            // 3. wing: rotate around the body to flap (side = left or right)
            float flap = 0.45f * std::sin(time * 2.5f);
            glm::mat4 w = glm::rotate(body, -side * flap, glm::vec3(1, 0, 0));
            w = glm::scale(w, glm::vec3(1, 1, side));
            part(shader, wing, w, {0, 0, 0}, glm::vec3(1), blue);

            for (int i = 1; i <= 5; i++)                                          // glowing dots
                part(shader, ball, w, {-0.25f - i * 0.04f, 0.2f, i * 0.48f}, glm::vec3(0.18f), cyan, true);
        }
    }

private:
    Mesh wing;

    static void part(const Shader& shader, const Mesh& mesh, const glm::mat4& base,
                     glm::vec3 at, glm::vec3 size, glm::vec3 color, bool glowing = false) {
        shader.set("model", glm::scale(glm::translate(base, at), size));
        shader.set("color", color);
        shader.setInt("glow", glowing);
        mesh.draw();
        shader.setInt("glow", 0);
    }
};