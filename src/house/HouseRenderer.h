#pragma once
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include "amusement/engine/RenderQueue.h"
#include "amusement/engine/SurfaceTexture.h"
#include "core/Shader.h"
#include "house/core/HouseCanvas.h"

namespace house {

// All OpenGL state of the house: static meshes, textures and the draw passes.
class HouseRenderer {
public:
    explicit HouseRenderer(const std::vector<std::string>& hintTexts);

    void drawSolid(const Shader& shader, const HouseCanvas& canvas) const;
    void drawTransparent(const Shader& shader, const HouseCanvas& canvas, glm::vec3 eye) const;
    void drawMirror(const Shader& shader, glm::vec3 center) const;
    void drawHint(const Shader& shader, float aspect, int hint) const;

private:
    amusement::TextureSet m_textures;
    Mesh m_shell, m_lawn, m_mirror;
    Mesh m_blades[3];
    std::vector<Mesh> m_hints;

    void drawLawn(const Shader& shader, const glm::mat4& place) const;
    void drawShell(const Shader& shader, const glm::mat4& place) const;
    void drawItem(const Shader& shader, const amusement::DrawItem& item) const;
    static void resetState(const Shader& shader);
};

} // namespace house
