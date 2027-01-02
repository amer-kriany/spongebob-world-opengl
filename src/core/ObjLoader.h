#pragma once
#include <fstream>
#include <sstream>
#include <string>
#include "core/Mesh.h"

// reads a simple .obj file: "v x y z" = a point, "f a b c" = a triangle
inline Mesh loadObj(const std::string& path) {
    std::ifstream file(path);
    std::vector<glm::vec3> points, triangles;
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream in(line);
        std::string type;
        in >> type;

        if (type == "v") {
            glm::vec3 p;
            in >> p.x >> p.y >> p.z;
            points.push_back(p);
        } else if (type == "f") {
            for (int i = 0; i < 3; i++) {
                int index;
                in >> index;
                triangles.push_back(points[index - 1]);   // obj counts from 1
            }
        }
    }
    return Mesh(triangles);
}