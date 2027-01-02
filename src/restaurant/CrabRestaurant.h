// ============================================================================
//  المطعم البحري والساحة (الخيار الثاني - المجتمع التخيلي - المنطقة 2)
//  Sea restaurant + plaza: dining hall, cashier, kitchen, manager office, outdoor square.
//
//  AI disclosure: this file and CrabRestaurant.cpp were generated with the
//  help of an AI assistant (Claude).
// ============================================================================
#pragma once
#include <glad/glad.h>   // must come before anything that includes GLFW
#include <memory>
#include <vector>
#include <glm/glm.hpp>
#include "core/Camera.h"      // Box
#include "core/Shader.h"
#include "amusement/engine/RenderQueue.h"
#include "amusement/engine/Shapes.h"
#include "amusement/engine/SurfaceTexture.h"

namespace restaurant {

class RestaurantScene;   // the object tree (defined in the .cpp)

// Facade of the zone, used the same way as amusement::AmusementPark.
class CrabRestaurant {
public:
    // position: zone origin in the world. yawRadians: a multiple of 90 degrees.
    // Local +Z is the front (plaza and entrance). Needs a live OpenGL context.
    CrabRestaurant(const glm::vec3& position, float yawRadians);
    ~CrabRestaurant();

    void update(float deltaTime, const glm::vec3& playerPosition);
    void drawSolid(const Shader& shader) const;
    void drawTransparent(const Shader& shader) const;   // glass, bubbles

    std::vector<Box> solids() const;    // fixed walls and furniture
    std::vector<Box> movers() const;    // doors, call every frame
    const std::vector<glm::vec3>& lightPositions() const { return m_lights; }

    // F key: opens/closes a door, uses the fridge / grill / register / safe,
    // or sits on the nearest chair. While seated, F stands up again.
    void interact(Camera& camera);
    bool seated() const { return m_seated; }   // main.cpp stops walking while true

private:
    glm::mat4 m_place;
    amusement::ShapeLibrary m_lib;
    amusement::TextureSet m_textures;
    std::unique_ptr<RestaurantScene> m_scene;
    amusement::RenderQueue m_queue;
    std::vector<glm::vec3> m_lights;
    bool m_seated = false;
    glm::vec3 m_standPosition{0.0f};      // where the player was before sitting
};

} // namespace restaurant
