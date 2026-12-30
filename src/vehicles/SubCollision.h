#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include "physics/Solids.h"

// a boat seen from above: a thick line from "back" to "front"
struct Hull {
    glm::vec3 pos;
    float angle, back, front, halfWidth;
};

// move the submarine out and remove the speed going into the obstacle
inline void pushOut(glm::vec3& sub, glm::vec3& velocity, glm::vec3 away, float minDist) {
    float dist = glm::length(away);
    if (dist >= minDist || dist < 0.001f) return;

    glm::vec3 normal = away / dist;
    sub += normal * (minDist - dist);
    float into = glm::dot(velocity, normal);
    if (into < 0.0f) velocity -= normal * into * 1.3f;   // small bounce
}

inline void collide(glm::vec3& sub, float subAngle, glm::vec3& velocity, const Hull& h) {
    static const std::vector<Box> harbor = harborSolids();   // built once

    glm::vec3 subDir(std::cos(subAngle), 0.0f, -std::sin(subAngle));
    glm::vec3 boatDir(std::cos(h.angle), 0.0f, -std::sin(h.angle));

    for (float x : {-2.3f, 0.0f, 2.3f}) {                // tail, middle, nose
        // the boat (skipped when we dive under it)
        if (sub.y + 1.8f >= h.pos.y - 3.0f) {
            glm::vec3 point = sub + subDir * x;
            float along = glm::clamp(glm::dot(point - h.pos, boatDir), h.back, h.front);
            glm::vec3 away = point - (h.pos + boatDir * along);
            away.y = 0.0f;
            pushOut(sub, velocity, away, h.halfWidth + 1.2f);
        }

        // the dock, piles, fence and barge
        for (const Box& box : harbor) {
            auto [low, high, unused] = box;
            glm::vec3 point = sub + subDir * x;
            if (point.y + 1.2f < low.y || point.y - 1.2f > high.y) continue;

            glm::vec3 away = point - glm::clamp(point, low, high);
            away.y = 0.0f;
            pushOut(sub, velocity, away, 1.2f);
        }
    }
}