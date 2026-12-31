#include "house/parts/Windows.h"
#include <glm/gtc/matrix_transform.hpp>
#include "house/core/HouseConfig.h"
#include "house/geometry/ProceduralMeshes.h"

namespace house {

Windows::Windows() {
    for (float a : kWindowAngles)
        m_windows.push_back({geometry::makeWindowReveal(a), geometry::makeWindowTrim(a, 1.0f, 0.13f),
                             geometry::makeWindowTrim(a, kInnerScale, 0.12f), geometry::makeWindowPane(a)});
}

void Windows::draw(HouseCanvas& canvas) const {
    const amusement::Material frame = amusement::metal({0.3f, 0.45f, 0.55f}, 0.5f, 48.0f);
    const amusement::Material cream = amusement::solid({0.93f, 0.85f, 0.66f});
    amusement::Material glass = amusement::glass({0.52f, 0.82f, 0.94f}, 0.20f);
    glass.specular = 0.85f;
    glass.shininess = 120.0f;

    for (int i = 0; i < kWindowCount; ++i) {
        const Meshes& w = m_windows[i];
        canvas.submit(w.reveal, cream, canvas.place());
        canvas.submit(w.outerTrim, frame, canvas.place());
        canvas.submit(w.innerTrim, cream, canvas.place());
        canvas.submit(w.pane, glass, canvas.place());

        // cross bars
        const float a = kWindowAngles[i], r = shellRadius(kWindowY) * (1.0f + kInnerScale) * 0.5f;
        const glm::mat4 at = glm::rotate(glm::translate(canvas.place(), around(a, r, kWindowY)), -a, glm::vec3(0, 1, 0));
        canvas.submit(*canvas.lib().cylinder, frame, glm::scale(at, glm::vec3(0.07f, 2 * kWindowR, 0.07f)));
        canvas.submit(*canvas.lib().cylinder, frame,
                      glm::scale(glm::rotate(at, kPi * 0.5f, glm::vec3(0, 0, 1)), glm::vec3(0.07f, 2 * kWindowR, 0.07f)));
    }
}

} // namespace house
