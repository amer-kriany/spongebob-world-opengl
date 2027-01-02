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

    // a ship shoves buoys out of its way (call after update)
    // the ship = a line from 'back' to 'front' (its own x axis) with some width around it
    void pushByShip(const glm::mat4& place, float back, float front, float halfWidth, float dt) {
        const float buoy = 0.7f;                       // buoy size
        for (size_t i = 0; i < pos.size() && i < vel.size(); i++) {
            // 1. where is the buoy, seen from the ship?
            glm::vec3 local(glm::inverse(place) * glm::vec4(pos[i].x, LAGOON_Y, pos[i].y, 1.0f));

            // 2. closest point on the ship's middle line
            glm::vec2 closest(glm::clamp(local.x, back, front), 0.0f);
            glm::vec2 away = glm::vec2(local.x, local.z) - closest;
            float dist = glm::length(away);
            if (dist >= halfWidth + buoy) continue;    // not touching

            // 3. move it to the edge of the ship, and let it keep sliding
            glm::vec2 dir = dist > 0.001f ? away / dist : glm::vec2(0.0f, 1.0f);
            glm::vec2 edge = closest + dir * (halfWidth + buoy);
            glm::vec3 moved(place * glm::vec4(edge.x, local.y, edge.y, 1.0f));
            glm::vec3 out(place * glm::vec4(dir.x, 0.0f, dir.y, 0.0f));
            pos[i] = {moved.x, moved.z};
            if (dt > 0.0f) vel[i] = glm::normalize(glm::vec2(out.x, out.z)) * maxSpeed;
        }
    }

private:
    std::vector<glm::vec2> vel;
    const float touch = 1.0f;
    const float maxSpeed = 8.0f;
};
