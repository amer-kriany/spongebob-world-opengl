#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include "Mesh.h"
#include "Shader.h"

// U-shaped wooden dock: planks, posts, rope
class Dock {
public:
    void draw(const Shader& shader, const Mesh& cube) const {
        auto box = [&](glm::vec3 pos, glm::vec3 size, glm::vec3 color) {
            shader.set("model", glm::scale(glm::translate(glm::mat4(1.0f), pos), size));
            shader.set("color", color);
            cube.draw();
        };
        glm::vec3 light(0.65f, 0.43f, 0.22f), dark(0.42f, 0.26f, 0.12f), rope(0.85f, 0.75f, 0.55f);

        // planks: covers one rectangle, alternating 2 colors
        auto deck = [&](float fromX, float toX, float z, float depth) {
            int i = 0;
            for (float x = fromX + 0.25f; x < toX; x += 0.5f)
                box({x, 2, z}, {0.45f, 0.2f, depth}, i++ % 2 ? light : light * 0.85f);
        };
        deck(-6,  6,  0.0f, 3);   // main walkway
        deck(-6, -3, -4.5f, 6);   // left arm
        deck( 3,  6, -4.5f, 6);   // right arm

        // fence: walk around the outline, corner to corner
        glm::vec2 corners[] = {{-6, 1.5f}, {6, 1.5f}, {6, -7.5f}, {3, -7.5f},
                               {3, -1.5f}, {-3, -1.5f}, {-3, -7.5f}, {-6, -7.5f}};
        for (int c = 0; c < 8; c++) {
            glm::vec2 a = corners[c], b = corners[(c + 1) % 8];
            int parts = int(glm::distance(a, b) / 3);
            for (int i = 0; i < parts; i++) {
                glm::vec2 p = glm::mix(a, b, float(i) / parts);
                box({p.x, 1.2f, p.y}, {0.3f, 3.6f, 0.3f}, dark);   // post
            }
            glm::vec2 mid = (a + b) * 0.5f, len = glm::abs(b - a);
            box({mid.x, 2.8f, mid.y}, {len.x + 0.08f, 0.08f, len.y + 0.08f}, rope);
        }
    }
};
