#include "amusement/AmusementPark.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include "physics/Solids.h"   // localBox()

namespace amusement {
namespace {
    // Draws every item with the world's shader uniforms; repeated state is not set twice.
    void drawItems(const std::vector<DrawItem>& items, const Shader& shader, const TextureSet& textures)
    {
        float lastAlpha = -1.0f;
        int lastGlow = -1;
        int lastTexture = -1;
        int lastLocalTexture = -1;
        float lastSpecular = -1.0f;
        float lastShininess = -1.0f;

        for (const DrawItem& item : items) {
            shader.set("model", item.model);
            shader.set("color", item.material.color);

            if (item.material.specular != lastSpecular) {
                shader.set("specularStrength", item.material.specular);
                lastSpecular = item.material.specular;
            }
            if (item.material.shininess != lastShininess) {
                shader.set("shininess", item.material.shininess);
                lastShininess = item.material.shininess;
            }
            if (item.material.alpha != lastAlpha) {
                shader.set("alpha", item.material.alpha);
                lastAlpha = item.material.alpha;
            }
            const int glow = item.material.glow ? 1 : 0;
            if (glow != lastGlow) {
                shader.setInt("glow", glow);
                lastGlow = glow;
            }
            const int texture = static_cast<int>(item.material.texture);
            if (texture != lastTexture) {
                if (item.material.texture == TextureId::None) {
                    shader.setInt("useTex", 0);
                } else {
                    textures.bind(item.material.texture);
                    shader.setInt("useTex", 1);
                }
                lastTexture = texture;
            }
            const int localTexture = item.material.localTexture ? 1 : 0;
            if (localTexture != lastLocalTexture) {
                shader.setInt("useLocalTex", localTexture);
                lastLocalTexture = localTexture;
            }
            item.mesh->draw();
        }

        // leave the shader the way the world expects it
        shader.set("alpha", 1.0f);
        shader.setInt("glow", 0);
        shader.setInt("useTex", 0);
        shader.setInt("useLocalTex", 0);
        shader.set("specularStrength", 0.0f);
        shader.set("shininess", 32.0f);
    }

    // Oriented boxes: each one lives in the zone space, moved to its centre and turned by its yaw.
    std::vector<Box> toBoxes(const std::vector<Collider>& colliders, const glm::mat4& place)
    {
        std::vector<Box> boxes;
        for (const Collider& c : colliders) {
            const glm::mat4 space = glm::rotate(glm::translate(place, c.center), c.yaw, glm::vec3(0.0f, 1.0f, 0.0f));
            boxes.push_back(localBox(space, glm::vec3(0.0f), c.size));
        }
        return boxes;
    }
}

AmusementPark::AmusementPark(const glm::vec3& position, float yawRadians)
    : m_place(glm::rotate(glm::translate(glm::mat4(1.0f), position), yawRadians, glm::vec3(0.0f, 1.0f, 0.0f))),
      m_lib(ShapeLibrary::create()),
      m_textures(),
      m_zone(std::make_unique<AmusementZone>(m_lib))
{
    for (const glm::vec3& local : m_zone->lightPositions())
        m_lightPositions.emplace_back(m_place * glm::vec4(local, 1.0f));
    m_zone->draw(m_queue, m_place);   // so the first frame is not empty
}

void AmusementPark::update(float deltaTime)
{
    m_zone->update(deltaTime);

    // one walk through the tree per frame: world matrices are computed once
    m_queue.clear();
    m_zone->draw(m_queue, m_place);
}

void AmusementPark::drawSolid(const Shader& shader) const
{
    shader.set("waves", 0.0f);
    drawItems(m_queue.opaque(), shader, m_textures);
}

void AmusementPark::drawTransparent(const Shader& shader) const
{
    shader.set("waves", 0.0f);
    glDepthMask(GL_FALSE);
    drawItems(m_queue.transparent(), shader, m_textures);
    glDepthMask(GL_TRUE);
}

std::vector<Box> AmusementPark::solids() const
{
    return toBoxes(m_zone->colliders(), m_place);
}

std::vector<Box> AmusementPark::movers() const
{
    return toBoxes(m_zone->dynamicColliders(), m_place);
}

void AmusementPark::interact(const glm::vec3& worldPosition)
{
    const glm::vec3 local = glm::vec3(glm::inverse(m_place) * glm::vec4(worldPosition, 1.0f));
    m_zone->interact(local);
}

} // namespace amusement
