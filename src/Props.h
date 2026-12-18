#pragma once
#include <glm/gtc/matrix_transform.hpp>
#include "Mesh.h"
#include "Shader.h"

// small harbor stuff: kiosk, lamps, signs, buoys
class Props {
public:
    void draw(const Shader& shader, const Mesh& cube, const Mesh& ball, const Mesh& cyl, float time) const {
        auto part = [&](const Mesh& mesh, glm::vec3 pos, glm::vec3 size, glm::vec3 color) {
            shader.set("model", glm::scale(glm::translate(glm::mat4(1.0f), pos), size));
            shader.set("color", color);
            mesh.draw();
        };
        glm::vec3 wood(0.45f, 0.25f, 0.1f), metal(0.3f, 0.3f, 0.35f), white(0.95f), red(0.85f, 0.15f, 0.1f);

        // barrel kiosk
        part(cyl,  {-4, 3.1f, 0},     {2.4f, 2.2f, 2.4f}, wood);
        part(cyl,  {-4, 4.3f, 0},     {2.8f, 0.2f, 2.8f}, metal);
        part(cube, {-4, 4.9f, 0},     {3, 0.2f, 3},       red);                 // roof
        part(cube, {-4, 3.2f, 1.2f},  {2.4f, 0.1f, 0.6f}, wood);                // counter

        // lamp posts
        for (float x : {-5.5f, 5.5f}) {
            part(cyl,  {x, 4.5f, 1},    {0.2f, 5, 0.2f}, metal);
            part(ball, {x, 7.2f, 1},    glm::vec3(0.7f), glm::vec3(1.0f, 0.95f, 0.6f));
        }

        // crane
        part(cyl,  {5, 4.5f, -3},    {0.3f, 5, 0.3f}, metal);
        part(cube, {3.8f, 7, -3},    {2.6f, 0.3f, 0.3f}, metal);
        part(cube, {2.6f, 6, -3},    {0.05f, 2, 0.05f}, white);                 // rope

        // sign
        part(cyl,  {0, 3.1f, 1.8f},  {0.15f, 2.2f, 0.15f}, wood);
        part(cube, {0, 4.2f, 1.8f},  {2.4f, 1.0f, 0.15f}, white);

        // buoys, bobbing on the lagoon
        glm::vec2 spots[] = {{-12, -8}, {-8, -12}, {8, -12}, {12, -8}, {-16, -16}, {16, -16}};
        for (int i = 0; i < 6; i++)
            part(ball, {spots[i].x, 1.5f + 0.15f * sin(time * 2 + i), spots[i].y}, {0.9f, 1.2f, 0.9f}, i % 2 ? red : glm::vec3(1, 0.8f, 0.1f));
    }
};
