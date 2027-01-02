#include "amusement/engine/MeshObject.h"
#include "amusement/engine/RenderQueue.h"

namespace amusement {

MeshObject::MeshObject(std::shared_ptr<const Mesh> mesh, Material material)
    : m_mesh(std::move(mesh)), m_material(material)
{
}

void MeshObject::onDraw(RenderQueue& queue, const glm::mat4& model) const
{
    queue.submit(*m_mesh, m_material, model);
}

} // namespace amusement
