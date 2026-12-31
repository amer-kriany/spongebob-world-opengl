#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <algorithm>
#include <vector>

#include "core/Camera.h"
#include "core/Mesh.h"
#include "core/Shader.h"
#include "core/Texture.h"
#include "core/Terrain.h"
#include "physics/Solids.h"

// Three houses beside the amusement park.
// Doors face the sea (-Z).
class Houses {
public:
    explicit Houses(const std::vector<Box>& parkSolids)
        : dome(makeDome()), cone(makeCone()) {

        glm::vec2 low(1e9f), high(-1e9f);

        for (const Box& b : parkSolids) {
            glm::mat4 toWorld = glm::inverse(b.toLocal);

            for (int i = 0; i < 8; i++) {
                glm::vec3 corner(
                    (i & 1) ? b.max.x : b.min.x,
                    (i & 2) ? b.max.y : b.min.y,
                    (i & 4) ? b.max.z : b.min.z
                );

                glm::vec3 w(toWorld * glm::vec4(corner, 1.0f));

                low = glm::min(low, glm::vec2(w.x, w.z));
                high = glm::max(high, glm::vec2(w.x, w.z));
            }
        }

        if (parkSolids.empty()) {
            low = {-100.0f, 60.0f};
            high = {-50.0f, 100.0f};
        }

        // Houses beside the park, farther inland.
        const float x = glm::min(high.x + 18.0f, WORLD - 44.0f);
        const float z = low.y + 60.0f;

        // Park entrance is on the +X-facing side.
        const float gateX = high.x;
        const float gateZ = (low.y + high.y) * 0.5f;

        const float toSea = 3.14159265f;

        buildShellHouse(place({x,         GROUND_Y, z}, toSea));
        buildCoralTower(place({x + 17.0f, GROUND_Y, z}, toSea));
        buildBoatHouse (place({x + 34.0f, GROUND_Y, z}, toSea));

        buildStreet(
            place({x + 17.0f, GROUND_Y, z}, toSea),
            gateX,
            gateZ,
            low.y,
            high.y
        );
    }

    void update(float dt, glm::vec3 playerPos) {
        for (Door& d : doors) {
            glm::vec3 middle(
                d.frame * glm::vec4(DOOR_W / 2, DOOR_H / 2, 0.0f, 1.0f)
            );

            d.open = glm::length(playerPos - middle) < 6.0f;

            float target = d.open ? 90.0f : 0.0f;
            float step = 90.0f * dt;

            d.angle += glm::clamp(target - d.angle, -step, step);
        }
    }

    void interact(glm::vec3 p) {
        Door* nearest = nullptr;
        float best = 4.5f;

        for (Door& d : doors) {
            glm::vec3 middle(
                d.frame * glm::vec4(DOOR_W / 2, DOOR_H / 2, 0.0f, 1.0f)
            );

            float distance = glm::length(p - middle);

            if (distance < best) {
                best = distance;
                nearest = &d;
            }
        }

        if (nearest)
            nearest->open = !nearest->open;
    }

    const std::vector<Box>& solids() const {
        return walls;
    }

    std::vector<Box> movers() const {
        std::vector<Box> boxes;

        for (const Door& d : doors) {
            boxes.push_back(
                localBox(
                    swing(d),
                    {DOOR_W / 2, DOOR_H / 2, 0.0f},
                    {DOOR_W, DOOR_H, 0.2f}
                )
            );
        }

        return boxes;
    }

