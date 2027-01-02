#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

// loads, compiles and uses a shader program
class Shader {
public:
    Shader(const std::string& vert, const std::string& frag) {
        GLuint v = compile(GL_VERTEX_SHADER, vert);
        GLuint f = compile(GL_FRAGMENT_SHADER, frag);
        id = glCreateProgram();
        glAttachShader(id, v);
        glAttachShader(id, f);
        glLinkProgram(id);
        glDeleteShader(v);
        glDeleteShader(f);
    }

    void use() const { glUseProgram(id); }
    GLint location(const char* name) const { return glGetUniformLocation(id, name); }
    void setInt(const char* name, int i) const { glUniform1i(glGetUniformLocation(id, name), i); }
    void setArray(const char* name, const glm::vec3* v, int n) const { glUniform3fv(glGetUniformLocation(id, name), n, glm::value_ptr(v[0])); }
    void set(const char* name, float f) const { glUniform1f(glGetUniformLocation(id, name), f); }

    void set(const char* name, const glm::mat4& m) const {
        glUniformMatrix4fv(glGetUniformLocation(id, name), 1, GL_FALSE, glm::value_ptr(m));
    }

    void set(const char* name, const glm::vec3& v) const {
        glUniform3fv(glGetUniformLocation(id, name), 1, glm::value_ptr(v));
    }

private:
    GLuint id;

    static GLuint compile(GLenum type, const std::string& path) {
        std::ifstream file(ROOT + path);
        std::stringstream text;
        text << file.rdbuf();
        std::string code = text.str();
        const char* source = code.c_str();

        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        GLint ok;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char log[512];
            glGetShaderInfoLog(shader, 512, nullptr, log);
            std::cout << path << ": " << log << std::endl;
        }
        return shader;
    }
};
