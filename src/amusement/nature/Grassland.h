#pragma once
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

// The grass inside the fence (a textured slab plus a small margin) and swaying sea-grass tufts.
// Tufts never grow on paving or under buildings.
class Grassland : public SceneObject {
public:
    explicit Grassland(const ShapeLibrary& lib);

private:
    void buildGround(const ShapeLibrary& lib);
    void buildTufts(const ShapeLibrary& lib);
};

} // namespace amusement
