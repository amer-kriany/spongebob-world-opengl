#pragma once
#include <vector>
#include "amusement/engine/Collidable.h"
#include "amusement/engine/Interactable.h"
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

class BoothInterior;
class GlassDoor;

// Walk-in glass ticket room (4.4 x 3.8 m) with a sales window, a furnished interior and a door
// that opens and closes on the interact key. Origin = centre of the floor, glass front towards +Z.
class TicketBooth : public SceneObject, public Collidable, public Interactable {
public:
    // doorSide: +1 / -1 decides on which side of the front wall the door is (the window is opposite)
    TicketBooth(const ShapeLibrary& lib, float doorSide);

    std::vector<Collider> colliders() const override;
    std::vector<Collider> dynamicColliders() const override;

    glm::vec3 interactionPoint() const override;
    void interact() override;

private:
    void buildBase(const ShapeLibrary& lib);
    void buildGlassWalls(const ShapeLibrary& lib);
    void buildFront(const ShapeLibrary& lib);
    void buildRoof(const ShapeLibrary& lib);

    float m_doorSide;
    GlassDoor* m_door = nullptr;             // non-owning: owned by our children
    BoothInterior* m_interior = nullptr;     // non-owning
};

} // namespace amusement
