#pragma once
#include <cmath>
#include "core/Camera.h"   // Box
#include "core/Mesh.h"
#include "core/Shader.h"

// Cars driving around the block. The roads themselves are in Houses.h.
class CrabStreet {
public:
    void draw(const Shader& shader, const Mesh& cube, const Mesh& cyl, float time) const {
        shader.setInt("useTex", 0);

        const glm::vec3 colors[CARS] = {{0.85f, 0.15f, 0.12f}, {0.15f, 0.45f, 0.85f}, {0.20f, 0.70f, 0.30f}};
        for (int i = 0; i < CARS; i++)
            drawCar(shader, cube, cyl, carPlace(i, time), colors[i]);
    }

    // so the player cannot walk through a car
    std::vector<Box> solids(float time) const {
        std::vector<Box> boxes;
        for (int i = 0; i < CARS; i++)
            boxes.push_back({{-1.5f, 0.0f, -0.8f}, {1.5f, 2.0f, 0.8f}, glm::inverse(carPlace(i, time))});
        return boxes;
    }

private:
    static constexpr int CARS = 3;

    // Cars follow a closed loop of corners: one lane going, the other coming back.
    static glm::mat4 carPlace(int i, float time) {
        const glm::vec2 p[] = {{-38.5f, 100.5f}, {-38.5f, 15.5f}, {-1.5f, 15.5f}, {-1.5f, 100.5f}};
        const int n = 4;

        float total = 0.0f;
        for (int k = 0; k < n; k++) total += glm::distance(p[k], p[(k + 1) % n]);

        float d = std::fmod(time * 6.0f + i * total / CARS, total);   // 6 = speed

        int k = 0;
        while (d > glm::distance(p[k], p[(k + 1) % n])) {
            d -= glm::distance(p[k], p[(k + 1) % n]);
            k = (k + 1) % n;
        }

        glm::vec2 dir = glm::normalize(p[(k + 1) % n] - p[k]);
        glm::vec2 at = p[k] + dir * d;

        glm::mat4 m = glm::translate(glm::mat4(1), glm::vec3(at.x, GROUND_Y + 0.1f, at.y));
        m = glm::rotate(m, std::atan2(-dir.y, dir.x), glm::vec3(0, 1, 0));   // front = +X
        return glm::scale(m, glm::vec3(1.3f));                              // car size
    }

    static void part(const Shader& shader, const Mesh& mesh, const glm::mat4& base,
                     glm::vec3 at, glm::vec3 size, glm::vec3 color) {
        shader.set("model", glm::scale(glm::translate(base, at), size));
        shader.set("color", color);
        mesh.draw();
    }

    static void drawCar(const Shader& shader, const Mesh& cube, const Mesh& cyl,
                        const glm::mat4& car, glm::vec3 color) {
        part(shader, cube, car, {0.0f, 0.7f, 0.0f}, {3.0f, 0.6f, 1.6f}, color);                    // body
        part(shader, cube, car, {-0.3f, 1.3f, 0.0f}, {1.5f, 0.6f, 1.4f}, {0.70f, 0.90f, 1.0f});    // windows
        part(shader, cube, car, {-0.3f, 1.65f, 0.0f}, {1.6f, 0.12f, 1.5f}, color);                 // roof

        for (float z : {-0.5f, 0.5f})   // headlights
            part(shader, cube, car, {1.52f, 0.75f, z}, {0.08f, 0.2f, 0.3f}, {1.0f, 0.95f, 0.6f});

        for (float x : {-1.0f, 1.0f})
            for (float z : {-0.85f, 0.85f}) {   // wheels: a cylinder laid on its side
                glm::mat4 w = glm::translate(car, glm::vec3(x, 0.4f, z));
                w = glm::rotate(w, glm::radians(90.0f), glm::vec3(1, 0, 0));
                part(shader, cyl, w, {0, 0, 0}, {0.75f, 0.3f, 0.75f}, {0.08f, 0.08f, 0.09f});
            }
    }
};