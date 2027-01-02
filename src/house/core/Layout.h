#pragma once
#include <vector>
#include <glm/glm.hpp>

// Static, solid boxes of the floor plan. Rooms draw them, collision reads them.
namespace house::layout {

struct Block { glm::vec3 center, size; };

inline const Block kPartitionLeft  {{-3.95f, 1.5f, 0.8f},  {4.7f, 3.0f, 0.25f}};
inline const Block kPartitionRight {{ 3.95f, 1.5f, 0.8f},  {4.7f, 3.0f, 0.25f}};
inline const Block kPartitionBack  {{ 0.0f, 1.5f, 4.65f},  {0.25f, 3.0f, 3.3f}};
inline const Block kSofaSeat       {{-4.3f, 0.35f, -2.2f}, {1.1f, 0.7f, 2.6f}};
inline const Block kSofaBack       {{-4.75f, 0.95f, -2.2f},{0.25f, 0.6f, 2.6f}};
inline const Block kTvCabinet      {{ 4.5f, 0.4f, -2.2f},  {0.7f, 0.8f, 2.0f}};
inline const Block kKitchenCounter {{ 2.3f, 0.55f, 4.7f},  {2.4f, 1.1f, 0.8f}};
inline const Block kFridge         {{ 4.5f, 1.2f, 2.4f},   {1.0f, 2.4f, 1.0f}};
inline const Block kBed            {{-3.3f, 0.35f, 3.6f},  {1.7f, 0.7f, 2.8f}};
inline const Block kWardrobe       {{-5.0f, 1.2f, 2.0f},   {0.8f, 2.4f, 1.4f}};

inline const std::vector<Block>& solidBlocks() {
    static const std::vector<Block> blocks = {kPartitionLeft, kPartitionRight, kPartitionBack, kSofaSeat, kSofaBack,
                                              kTvCabinet, kKitchenCounter, kFridge, kBed, kWardrobe};
    return blocks;
}

} // namespace house::layout
