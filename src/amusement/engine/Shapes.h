#pragma once
#include <memory>
#include "core/Mesh.h"

namespace amusement {

using MeshPtr = std::shared_ptr<const Mesh>;

// Extra primitives in the same format as the world's Mesh (plain triangle list, no normals).
Mesh makeCone(int segments = 20);                                   // radius 0.5, height 1, apex +Y
Mesh makeDisc(int segments = 64);                                   // radius 0.5, height 1, both caps
Mesh makeTorus(float majorRadius, float minorRadius, int segments, int sides);   // ring in the XZ plane

// One shared copy of every primitive on the GPU.
struct ShapeLibrary {
    MeshPtr cube;       // 1 x 1 x 1                       (world's makeCube)
    MeshPtr sphere;     // diameter 1                      (world's makeSphere)
    MeshPtr cylinder;   // diameter 1, height 1, axis Y    (world's makeCylinder)
    MeshPtr cone;
    MeshPtr disc;       // smooth round floors
    MeshPtr torus;      // major radius 1, minor radius 0.025 (thin ring)

    static ShapeLibrary create();
};

} // namespace amusement
