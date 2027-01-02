#pragma once
#include "house/core/HouseCanvas.h"

namespace house {

// Sofa, rug and the television (E switches it on and off).
class LivingRoom {
public:
    void toggleTv() { m_tvOn = !m_tvOn; }
    bool tvOn() const { return m_tvOn; }
    void draw(HouseCanvas& canvas) const;

private:
    bool m_tvOn = true;
};

} // namespace house
