#pragma once
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

// Everything that swims above the park: a school of fish circling the plaza and drifting jellyfish.
class Wildlife : public SceneObject {
public:
    Wildlife(const ShapeLibrary& lib, unsigned seed);
};

} // namespace amusement
