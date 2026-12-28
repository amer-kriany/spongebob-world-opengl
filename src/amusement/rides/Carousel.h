#pragma once
#include "amusement/engine/Collidable.h"
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

// Merry-go-round: a rotating platform with fish that bob up and down on golden poles.
class Carousel : public SceneObject, public Collidable {
public:
    Carousel(const ShapeLibrary& lib, float radius = 4.5f, int mountCount = 8);

    float canopyHeight() const { return m_canopyHeight; }
    float outerRadius() const { return m_outerRadius; }

    std::vector<Collider> colliders() const override;

private:
    float m_canopyHeight;
    float m_outerRadius;
};

} // namespace amusement
