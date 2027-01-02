#include "house/parts/Decor.h"
#include <glm/gtc/matrix_transform.hpp>
#include "house/core/HouseConfig.h"
#include "house/core/Layout.h"
#include "house/core/Materials.h"

#include "house/parts/Mirror.h"

using amusement::Material;
using amusement::TextureId;

namespace house {

void drawDecor(HouseCanvas& canvas) {
    const Material wood = amusement::texturedLocal({0.50f, 0.30f, 0.16f}, TextureId::Wood);
    const Material brass = amusement::metal({0.92f, 0.70f, 0.30f}, 0.8f, 80.0f);
    const Material gold = materials::gold();
    const Material curtain = amusement::texturedLocal({0.78f, 0.20f, 0.16f}, TextureId::Fabric);
    const Material leaf = amusement::solid({0.16f, 0.48f, 0.18f});
    auto on = [&](const glm::mat4& base, const amusement::MeshPtr& mesh, glm::vec3 c, glm::vec3 size,
                  const Material& m) { canvas.submit(*mesh, m, glm::scale(glm::translate(base, c), size)); };
    auto wallAt = [&](float angle, float radius, float y) {
        return glm::rotate(glm::translate(canvas.place(), around(angle, radius, y)), -angle, glm::vec3(0, 1, 0));
    };

    // floor, ceiling and partitions
    canvas.shape(canvas.lib().cylinder, {0.0f, 0.02f, 0.0f}, {2 * shellRadius(0), 0.04f, 2 * shellRadius(0)}, materials::wood());
    canvas.shape(canvas.lib().cylinder, {0.0f, 6.05f, 0.0f}, {15.2f, 0.1f, 15.2f}, amusement::solid({0.86f, 0.80f, 0.68f}));
    for (const layout::Block* b : {&layout::kPartitionLeft, &layout::kPartitionRight, &layout::kPartitionBack})
        canvas.box(b->center, b->size, materials::wallPaint());

    const float innerR = shellRadius(kWindowY) * kInnerScale, outerR = shellRadius(kWindowY);
    const glm::vec3 flowers[] = {{1.0f, 0.35f, 0.45f}, {1.0f, 0.85f, 0.2f}, {0.75f, 0.5f, 1.0f}};
    for (float a : kWindowAngles) {
        const glm::mat4 in = wallAt(a, innerR - 0.58f, kWindowY);     // curtains and rod
        for (float x : {-1.25f, 1.25f})
            for (int fold = -1; fold <= 1; ++fold)
                on(in, canvas.lib().cylinder, {x + fold * 0.14f, -0.12f, fold == 0 ? 0.05f : 0.0f}, {0.19f, 2.35f, 0.12f}, curtain);
        on(in, canvas.lib().cube, {0.0f, 1.12f, 0.05f}, {3.2f, 0.07f, 0.07f}, brass);
        const glm::mat4 out = wallAt(a, outerR + 0.02f, kWindowY);    // flower box (local -z = outdoors)
        on(out, canvas.lib().cube, {0.0f, -1.22f, -0.22f}, {1.7f, 0.28f, 0.42f}, wood);
        for (int i = 0; i < 9; ++i) {
            const float x = -0.72f + i * 0.18f;
            on(out, canvas.lib().sphere, {x, -1.02f, -0.24f}, {0.26f, 0.2f, 0.26f}, leaf);
            on(out, canvas.lib().sphere, {x, -0.90f, -0.30f + 0.08f * (i % 2)}, glm::vec3(0.12f),
               amusement::solid(flowers[i % 3]));
        }
    }
    // paintings between the windows
    int n = 0;
    for (float a : {1.35f, -1.35f, 2.52f, -2.52f}) {
        const glm::mat4 at = wallAt(a, shellRadius(2.7f) * kInnerScale - 0.18f, 2.7f);
        on(at, canvas.lib().cube, {0, 0, 0}, {1.35f, 1.0f, 0.08f}, brass);
        on(at, canvas.lib().cube, {0, 0, 0.05f}, {1.18f, 0.84f, 0.03f}, amusement::solid({0.10f, 0.35f, 0.55f}));
        on(at, canvas.lib().cube, {0, -0.27f, 0.07f}, {1.18f, 0.30f, 0.02f}, amusement::solid({0.85f, 0.68f, 0.40f}));
        on(at, canvas.lib().sphere, {(n++ % 2) ? 0.28f : -0.28f, 0.14f, 0.07f}, {0.28f, 0.28f, 0.03f},
           amusement::solid({1.0f, 0.62f, 0.22f}));
    }

    // wooden ceiling beams
    for (float x : {-3.6f, -1.2f, 1.2f, 3.6f}) canvas.box({x, 5.88f, 0.0f}, {0.24f, 0.22f, 12.6f}, wood);

    // Mirror frame (the glass itself is drawn by drawMirror).
    for (float z : {3.45f, 4.95f}) canvas.box({kMirrorX, 1.6f, z}, {0.08f, 2.1f, 0.1f}, gold);
    for (float y : {0.6f, 2.6f}) canvas.box({kMirrorX, y, 4.2f}, {0.08f, 0.1f, 1.6f}, gold);
}

} // namespace house
