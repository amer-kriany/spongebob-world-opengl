#include "house/parts/Garden.h"
#include <glm/gtc/matrix_transform.hpp>
#include "house/core/HouseConfig.h"
#include "house/core/Layout.h"
#include "house/core/Materials.h"

using amusement::Material;
using amusement::TextureId;

namespace house {

void drawGarden(HouseCanvas& canvas, float time) {
    const Material stone = amusement::textured({0.75f, 0.72f, 0.65f}, TextureId::Stone);
    const Material wood = amusement::textured({0.8f, 0.55f, 0.3f}, TextureId::Wood);

    for (int i = 0; i < 9; ++i)                                  // stepping stones, up to the gate
        canvas.shape(canvas.lib().cylinder, {(i % 2 ? 0.2f : -0.2f), 0.04f, -8.6f - i}, {1.3f, 0.08f, 0.8f}, stone);

    auto fence = [&](glm::vec3 a, glm::vec3 b) {
        const int n = std::max(1, static_cast<int>(glm::distance(a, b)));
        for (int i = 0; i <= n; ++i)
            canvas.box(glm::mix(a, b, float(i) / n) + glm::vec3(0, 0.6f, 0), {0.16f, 1.2f, 0.16f}, wood);
        const glm::vec3 size = glm::abs(b - a) + glm::vec3(0.08f, 0.1f, 0.08f);
        for (float y : {0.45f, 0.95f}) canvas.box((a + b) * 0.5f + glm::vec3(0, y, 0), size, wood);
    };
    fence({-13.0f, 0, -17.0f}, {-1.3f, 0, -17.0f});
    fence({1.3f, 0, -17.0f}, {13.0f, 0, -17.0f});
    fence({-13.0f, 0, -17.0f}, {-13.0f, 0, 12.5f});
    fence({13.0f, 0, -17.0f}, {13.0f, 0, 12.5f});
    fence({-13.0f, 0, 12.5f}, {13.0f, 0, 12.5f});

    // A small decorative shell fountain gives the expanded lawn a focal point.
    canvas.shape(canvas.lib().cylinder, {6.2f, 0.18f, 7.2f}, {2.0f, 0.32f, 2.0f},
          amusement::textured({0.55f, 0.68f, 0.72f}, TextureId::Stone));
    canvas.shape(canvas.lib().cylinder, {6.2f, 0.43f, 7.2f}, {1.35f, 0.18f, 1.35f},
          amusement::metal({0.28f, 0.55f, 0.62f}, 0.55f, 60.0f));
    canvas.shape(canvas.lib().sphere, {6.2f, 0.88f, 7.2f}, {0.36f, 0.72f, 0.36f},
          amusement::glass({0.35f, 0.82f, 0.95f}, 0.24f));
    for (int jet = 0; jet < 4; ++jet) {
        const float a = jet * 1.5707963f;
        canvas.shape(canvas.lib().cylinder, {6.2f + 0.62f * std::cos(a), 0.70f, 7.2f + 0.62f * std::sin(a)},
              {0.07f, 0.48f, 0.07f}, amusement::light({0.35f, 0.78f, 0.95f}));
    }

    // rocks and shells
    const glm::vec2 spots[] = {{-7.5f, -11}, {6.8f, -10}, {8.8f, -5}, {-9, -3}, {9, 4}, {-8.5f, 6}};
    int i = 0;
    for (glm::vec2 p : spots) {
        canvas.shape(canvas.lib().sphere, {p.x, 0.25f, p.y}, {1.2f, 0.7f, 0.9f}, stone, {0.0f, float(i), 0.0f});
        canvas.shape(canvas.lib().cone, {p.x + 1.0f, 0.18f, p.y + 0.6f}, {0.55f, 0.55f, 0.2f},
              amusement::solid({1.0f, 0.65f, 0.7f}), {1.2f, float(i++), 0.0f});
    }

    // seaweed: a chain of segments, each one leaning a little more than the one below
    const glm::vec2 weeds[] = {{-6, -12.5f}, {-4, -12}, {4.5f, -12.3f}, {8.5f, -11.5f}, {-9, -8}, {9.2f, 0},
                               {-9.3f, 2}, {6, 8}, {-5, 8.3f}};
    float phase = 0.0f;
    for (glm::vec2 p : weeds) {
        glm::mat4 joint = glm::translate(canvas.place(), glm::vec3(p.x, 0.0f, p.y));
        phase += 1.7f;
        for (int k = 0; k < 5; ++k) {
            joint = glm::rotate(joint, 0.12f * std::sin(time * 1.5f + phase + k * 0.6f), glm::vec3(0, 0, 1));
            canvas.submit(*canvas.lib().sphere, amusement::solid({0.1f, 0.5f + 0.06f * k, 0.3f}),
                           glm::scale(glm::translate(joint, glm::vec3(0, 0.25f, 0)), glm::vec3(0.28f, 0.65f, 0.14f)));
            joint = glm::translate(joint, glm::vec3(0.0f, 0.5f, 0.0f));
        }
    }
}

} // namespace house
