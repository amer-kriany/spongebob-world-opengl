#pragma once
#include <vector>
#include "house/core/Hinge.h"
#include "house/core/HouseCanvas.h"

namespace house {

// Counter with two cabinet doors and a refrigerator that open.
class Kitchen {
public:
    void toggleFridge() { m_fridgeDoor.toggle(); }
    void toggleCabinets() { m_cabinetsOpen = !m_cabinetsOpen; }
    bool fridgeOpen() const { return m_fridgeDoor.isOpen(); }
    bool cabinetsOpen() const { return m_cabinetsOpen; }

    void update(float dt, glm::vec3 eye);
    void draw(HouseCanvas& canvas) const;
    void addColliders(std::vector<Box>& out, const glm::mat4& place) const;

private:
    Hinge m_fridgeDoor{{4.0f, 0.0f, 1.88f}, 1.0f, 2.4f, 1.45f};
    bool m_cabinetsOpen = false;
    float m_cabinetAngle = 0.0f;

    glm::mat4 cabinetHinge(const glm::mat4& place, bool left) const;
};

} // namespace house
