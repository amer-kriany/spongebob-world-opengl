#include "amusement/engine/SurfaceTexture.h"

#include <algorithm>
#include <cmath>
#include "amusement/engine/Math.h"

namespace amusement {
namespace {
    constexpr int kSize = 256;
    constexpr int kTextureCount = 10;  // Grass, Paving, Stone, Wood, Sand, Fabric, Leather, Ceramic, Plastic, Steel

    struct Rgb { float r, g, b; };

    // repeatable pseudo random number in 0..1 for an integer cell
    float noise(int x, int y, int salt)
    {
        unsigned int n = static_cast<unsigned int>(x) * 374761393u
                       + static_cast<unsigned int>(y) * 668265263u
                       + static_cast<unsigned int>(salt) * 2246822519u;
        n = (n ^ (n >> 13)) * 1274126177u;
        n ^= n >> 16;
        return static_cast<float>(n & 0xFFFFFFu) / 16777215.0f;
    }

    // sine that repeats once per unit of t (so patterns tile without seams)
    float wave(float t) { return std::sin(math::kTwoPi * t); }

    Rgb grass(int x, int y)
    {
        const float u = static_cast<float>(x) / kSize, v = static_cast<float>(y) / kSize;
        const float patches = 0.5f + 0.5f * wave(2.0f * u) * wave(3.0f * v + 0.25f);
        const float speck = noise(x, y, 1);
        const float blade = noise(x * 3, y / 5, 2) > 0.82f ? 0.16f : 0.0f;   // short bright strokes
        const float shade = 0.68f + 0.18f * patches + 0.16f * speck + blade;
        return {0.30f * shade, 0.68f * shade, 0.22f * shade};
    }

    // paving stones laid in a running bond: 1 m x 0.5 m each
    Rgb paving(int x, int y)
    {
        constexpr int w = 64, h = 32;
        const int row = y / h;
        const int xx = (x + (row % 2) * (w / 2)) % kSize;
        const int sx = xx % w, sy = y % h;
        if (sx < 2 || sy < 2) return {0.30f, 0.28f, 0.26f};          // mortar
        const float tone = 0.78f + 0.22f * noise(xx / w, row, 3);
        const float grit = 0.92f + 0.08f * noise(x, y, 4);
        const float s = tone * grit;
        return {0.76f * s, 0.73f * s, 0.66f * s};
    }

    // big bevelled blocks: 2 m x 1 m each
    Rgb stone(int x, int y)
    {
        constexpr int w = 128, h = 64;
        const int row = y / h;
        const int xx = (x + (row % 2) * (w / 2)) % kSize;
        const int sx = xx % w, sy = y % h;
        const int edge = std::min(std::min(sx, w - 1 - sx), std::min(sy, h - 1 - sy));
        if (edge < 3) return {0.32f, 0.34f, 0.38f};                  // joint
        const float bevel = edge < 8 ? 0.85f + 0.15f * (edge - 3) / 5.0f : 1.0f;
        const float tone = 0.80f + 0.20f * noise(xx / w, row, 5);
        const float grit = 0.85f + 0.15f * noise(x, y, 6);
        const float s = tone * grit * bevel;
        return {0.68f * s, 0.73f * s, 0.80f * s};
    }

    // vertical boards, 0.5 m wide, with grain
    Rgb wood(int x, int y)
    {
        constexpr int boardWidth = 32;
        const int board = x / boardWidth;
        if (x % boardWidth < 2) return {0.25f, 0.15f, 0.08f};        // gap between boards
        const float u = static_cast<float>(x) / kSize, v = static_cast<float>(y) / kSize;
        const float tone = 0.80f + 0.20f * noise(board, 0, 7);
        const float grain = 0.88f + 0.12f * wave(40.0f * u + 0.15f * wave(2.0f * v + 0.1f * board));
        const float grit = 0.94f + 0.06f * noise(x, y, 8);
        const float s = tone * grain * grit;
        return {0.66f * s, 0.45f * s, 0.24f * s};
    }

    Rgb sand(int x, int y)
    {
        const float u = static_cast<float>(x) / kSize, v = static_cast<float>(y) / kSize;
        const float ripple = 0.94f + 0.06f * wave(3.0f * u + 0.5f * wave(2.0f * v));
        const float grit = 0.86f + 0.14f * noise(x, y, 9);
        const float s = ripple * grit;
        return {0.88f * s, 0.80f * s, 0.62f * s};
    }

