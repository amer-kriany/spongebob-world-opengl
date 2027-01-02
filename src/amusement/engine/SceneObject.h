#pragma once
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>
#include <glm/glm.hpp>
#include "amusement/engine/Transform.h"

namespace amusement {

class RenderQueue;

// Base class of everything in the park. Objects form a tree:
// a child's transform is relative to its parent (Ferris wheel -> cabins).
//
// update()/draw() are non-virtual and walk the tree (Template Method pattern);
// derived classes customise behaviour through onUpdate()/onDraw().
class SceneObject {
public:
    SceneObject() = default;
    virtual ~SceneObject() = default;
    SceneObject(const SceneObject&) = delete;
    SceneObject& operator=(const SceneObject&) = delete;

    Transform& transform() { return m_transform; }
    const Transform& transform() const { return m_transform; }

    template <typename T, typename... Args>
    T& addChild(Args&&... args)
    {
        static_assert(std::is_base_of_v<SceneObject, T>, "T must derive from SceneObject");
        auto child = std::make_unique<T>(std::forward<Args>(args)...);
        T& ref = *child;
        m_children.push_back(std::move(child));
        return ref;
    }

    void update(float deltaTime);
    void draw(RenderQueue& queue, const glm::mat4& parentModel = glm::mat4(1.0f)) const;

protected:
    virtual void onUpdate(float deltaTime) { (void)deltaTime; }
    virtual void onDraw(RenderQueue& queue, const glm::mat4& model) const
    {
        (void)queue;
        (void)model;
    }

private:
    Transform m_transform;
    std::vector<std::unique_ptr<SceneObject>> m_children;
};

} // namespace amusement
