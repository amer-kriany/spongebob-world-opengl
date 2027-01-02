#pragma once
#include <memory>
#include "core/Mesh.h"
#include "amusement/engine/Material.h"
#include "amusement/engine/SceneObject.h"

namespace amusement {

// A SceneObject that draws one mesh with one material.
// The mesh is shared: hundreds of corals reuse a single cone on the GPU.
class MeshObject : public SceneObject {
public:
    MeshObject(std::shared_ptr<const Mesh> mesh, Material material);

protected:
    void onDraw(RenderQueue& queue, const glm::mat4& model) const override;

private:
    std::shared_ptr<const Mesh> m_mesh;
    Material m_material;
};

} // namespace amusement
