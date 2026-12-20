#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include "core/Mesh.h"
#include "core/Shader.h"

// yellow submarine: solid hull, hatch on top, furnished inside
class Submarine {
public:
    void draw(const Shader& shader, const Mesh& cube, const Mesh& ball, const Mesh& cyl,
              const glm::mat4& place, float time, float hatch) const {
        auto part = [&](const Mesh& mesh, glm::mat4 m, glm::vec3 pos, glm::vec3 size, glm::vec3 color) {
            shader.set("model", glm::scale(glm::translate(m, pos), size));
            shader.set("color", color);
            mesh.draw();
        };
        glm::vec3 yellow(1.0f, 0.8f, 0.1f), orange(0.9f, 0.5f, 0.1f), glass(0.5f, 0.85f, 1.0f);
        glm::vec3 grey(0.35f, 0.37f, 0.4f), red(0.7f, 0.1f, 0.1f), green(0.2f, 0.9f, 0.3f);

        // ---------- OUTSIDE ----------
        part(hull, place, {0, 0, 0}, {5, 2.4f, 2.4f}, yellow);               // solid hull with a hole on top

        part(cube, place, { 1.0f, 1.45f, 0},    {0.1f, 0.8f, 1.1f}, yellow); // 4 walls around the hole
        part(cube, place, {-1.0f, 1.45f, 0},    {0.1f, 0.8f, 1.1f}, yellow);
        part(cube, place, {0, 1.45f,  0.5f},    {2.1f, 0.8f, 0.1f}, yellow);
        part(cube, place, {0, 1.45f, -0.5f},    {2.1f, 0.8f, 0.1f}, yellow);

        glm::mat4 lid = glm::translate(place, glm::vec3(-1.05f, 1.85f, 0));  // hinge at the back
        lid = glm::rotate(lid, glm::radians(hatch), glm::vec3(0, 0, 1));
        part(cube, lid, {1.05f, 0, 0}, {2.1f, 0.1f, 1.1f}, orange);          // lid

        part(cube, place, {-1.5f, 1.4f, 0},  {0.15f, 1.0f, 0.15f}, orange);  // periscope
        part(cube, place, {-1.3f, 1.9f, 0},  {0.55f, 0.2f, 0.2f},  orange);

        glm::mat4 spin = glm::translate(place, glm::vec3(-2.7f, 0, 0));      // propeller
        spin = glm::rotate(spin, time * 8.0f, glm::vec3(1, 0, 0));
        part(cube, spin, {0, 0, 0}, {0.15f, 1.6f, 0.25f}, orange);
        part(cube, spin, {0, 0, 0}, {0.15f, 0.25f, 1.6f}, orange);

        // ---------- INSIDE ----------
        part(cube, place, {0, -0.8f, 0}, {2.8f, 0.1f, 1.4f}, grey);          // floor

        for (float z : {-0.55f, 0.55f}) {                                    // 2 seats
            part(cube, place, {0.3f, -0.5f, z},  {0.6f, 0.4f, 0.5f}, red);
            part(cube, place, {0.05f, -0.1f, z}, {0.15f, 0.7f, 0.5f}, red);
        }

        part(cube, place, {1.4f, -0.3f, 0}, {0.4f, 0.9f, 1.4f}, grey * 0.6f); // control panel
        for (int i = 0; i < 5; i++)                                          // buttons
            part(ball, place, {1.18f, -0.1f, -0.55f + 0.275f * i}, glm::vec3(0.15f), i % 2 ? green : red);

        glm::mat4 wheel = glm::rotate(glm::translate(place, glm::vec3(1.0f, 0.1f, 0)),
                                      glm::radians(90.0f), glm::vec3(0, 0, 1));
        part(cyl, wheel, {0, 0, 0}, {0.5f, 0.08f, 0.5f}, orange);            // steering wheel

        glm::mat4 pipe = glm::rotate(glm::translate(place, glm::vec3(0, 0.85f, 0.5f)),
                                     glm::radians(90.0f), glm::vec3(0, 0, 1));
        part(cyl, pipe, {0, 0, 0}, {0.12f, 3.2f, 0.12f}, orange);            // ceiling pipe
        part(ball, place, {0, 0.9f, 0}, glm::vec3(0.25f), glm::vec3(1.0f, 0.95f, 0.6f)); // lamp bulb

        // ---------- PORTHOLES (glass, drawn last) ----------
        glDepthMask(GL_FALSE);
        shader.set("alpha", 0.7f);
        for (float x : {-1.0f, 0.0f, 1.0f})
            for (float z : {-1.13f, 1.13f})
                part(ball, place, {x, 0.1f, z}, {0.6f, 0.6f, 0.25f}, glass);
        shader.set("alpha", 1.0f);
        glDepthMask(GL_TRUE);
    }

private:
    Mesh hull = makeSphere(2);   // hull without its top cap
};
