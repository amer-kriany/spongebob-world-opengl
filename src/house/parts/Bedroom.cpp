#include "house/parts/Bedroom.h"
#include "house/core/HouseConfig.h"
#include "house/core/Layout.h"
#include "house/core/Materials.h"

using amusement::Material;
using amusement::TextureId;

namespace house {

void drawBedroom(HouseCanvas& canvas) {
    const Material wood = materials::wood(), darkWood = materials::darkWood(), gold = materials::gold();
    const Material fabricBlue = materials::fabricBlue(), fabricCream = materials::fabricCream();
    for (const layout::Block* b : {&layout::kBed, &layout::kWardrobe}) canvas.box(b->center, b->size, darkWood);

    // Bedroom: distinct woven blanket, pillow, stitched seams, headboard and bedside drawers.
    canvas.box({-3.3f, 0.8f, 3.5f}, {1.6f, 0.2f, 2.5f}, fabricBlue);
    canvas.box({-3.3f, 0.95f, 4.6f}, {1.1f, 0.2f, 0.5f}, fabricCream);
    canvas.box({-3.3f, 1.15f, 5.0f}, {1.9f, 1.25f, 0.16f}, darkWood);
    for (float z : {2.85f, 3.15f, 3.45f})
        canvas.box({-3.3f, 0.91f, z}, {1.52f, 0.018f, 0.035f}, amusement::solid({0.82f,0.88f,0.96f}));
    canvas.box({-4.75f, 0.48f, 3.8f}, {0.85f, 0.9f, 0.9f}, darkWood);
    canvas.box({-4.75f, 0.95f, 3.8f}, {0.9f, 0.08f, 0.95f}, wood);
    canvas.box({-4.75f, 0.82f, 3.30f}, {0.65f, 0.035f, 0.035f}, gold);
}

} // namespace house