    void draw(
        const Shader& shader,
        const Mesh& cube,
        const Mesh& ball,
        const Mesh& cyl,
        const Texture& sand,
        const Texture& wood
    ) const {
        shader.set("waves", 0.0f);
        shader.set("alpha", 1.0f);

        const Mesh* meshes[] = {
            &cube, &ball, &cyl, &dome, &cone
        };

        for (const Part& p : parts) {
            if (p.alpha < 0.999f)
                continue;

            if (p.paint == SANDY)
                sand.bind(0);

            if (p.paint == WOODY)
                wood.bind(0);

            shader.setInt("useTex", p.paint == PLAIN ? 0 : 1);
            shader.setInt("glow", p.glow ? 1 : 0);
            shader.set("alpha", 1.0f);
            shader.set("model", p.model);
            shader.set("color", p.color);

            meshes[p.shape]->draw();
        }

        glDepthMask(GL_FALSE);

        for (const Part& p : parts) {
            if (p.alpha >= 0.999f)
                continue;

            shader.setInt("useTex", 0);
            shader.setInt("glow", 0);
            shader.set("alpha", p.alpha);
            shader.set("model", p.model);
            shader.set("color", p.color);

            meshes[p.shape]->draw();
        }

        glDepthMask(GL_TRUE);
        shader.set("alpha", 1.0f);
        shader.setInt("glow", 0);
        shader.setInt("useTex", 0);

        for (const Door& d : doors) {
            glm::mat4 m = swing(d);

            auto piece = [&](const Mesh& mesh,
                             glm::vec3 at,
                             glm::vec3 size,
                             glm::vec3 color) {
                shader.set(
                    "model",
                    glm::scale(glm::translate(m, at), size)
                );

                shader.set("color", color);
                mesh.draw();
            };

            piece(
                cube,
                {DOOR_W / 2, DOOR_H / 2, 0},
                {DOOR_W, DOOR_H, 0.2f},
                d.color
            );

            for (int i = 1; i < 4; i++) {
                piece(
                    cube,
                    {DOOR_W * i / 4, DOOR_H / 2, 0},
                    {0.05f, DOOR_H, 0.23f},
                    d.color * 0.6f
                );
            }

            piece(
                ball,
                {DOOR_W - 0.35f, 1.5f, 0},
                {0.25f, 0.25f, 0.55f},
                {0.95f, 0.8f, 0.2f}
            );
        }
    }

private:
    static constexpr float DOOR_W = 2.4f;
    static constexpr float DOOR_H = 3.2f;

    enum Shape {
        CUBE,
        BALL,
        CYL,
        DOME,
        CONE
    };

    enum Paint {
        PLAIN,
        SANDY,
        WOODY
    };

    struct Part {
        Shape shape;
        glm::mat4 model;
        glm::vec3 color;
        Paint paint;
        float alpha = 1.0f;
        bool glow = false;
    };

    struct Door {
        glm::mat4 frame;
        glm::vec3 color;
        bool open = false;
        float angle = 0.0f;
    };

    Mesh dome, cone;

    std::vector<Part> parts;
    std::vector<Box> walls;
    std::vector<Door> doors;

    // ---------------------------------------------------------
    // Meshes
    // ---------------------------------------------------------

