#pragma once
#include <glm/glm.hpp>
#include <vector>
#include "house/core/Hinge.h"
#include "house/core/HouseCanvas.h"

namespace house {

// Front door and garden gate.
class Doors {
public:
    // the door hinge sits at the INNER end of the porch, so the leaf swings into the open room
    Hinge front{{-1.17f, 0.0f, -6.08f}, 2.34f, 3.2f, -1.60f};
    Hinge gate{{-1.3f, 0.0f, -17.0f}, 2.6f, 1.2f, -1.75f};    // in the fence line

    void update(float dt, glm::vec3 eye) { front.update(dt, eye); gate.update(dt, eye); }
    void draw(HouseCanvas& canvas) const;
    void addColliders(std::vector<Box>& out, const glm::mat4& place) const;
};

} // namespace house
