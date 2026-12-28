#pragma once
#include <vector>
#include "amusement/Layout.h"
#include "amusement/engine/Collidable.h"
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

class LampPost;

// All the paving: the roundabout in the middle, the four paths leaving it
// (gate, Ferris wheel, carousel, coral garden), the ride pads and the street lamps.
class Walkways : public SceneObject, public Collidable {
public:
    explicit Walkways(const ShapeLibrary& lib);

    std::vector<Collider> colliders() const override;
    std::vector<glm::vec3> lightPositions() const;

private:
    void addSlab(const ShapeLibrary& lib, const layout::Rect& area, float height);
    void addLamp(const ShapeLibrary& lib, float x, float z, float facingX, float facingZ);

    std::vector<const LampPost*> m_lamps;   // non-owning: owned by our children
};

} // namespace amusement
