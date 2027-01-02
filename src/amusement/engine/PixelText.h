#pragma once
#include <string>
#include "core/Mesh.h"

namespace amusement {

// Builds ONE mesh that spells `text` with 5x5 pixel letters (A-Z; anything else stays blank),
// centred on the origin and readable from +Z. Neighbouring pixels of a row are merged into one bar,
// so a whole word is a handful of boxes and a single draw call.
Mesh makeTextMesh(const std::string& text, float pixelSize, float depth);

} // namespace amusement
