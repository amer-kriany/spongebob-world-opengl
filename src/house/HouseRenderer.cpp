#include "house/HouseRenderer.h"
#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>
#include "amusement/engine/PixelText.h"
#include "house/core/HouseConfig.h"
#include "house/geometry/ProceduralMeshes.h"

using amusement::Material;
using amusement::TextureId;

namespace house {

HouseRenderer::HouseRenderer(const std::vector<std::string>& hintTexts)
    : m_shell(geometry::makeShell()),
      m_lawn(geometry::makeLawn()),
      m_mirror(makeCube()),
      m_blades{geometry::makeGrassBlades(0), geometry::makeGrassBlades(1), geometry::makeGrassBlades(2)} {
    for (const std::string& text : hintTexts) m_hints.push_back(amusement::makeTextMesh(text.c_str(), 1.0f, 1.0f));
}

void HouseRenderer::drawItem(const Shader& shader, const amusement::DrawItem& item) const {
    const Material& m = item.material;
    shader.set("model", item.model);
    shader.set("color", m.color);
    shader.set("alpha", m.alpha);
    shader.set("specularStrength", m.specular);
    shader.set("shininess", m.shininess);
    shader.set("roughness", m.roughness);
    shader.set("metallic", m.metallic);
    shader.set("pbrStrength", 1.0f);
    shader.setInt("glow", m.glow ? 1 : 0);
    shader.setInt("useLocalTex", m.localTexture ? 1 : 0);
    shader.setInt("useTex", m.texture == TextureId::None ? 0 : 1);
    if (m.texture != TextureId::None) m_textures.bind(m.texture);
    item.mesh->draw();
}

void HouseRenderer::resetState(const Shader& shader) {
    shader.set("alpha", 1.0f);
    shader.setInt("glow", 0);
    shader.setInt("useTex", 0);
    shader.setInt("useLocalTex", 0);
    shader.setInt("detail", 0);
    shader.setInt("smoothShell", 0);
    shader.set("specularStrength", 0.0f);
    shader.set("shininess", 32.0f);
    shader.set("roughness", 0.78f);
    shader.set("metallic", 0.0f);
    shader.set("pbrStrength", 0.0f);
}
void HouseRenderer::drawLawn(const Shader& shader, const glm::mat4& place) const {
    shader.set("model", place);
    shader.set("color", glm::vec3(0.34f, 0.60f, 0.20f));
    m_textures.bind(TextureId::Grass);
    shader.setInt("useTex", 1);
    shader.setInt("detail", 6);
    m_lawn.draw();
    shader.setInt("useTex", 0);
    const glm::vec3 greens[] = {{0.13f, 0.36f, 0.08f}, {0.19f, 0.43f, 0.10f}, {0.27f, 0.49f, 0.12f}};
    for (int i = 0; i < 3; ++i) {
        shader.set("color", greens[i]);
        m_blades[i].draw();
    }
    shader.setInt("detail", 0);
}

// outer pineapple skin and inner wall; the door and window holes are cut per pixel
void HouseRenderer::drawShell(const Shader& shader, const glm::mat4& place) const {
    shader.setInt("smoothShell", 1);
    shader.setInt("shellCut", 1);
    shader.set("pbrStrength", 1.0f);
    shader.set("roughness", 0.64f);

    shader.setInt("detail", 5);                       // procedural pineapple skin
    shader.set("shellScale", 1.0f);
    shader.set("model", place);
    shader.set("color", glm::vec3(1.0f, 0.72f, 0.08f));
    m_shell.draw();

    shader.setInt("detail", 7);                       // plaster wall with wood panelling
    shader.set("shellScale", kInnerScale);
    shader.set("model", glm::scale(place, glm::vec3(kInnerScale, 1.0f, kInnerScale)));
    shader.set("color", glm::vec3(0.46f, 0.70f, 0.72f));
    m_shell.draw();

    shader.setInt("detail", 0);
    shader.setInt("shellCut", 0);
    shader.setInt("smoothShell", 0);
}

void HouseRenderer::drawSolid(const Shader& shader, const HouseCanvas& canvas) const {
    shader.set("waves", 0.0f);
    resetState(shader);
    shader.setInt("houseScene", 1);

    // the shader cuts the openings from the same numbers the meshes are built with
    for (int i = 0; i < kWindowCount; ++i)
        shader.set(("windowAngle[" + std::to_string(i) + "]").c_str(), kWindowAngles[i]);
    shader.set("windowY", kWindowY);
    shader.set("windowRadius", kWindowR);
    shader.set("doorHalfWidth", kDoorHalfWidth);
    shader.set("doorTop", kDoorTop);

    drawLawn(shader, canvas.place());
    drawShell(shader, canvas.place());
    for (const amusement::DrawItem& item : canvas.queue().opaque()) drawItem(shader, item);

    resetState(shader);
    shader.setInt("houseScene", 0);
}

void HouseRenderer::drawTransparent(const Shader& shader, const HouseCanvas& canvas, glm::vec3 eye) const {
    // back to front, so that glass blends correctly over glass behind it
    std::vector<amusement::DrawItem> items = canvas.queue().transparent();
    std::sort(items.begin(), items.end(), [&](const amusement::DrawItem& a, const amusement::DrawItem& b) {
        return glm::distance(eye, glm::vec3(a.model[3])) > glm::distance(eye, glm::vec3(b.model[3]));
    });
    glDepthMask(GL_FALSE);
    shader.setInt("houseScene", 1);
    for (const amusement::DrawItem& item : items) drawItem(shader, item);
    glDepthMask(GL_TRUE);
    shader.setInt("houseScene", 0);
    resetState(shader);
}

void HouseRenderer::drawMirror(const Shader& shader, glm::vec3 center) const {
    shader.set("model", glm::scale(glm::translate(glm::mat4(1.0f), center), glm::vec3(0.02f, 1.9f, 1.4f)));
    shader.set("color", glm::vec3(0.6f, 0.7f, 0.75f));
    m_mirror.draw();
}

// screen-space text: identity camera, so coordinates are -1..1 on the screen
void HouseRenderer::drawHint(const Shader& shader, float aspect, int hint) const {
    glDisable(GL_DEPTH_TEST);
    shader.set("viewProj", glm::mat4(1.0f));
    shader.set("waves", 0.0f);
    shader.setInt("glow", 1);
    const glm::mat4 at = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -0.75f, 0.0f));
    shader.set("model", glm::scale(at, glm::vec3(0.012f / aspect, 0.012f, 0.0001f)));
    shader.set("color", glm::vec3(1.0f, 0.95f, 0.4f));
    m_hints[hint].draw();
    shader.setInt("glow", 0);
    glEnable(GL_DEPTH_TEST);
}

} // namespace house
