#pragma once
#include <vector>
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

// Procedurally generated reef: branching, tube and brain coral, sea fans, anemones and swaying seaweed,
// scattered inside the given rectangles.
class CoralReef : public SceneObject {
public:
    struct Area {
        glm::vec2 min;   // zone-local x, z
        glm::vec2 max;
    };

    // density = coral clusters per square metre
    CoralReef(const ShapeLibrary& lib, const std::vector<Area>& areas, unsigned seed, float density);
};

} // namespace amusement
