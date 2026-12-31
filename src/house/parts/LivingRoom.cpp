#include "house/parts/LivingRoom.h"
#include "house/core/HouseConfig.h"
#include "house/core/Layout.h"
#include "house/core/Materials.h"

using amusement::Material;
using amusement::TextureId;

namespace house {

void LivingRoom::draw(HouseCanvas& canvas) const {
    const Material wood = materials::wood(), darkWood = materials::darkWood(), gold = materials::gold();
    for (const layout::Block* b : {&layout::kSofaSeat, &layout::kSofaBack})
        canvas.box(b->center, b->size, materials::leather());
    canvas.box(layout::kTvCabinet.center, layout::kTvCabinet.size, darkWood);

    // Living-room rug and a layered TV cabinet.
    canvas.shape(canvas.lib().cylinder, {-2.2f, 0.05f, -2.2f}, {3.0f, 0.02f, 3.0f},
          amusement::texturedLocal({0.32f, 0.40f, 0.72f}, TextureId::Fabric));
    canvas.box({4.5f, 0.84f, -2.2f}, {0.82f, 0.12f, 2.05f}, darkWood);
    canvas.box({4.5f, 0.58f, -2.2f}, {0.74f, 0.36f, 1.92f}, wood);
    for (float z : {-2.75f, -1.65f}) {
        canvas.box({4.115f, 0.58f, z}, {0.025f, 0.24f, 0.72f}, gold);
        canvas.shape(canvas.lib().sphere, {4.09f, 0.58f, z}, glm::vec3(0.055f), gold);
    }

    // Interactive television: E toggles a dark standby screen and a lit animated-style display.
    const Material tvFrame = amusement::metal({0.035f, 0.045f, 0.055f}, 0.72f, 96.0f);
    canvas.box({4.47f, 1.42f, -2.2f}, {0.30f, 1.12f, 1.82f}, tvFrame);
    canvas.box({4.30f, 1.42f, -2.2f}, {0.055f, 0.98f, 1.66f}, amusement::solid({0.012f,0.018f,0.025f}));
    Material tvGlass = amusement::glass({0.10f, 0.32f, 0.42f}, 0.20f);
    tvGlass.specular = 1.0f;
    tvGlass.shininess = 180.0f;
    canvas.box({4.265f, 1.45f, -2.2f}, {0.018f, 0.88f, 1.52f}, tvGlass);
    if (m_tvOn) {
        canvas.box({4.248f, 1.45f, -2.2f}, {0.012f, 0.78f, 1.38f}, amusement::light({0.035f,0.24f,0.34f}));
        canvas.box({4.239f, 1.68f, -2.2f}, {0.008f, 0.22f, 1.30f}, amusement::light({0.10f,0.46f,0.58f}));
        canvas.box({4.237f, 1.34f, -2.52f}, {0.008f, 0.28f, 0.48f}, amusement::light({0.95f,0.62f,0.18f}));
        canvas.box({4.237f, 1.34f, -1.92f}, {0.008f, 0.28f, 0.48f}, amusement::light({0.20f,0.66f,0.42f}));
        canvas.shape(canvas.lib().sphere, {4.232f, 1.55f, -2.2f}, {0.012f,0.22f,0.22f}, amusement::light({0.95f,0.82f,0.48f}));
    } else {
        canvas.box({4.248f, 1.45f, -2.2f}, {0.012f, 0.78f, 1.38f}, amusement::solid({0.006f,0.009f,0.014f}));
    }
    Material screenGlint = amusement::glass({0.72f,0.90f,1.0f}, 0.16f);
    screenGlint.specular = 0.98f; screenGlint.shininess = 190.0f;
    canvas.box({4.228f, 1.70f, -2.48f}, {0.009f, 0.025f, 0.78f}, screenGlint);
    canvas.box({4.228f, 1.25f, -1.88f}, {0.009f, 0.018f, 0.30f}, screenGlint);
    canvas.shape(canvas.lib().sphere, {4.25f, 0.94f, -1.55f}, glm::vec3(0.055f),
          amusement::light(m_tvOn ? glm::vec3(0.25f,0.9f,0.45f) : glm::vec3(0.85f,0.15f,0.12f)));
}

} // namespace house
