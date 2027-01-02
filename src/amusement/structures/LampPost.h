#pragma once
#include "amusement/engine/Collidable.h"
#include "amusement/engine/SceneObject.h"
#include "amusement/engine/Shapes.h"

namespace amusement {

// Street lamp: a post with a glowing bulb. Origin = foot of the post.
class LampPost : public SceneObject, public Collidable {
public:
    explicit LampPost(const ShapeLibrary& lib, float height = 3.5f);

    glm::vec3 lightPosition() const;
    std::vector<Collider> colliders() const override;

private:
    float m_height;
};

} // namespace amusement
