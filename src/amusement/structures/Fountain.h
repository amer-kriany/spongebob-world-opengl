#pragma once
#include "amusement/engine/Collidable.h"
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

// Tiered stone basin with a central spout and translucent water jets. Origin = centre of the basin floor.
class Fountain : public SceneObject, public Collidable {
public:
    explicit Fountain(const ShapeLibrary& lib);

    std::vector<Collider> colliders() const override;
};

} // namespace amusement
