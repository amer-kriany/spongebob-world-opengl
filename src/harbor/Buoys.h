#pragma once
#include <glm/glm.hpp>
#include <vector>
#include "core/Terrain.h"

// buoys you can push around the lagoon
class Buoys {
public:
    std::vector<glm::vec2> pos = {{-90, -40}, {-45, -70}, {45, -70}, {90, -40},
                                  {-130, -130}, {130, -130}, {-130, -30}, {130, -30},
                                  {0, -150}, {-90, -180}, {90, -180}, {0, -60}};

    void update(glm::vec3 camera, float dt) {
        if (vel.size() != pos.size()) vel.assign(pos.size(), glm::vec2(0.0f));
        glm::vec2 cam(camera.x, camera.z);

        for (size_t i = 0; i < pos.size(); i++) {
            // 1. are we touching it? (camera at buoy height and close sideways)
            glm::vec2 away = pos[i] - cam;
            float dist = glm::length(away);
            bool atHeight = camera.y > LAGOON_Y - 0.8f && camera.y < LAGOON_Y + 2.0f;

            if (atHeight && dist < touch && dt > 0.0f) {
                glm::vec2 dir = dist > 0.001f ? away / dist : glm::vec2(1.0f, 0.0f);
                glm::vec2 push = dir * (touch - dist);
                pos[i] += push;
                vel[i] = push / dt;
                if (glm::length(vel[i]) > maxSpeed)
                    vel[i] = glm::normalize(vel[i]) * maxSpeed;
            }

            // 2. drift, and slow down like in water
            pos[i] += vel[i] * dt;
            vel[i] *= glm::max(0.0f, 1.0f - 1.5f * dt);

            // 3. stay inside the lagoon (away from the dock)
            pos[i].x = glm::clamp(pos[i].x, LAGOON_X0 + 40.0f, LAGOON_X1 - 40.0f);
            pos[i].y = glm::clamp(pos[i].y, LAGOON_Z0 + 40.0f, -9.0f);
        }
    }

private:
    std::vector<glm::vec2> vel;
    const float touch = 1.0f;
    const float maxSpeed = 8.0f;
};
