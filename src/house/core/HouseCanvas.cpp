#include "house/core/HouseCanvas.h"
#include <glm/gtc/matrix_transform.hpp>
#include "amusement/engine/Transform.h"

namespace house {

HouseCanvas::HouseCanvas(glm::vec3 origin)
    : m_place(glm::rotate(glm::translate(glm::mat4(1.0f), origin), glm::radians(90.0f), glm::vec3(0, 1, 0))),
      m_lib(amusement::ShapeLibrary::create()) {}

void HouseCanvas::shape(const amusement::MeshPtr& mesh, glm::vec3 center, glm::vec3 size,
                        const amusement::Material& material, glm::vec3 euler) {
    amusement::Transform t;
    t.position = center;
    t.rotation = euler;
    t.scale = size;
    m_queue.submit(*mesh, material, m_place * t.matrix());
}

void HouseCanvas::box(glm::vec3 center, glm::vec3 size, const amusement::Material& material) {
    shape(m_lib.cube, center, size, material);
}

} // namespace house
