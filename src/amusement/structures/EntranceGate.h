#pragma once
#include "amusement/engine/Collidable.h"
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

// Entrance gate: two carved pillars with fish statues, an arch, a banner and a pearl crown.
// Origin = centre of the passage on the ground. The opening below the arch stays walkable.
class EntranceGate : public SceneObject, public Collidable {
public:
    explicit EntranceGate(const ShapeLibrary& lib);

    std::vector<Collider> colliders() const override;
};

} // namespace amusement
