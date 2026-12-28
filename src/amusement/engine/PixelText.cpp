#include "amusement/engine/PixelText.h"

#include <cctype>
#include <vector>

namespace amusement {
namespace {
    constexpr int kGlyphSize = 5;
    constexpr int kAdvance = 6;    // 5 columns + 1 empty column between letters

    // rows from top to bottom, '1' = filled
    const char* const kGlyphs[26][kGlyphSize] = {
        {"01110", "10001", "11111", "10001", "10001"},   // A
        {"11110", "10001", "11110", "10001", "11110"},   // B
        {"01111", "10000", "10000", "10000", "01111"},   // C
        {"11110", "10001", "10001", "10001", "11110"},   // D
        {"11111", "10000", "11110", "10000", "11111"},   // E
        {"11111", "10000", "11110", "10000", "10000"},   // F
        {"01111", "10000", "10011", "10001", "01111"},   // G
        {"10001", "10001", "11111", "10001", "10001"},   // H
        {"11111", "00100", "00100", "00100", "11111"},   // I
        {"00111", "00010", "00010", "10010", "01100"},   // J
        {"10010", "10100", "11000", "10100", "10010"},   // K
        {"10000", "10000", "10000", "10000", "11111"},   // L
        {"10001", "11011", "10101", "10001", "10001"},   // M
        {"10001", "11001", "10101", "10011", "10001"},   // N
        {"01110", "10001", "10001", "10001", "01110"},   // O
        {"11110", "10001", "11110", "10000", "10000"},   // P
        {"01110", "10001", "10101", "10010", "01101"},   // Q
        {"11110", "10001", "11110", "10100", "10010"},   // R
        {"01111", "10000", "01110", "00001", "11110"},   // S
        {"11111", "00100", "00100", "00100", "00100"},   // T
        {"10001", "10001", "10001", "10001", "01110"},   // U
        {"10001", "10001", "10001", "01010", "00100"},   // V
        {"10001", "10001", "10101", "11011", "10001"},   // W
        {"10001", "01010", "00100", "01010", "10001"},   // X
        {"10001", "01010", "00100", "00100", "00100"},   // Y
        {"11111", "00010", "00100", "01000", "11111"},   // Z
    };

    // The world's shader draws both sides of every triangle, so the winding order does not matter.
    void appendBox(std::vector<glm::vec3>& points, const glm::vec3& lo, const glm::vec3& hi)
    {
        const glm::vec3 c[8] = {
            {lo.x, lo.y, lo.z}, {hi.x, lo.y, lo.z}, {lo.x, hi.y, lo.z}, {hi.x, hi.y, lo.z},
            {lo.x, lo.y, hi.z}, {hi.x, lo.y, hi.z}, {lo.x, hi.y, hi.z}, {hi.x, hi.y, hi.z}};
        static const int faces[12][3] = {
            {0, 1, 3}, {0, 3, 2}, {4, 6, 7}, {4, 7, 5}, {0, 2, 6}, {0, 6, 4},
            {1, 5, 7}, {1, 7, 3}, {0, 4, 5}, {0, 5, 1}, {2, 3, 7}, {2, 7, 6}};
        for (const auto& face : faces)
            for (int corner : face)
                points.push_back(c[corner]);
    }
}

Mesh makeTextMesh(const std::string& text, float pixelSize, float depth)
{
    std::vector<glm::vec3> points;

    const int letters = static_cast<int>(text.size());
    const float totalWidth = (letters * kAdvance - 1) * pixelSize;
    const float left = -totalWidth * 0.5f;
    const float top = kGlyphSize * pixelSize * 0.5f;

    for (int i = 0; i < letters; ++i) {
        const char ch = static_cast<char>(std::toupper(static_cast<unsigned char>(text[i])));
        if (ch < 'A' || ch > 'Z') continue;
        const char* const* glyph = kGlyphs[ch - 'A'];

        for (int row = 0; row < kGlyphSize; ++row) {
            int col = 0;
            while (col < kGlyphSize) {
                if (glyph[row][col] != '1') { ++col; continue; }

                int end = col;
                while (end < kGlyphSize && glyph[row][end] == '1') ++end;   // one bar for the whole run

                const float x0 = left + (i * kAdvance + col) * pixelSize;
                const float x1 = left + (i * kAdvance + end) * pixelSize;
                const float yTop = top - row * pixelSize;
                appendBox(points, {x0, yTop - pixelSize, -depth * 0.5f}, {x1, yTop, depth * 0.5f});
                col = end;
            }
        }
    }
    return Mesh(points);
}

} // namespace amusement
