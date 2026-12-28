#include "amusement/engine/SceneObject.h"

namespace amusement {

void SceneObject::update(float deltaTime)
{
    onUpdate(deltaTime);
    for (auto& child : m_children)
        child->update(deltaTime);
}

void SceneObject::draw(RenderQueue& queue, const glm::mat4& parentModel) const
{
    const glm::mat4 model = parentModel * m_transform.matrix();
    onDraw(queue, model);
    for (const auto& child : m_children)
        child->draw(queue, model);
}

} // namespace amusement
