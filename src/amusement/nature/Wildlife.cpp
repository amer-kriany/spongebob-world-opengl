#include "amusement/nature/Wildlife.h"
#include "amusement/engine/Random.h"
#include "amusement/nature/SeaLife.h"

namespace amusement {
namespace {
    constexpr int kFishCount = 14;
    constexpr float kOrbitRadius = 8.0f;
    constexpr float kMinHeight = 9.0f;
    constexpr float kMaxHeight = 13.0f;
}

Wildlife::Wildlife(const ShapeLibrary& lib, unsigned seed)
{
    Random rng(seed);
    SeaLife::addFishSchool(*this, lib, kFishCount, kOrbitRadius, kMinHeight, kMaxHeight, rng);

    SeaLife::addJellyfish(*this, lib, {-6.0f, 8.0f, 12.0f}, 1.2f, {1.0f, 0.5f, 0.8f});
    SeaLife::addJellyfish(*this, lib, {9.0f, 10.0f, 14.0f}, 1.5f, {0.6f, 0.5f, 1.0f});
    SeaLife::addJellyfish(*this, lib, {-14.0f, 7.0f, -12.0f}, 1.3f, {0.4f, 0.9f, 1.0f});
    SeaLife::addJellyfish(*this, lib, {15.0f, 9.0f, -10.0f}, 1.4f, {1.0f, 0.7f, 0.4f});
    SeaLife::addJellyfish(*this, lib, {0.0f, 12.0f, -8.0f}, 1.8f, {0.9f, 0.5f, 1.0f});
}

} // namespace amusement
