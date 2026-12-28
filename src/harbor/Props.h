#pragma once
#include <cmath>
#include <vector>
#include <cstring>
#include <glm/gtc/matrix_transform.hpp>
#include "core/Mesh.h"
#include "core/Shader.h"

// small harbor stuff: kiosk, sign, lamps, barge with crane, buoys
class Props {
public:
    void draw(const Shader& shader, const Mesh& cube, const Mesh& ball, const Mesh& cyl, float time,
              const std::vector<glm::vec2>& buoyPos) const {
        Painter p{shader, cube, ball, cyl};
        kiosk(p);
        sign(p);
        lamps(p);
        barge(p);
        crane(p, time);
        buoys(p, time, buoyPos);
    }

private:
    // draws one shape: mesh, parent matrix, position, size, color
    struct Painter {
        const Shader& shader;
        const Mesh &cube, &ball, &cyl;
        void part(const Mesh& mesh, glm::mat4 m, glm::vec3 pos, glm::vec3 size, glm::vec3 color) const {
            shader.set("model", glm::scale(glm::translate(m, pos), size));
            shader.set("color", color);
            mesh.draw();
        }
    };

    const glm::mat4 world{1.0f};
    const glm::vec3 wood{0.45f, 0.25f, 0.1f}, lightWood{0.7f, 0.5f, 0.3f}, metal{0.3f, 0.3f, 0.35f};
    const glm::vec3 white{0.95f}, red{0.85f, 0.15f, 0.1f}, blue{0.1f, 0.25f, 0.5f};

    // ---------- letters: 5 rows of 5 bits, 1 = draw a tiny cube ----------
    static const int* glyph(char c) {
        static const int H[5] = {0b10001, 0b10001, 0b11111, 0b10001, 0b10001};
        static const int A[5] = {0b01110, 0b10001, 0b11111, 0b10001, 0b10001};
        static const int R[5] = {0b11110, 0b10001, 0b11110, 0b10100, 0b10010};
        static const int B[5] = {0b11110, 0b10001, 0b11110, 0b10001, 0b11110};
        static const int O[5] = {0b01110, 0b10001, 0b10001, 0b10001, 0b01110};
        static const int S[5] = {0b01111, 0b10000, 0b01110, 0b00001, 0b11110};
        static const int N[5] = {0b10001, 0b11001, 0b10101, 0b10011, 0b10001};
        static const int C[5] = {0b01111, 0b10000, 0b10000, 0b10000, 0b01111};
        static const int K[5] = {0b10010, 0b10100, 0b11000, 0b10100, 0b10010};
        static const int none[5] = {0, 0, 0, 0, 0};
        switch (c) {
            case 'H': return H; case 'A': return A; case 'R': return R;
            case 'B': return B; case 'O': return O; case 'S': return S;
            case 'N': return N; case 'C': return C; case 'K': return K;
            default:  return none;
        }
    }

    void text(const Painter& p, const char* word, glm::vec3 center, float px, glm::vec3 color) const {
        int n = std::strlen(word);
        for (int i = 0; i < n; i++) {
            const int* g = glyph(word[i]);
            for (int row = 0; row < 5; row++)
                for (int col = 0; col < 5; col++)
                    if (g[row] & (1 << (4 - col))) {
                        float x = center.x + (i * 6 + col - (n * 6 - 1) / 2.0f) * px;
                        float y = center.y + (2 - row) * px;
                        p.part(p.cube, world, {x, y, center.z}, {px, px, 0.04f}, color);
                    }
        }
    }

