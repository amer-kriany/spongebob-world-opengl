#pragma once
#include <vector>
#include "amusement/engine/Collidable.h"
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

// A swinging glass door. The object's origin is the hinge (on the floor); the leaf extends along
// the X axis away from `doorSide`, and swings towards +Z (outwards) when it opens.
class GlassDoor : public SceneObject, public Collidable {
public:
    GlassDoor(const ShapeLibrary& lib, float doorSide, float width, float height, float handleHeight = 1.05f);

    void toggle() { m_open = !m_open; }
    bool isOpen() const { return m_open; }

    std::vector<Collider> colliders() const override { return {}; }
    // The leaf itself, in the door's closed pose: the owner turns it by the door's current rotation.
    std::vector<Collider> dynamicColliders() const override;

protected:
    void onUpdate(float deltaTime) override;

private:
    float m_doorSide;
    float m_width;
    float m_height;
    bool m_open = false;
    float m_angle = 0.0f;   // current opening angle, 0 = closed
};

} // namespace amusement
