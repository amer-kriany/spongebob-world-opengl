#pragma once
#include <glad/glad.h>   // must come before anything that includes GLFW
#include <memory>
#include <vector>
#include <glm/glm.hpp>
#include "core/Camera.h"      // Box
#include "core/Shader.h"
#include "amusement/AmusementZone.h"
#include "amusement/engine/RenderQueue.h"
#include "amusement/engine/Shapes.h"
#include "amusement/engine/SurfaceTexture.h"

namespace amusement {

// Facade of the whole zone: build it once, then call update() and the two draw functions
// every frame. Everything is drawn through the world's own Shader and Mesh.
class AmusementPark {
public:
    // position: where the zone origin goes in the world.
    // yawRadians: rotation around Y. Keep it a multiple of 90 degrees: the world's shader projects
    // textures from world space, so only then do paving lines run along the paths.
    // Needs a live OpenGL context (it creates meshes and textures).
    AmusementPark(const glm::vec3& position, float yawRadians);

    void update(float deltaTime);

    void drawSolid(const Shader& shader) const;

    // See-through things (jellyfish, fountain water). Call after all solid things.
    void drawTransparent(const Shader& shader) const;

    // Invisible walls for the world camera.
    std::vector<Box> solids() const;    // never move: add once to camera.solids
    std::vector<Box> movers() const;    // change every frame (doors): add to camera.movers each frame
    const std::vector<glm::vec3>& lightPositions() const { return m_lightPositions; }

    // The player pressed the interact key at this world position: opens/closes the nearest door in reach.
    void interact(const glm::vec3& worldPosition);

private:
    glm::mat4 m_place;
    ShapeLibrary m_lib;
    TextureSet m_textures;
    std::unique_ptr<AmusementZone> m_zone;
    RenderQueue m_queue;
    std::vector<glm::vec3> m_lightPositions;
};

} // namespace amusement
