#pragma once
#include "core/Mesh.h"

// Triangle meshes generated once at start-up.
namespace house::geometry {

Mesh makeShell();                                       // full pineapple skin; openings are cut per pixel
Mesh makeWindowReveal(float angle);                     // the wall thickness inside a window hole
Mesh makeWindowTrim(float angle, float scale, float thickness);   // smooth round frame following the wall
Mesh makeWindowPane(float angle);                       // curved glass
Mesh makeLawn();
Mesh makeGrassBlades(int shade);                        // shade 0..2

} // namespace house::geometry
