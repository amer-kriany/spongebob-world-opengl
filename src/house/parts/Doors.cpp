#include "house/parts/Doors.h"
#include <glm/gtc/matrix_transform.hpp>

using amusement::Material;
using amusement::TextureId;

namespace house {

void Doors::draw(HouseCanvas& canvas) const {
    const Material wood = amusement::texturedLocal({0.75f, 0.45f, 0.22f}, TextureId::Wood);
    const Material metal = amusement::metal({0.6f, 0.7f, 0.75f}, 0.8f, 80.0f);
    auto part = [&](const glm::mat4& hinge, const amusement::MeshPtr& mesh, glm::vec3 c, glm::vec3 size,
                    const Material& m) {
        canvas.submit(*mesh, m, glm::scale(glm::translate(hinge, c), size));
    };

    const glm::mat4 door = front.matrix(canvas.place());
    part(door, canvas.lib().cube, {1.17f, 1.6f, 0}, {2.32f, 3.18f, 0.12f}, wood);
    for (float y : {0.6f, 2.4f}) part(door, canvas.lib().cube, {1.17f, y, 0}, {2.32f, 0.14f, 0.15f}, metal);
    part(door, canvas.lib().sphere, {2.02f, 1.5f, 0}, {0.18f, 0.18f, 0.34f}, metal);             // knob, both sides
    part(door, canvas.lib().sphere, {1.17f, 2.0f, 0}, {0.6f, 0.6f, 0.15f}, amusement::light({0.55f, 0.8f, 0.9f}));

    const glm::mat4 gateAt = gate.matrix(canvas.place());
    for (int i = 0; i < 6; ++i) part(gateAt, canvas.lib().cube, {0.2f + i * 0.44f, 0.6f, 0}, {0.16f, 1.2f, 0.1f}, wood);
    for (float y : {0.35f, 0.95f}) part(gateAt, canvas.lib().cube, {1.3f, y, 0}, {2.55f, 0.1f, 0.12f}, wood);
}

void Doors::addColliders(std::vector<Box>& out, const glm::mat4& place) const {
    out.push_back(front.collider(place));
    out.push_back(gate.collider(place));
}

} // namespace house
