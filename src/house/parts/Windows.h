#pragma once
#include <vector>
#include "house/core/HouseCanvas.h"

namespace house {

// Round windows that follow the curve of the wall: smooth frames inside and out, reveal and glass.
class Windows {
public:
    Windows();
    void draw(HouseCanvas& canvas) const;

private:
    struct Meshes { Mesh reveal, outerTrim, innerTrim, pane; };
    std::vector<Meshes> m_windows;
};

} // namespace house
