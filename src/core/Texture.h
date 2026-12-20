#pragma once
#include <glad/glad.h>
#include <cmath>
#include <cstdlib>
#include <vector>

// a small repeating picture, made by code and stored on the GPU
class Texture {
public:
    enum Kind { WOOD, SAND };

    Texture(Kind kind) {
        const int size = 128;
        const float twoPi = 6.28318f;
        std::vector<unsigned char> pixels(size * size * 3);

        for (int y = 0; y < size; y++) {
            for (int x = 0; x < size; x++) {
                float v;
                if (kind == WOOD)   // wavy stripes
                    v = 0.78f + 0.22f * std::sin(y * twoPi * 5 / size + 2 * std::sin(x * twoPi / size));
                else                // random grains
                    v = 0.85f + 0.15f * (rand() % 100) / 100.0f;

                for (int c = 0; c < 3; c++)
                    pixels[(y * size + x) * 3 + c] = (unsigned char)(255 * v);
            }
        }

        glGenTextures(1, &id);
        glBindTexture(GL_TEXTURE_2D, id);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, size, size, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    }

    void bind(int unit) const {
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_2D, id);
    }

private:
    GLuint id;
};
