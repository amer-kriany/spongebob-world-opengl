#include "shapes/ShapeFactory.h"
#include <cmath>

namespace {
    constexpr float kPi = 3.14159265358979f;

    struct MeshData {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
    };

    void addTriangle(MeshData& d, unsigned a, unsigned b, unsigned c)
    {
        d.indices.insert(d.indices.end(), {a, b, c});
    }

    // Flat disc used as a cylinder/cone cap. facingUp: normal +Y, otherwise -Y.
    void addCap(MeshData& d, float radius, float y, int segments, bool facingUp)
    {
        const float ny = facingUp ? 1.0f : -1.0f;
        const unsigned center = static_cast<unsigned>(d.vertices.size());
        d.vertices.push_back({{0.0f, y, 0.0f}, {0.0f, ny, 0.0f}, {0.5f, 0.5f}});

        for (int j = 0; j <= segments; ++j) {
            const float phi = 2.0f * kPi * j / segments;
            const float x = std::cos(phi), z = std::sin(phi);
            d.vertices.push_back({{radius * x, y, radius * z}, {0.0f, ny, 0.0f},
                                  {0.5f + 0.5f * x, 0.5f + 0.5f * z}});
        }
        for (int j = 0; j < segments; ++j) {
            const unsigned k = center + 1 + j;
            if (facingUp) addTriangle(d, center, k + 1, k);
            else          addTriangle(d, center, k, k + 1);
        }
    }
}

namespace ShapeFactory {

Mesh cube(float size)
{
    struct Face { glm::vec3 n, u, v; };
    // u x v == n for every face -> counter-clockwise when seen from outside
    const Face faces[6] = {
        {{ 1, 0, 0}, {0, 0,-1}, {0, 1, 0}},
        {{-1, 0, 0}, {0, 0, 1}, {0, 1, 0}},
        {{ 0, 1, 0}, {1, 0, 0}, {0, 0,-1}},
        {{ 0,-1, 0}, {1, 0, 0}, {0, 0, 1}},
        {{ 0, 0, 1}, {1, 0, 0}, {0, 1, 0}},
        {{ 0, 0,-1}, {-1,0, 0}, {0, 1, 0}},
    };
    const glm::vec2 corners[4] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
    const glm::vec2 uvs[4]     = {{0, 0}, {1, 0}, {1, 1}, {0, 1}};

    MeshData d;
    const float h = size * 0.5f;
    for (const Face& f : faces) {
        const unsigned base = static_cast<unsigned>(d.vertices.size());
        for (int i = 0; i < 4; ++i) {
            glm::vec3 p = (f.n + f.u * corners[i].x + f.v * corners[i].y) * h;
            d.vertices.push_back({p, f.n, uvs[i]});
        }
        addTriangle(d, base, base + 1, base + 2);
        addTriangle(d, base, base + 2, base + 3);
    }
    return Mesh(d.vertices, d.indices);
}

Mesh sphere(float radius, int sectors, int stacks)
{
    MeshData d;
    for (int i = 0; i <= stacks; ++i) {
        const float theta = kPi * i / stacks;            // 0 (top) -> pi (bottom)
        for (int j = 0; j <= sectors; ++j) {
            const float phi = 2.0f * kPi * j / sectors;
            glm::vec3 n(std::sin(theta) * std::cos(phi),
                        std::cos(theta),
                        std::sin(theta) * std::sin(phi));
            d.vertices.push_back({n * radius, n,
                                  {static_cast<float>(j) / sectors, 1.0f - static_cast<float>(i) / stacks}});
        }
    }
    for (int i = 0; i < stacks; ++i) {
        for (int j = 0; j < sectors; ++j) {
            const unsigned a = i * (sectors + 1) + j;
            const unsigned b = a + sectors + 1;
            if (i != 0)          addTriangle(d, a, a + 1, b);
            if (i != stacks - 1) addTriangle(d, a + 1, b + 1, b);
        }
    }
    return Mesh(d.vertices, d.indices);
}

Mesh cylinder(float radius, float height, int segments)
{
    MeshData d;
    const float h = height * 0.5f;
    for (int j = 0; j <= segments; ++j) {
        const float phi = 2.0f * kPi * j / segments;
        const float x = std::cos(phi), z = std::sin(phi);
        const float u = static_cast<float>(j) / segments;
        d.vertices.push_back({{radius * x, -h, radius * z}, {x, 0, z}, {u, 0}});
        d.vertices.push_back({{radius * x,  h, radius * z}, {x, 0, z}, {u, 1}});
    }
    for (int j = 0; j < segments; ++j) {
        const unsigned b0 = 2 * j, t0 = b0 + 1, b1 = b0 + 2, t1 = b0 + 3;
        addTriangle(d, b0, t0, b1);
        addTriangle(d, b1, t0, t1);
    }
    addCap(d, radius,  h, segments, true);
    addCap(d, radius, -h, segments, false);
    return Mesh(d.vertices, d.indices);
}

Mesh cone(float radius, float height, int segments)
{
    MeshData d;
    const float h = height * 0.5f;
    for (int j = 0; j <= segments; ++j) {
        const float phi = 2.0f * kPi * j / segments;
        const float x = std::cos(phi), z = std::sin(phi);
        const float u = static_cast<float>(j) / segments;
        const glm::vec3 n = glm::normalize(glm::vec3(height * x, radius, height * z));
        d.vertices.push_back({{radius * x, -h, radius * z}, n, {u, 0}});
        d.vertices.push_back({{0.0f, h, 0.0f}, n, {u, 1}});     // apex (one per segment for smooth normals)
    }
    for (int j = 0; j < segments; ++j) {
        const unsigned b0 = 2 * j, t0 = b0 + 1, b1 = b0 + 2;
        addTriangle(d, b0, t0, b1);
    }
    addCap(d, radius, -h, segments, false);
    return Mesh(d.vertices, d.indices);
}

} // namespace ShapeFactory
