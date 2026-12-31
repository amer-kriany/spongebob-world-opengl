#include "house/geometry/ProceduralMeshes.h"
#include <algorithm>
#include <vector>
#include "house/core/HouseConfig.h"

namespace house::geometry {

namespace {
    // yard limits (a little past the fence, so no sand shows around it)
    constexpr float kLawnX = 15.0f, kLawnZ0 = -19.0f, kLawnZ1 = 14.5f;
    constexpr float kLawnHole = 6.33f;   // just outside the inner wall: grass can never show indoors

}

    // flat lawn: rays from the house wall out to the rectangle border
    Mesh makeLawn() {
        const int n = 256;
        std::vector<glm::vec3> p;
        auto inner = [](float a) { return around(a, kLawnHole, 0.03f); };
        auto outer = [](float a) {
            const float dx = std::sin(a), dz = -std::cos(a);
            float t = 100.0f;
            if (std::fabs(dx) > 1e-4f) t = std::min(t, kLawnX / std::fabs(dx));
            if (dz > 1e-4f) t = std::min(t, kLawnZ1 / dz);
            if (dz < -1e-4f) t = std::min(t, kLawnZ0 / dz);
            return glm::vec3(dx * t, 0.03f, dz * t);
        };
        // the four corners, so the rectangle is filled exactly
        std::vector<float> angles;
        for (int i = 0; i <= n; ++i) angles.push_back(2.0f * kPi * i / n);
        for (float x : {-kLawnX, kLawnX})
            for (float z : {kLawnZ0, kLawnZ1}) {
                float a = std::atan2(x, -z);
                angles.push_back(a < 0.0f ? a + 2.0f * kPi : a);
            }
        std::sort(angles.begin(), angles.end());
        for (std::size_t i = 0; i + 1 < angles.size(); ++i) {
            const float a = angles[i], b = angles[i + 1];
            p.insert(p.end(), {inner(a), outer(a), inner(b), inner(b), outer(a), outer(b)});
        }
        return Mesh(p);
    }

namespace {
    float random01(int x, int z, int salt) {
        unsigned n = unsigned(x) * 374761393u + unsigned(z) * 668265263u + unsigned(salt) * 2246822519u;
        n = (n ^ (n >> 13)) * 1274126177u;
        return float((n ^ (n >> 16)) & 0xFFFFu) / 65535.0f;
    }

}

    Mesh makeGrassBlades(int shade) {
        const float cell = 0.21f;
        std::vector<glm::vec3> p;
        for (int i = 0; i * cell < 2 * kLawnX; ++i)
            for (int k = 0; k * cell < kLawnZ1 - kLawnZ0; ++k) {
                if (int(random01(i, k, 7) * 2.999f) != shade) continue;
                const float x = -kLawnX + (i + random01(i, k, 1)) * cell;
                const float z = kLawnZ0 + (k + random01(i, k, 2)) * cell;
                if (std::hypot(x, z) < 6.75f) continue;                         // house footprint
                if (std::fabs(x) < 1.45f && z < -5.8f && z > -8.2f) continue;   // porch
                if (std::fabs(x) < 0.85f && z <= -8.2f && z > -17.0f) continue; // stone path
                if (std::hypot(x - 6.2f, z - 7.2f) < 1.1f) continue;            // fountain
                const float h = 0.10f + 0.17f * random01(i, k, 3);
                for (int b = 0; b < 3; ++b) {
                    const float a = 6.2831853f * (random01(i, k, 4) + b / 3.0f);
                    const glm::vec3 side(0.022f * std::cos(a), 0.0f, 0.022f * std::sin(a));
                    const glm::vec3 root(x, 0.03f, z);
                    const glm::vec3 tip = root + glm::vec3(-side.z * 3.0f, h, side.x * 3.0f);
                    p.insert(p.end(), {root - side, root + side, tip});
                }
            }
        return Mesh(p);
    }

} // namespace house::geometry