    static Mesh makeDome() {
        auto point = [](int i, int j) {
            float a = i * 1.570796f / 10;
            float b = j * 6.283185f / 32;

            return 0.5f * glm::vec3(
                std::sin(a) * std::cos(b),
                std::cos(a),
                std::sin(a) * std::sin(b)
            );
        };

        std::vector<glm::vec3> p;

        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 32; j++) {
                p.insert(p.end(), {
                    point(i, j),
                    point(i + 1, j),
                    point(i, j + 1),

                    point(i, j + 1),
                    point(i + 1, j),
                    point(i + 1, j + 1)
                });
            }
        }

        return Mesh(p);
    }

    static Mesh makeCone() {
        std::vector<glm::vec3> p;

        for (int i = 0; i < 32; i++) {
            float a = i * 6.283185f / 32;
            float b = (i + 1) * 6.283185f / 32;

            p.insert(p.end(), {
                glm::vec3(0.5f * std::cos(a), 0, 0.5f * std::sin(a)),
                glm::vec3(0, 1, 0),
                glm::vec3(0.5f * std::cos(b), 0, 0.5f * std::sin(b))
            });
        }

        return Mesh(p);
    }

    // ---------------------------------------------------------
    // Helpers
    // ---------------------------------------------------------

    static glm::mat4 place(glm::vec3 pos, float angle) {
        return glm::rotate(
            glm::translate(glm::mat4(1.0f), pos),
            angle,
            glm::vec3(0, 1, 0)
        );
    }

    static glm::mat4 swing(const Door& d) {
        return glm::rotate(
            d.frame,
            -glm::radians(d.angle),
            glm::vec3(0, 1, 0)
        );
    }

    void add(
        Shape shape,
        const glm::mat4& m,
        glm::vec3 at,
        glm::vec3 size,
        glm::vec3 color,
        Paint paint = PLAIN,
        float alpha = 1.0f,
        bool glow = false
    ) {
        parts.push_back({
            shape,
            glm::scale(glm::translate(m, at), size),
            color,
            paint,
            alpha,
            glow
        });
    }

    void block(
        const glm::mat4& m,
        glm::vec3 at,
        glm::vec3 size,
        glm::vec3 color,
        Paint paint
    ) {
        add(CUBE, m, at, size, color, paint);
        walls.push_back(localBox(m, at, size));
    }

    void blockWithWindows(
        const glm::mat4& m,
        glm::vec3 center,
        glm::vec3 size,
        glm::vec3 color,
        Paint paint,
        const std::vector<glm::vec2>& openings
    ) {
        const float halfW = size.x * 0.5f;
        const float halfH = size.y * 0.5f;
        const float holeW = 1.5f;
        const float holeH = 2.6f;

        std::vector<float> xs{-halfW, halfW};
        std::vector<float> ys{-halfH, halfH};

        for (const glm::vec2& opening : openings) {
            xs.push_back(opening.x - holeW * 0.5f);
            xs.push_back(opening.x + holeW * 0.5f);

            ys.push_back(opening.y - center.y - holeH * 0.5f);
            ys.push_back(opening.y - center.y + holeH * 0.5f);
        }

        auto sortUnique = [](std::vector<float>& values) {
            std::sort(values.begin(), values.end());

            values.erase(
                std::unique(
                    values.begin(),
                    values.end(),
                    [](float a, float b) {
                        return std::abs(a - b) < 0.001f;
                    }
                ),
                values.end()
            );
        };

        sortUnique(xs);
        sortUnique(ys);

        for (size_t ix = 0; ix + 1 < xs.size(); ++ix) {
            for (size_t iy = 0; iy + 1 < ys.size(); ++iy) {
                float x = (xs[ix] + xs[ix + 1]) * 0.5f;
                float y = (ys[iy] + ys[iy + 1]) * 0.5f + center.y;

                bool insideOpening = false;

                for (const glm::vec2& opening : openings) {
                    if (
                        std::abs(x - opening.x) < holeW * 0.5f &&
                        std::abs(y - opening.y) < holeH * 0.5f
                    ) {
                        insideOpening = true;
                        break;
                    }
                }

                if (!insideOpening) {
                    glm::vec3 pieceSize(
                        xs[ix + 1] - xs[ix],
                        ys[iy + 1] - ys[iy],
                        size.z
                    );

                    glm::vec3 pieceAt = center + glm::vec3(
                        x,
                        (ys[iy] + ys[iy + 1]) * 0.5f,
                        0.0f
                    );

                    block(m, pieceAt, pieceSize, color, paint);
                }
            }
        }
    }

    void invisible(
        const glm::mat4& m,
        glm::vec3 at,
        glm::vec3 size
    ) {
        walls.push_back(localBox(m, at, size));
    }

    void front(
        const glm::mat4& m,
        float z,
        float width,
        float height,
        glm::vec3 color,
        Paint paint,
        glm::vec3 doorColor,
        bool withWindows = false
    ) {
        float side = (width - DOOR_W) / 2;

        for (float s : {-1.0f, 1.0f}) {
            float wallCenterX = s * (DOOR_W + side) / 2;

            if (withWindows) {
                float windowCenterX = s * 2.35f - wallCenterX;

                blockWithWindows(
                    m,
                    {wallCenterX, height / 2, z},
                    {side, height, 0.4f},
                    color,
                    paint,
                    {{windowCenterX, 2.1f}}
                );
            } else {
                block(
                    m,
                    {wallCenterX, height / 2, z},
                    {side, height, 0.4f},
                    color,
                    paint
                );
            }

            add(
                CUBE,
                m,
                {s * (DOOR_W / 2 + 0.1f), DOOR_H / 2, z + 0.22f},
                {0.2f, DOOR_H, 0.1f},
                doorColor * 0.5f
            );
        }

        block(
            m,
            {0, (DOOR_H + height) / 2, z},
            {DOOR_W, height - DOOR_H, 0.4f},
            color,
            paint
        );

        add(
            CUBE,
            m,
            {0, DOOR_H + 0.1f, z + 0.22f},
            {DOOR_W + 0.4f, 0.2f, 0.1f},
            doorColor * 0.5f
        );

        doors.push_back({
            glm::translate(m, glm::vec3(-DOOR_W / 2, 0.0f, z)),
            doorColor
        });
    }

    void octagon(
        const glm::mat4& m,
        float apothem,
        float height,
        glm::vec3 color,
        Paint paint,
        glm::vec3 doorColor,
        const std::vector<float>& windowHeights
    ) {
        float side = 2 * apothem * 0.41421f;

        for (int i = 1; i < 8; i++) {
            glm::mat4 turned = glm::rotate(
                m,
                glm::radians(45.0f * i),
                glm::vec3(0, 1, 0)
            );

            if (i == 2 || i == 4 || i == 6) {
                std::vector<glm::vec2> openings;

                for (float wy : windowHeights)
                    openings.push_back({0.0f, wy});

                blockWithWindows(
                    turned,
                    {0, height / 2, apothem},
                    {side + 0.2f, height, 0.4f},
                    color,
                    paint,
                    openings
                );
            } else {
                block(
                    turned,
                    {0, height / 2, apothem},
                    {side + 0.2f, height, 0.4f},
                    color,
                    paint
                );
            }
        }

        front(
            m,
            apothem,
            side + 0.2f,
            height,
            color,
            paint,
            doorColor
        );
    }

    void window(const glm::mat4& m, float x, float y, float z) {
        glm::mat4 w = glm::translate(m, glm::vec3(x, y, z));

        const float outerW = 1.5f;
        const float outerH = 2.6f;
        const float border = 0.12f;

        const float innerW = outerW - 2.0f * border;
        const float innerH = outerH - 2.0f * border;
        const float depth = 0.12f;

        add(
            CUBE, w,
            {0, outerH * 0.5f - border * 0.5f, 0},
            {outerW, border, depth},
            {0.95f, 0.95f, 0.9f}
        );

        add(
            CUBE, w,
            {0, -outerH * 0.5f + border * 0.5f, 0},
            {outerW, border, depth},
            {0.95f, 0.95f, 0.9f}
        );

        add(
            CUBE, w,
            {-outerW * 0.5f + border * 0.5f, 0, 0},
            {border, innerH, depth},
            {0.95f, 0.95f, 0.9f}
        );

        add(
            CUBE, w,
            {outerW * 0.5f - border * 0.5f, 0, 0},
            {border, innerH, depth},
            {0.95f, 0.95f, 0.9f}
        );

        add(
            CUBE, w,
            {0, 0, 0},
            {innerW, innerH, 0.05f},
            {0.25f, 0.72f, 0.95f},
            PLAIN,
            0.22f
        );
    }

    // ---------------------------------------------------------
    // Street
    // ---------------------------------------------------------

    void buildStreet(
        const glm::mat4& m,
        float gateX,
        float gateZ,
        float parkMinZ,
        float parkMaxZ
    ) {
        const glm::vec3 road(0.22f, 0.25f, 0.29f);
        const glm::vec3 paint(0.98f, 0.96f, 0.82f);
        const glm::vec3 sidewalk(0.76f, 0.74f, 0.68f);
        const glm::vec3 curb(0.88f, 0.85f, 0.77f);
        const glm::vec3 pole(0.12f, 0.17f, 0.22f);
        const glm::vec3 lampWarm(1.0f, 0.78f, 0.32f);
        const glm::vec3 lampCore(1.0f, 0.96f, 0.72f);

        constexpr float roadY = 0.08f;
        constexpr float streetZ = 12.0f;
        constexpr float streetWidth = 7.2f;
        constexpr float streetLength = 60.0f;
        constexpr float parkRoadWidth = 7.2f;

        const glm::mat4 worldToLocal = glm::inverse(m);

        auto localPoint = [&](float worldX, float worldZ) {
            glm::vec4 p = worldToLocal *
                glm::vec4(worldX, GROUND_Y, worldZ, 1.0f);

            return glm::vec3(p);
        };

        // Main residential street.
        add(
            CUBE, m,
            {0.0f, roadY, streetZ},
            {streetLength, 0.16f, streetWidth},
            road
        );

        // Residential sidewalks and curbs.
        for (float side : {-1.0f, 1.0f}) {
            const float edge =
                streetZ + side * (streetWidth * 0.5f + 1.25f);

            add(
                CUBE, m,
                {0.0f, 0.11f, edge},
                {streetLength, 0.22f, 2.5f},
                sidewalk
            );

            add(
                CUBE, m,
                {0.0f, 0.14f, streetZ + side * streetWidth * 0.5f},
                {streetLength, 0.28f, 0.28f},
                curb
            );
        }

        // Centre markings.
        for (int i = -6; i <= 6; ++i) {
            add(
                CUBE, m,
                {i * 4.35f, 0.166f, streetZ},
                {2.15f, 0.025f, 0.16f},
                paint
            );
        }

        // Road running alongside the entire park.
        const float parkRoadWorldX = gateX + 8.0f;

        const float roadStartZ = parkMinZ - 10.0f;
        const float roadEndZ = parkMaxZ + 10.0f;

        const float roadCenterZ = (roadStartZ + roadEndZ) * 0.5f;
        const float roadLength = roadEndZ - roadStartZ;

        const glm::vec3 parkRoadCenter =
            localPoint(parkRoadWorldX, roadCenterZ);

        add(
            CUBE, m,
            {parkRoadCenter.x, roadY, parkRoadCenter.z},
            {parkRoadWidth, 0.16f, roadLength},
            road
        );

        // Sidewalks and curbs alongside the park road.
        for (float side : {-1.0f, 1.0f}) {
            const float sidewalkWorldX =
                parkRoadWorldX + side * (parkRoadWidth * 0.5f + 1.25f);

            const glm::vec3 sidewalkCenter =
                localPoint(sidewalkWorldX, roadCenterZ);

            add(
                CUBE, m,
                {sidewalkCenter.x, 0.11f, sidewalkCenter.z},
                {2.5f, 0.22f, roadLength},
                sidewalk
            );

            const float curbWorldX =
                parkRoadWorldX + side * parkRoadWidth * 0.5f;

            const glm::vec3 curbCenter =
                localPoint(curbWorldX, roadCenterZ);

            add(
                CUBE, m,
                {curbCenter.x, 0.14f, curbCenter.z},
                {0.28f, 0.28f, roadLength},
                curb
            );
        }

        // Corner connecting the park-side road to the park entrance.
        const float entranceRoadLength = 8.0f;
        const float entranceRoadCenterX =
            gateX + entranceRoadLength * 0.5f;

        const glm::vec3 entranceCenter =
            localPoint(entranceRoadCenterX, gateZ);

        add(
            CUBE, m,
            {entranceCenter.x, roadY, entranceCenter.z},
            {entranceRoadLength + 0.5f, 0.16f, parkRoadWidth},
            road
        );

        // Corner curb details.
        for (float side : {-1.0f, 1.0f}) {
            const glm::vec3 curbCenter =
                localPoint(
                    entranceRoadCenterX,
                    gateZ + side * parkRoadWidth * 0.5f
                );

            add(
                CUBE, m,
                {curbCenter.x, 0.14f, curbCenter.z},
                {entranceRoadLength, 0.28f, 0.28f},
                curb
            );
        }

        // Street lamps.
        auto lamp = [&](float worldX, float worldZ) {
            const glm::vec3 p = localPoint(worldX, worldZ);

            add(
                CYL, m,
                {p.x, 2.35f, p.z},
                {0.24f, 4.7f, 0.24f},
                pole
            );

            glm::mat4 arm = glm::translate(
                m,
                glm::vec3(p.x + 0.48f, 4.55f, p.z)
            );

            arm = glm::rotate(
                arm,
                glm::radians(90.0f),
                glm::vec3(0, 0, 1)
            );

            add(
                CYL, arm,
                {0, 0, 0},
                {0.16f, 0.95f, 0.16f},
                pole
            );

            add(
                CYL, m,
                {p.x + 0.88f, 4.32f, p.z},
                {0.16f, 0.52f, 0.16f},
                pole
            );

            add(
                BALL, m,
                {p.x + 0.88f, 4.02f, p.z},
                {0.78f, 0.78f, 0.78f},
                lampWarm, PLAIN, 1.0f, true
            );

            add(
                BALL, m,
                {p.x + 0.88f, 4.02f, p.z},
                {0.38f, 0.38f, 0.38f},
                lampCore, PLAIN, 1.0f, true
            );

            invisible(
                m,
                {p.x, 2.35f, p.z},
                {0.34f, 4.7f, 0.34f}
            );
        };

        // Lamps along the residential street.
        for (float localX : {-25.0f, -9.0f, 9.0f, 25.0f}) {
            glm::vec4 world =
                m * glm::vec4(localX, 0.0f, streetZ - 5.2f, 1.0f);

            lamp(world.x, world.z);
        }

        // Lamps along the road beside the park.
        for (float worldZ = roadStartZ + 8.0f;
             worldZ < roadEndZ;
             worldZ += 20.0f) {
            lamp(parkRoadWorldX + 5.5f, worldZ);
        }
    }

    // ---------------------------------------------------------
    // 1. Seashell dome
    // ---------------------------------------------------------

    void buildShellHouse(const glm::mat4& m) {
        const glm::vec3 pink(1.0f, 0.68f, 0.70f);
        const glm::vec3 cream(1.0f, 0.92f, 0.82f);

        const float A = 5.0f;
        const float H = 4.0f;

        octagon(
            m, A, H,
            cream, SANDY,
            {0.85f, 0.35f, 0.45f},
            {2.2f}
        );

        for (float angle : {-90.0f, 90.0f, 180.0f}) {
            window(
                glm::rotate(m, glm::radians(angle), glm::vec3(0, 1, 0)),
                0, 2.2f, A
            );
        }

        add(DOME, m, {0, H, 0}, {11.2f, 8.0f, 11.2f}, pink);

        for (int rib = 0; rib < 10; rib++) {
            float b = rib * 6.283185f / 10;

            for (int k = 1; k <= 14; k++) {
                float a = k * 1.570796f / 15;
                float r = 5.62f * std::sin(a);
                float size = 0.25f + 0.3f * std::sin(a);

                add(
                    BALL, m,
                    {
                        r * std::cos(b),
                        H + 4.02f * std::cos(a),
                        r * std::sin(b)
                    },
                    glm::vec3(size),
                    cream
                );
            }
        }

        add(
            BALL, m,
            {0, H + 4.4f, 0},
            glm::vec3(1.1f),
            {0.97f, 0.97f, 1.0f}
        );

        invisible(m, {0, H + 0.6f, 0}, {9.6f, 1.2f, 9.6f});
        invisible(m, {0, H + 2.0f, 0}, {8.0f, 1.6f, 8.0f});
        invisible(m, {0, H + 3.6f, 0}, {4.6f, 1.6f, 4.6f});

        add(
            BALL, m,
            {-2.5f, 0.6f, -2.5f},
            {2.0f, 1.2f, 2.0f},
            {0.5f, 0.8f, 0.75f}
        );

        add(
            CYL, m,
            {2.3f, 0.6f, -2.3f},
            {0.3f, 1.2f, 0.3f},
            cream
        );

        add(
            CYL, m,
            {2.3f, 1.25f, -2.3f},
            {2.0f, 0.15f, 2.0f},
            pink
        );
    }

    // ---------------------------------------------------------
    // 2. Coral tower
    // ---------------------------------------------------------

    void buildCoralTower(const glm::mat4& m) {
        const glm::vec3 coral(0.95f, 0.45f, 0.35f);
        const glm::vec3 orange(1.0f, 0.62f, 0.25f);
        const glm::vec3 purple(0.55f, 0.3f, 0.7f);

        const float A = 4.0f;
        const float H = 9.0f;
        const float FLOOR = 4.4f;

        octagon(
            m, A, H,
            coral, SANDY,
            {0.35f, 0.25f, 0.6f},
            {2.2f, 6.8f}
        );

        block(
            m,
            {0, FLOOR, 1.6f},
            {7.2f, 0.3f, 4.0f},
            orange,
            WOODY
        );

        block(
            m,
            {-2.6f, FLOOR, -2.0f},
            {2.0f, 0.3f, 3.2f},
            orange,
            WOODY
        );

        block(
            m,
            {2.6f, FLOOR, -2.0f},
            {2.0f, 0.3f, 3.2f},
            orange,
            WOODY
        );

        for (float angle : {-90.0f, 90.0f, 180.0f}) {
            glm::mat4 turned = glm::rotate(
                m,
                glm::radians(angle),
                glm::vec3(0, 1, 0)
            );

            window(turned, 0, 2.2f, A);
            window(turned, 0, 6.8f, A);
        }

        window(m, 0, 6.8f, A);

        add(
            CYL, m,
            {0, H + 0.1f, 0},
            {9.8f, 0.35f, 9.8f},
            orange
        );

        add(
            CONE, m,
            {0, H + 0.2f, 0},
            {10.4f, 5.5f, 10.4f},
            purple
        );

        add(
            BALL, m,
            {0, H + 5.8f, 0},
            glm::vec3(0.8f),
            orange
        );

        invisible(m, {0, H + 0.6f, 0}, {8.0f, 1.2f, 8.0f});
        invisible(m, {0, H + 2.2f, 0}, {5.4f, 2.0f, 5.4f});
        invisible(m, {0, H + 4.2f, 0}, {2.6f, 2.0f, 2.6f});

        for (float angle : {45.0f, 135.0f, 225.0f, 315.0f}) {
            glm::mat4 t = glm::rotate(
                m,
                glm::radians(angle),
                glm::vec3(0, 1, 0)
            );

            add(
                CYL, t,
                {0, 1.6f, 4.7f},
                {0.6f, 3.2f, 0.6f},
                orange
            );

            add(
                BALL, t,
                {0, 3.3f, 4.7f},
                glm::vec3(1.0f),
                coral
            );

            glm::mat4 arm = glm::rotate(
                glm::translate(t, glm::vec3(0, 1.8f, 4.7f)),
                glm::radians(40.0f),
                glm::vec3(0, 0, 1)
            );

            add(
                CYL, arm,
                {0, 0.8f, 0},
                {0.35f, 1.6f, 0.35f},
                orange
            );

            add(
                BALL, arm,
                {0, 1.6f, 0},
                glm::vec3(0.6f),
                purple
            );

            invisible(t, {0, 1.8f, 4.7f}, {0.6f, 3.6f, 0.6f});
        }
    }

    // ---------------------------------------------------------
    // 3. Overturned boat
    // ---------------------------------------------------------

    void buildBoatHouse(const glm::mat4& m) {
        const glm::vec3 wall(0.55f, 0.75f, 0.80f);
        const glm::vec3 hull(0.55f, 0.33f, 0.18f);
        const glm::vec3 dark(0.35f, 0.2f, 0.1f);

        const float W = 7.0f;
        const float L = 10.0f;
        const float H = 3.8f;

        for (float s : {-1.0f, 1.0f}) {
            glm::mat4 side = glm::rotate(
                m,
                glm::radians(90.0f * s),
                glm::vec3(0, 1, 0)
            );

            blockWithWindows(
                side,
                {0, H / 2, W / 2},
                {L + 0.4f, H, 0.4f},
                wall,
                WOODY,
                {{-2.5f, 2.1f}, {2.5f, 2.1f}}
            );
        }

        block(
            m,
            {0, H / 2, -L / 2},
            {W, H, 0.4f},
            wall,
            WOODY
        );

        front(
            m,
            L / 2,
            W + 0.4f,
            H,
            wall,
            WOODY,
            {0.75f, 0.2f, 0.15f},
            true
        );

        for (float s : {-1.0f, 1.0f}) {
            glm::mat4 side = glm::rotate(
                m,
                glm::radians(90.0f * s),
                glm::vec3(0, 1, 0)
            );

            window(side, -2.5f, 2.1f, W / 2);
            window(side, 2.5f, 2.1f, W / 2);
        }

        window(m, -2.35f, 2.1f, L / 2);
        window(m, 2.35f, 2.1f, L / 2);

        block(
            m,
            {0, H + 0.15f, 0},
            {W + 0.8f, 0.3f, L + 0.8f},
            dark,
            WOODY
        );

        add(
            DOME, m,
            {0, H + 0.3f, 0},
            {8.6f, 6.4f, 12.6f},
            hull,
            WOODY
        );

        for (int k = -12; k <= 12; k++) {
            float z = k * 0.48f;

            float y = H + 0.3f +
                3.2f * std::sqrt(
                    1.0f - (z / 6.3f) * (z / 6.3f)
                );

            add(
                BALL, m,
                {0, y, z},
                {0.35f, 0.45f, 0.75f},
                dark
            );
        }

        invisible(m, {0, H + 1.2f, 0}, {6.6f, 1.8f, 10.0f});
        invisible(m, {0, H + 2.8f, 0}, {4.2f, 1.4f, 7.6f});

        // Chimney.
        add(
            CYL, m,
            {1.8f, H + 3.0f, -2.0f},
            {1.0f, 3.0f, 1.0f},
            {0.6f, 0.25f, 0.2f}
        );

        add(
            CYL, m,
            {1.8f, H + 4.6f, -2.0f},
            {1.3f, 0.3f, 1.3f},
            {0.2f, 0.2f, 0.2f}
        );

        invisible(
            m,
            {1.8f, H + 3.6f, -2.0f},
            {1.0f, 2.2f, 1.0f}
        );

        // Bed and pillow.
        block(
            m,
            {-2.2f, 0.4f, -3.2f},
            {2.0f, 0.8f, 3.0f},
            {0.85f, 0.3f, 0.3f},
            PLAIN
        );

        add(
            CUBE, m,
            {-2.2f, 0.95f, -4.2f},
            {1.6f, 0.35f, 0.7f},
            {0.95f, 0.95f, 0.95f}
        );
    }
};