    // ---------- barrel snack kiosk ----------
    void kiosk(const Painter& p) const {
        const float x = -2.8f, z = -0.3f;                                          // far from the lamp post

        p.part(p.cyl, world, {x, 3.1f, z}, {2.4f, 2.2f, 2.4f}, wood);              // barrel
        for (float y : {2.5f, 3.7f})
            p.part(p.cyl, world, {x, y, z}, {2.5f, 0.1f, 2.5f}, metal);            // metal bands
        p.part(p.cyl, world, {x, 4.25f, z}, {2.5f, 0.15f, 2.5f}, lightWood);       // lid

        p.part(p.cube, world, {x, 3.4f, z + 1.1f}, {1.8f, 1.3f, 0.1f}, lightWood); // window frame
        p.part(p.cube, world, {x, 3.4f, z + 1.17f}, {1.5f, 1.0f, 0.05f}, glm::vec3(0.05f)); // window hole
        p.part(p.cube, world, {x, 2.85f, z + 1.5f}, {2.0f, 0.1f, 0.8f}, lightWood);// counter
        p.part(p.ball, world, {x - 0.5f, 3.0f, z + 1.5f}, glm::vec3(0.3f), glm::vec3(0.8f, 0.55f, 0.2f)); // food
        p.part(p.ball, world, {x,        3.0f, z + 1.5f}, glm::vec3(0.3f), red);
        p.part(p.ball, world, {x + 0.5f, 3.0f, z + 1.5f}, glm::vec3(0.3f), glm::vec3(0.3f, 0.8f, 0.3f));

        // striped awning tilted over the window
        glm::mat4 awning = glm::rotate(glm::translate(world, glm::vec3(x, 4.2f, z + 1.1f)),
                                       glm::radians(20.0f), glm::vec3(1, 0, 0));
        for (int i = 0; i < 6; i++)
            p.part(p.cube, awning, {(i - 2.5f) * 0.5f, 0, 0.7f}, {0.5f, 0.08f, 1.6f}, i % 2 ? white : red);

        // board on two posts: "SNACKS"
        for (float side : {-1.2f, 1.2f})
            p.part(p.cyl, world, {x + side, 5.0f, z + 0.9f}, {0.12f, 1.6f, 0.12f}, wood);
        p.part(p.cube, world, {x, 5.4f, z + 0.9f}, {2.6f, 0.8f, 0.12f}, blue);
        text(p, "SNACKS", {x, 5.4f, z + 0.98f}, 0.065f, white);

        // flag
        p.part(p.cyl,  world, {x, 5.0f, z - 0.6f}, {0.1f, 1.6f, 0.1f}, metal);
        p.part(p.cube, world, {x + 0.35f, 5.6f, z - 0.6f}, {0.7f, 0.4f, 0.05f}, red);
    }

    // ---------- HARBOR sign ----------
    void sign(const Painter& p) const {
        const float x = 1.8f;
        p.part(p.cyl,  world, {x, 3.5f, 1.8f}, {0.2f, 3.0f, 0.2f}, wood);
        p.part(p.cube, world, {x, 4.6f, 1.8f}, {4.6f, 1.4f, 0.15f}, wood);
        p.part(p.cube, world, {x, 4.6f, 1.88f}, {4.4f, 1.2f, 0.05f}, blue);
        text(p, "HARBOR", {x, 4.6f, 1.93f}, 0.11f, white);
    }

    void lamps(const Painter& p) const {
        for (float x : {-5.5f, 5.5f}) {
            p.part(p.cyl,  world, {x, 4.5f, 1}, {0.2f, 5, 0.2f}, metal);
            p.part(p.ball, world, {x, 7.2f, 1}, glm::vec3(0.7f), glm::vec3(1.0f, 0.95f, 0.6f));
        }
    }

    // ---------- cargo barge parked next to the dock ----------
    void barge(const Painter& p) const {
        p.part(p.cube, world, {8.5f, 1.5f, -3}, {3, 1.2f, 6}, glm::vec3(0.25f, 0.3f, 0.4f));  // hull
        p.part(p.cube, world, {8.5f, 2.08f, -3}, {2.8f, 0.05f, 5.8f}, wood);                  // deck
        p.part(p.cube, world, {8.5f, 1.8f, -3}, {3.05f, 0.15f, 6.05f}, red);                  // stripe

        crate(p, {8.0f, 2.6f, -1.4f});                                                        // cargo
        crate(p, {9.0f, 2.6f, -1.4f});
        crate(p, {8.0f, 3.6f, -1.4f});
        crate(p, {8.0f, 2.6f, -4.6f});
        crate(p, {9.0f, 2.6f, -4.6f});
    }

    void crate(const Painter& p, glm::vec3 pos) const {
        p.part(p.cube, world, pos, glm::vec3(1.0f), glm::vec3(0.62f, 0.42f, 0.2f));
        for (float y : {-0.3f, 0.3f})
            p.part(p.cube, world, pos + glm::vec3(0, y, 0), {1.03f, 0.12f, 1.03f}, wood);
    }

