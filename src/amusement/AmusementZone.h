#pragma once
#include <type_traits>
#include <utility>
#include <vector>
#include <glm/glm.hpp>
#include "amusement/engine/Collidable.h"
#include "amusement/engine/Interactable.h"
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

class Walkways;

// Zone 3: amusement park + coral reef.
// This class only assembles ready-made components and places them; every piece of the park
// (walkways, fountain, fence, gate, booths, rides, reef, ...) lives in its own class.
class AmusementZone : public SceneObject {
public:
    explicit AmusementZone(const ShapeLibrary& lib);

    // Walls for the camera, zone-local. Static ones never change; dynamic ones (doors) are asked every frame.
    std::vector<Collider> colliders() const;
    std::vector<Collider> dynamicColliders() const;
    std::vector<glm::vec3> lightPositions() const;

    // Uses the nearest interactable within reach of `position` (zone-local). Returns true if one was used.
    bool interact(const glm::vec3& position);

private:
    struct Solid {
        const Collidable* collidable;
        const SceneObject* object;   // same object: gives the position and rotation the colliders are moved by
    };

    // Adds a component as a child and remembers it if it is solid and/or interactive.
    template <typename T, typename... Args>
    T& addComponent(Args&&... args)
    {
        T& component = addChild<T>(std::forward<Args>(args)...);
        if constexpr (std::is_base_of_v<Collidable, T>)
            m_solids.push_back(Solid{&component, &component});
        if constexpr (std::is_base_of_v<Interactable, T>)
            m_interactables.push_back(&component);
        return component;
    }

    std::vector<Solid> m_solids;
    std::vector<Interactable*> m_interactables;
    Walkways* m_walkways = nullptr;
};

} // namespace amusement
