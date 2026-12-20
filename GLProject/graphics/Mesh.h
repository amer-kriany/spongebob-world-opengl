#pragma once
#include <vector>
#include <glad/glad.h>
#include "graphics/Vertex.h"

// Owns the GPU buffers (VAO/VBO/EBO) of one indexed mesh.
// Move-only: copying would lead to double deletion of the buffers.
class Mesh {
public:
    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void draw() const;

private:
    void release();

    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLuint m_ebo = 0;
    GLsizei m_indexCount = 0;
};
