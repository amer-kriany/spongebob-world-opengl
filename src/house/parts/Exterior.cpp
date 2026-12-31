
#include "house/parts/Exterior.h"

#include <glm/gtc/matrix_transform.hpp>

#include "house/core/HouseConfig.h"
#include "house/core/Layout.h"
#include "house/core/Materials.h"

using amusement::Material;
using amusement::TextureId;

namespace house {

void drawExterior(HouseCanvas& canvas) {
    const Material frame =
        amusement::metal({0.3f, 0.45f, 0.55f}, 0.5f, 48.0f);

    Material stone =
        amusement::textured({0.5f, 0.58f, 0.65f}, TextureId::Stone);

    stone.roughness = 0.88f;

    // Door frame as a short porch.
    for (float x : {-1.33f, 1.33f}) {
        canvas.box(
            {x, 1.6f, -7.05f},
            {0.25f, 3.2f, 2.1f},
            frame
        );
    }

    // Keep the top beam above the door.
    canvas.box(
        {0.0f, 3.33f, -7.05f},
        {2.9f, 0.26f, 2.1f},
        frame
    );

    canvas.box(
        {0.0f, 0.03f, -7.1f},
        {2.4f, 0.06f, 2.0f},
        stone
    );

    // Chimney.
    canvas.shape(
        canvas.lib().cylinder,
        {2.6f, 11.35f, 0.8f},
        {0.82f, 1.7f, 0.82f},
        stone
    );

    canvas.shape(
        canvas.lib().cylinder,
        {2.6f, 12.18f, 0.8f},
        {1.12f, 0.22f, 1.12f},
        frame
    );

    canvas.shape(
        canvas.lib().cylinder,
        {2.6f, 12.30f, 0.8f},
        {0.72f, 0.08f, 0.72f},
        amusement::solid({0.16f, 0.19f, 0.22f})
    );

    // Leaf crown: three rings of long flat cones.
    for (int ring = 0; ring < 3; ++ring) {
        const int n = 9 - ring * 2;

        for (int i = 0; i < n; ++i) {
            const float a =
                2.0f * kPi * i / n + ring * 0.35f;

            const float tilt = 1.0f - 0.35f * ring;
            const float len = 3.8f + 0.6f * ring;

            glm::mat4 m = glm::translate(
                canvas.place(),
                glm::vec3(0.0f, kShellTop, 0.0f)
            );

            m = glm::rotate(m, a, glm::vec3(0, 1, 0));
            m = glm::rotate(m, tilt, glm::vec3(1, 0, 0));

            m = glm::scale(
                glm::translate(
                    m,
                    glm::vec3(0.0f, len * 0.5f, 0.0f)
                ),
                glm::vec3(1.3f, len, 0.35f)
            );

            canvas.submit(
                *canvas.lib().cone,
                amusement::solid({
                    0.12f,
                    0.45f + 0.1f * ring,
                    0.15f
                }),
                m
            );
        }
    }
}

} // namespace house
