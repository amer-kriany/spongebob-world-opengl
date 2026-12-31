#pragma once
#include <glm/glm.hpp>
#include "amusement/engine/RenderQueue.h"
#include "amusement/engine/Shapes.h"
#include "core/Mesh.h"

namespace house {

// What every part draws on: basic shapes placed in house space, collected for one frame.
class HouseCanvas {
public:
    explicit HouseCanvas(glm::vec3 origin);

    void clear() { m_queue.clear(); }
    void box(glm::vec3 center, glm::vec3 size, const amusement::Material& material);
    void shape(const amusement::MeshPtr& mesh, glm::vec3 center, glm::vec3 size, const amusement::Material& material,
               glm::vec3 euler = glm::vec3(0.0f));
    void submit(const Mesh& mesh, const amusement::Material& material, const glm::mat4& model) {
        m_queue.submit(mesh, material, model);
    }

    const glm::mat4& place() const { return m_place; }          // house space -> world
    const amusement::ShapeLibrary& lib() const { return m_lib; }
    const amusement::RenderQueue& queue() const { return m_queue; }

private:
    glm::mat4 m_place;
    amusement::ShapeLibrary m_lib;
    amusement::RenderQueue m_queue;
};

} // namespace house
