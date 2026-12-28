#pragma once
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

// The coral garden at the end of the north path: a sand bed with a stone curb and a dense reef on it.
class CoralGarden : public SceneObject {
public:
    CoralGarden(const ShapeLibrary& lib, unsigned seed);
};

} // namespace amusement
