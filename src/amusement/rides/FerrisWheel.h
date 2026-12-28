#pragma once
#include <vector>
#include "amusement/engine/Collidable.h"
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

// Ferris wheel in the XY plane (axis along Z). The wheel rotates and every cabin
// counter-rotates, so the passengers always stay upright.
class FerrisWheel : public SceneObject, public Collidable {
public:
    FerrisWheel(const ShapeLibrary& lib, float radius = 6.0f, int cabinCount = 8);

    float hubHeight() const { return m_hubHeight; }
    float halfSpan() const { return m_halfSpan; }

    std::vector<Collider> colliders() const override;

protected:
    void onUpdate(float deltaTime) override;

private:
    float m_hubHeight;
    float m_halfSpan;
    SceneObject* m_wheel = nullptr;               // non-owning: owned by our children
    std::vector<SceneObject*> m_cabinPivots;      // non-owning
};

} // namespace amusement
