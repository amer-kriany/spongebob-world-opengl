#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "core/Mesh.h"
#include "amusement/engine/Material.h"

namespace amusement {

struct DrawItem {
    const Mesh* mesh;
    Material material;
    glm::mat4 model;
};

// Filled once per frame by walking the scene tree; drawn afterwards in two passes
// (opaque first, then see-through).
class RenderQueue {
public:
    void clear()
    {
        m_opaque.clear();
        m_transparent.clear();
    }

    void submit(const Mesh& mesh, const Material& material, const glm::mat4& model)
    {
        auto& list = material.alpha < 0.999f ? m_transparent : m_opaque;
        list.push_back(DrawItem{&mesh, material, model});
    }

    const std::vector<DrawItem>& opaque() const { return m_opaque; }
    const std::vector<DrawItem>& transparent() const { return m_transparent; }

private:
    std::vector<DrawItem> m_opaque;
    std::vector<DrawItem> m_transparent;
};

} // namespace amusement
