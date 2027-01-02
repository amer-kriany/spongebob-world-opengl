#pragma once
#include <vector>
#include <cstdlib>
#include <glm/gtc/matrix_transform.hpp>
#include "core/Mesh.h"
#include "core/Shader.h"

// bubbles that come out of the propeller and float up
class Bubbles {
public:
    void update(const glm::mat4& place, float speed, float dt, float surface) {
        wait += dt * speed * 3.0f;            // faster = more bubbles
        while (wait >= 1.0f) {
            wait -= 1.0f;
            glm::vec3 local(-3.0f, random() * 0.8f, random() * 0.8f);
            list.push_back({ glm::vec3(place * glm::vec4(local, 1.0f)), 2.5f });
        }
        for (auto& b : list) {
            b.pos.y += 2.0f * dt;
            b.life -= dt;
        }
        for (size_t i = 0; i < list.size();) {
            if (list[i].life <= 0.0f || list[i].pos.y > surface) {
                list[i] = list.back();
                list.pop_back();
            } else i++;
        }
    }

    void draw(const Shader& shader, const Mesh& ball) const {
        glDepthMask(GL_FALSE);
        shader.setInt("glow", 1);
        shader.set("alpha", 0.45f);
        shader.set("color", glm::vec3(0.8f, 0.95f, 1.0f));
        for (const auto& b : list) {
            glm::mat4 m = glm::translate(glm::mat4(1.0f), b.pos);
            shader.set("model", glm::scale(m, glm::vec3(0.08f + 0.07f * b.life)));
            ball.draw();
        }
        shader.set("alpha", 1.0f);
        shader.setInt("glow", 0);
        glDepthMask(GL_TRUE);
    }

private:
    struct Bubble { glm::vec3 pos; float life; };
    std::vector<Bubble> list;
    float wait = 0.0f;
    static float random() { return std::rand() / (float)RAND_MAX - 0.5f; }
};