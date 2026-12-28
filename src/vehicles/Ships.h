#pragma once
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include "core/Mesh.h"
#include "core/Shader.h"

// draws a shape in the ship's own space (front of the ship = +x)
struct ShipPainter {
    const Shader& shader;
    glm::mat4 place;
    void part(const Mesh& mesh, glm::vec3 pos, glm::vec3 size, glm::vec3 color,
              float turnY = 0.0f, float tiltZ = 0.0f) const {
        glm::mat4 m = glm::translate(place, pos);
        m = glm::rotate(m, glm::radians(turnY), glm::vec3(0, 1, 0));
        m = glm::rotate(m, glm::radians(tiltZ), glm::vec3(0, 0, 1));
        shader.set("model", glm::scale(m, size));
        shader.set("color", color);
        mesh.draw();
    }
};

// ---------- big cargo ship: 40 m long, bridge at the back, containers in front ----------
class CargoShip {
public:
    void draw(const Shader& shader, const Mesh& cube, const Mesh& cyl, const glm::mat4& place, float time) const {
        ShipPainter p{shader, place};
        glm::vec3 blue(0.1f, 0.2f, 0.4f), red(0.7f, 0.12f, 0.1f), white(0.95f), dark(0.08f, 0.1f, 0.15f);
        glm::vec3 deck(0.5f, 0.35f, 0.2f);

        // hull
        p.part(cube, {0, 0, 0},        {40, 5, 10},          blue);
        p.part(cube, {20, 0, 0},       {7.07f, 4.98f, 7.07f}, blue, 45);       // pointed bow
        p.part(cube, {0, -1.6f, 0},    {40.2f, 1.8f, 10.2f}, red);             // red bottom paint
        p.part(cube, {20, -1.6f, 0},   {7.1f, 1.78f, 7.1f},  red, 45);
        p.part(cube, {0, 2.55f, 0},    {40, 0.15f, 9.6f},    deck);

        // bridge, windows, funnel, mast, spinning radar
        p.part(cube, {-14, 5.5f, 0},     {8, 6, 8},          white);
        p.part(cube, {-9.95f, 6.3f, 0},  {0.1f, 1.4f, 7},    dark);
        p.part(cube, {-14, 9.2f, 0},     {7, 1.6f, 7},       white);
        p.part(cube, {-10.45f, 9.3f, 0}, {0.1f, 1.0f, 6.4f}, dark);
        p.part(cyl,  {-16, 11.5f, 0},    {2.6f, 4, 2.6f},    red);
        p.part(cyl,  {-16, 13.7f, 0},    {2.7f, 0.5f, 2.7f}, dark);
        p.part(cyl,  {-12, 12, 0},       {0.2f, 4, 0.2f},    white);
        p.part(cube, {-12, 14.1f, 0},    {0.2f, 0.15f, 3.0f}, dark, time * 60);

        // containers: 5 rows x 3 columns, some stacked 2 high
        glm::vec3 colors[] = {{0.8f, 0.2f, 0.15f}, {0.15f, 0.4f, 0.7f}, {0.9f, 0.65f, 0.1f}, {0.2f, 0.6f, 0.3f}};
        for (int row = 0; row < 5; row++)
            for (int col = -1; col <= 1; col++)
                for (int layer = 0; layer < 2; layer++) {
                    if (layer == 1 && (row + col + 4) % 2 == 0) continue;
                    p.part(cube, {-5 + 4.7f * row, 3.8f + 2.3f * layer, 3.0f * col}, {4.5f, 2.2f, 2.8f},
                           colors[(row + col * 2 + layer + 8) % 4]);
                }
    }
};

// ---------- pirate galleon: 26 m long, 3 masts, billowing sails ----------
class Galleon {
public:
    void draw(const Shader& shader, const Mesh& cube, const Mesh& cyl, const Mesh& ball,
              const glm::mat4& place, float time) const {
        ShipPainter p{shader, place};
        glm::vec3 wood(0.35f, 0.2f, 0.1f), wood2(0.5f, 0.32f, 0.15f), gold(0.9f, 0.7f, 0.2f);
        glm::vec3 sail(0.95f, 0.9f, 0.75f), black(0.05f);

        // hull, gold stripe, deck
        p.part(cube, {0, 0, 0},       {26, 4, 7},             wood);
        p.part(cube, {13, 0, 0},      {4.95f, 3.98f, 4.95f},  wood, 45);          // pointed bow
        p.part(cube, {0, 0.9f, 0},    {26.1f, 0.3f, 7.1f},    gold);
        p.part(cube, {13, 0.9f, 0},   {4.97f, 0.3f, 4.97f},   gold, 45);
        p.part(cube, {0, 2.05f, 0},   {26, 0.15f, 6.8f},      wood2);

        // stern castle with a glowing window and lantern
        p.part(cube, {-10, 3.6f, 0},      {7, 3, 7.2f},        wood);
        p.part(cube, {-10, 5.2f, 0},      {7.2f, 0.15f, 7.4f}, wood2);
        p.part(cube, {-13.55f, 3.8f, 0},  {0.1f, 1.2f, 5},     glm::vec3(1.0f, 0.85f, 0.4f));
        p.part(ball, {-13.0f, 5.9f, 0},   glm::vec3(0.6f),     glm::vec3(1.0f, 0.9f, 0.5f));

        // cannon ports along both sides
        for (int i = 0; i < 6; i++)
            for (float side : {-3.55f, 3.55f})
                p.part(cube, {-4 + 3.5f * i, 0.6f, side}, {0.9f, 0.8f, 0.12f}, black);

        // bowsprit
        p.part(cube, {16.5f, 3.5f, 0}, {7, 0.35f, 0.35f}, wood, 0, 12);

        // 3 masts: x position and height
        const float mx[3] = {-5, 3, 10}, mh[3] = {17, 21, 14};
        for (int i = 0; i < 3; i++) {
            float x = mx[i], h = mh[i];
            float billow = 0.3f * std::sin(time * 0.8f + i);                   // sails puff in and out
            p.part(cyl,  {x, 2 + h / 2, 0},           {0.5f, h, 0.5f},          wood);                 // mast
            p.part(cube, {x, 2 + h * 0.7f, 0},        {0.3f, 0.3f, 9.0f},       wood);                 // yard
            p.part(cube, {x + 0.7f + billow, 2 + h * 0.45f, 0}, {0.3f, h * 0.5f, 8.0f}, sail);          // sail
            p.part(cube, {x + 1.0f, 2 + h + 0.5f, 0}, {2.0f, 1.0f, 0.05f},      black);                // flag
            p.part(cube, {x + 1.0f, 2 + h + 0.5f, 0.04f}, {0.5f, 0.5f, 0.03f},  glm::vec3(0.95f));
        }
    }
};
