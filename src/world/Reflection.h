#pragma once
#include <glad/glad.h>

// a hidden screen: we draw the mirrored world into it, then paint it on the water
class Reflection {
public:
    Reflection() {
        glGenFramebuffers(1, &frame);
        glGenTextures(1, &picture);
        glGenRenderbuffers(1, &depth);
    }

    // start drawing into the hidden picture (half the screen size = faster)
    void begin(int screenWidth, int screenHeight) {
        resize(screenWidth / 2 + 1, screenHeight / 2 + 1);
        glBindFramebuffer(GL_FRAMEBUFFER, frame);
        glViewport(0, 0, width, height);
    }

    // go back to drawing on the real screen
    void end(int screenWidth, int screenHeight) const {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glViewport(0, 0, screenWidth, screenHeight);
    }

    void bind(int unit) const {
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_2D, picture);
        glActiveTexture(GL_TEXTURE0);
    }

private:
    GLuint frame, picture, depth;
    int width = 0, height = 0;

    void resize(int w, int h) {
        if (w == width && h == height) return;     // only when the window changes
        width = w;
        height = h;

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, picture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glActiveTexture(GL_TEXTURE0);

        glBindRenderbuffer(GL_RENDERBUFFER, depth);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, w, h);

        glBindFramebuffer(GL_FRAMEBUFFER, frame);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, picture, 0);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depth);
    }
};
