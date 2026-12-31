#pragma once
#include "amusement/engine/Material.h"

// Shared surface families, so every room uses the same wood, fabric, steel...
namespace house::materials {

using amusement::Material;
using amusement::TextureId;

inline Material surface(glm::vec3 tint, TextureId texture, float roughness, float specular = 0.0f, float shininess = 32.0f) {
    Material m = amusement::texturedLocal(tint, texture);
    m.roughness = roughness;
    m.specular = specular;
    m.shininess = shininess;
    return m;
}
inline Material wood()        { return surface({0.88f, 0.66f, 0.43f}, TextureId::Wood, 0.72f); }
inline Material darkWood()    { return surface({0.48f, 0.30f, 0.18f}, TextureId::Wood, 0.66f); }
inline Material fabricBlue()  { return surface({0.42f, 0.58f, 0.88f}, TextureId::Fabric, 0.96f); }
inline Material fabricCream() { return surface({0.96f, 0.92f, 0.82f}, TextureId::Fabric, 0.96f); }
inline Material leather()     { return surface({0.78f, 0.34f, 0.23f}, TextureId::Leather, 0.78f, 0.18f, 38.0f); }
inline Material ceramic()     { return surface({0.92f, 0.90f, 0.82f}, TextureId::Ceramic, 0.78f, 0.38f, 76.0f); }
inline Material plastic()     { return surface({0.72f, 0.84f, 0.88f}, TextureId::Plastic, 0.78f, 0.28f, 54.0f); }
inline Material steel()       { return surface({0.82f, 0.88f, 0.91f}, TextureId::Steel, 0.78f, 0.68f, 100.0f); }
inline Material gold()        { return amusement::metal({0.9f, 0.7f, 0.2f}); }
inline Material wallPaint()   { return amusement::solid({0.35f, 0.65f, 0.75f}); }

} // namespace house::materials
