#pragma once
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

// One enclosed Ferris-wheel cabin (1.7 x 1.5 m): glass walls on a solid lower panel, a closed door on the
// +X side (the end of the aisle), a domed roof, a lamp and two benches facing each other.
// Walls, roof and benches all use `color`. Origin = the point where the cabin hangs from the wheel's cross bar.
class Gondola : public SceneObject {
public:
    Gondola(const ShapeLibrary& lib, const glm::vec3& color);
    void setFacing(float radians);

private:
    SceneObject* m_body = nullptr;
};

} // namespace amusement
