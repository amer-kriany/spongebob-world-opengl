#pragma once
#include <glm/glm.hpp>

namespace amusement {

// Something the player can use by pressing the interact key while standing close to it.
class Interactable {
public:
    virtual ~Interactable() = default;

    // The spot the player has to be near, expressed in the space of this object's parent
    // (so it already includes the object's own position and rotation).
    virtual glm::vec3 interactionPoint() const = 0;

    virtual void interact() = 0;
};

} // namespace amusement
