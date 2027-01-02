#pragma once
#include <glm/glm.hpp>
#include "amusement/engine/Random.h"
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement::SeaLife {

    // Fish with the nose along +X. Returns the root node so the caller can place/orient it.
    SceneObject& addFish(SceneObject& parent, const ShapeLibrary& lib, const glm::vec3& color, float size);

    // Fish swimming in circles around the parent's origin.
    void addFishSchool(SceneObject& parent, const ShapeLibrary& lib, int count, float orbitRadius,
                       float minHeight, float maxHeight, Random& rng);

    // Friendly jellyfish: pulses, drifts up and down, has a face. Bell and tentacles are see-through.
    void addJellyfish(SceneObject& parent, const ShapeLibrary& lib, const glm::vec3& position,
                      float size, const glm::vec3& color);
}
