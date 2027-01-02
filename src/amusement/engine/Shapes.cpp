#include "amusement/engine/Shapes.h"

#include <cmath>
#include <vector>
#include "amusement/engine/Math.h"

namespace amusement
{

    Mesh makeCone(int segments)
    {
        std::vector<glm::vec3> p;
        const glm::vec3 apex(0.0f, 0.5f, 0.0f), center(0.0f, -0.5f, 0.0f);
        for (int i = 0; i < segments; ++i)
        {
            const float a = math::kTwoPi * i / segments;
            const float b = math::kTwoPi * (i + 1) / segments;
            const glm::vec3 a0(0.5f * std::cos(a), -0.5f, 0.5f * std::sin(a));
            const glm::vec3 b0(0.5f * std::cos(b), -0.5f, 0.5f * std::sin(b));
            p.insert(p.end(), {a0, b0, apex});   // side
            p.insert(p.end(), {center, b0, a0}); // base
        }
        return Mesh(p);
    }

    Mesh makeDisc(int segments)
    {
        std::vector<glm::vec3> p;
        for (int i = 0; i < segments; ++i)
        {
            const float a = math::kTwoPi * i / segments;
            const float b = math::kTwoPi * (i + 1) / segments;
            const glm::vec3 a0(0.5f * std::cos(a), -0.5f, 0.5f * std::sin(a)), a1(0.5f * std::cos(a), 0.5f, 0.5f * std::sin(a));
            const glm::vec3 b0(0.5f * std::cos(b), -0.5f, 0.5f * std::sin(b)), b1(0.5f * std::cos(b), 0.5f, 0.5f * std::sin(b));
            p.insert(p.end(), {a0, b0, a1, a1, b0, b1});               // side
            p.insert(p.end(), {glm::vec3(0.0f, 0.5f, 0.0f), a1, b1});  // top
            p.insert(p.end(), {glm::vec3(0.0f, -0.5f, 0.0f), b0, a0}); // bottom
        }
        return Mesh(p);
    }

    Mesh makeTorus(float majorRadius, float minorRadius, int segments, int sides)
    {
        auto point = [&](int i, int j)
        {
            const float u = math::kTwoPi * i / segments;
            const float v = math::kTwoPi * j / sides;
            const float ring = majorRadius + minorRadius * std::cos(v);
            return glm::vec3(ring * std::cos(u), minorRadius * std::sin(v), ring * std::sin(u));
        };

        std::vector<glm::vec3> p;
        for (int i = 0; i < segments; ++i)
            for (int j = 0; j < sides; ++j)
                p.insert(p.end(), {point(i, j), point(i, j + 1), point(i + 1, j),
                                   point(i + 1, j), point(i, j + 1), point(i + 1, j + 1)});
        return Mesh(p);
    }

    ShapeLibrary ShapeLibrary::create()
    {
        ShapeLibrary lib;
        lib.cube = std::make_shared<Mesh>(makeCube());
        lib.sphere = std::make_shared<Mesh>(makeSphere());
        lib.cylinder = std::make_shared<Mesh>(makeCylinder());
        lib.cone = std::make_shared<Mesh>(makeCone(20));
        lib.disc = std::make_shared<Mesh>(makeDisc(64));
        lib.torus = std::make_shared<Mesh>(makeTorus(1.0f, 0.025f, 106, 30));
        return lib;
    }

}