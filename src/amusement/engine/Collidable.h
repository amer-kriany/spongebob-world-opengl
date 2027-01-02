#pragma once
#include <cmath>
#include <vector>
#include <glm/glm.hpp>

namespace amusement {

// An invisible box the camera cannot enter. Centre and size are in the owner's local space;
// yaw turns the box around its own centre (radians, around Y).
struct Collider {
    glm::vec3 center;
    glm::vec3 size;
    float yaw = 0.0f;
};

// Implemented by every object that is solid for the camera.
class Collidable {
public:
    virtual ~Collidable() = default;

    // Walls that never move. Collected once, when the park is built.
    virtual std::vector<Collider> colliders() const = 0;

    // Walls that can change every frame (a door that opens). Collected every frame.
    virtual std::vector<Collider> dynamicColliders() const { return {}; }
};

namespace detail {
    // Moves a list of colliders into the parent's space: first turned by `yaw` around Y
    // (the owner's own rotation), then moved by `offset`.
    inline void appendTransformed(std::vector<Collider>& out, const std::vector<Collider>& list,
                                  const glm::vec3& offset, float yaw)
    {
        const float c = std::cos(yaw), s = std::sin(yaw);
        for (const Collider& k : list) {
            const glm::vec3 turned(k.center.x * c + k.center.z * s, k.center.y, -k.center.x * s + k.center.z * c);
            out.push_back(Collider{turned + offset, k.size, k.yaw + yaw});
        }
    }
}

inline void appendColliders(std::vector<Collider>& out, const Collidable& source,
                            const glm::vec3& offset, float yaw = 0.0f)
{
    detail::appendTransformed(out, source.colliders(), offset, yaw);
}

inline void appendDynamicColliders(std::vector<Collider>& out, const Collidable& source,
                                   const glm::vec3& offset, float yaw = 0.0f)
{
    detail::appendTransformed(out, source.dynamicColliders(), offset, yaw);
}

} // namespace amusement