    // ---------- crane: moves one crate back and forth, barge <-> dock ----------
    void crane(const Painter& p, float time) const {
        const glm::vec3 pivot(5, 7, -3);
        const float reach = 3.5f;                 // arm length
        const float up = 1.5f, down = 3.9f;       // rope length: hook raised / hook on the ground
        auto smooth = [](float s) { s = glm::clamp(s, 0.0f, 1.0f); return s * s * (3 - 2 * s); };

        // each 6 seconds = one trip. angle 0 = over the barge, 90 = over the dock
        int trip = int(time / 6) % 2;
        float u = std::fmod(time, 6.0f);
        float from = trip == 0 ? 0.0f : 90.0f;
        float to   = trip == 0 ? 90.0f : 0.0f;

        float angle = from + (to - from) * smooth((u - 2) / 2);   // swing during seconds 2-4
        float rope;
        if      (u < 1) rope = glm::mix(up, down, smooth(u));         // lower the hook
        else if (u < 2) rope = glm::mix(down, up, smooth(u - 1));     // lift the crate
        else if (u < 4) rope = up;                                    // swing
        else if (u < 5) rope = glm::mix(up, down, smooth(u - 4));     // lower the crate
        else            rope = glm::mix(down, up, smooth(u - 5));     // hook goes up alone

        // post and arm
        p.part(p.cyl, world, {5, 4.5f, -3}, {0.3f, 5, 0.3f}, metal);
        glm::mat4 arm = glm::rotate(glm::translate(world, pivot), glm::radians(angle), glm::vec3(0, 1, 0));
        p.part(p.cube, arm, {1.5f, 0, 0},   {4.2f, 0.3f, 0.3f}, metal);               // arm
        p.part(p.cube, arm, {-0.8f, 0, 0},  {0.8f, 0.6f, 0.6f}, glm::vec3(0.2f));     // counterweight
        p.part(p.cube, arm, {reach, -rope / 2, 0}, {0.05f, rope, 0.05f}, white);      // rope
        p.part(p.cube, arm, {reach, -rope, 0},     {0.3f, 0.2f, 0.3f}, red);          // hook

        // where is the crate? hanging on the hook, or resting at one end
        auto hangingAt = [&](float deg, float ropeLength) {
            float a = glm::radians(deg);
            return glm::vec3(pivot.x + reach * std::cos(a), pivot.y - ropeLength - 0.5f, pivot.z - reach * std::sin(a));
        };
        glm::vec3 cratePos;
        if      (u < 1) cratePos = hangingAt(from, down);       // still waiting to be picked
        else if (u < 5) cratePos = hangingAt(angle, rope);      // carried by the hook
        else            cratePos = hangingAt(to, down);         // put down
        crate(p, cratePos);
    }

    // buoys, bobbing and tilting on the lagoon
    void buoys(const Painter& p, float time, const std::vector<glm::vec2>& spots) const {
        for (size_t i = 0; i < spots.size(); i++) {
            glm::vec3 body = i % 2 ? red : glm::vec3(1.0f, 0.8f, 0.1f);
            glm::mat4 m = glm::translate(world, glm::vec3(spots[i].x, LAGOON_Y + 0.3f + 0.15f * std::sin(time * 2 + i), spots[i].y));
            m = glm::rotate(m, 0.08f * std::sin(time * 1.5f + i), glm::vec3(1, 0, 0));   // gentle tilt

            p.part(p.ball, m, {0, -0.45f, 0}, {1.2f, 0.8f, 1.2f}, body);     // rounded bottom
            p.part(p.cyl,  m, {0, 0, 0},      {1.2f, 0.9f, 1.2f}, body);     // body
            p.part(p.cyl,  m, {0, 0.1f, 0},   {1.25f, 0.25f, 1.25f}, white); // stripe
            p.part(p.cyl,  m, {0, 0.65f, 0},  {0.5f, 0.4f, 0.5f}, body);     // neck
            p.part(p.cyl,  m, {0, 1.3f, 0},   {0.1f, 1.0f, 0.1f}, metal);    // pole
            p.part(p.ball, m, {0, 1.9f, 0},   glm::vec3(0.35f), glm::vec3(1.0f, 0.95f, 0.5f)); // light
        }
    }
};
