#pragma once
#include <vector>
#include "amusement/engine/Collidable.h"
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

// Wooden fence on a stone base all around the zone, with an opening for the entrance gate.
class Fence : public SceneObject, public Collidable {
public:
    explicit Fence(const ShapeLibrary& lib);

    std::vector<Collider> colliders() const override { return m_colliders; }

private:
    // One straight, axis-aligned run of fence between two points.
    void addRun(const ShapeLibrary& lib, const glm::vec2& from, const glm::vec2& to);
    void addPost(const ShapeLibrary& lib, const glm::vec2& position);

    std::vector<glm::vec2> m_posts;       // so two runs never put a post at the same corner
    std::vector<Collider> m_colliders;
};

} // namespace amusement
