#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include "core/Mesh.h"
#include "harbor/DockFence.h"
#include "core/Terrain.h"
#include "core/Shader.h"

// U-shaped wooden dock: planks, posts, rope, and a gap for loading
class Dock {
public:
    void draw(const Shader& shader, const Mesh& cube) const {
        auto box = [&](glm::vec3 pos, glm::vec3 size, glm::vec3 color) {
            shader.set("model", glm::scale(glm::translate(glm::mat4(1.0f), pos), size));
            shader.set("color", color);
            cube.draw();
        };
        glm::vec3 light(0.65f, 0.43f, 0.22f), dark(0.42f, 0.26f, 0.12f), rope(0.85f, 0.75f, 0.55f);
        glm::vec3 yellow(1.0f, 0.8f, 0.1f);

        // planks: covers one rectangle, alternating 2 colors
        auto deck = [&](float fromX, float toX, float z, float depth) {
            int i = 0;
            for (float x = fromX + 0.25f; x < toX; x += 0.5f)
                box({x, 2, z}, {0.45f, 0.2f, depth}, i++ % 2 ? light : light * 0.85f);
        };
        deck(-6,  6,  0.0f, 3);   // main walkway
        deck(-6, -3, -4.5f, 6);   // left arm
        deck( 3,  6, -4.5f, 6);   // right arm

        // fence = list of straight pieces (start x,z -> end x,z)
        // the right side has a gap (z from -1 to -6) where the crane loads the barge
        for (const Piece& f : dockFence()) {
            int parts = glm::max(1, int(glm::distance(f.a, f.b) / 3));
            for (int i = 0; i <= parts; i++) {                       // posts, including the end one
                glm::vec2 p = glm::mix(f.a, f.b, float(i) / parts);
                box({p.x, 1.2f, p.y}, {0.3f, 3.6f, 0.3f}, dark);
            }
            glm::vec2 mid = (f.a + f.b) * 0.5f, len = glm::abs(f.b - f.a);
            box({mid.x, 2.8f, mid.y}, {len.x + 0.08f, 0.08f, len.y + 0.08f}, rope);
        }

        // piles: from the lagoon floor up to the deck
        for (glm::vec2 p : dockPiles()) {
            float floorY = seabedHeight(p.x, p.y);
            box({p.x, (floorY + 2.0f) / 2, p.y}, {0.4f, 2.0f - floorY, 0.4f}, dark);
        }

        // gate posts: yellow, so the opening is obvious
        for (float z : {-1.0f, -6.0f}) {
            box({6, 1.2f, z}, {0.4f, 3.8f, 0.4f}, yellow);
            box({6, 3.2f, z}, {0.45f, 0.3f, 0.45f}, dark);
        }

        // loading square: painted yellow frame where the crane puts the crate
        box({5, 2.12f, -6.5f}, {1.6f, 0.03f, 1.6f}, yellow);
        box({5, 2.14f, -6.5f}, {1.3f, 0.03f, 1.3f}, light * 0.7f);
    }
};
