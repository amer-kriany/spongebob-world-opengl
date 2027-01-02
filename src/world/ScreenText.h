#pragma once
#include <cstring>
#include <glad/glad.h>

// Text on the screen with tiny squares: each square is a scissored glClear. No shaders needed.
namespace screentext {

// 5x7 letters, only the ones we need. Each number is one row (5 bits).
struct Letter { char c; unsigned char row[7]; };
const Letter FONT[] = {
    {'P', {30, 17, 17, 30, 16, 16, 16}}, {'R', {30, 17, 17, 30, 20, 18, 17}},
    {'E', {31, 16, 16, 30, 16, 16, 31}}, {'S', {15, 16, 16, 14, 1, 1, 30}},
    {'F', {31, 16, 16, 30, 16, 16, 16}}, {'T', {31, 4, 4, 4, 4, 4, 4}},
    {'O', {14, 17, 17, 17, 17, 17, 14}}, {'L', {16, 16, 16, 16, 16, 16, 31}},
    {'A', {14, 17, 17, 31, 17, 17, 17}}, {'U', {17, 17, 17, 17, 17, 17, 14}},
    {'N', {17, 25, 21, 19, 17, 17, 17}}, {'C', {14, 17, 16, 16, 16, 17, 14}},
    {'H', {17, 17, 17, 31, 17, 17, 17}},
};

inline void square(int x, int y, int w, int h, float r, float g, float b) {
    glScissor(x, y, w, h);
    glClearColor(r, g, b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

// centered text near the bottom of the screen
inline void draw(const char* text, int screenWidth, int screenHeight) {
    const int size = screenHeight / 200 + 1;              // one font pixel
    const int width = (int)std::strlen(text) * 6 * size;
    const int left = (screenWidth - width) / 2, bottom = screenHeight / 6;

    GLfloat oldColor[4];
    glGetFloatv(GL_COLOR_CLEAR_VALUE, oldColor);
    glEnable(GL_SCISSOR_TEST);

    square(left - 4 * size, bottom - 3 * size, width + 7 * size, 13 * size, 0.05f, 0.07f, 0.12f);   // dark box

    for (int i = 0; text[i]; i++)
        for (const Letter& letter : FONT) {
            if (letter.c != text[i]) continue;
            for (int row = 0; row < 7; row++)
                for (int col = 0; col < 5; col++)
                    if (letter.row[row] & (16 >> col))
                        square(left + (i * 6 + col) * size, bottom + (6 - row) * size, size, size, 1.0f, 0.9f, 0.2f);
        }

    glDisable(GL_SCISSOR_TEST);
    glClearColor(oldColor[0], oldColor[1], oldColor[2], oldColor[3]);
}
}