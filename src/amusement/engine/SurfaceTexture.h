#pragma once
#include <vector>
#include <glad/glad.h>
#include "amusement/engine/Material.h"

namespace amusement {

// A small repeating picture made by code (256 x 256) and stored on the GPU.
// Like the world's Mesh and Texture, the GPU object lives until the process ends.
class SurfaceTexture {
public:
    explicit SurfaceTexture(TextureId kind);
    void bind(int unit) const;

private:
    GLuint m_id = 0;
};

// Every texture the park uses, created once.
class TextureSet {
public:
    TextureSet();
    void bind(TextureId id) const;   // binds to unit 0 (the shader reads unit 0)

private:
    std::vector<SurfaceTexture> m_textures;   // index = id - 1
};

} // namespace amusement
