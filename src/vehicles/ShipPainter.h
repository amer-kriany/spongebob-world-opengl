#pragma once
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include "core/Mesh.h"
#include "core/Shader.h"

// a light on a ship (position in the world, and its color)
struct ShipLamp { glm::vec3 pos, color; };

// draws things in the ship's own space (front of the ship = +x)
struct ShipPainter {
    const Shader& shader;
    const Mesh &cube, &cyl, &ball;
    glm::mat4 place;

    void part(const Mesh& mesh, glm::vec3 pos, glm::vec3 size, glm::vec3 color,
              float turnY = 0.0f, float tiltZ = 0.0f) const {
        glm::mat4 m = glm::translate(place, pos);
        m = glm::rotate(m, glm::radians(turnY), glm::vec3(0, 1, 0));
        m = glm::rotate(m, glm::radians(tiltZ), glm::vec3(0, 0, 1));
        shader.set("model", glm::scale(m, size));
        shader.set("color", color);
        mesh.draw();
    }

    // a rope, rail or pole going from point a to point b
    void line(glm::vec3 a, glm::vec3 b, float thick, glm::vec3 color) const {
        glm::vec3 d = b - a;
        float turn = glm::degrees(std::atan2(-d.z, d.x));
        float tilt = glm::degrees(std::atan2(d.y, glm::length(glm::vec2(d.x, d.z))));
        part(cube, (a + b) / 2.0f, {glm::length(d), thick, thick}, color, turn, tilt);
    }

    // a railing: posts + a bar on top
    void rail(glm::vec3 a, glm::vec3 b, glm::vec3 color) const {
        int posts = int(glm::length(b - a) / 1.5f) + 1;
        for (int i = 0; i <= posts; i++) {
            glm::vec3 foot = glm::mix(a, b, i / float(posts));
            line(foot, foot + glm::vec3(0, 1, 0), 0.08f, color);
        }
        line(a + glm::vec3(0, 1, 0), b + glm::vec3(0, 1, 0), 0.12f, color);
    }

    // something that shines by itself (window, lantern, signal light)
    void shine(const Mesh& mesh, glm::vec3 pos, glm::vec3 size, glm::vec3 color) const {
        shader.setInt("glow", 1);
        part(mesh, pos, size, color);
        shader.setInt("glow", 0);
    }

    glm::vec3 world(glm::vec3 local) const { return glm::vec3(place * glm::vec4(local, 1.0f)); }
};
