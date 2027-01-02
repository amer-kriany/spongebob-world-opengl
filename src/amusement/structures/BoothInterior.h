#pragma once
#include "amusement/engine/Collidable.h"
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

// Everything inside the ticket booth: counter with register and tickets, chair, shelf with boxes,
// filing cabinet, plant, rug and a ceiling lamp. Same origin and orientation as the booth.
class BoothInterior : public SceneObject, public Collidable {
public:
    BoothInterior(const ShapeLibrary& lib, float doorSide);

    std::vector<Collider> colliders() const override { return m_colliders; }

private:
    std::vector<Collider> m_colliders;
};

} // namespace amusement