    // Fine woven fabric: two interlaced thread directions plus restrained fibre variation.
    Rgb fabric(int x, int y)
    {
        const float u = static_cast<float>(x) / kSize;
        const float v = static_cast<float>(y) / kSize;
        const float warp = 0.94f + 0.06f * wave(32.0f * u);
        const float weft = 0.94f + 0.06f * wave(32.0f * v + 0.35f);
        const float fibre = 0.94f + 0.06f * noise(x, y, 11);
        const float tone = warp * weft * fibre;
        return {tone, tone, tone};
    }

    Rgb leather(int x, int y)
    {
        const float u = float(x) / kSize, v = float(y) / kSize;
        const float pores = 0.94f + 0.06f * noise(x / 3, y / 3, 17);
        const float grain = 0.96f + 0.04f * wave(18.0f * u + 2.0f * wave(5.0f * v));
        const float seam = (x % 96 < 2 || y % 96 < 2) ? 0.78f : 1.0f;
        const float t = pores * grain * seam;
        return {0.48f * t, 0.24f * t, 0.12f * t};
    }

    Rgb ceramic(int x, int y)
    {
        const float speck = 0.97f + 0.03f * noise(x, y, 19);
        const float glaze = 0.98f + 0.02f * wave(float(y) / kSize * 8.0f);
        const float t = speck * glaze;
        return {0.90f * t, 0.88f * t, 0.80f * t};
    }

    Rgb plastic(int x, int y)
    {
        const float u = float(x) / kSize, v = float(y) / kSize;
        const float mould = 0.94f + 0.06f * wave(v * 48.0f);
        const float fleck = 0.97f + 0.03f * noise(x, y, 23);
        const float t = mould * fleck;
        return {0.72f * t, 0.82f * t, 0.86f * t};
    }

    Rgb steel(int x, int y)
    {
        const float u = float(x) / kSize;
        const float brushed = 0.90f + 0.10f * wave(u * 180.0f);
        const float variation = 0.96f + 0.04f * noise(x / 2, y, 29);
        const float t = brushed * variation;
        return {0.72f * t, 0.78f * t, 0.82f * t};
    }

    Rgb colorAt(TextureId kind, int x, int y)
    {
        switch (kind) {
            case TextureId::Grass:   return grass(x, y);
            case TextureId::Paving:  return paving(x, y);
            case TextureId::Stone:   return stone(x, y);
            case TextureId::Wood:    return wood(x, y);
            case TextureId::Sand:    return sand(x, y);
            case TextureId::Fabric:  return fabric(x, y);
            case TextureId::Leather: return leather(x, y);
            case TextureId::Ceramic: return ceramic(x, y);
            case TextureId::Plastic: return plastic(x, y);
            case TextureId::Steel:   return steel(x, y);
            default:                 return {1.0f, 1.0f, 1.0f};
        }
    }

    unsigned char toByte(float v) { return static_cast<unsigned char>(255.0f * std::min(1.0f, std::max(0.0f, v))); }
}

SurfaceTexture::SurfaceTexture(TextureId kind)
{
    std::vector<unsigned char> pixels(kSize * kSize * 3);
    for (int y = 0; y < kSize; ++y) {
        for (int x = 0; x < kSize; ++x) {
            const Rgb c = colorAt(kind, x, y);
            const size_t i = (static_cast<size_t>(y) * kSize + x) * 3;
            pixels[i] = toByte(c.r);
            pixels[i + 1] = toByte(c.g);
            pixels[i + 2] = toByte(c.b);
        }
    }

    glGenTextures(1, &m_id);
    glBindTexture(GL_TEXTURE_2D, m_id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, kSize, kSize, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

void SurfaceTexture::bind(int unit) const
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, m_id);
}

TextureSet::TextureSet()
{
    for (int id = 1; id <= kTextureCount; ++id)
        m_textures.emplace_back(static_cast<TextureId>(id));
}

void TextureSet::bind(TextureId id) const
{
    m_textures[static_cast<size_t>(id) - 1].bind(0);
}

} // namespace amusement
