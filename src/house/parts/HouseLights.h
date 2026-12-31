#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "core/Shader.h"
#include "house/core/HouseCanvas.h"

namespace house {

// The only light sources of the house: where they are, how they look, and what the shader gets.
class HouseLights {
public:
    void draw(HouseCanvas& canvas) const;
    void upload(const Shader& shader, glm::vec3 origin) const;

private:
    // main ceiling lamp + living room, kitchen, bedroom
    std::vector<glm::vec3> m_room = {{0.0f, 5.3f, 0.0f}, {-3.8f, 2.3f, -4.0f}, {5.35f, 2.8f, 5.25f}, {-1.3f, 1.8f, 5.3f}};
    // on the fence: four corners + the middle of both sides
    std::vector<glm::vec3> m_projectors = {{-12.65f, 1.05f, -16.65f}, {12.65f, 1.05f, -16.65f}, {-12.65f, 1.05f, 12.15f},
                                           {12.65f, 1.05f, 12.15f}, {-12.65f, 1.05f, -2.25f}, {12.65f, 1.05f, -2.25f}};
    // two beside the door, two on the gate posts, six along the path
    std::vector<glm::vec3> m_lanterns = {{-1.7f, 2.45f, -8.3f}, {1.7f, 2.45f, -8.3f}, {-1.5f, 2.05f, -17.0f},
                                         {1.5f, 2.05f, -17.0f}, {-1.1f, 0.58f, -10.0f}, {1.1f, 0.58f, -10.0f},
                                         {-1.1f, 0.58f, -12.5f}, {1.1f, 0.58f, -12.5f}, {-1.1f, 0.58f, -15.0f},
                                         {1.1f, 0.58f, -15.0f}};
};

} // namespace house
