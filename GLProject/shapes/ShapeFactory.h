#pragma once
#include "graphics/Mesh.h"

// Builds primitive meshes procedurally (all centered at the origin, CCW winding).
namespace ShapeFactory {
    Mesh cube(float size = 1.0f);
    Mesh sphere(float radius = 0.5f, int sectors = 36, int stacks = 18);
    Mesh cylinder(float radius = 0.5f, float height = 1.0f, int segments = 36);
    Mesh cone(float radius = 0.5f, float height = 1.0f, int segments = 36);
}
