#pragma once
#include "amusement/engine/Material.h"

// Materials shared by several classes. Class-specific materials stay inside their own .cpp.
namespace amusement::palette {

    inline const Material stone = textured({0.95f, 0.97f, 1.00f}, TextureId::Stone);
    inline const Material gold = solid({0.95f, 0.78f, 0.25f});
    inline const Material coralPink = solid({0.95f, 0.45f, 0.55f});
    inline const Material teal = solid({0.25f, 0.70f, 0.78f});
    inline const Material yellow = solid({0.95f, 0.80f, 0.30f});
    inline const Material lampPost = solid({0.30f, 0.32f, 0.38f});

    inline const Material pearl = light({0.80f, 0.95f, 1.00f});
    inline const Material lampBulb = light({1.00f, 0.90f, 0.60f});

} // namespace amusement::palette
