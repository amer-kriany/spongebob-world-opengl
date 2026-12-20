// Temporary test scene: verifies Mesh / Transform / ShapeFactory / normals / winding.
// Will be replaced by Application once the core is validated.
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <learnopengl/shader_m.h>
#include <learnopengl/camera.h>

#include "scene/Transform.h"
#include "shapes/ShapeFactory.h"

namespace {
    constexpr int kWidth = 1280;
    constexpr int kHeight = 720;

    Camera g_camera(glm::vec3(0.0f, 0.0f, 6.0f));
    float g_lastX = kWidth / 2.0f, g_lastY = kHeight / 2.0f;
    bool g_firstMouse = true;

    void onMouse(GLFWwindow*, double x, double y)
    {
        if (g_firstMouse) { g_lastX = (float)x; g_lastY = (float)y; g_firstMouse = false; }
        g_camera.ProcessMouseMovement((float)x - g_lastX, g_lastY - (float)y);
        g_lastX = (float)x; g_lastY = (float)y;
    }

    void onResize(GLFWwindow*, int w, int h) { glViewport(0, 0, w, h); }

    void processInput(GLFWwindow* w, float dt)
    {
        if (glfwGetKey(w, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(w, true);
        if (glfwGetKey(w, GLFW_KEY_W) == GLFW_PRESS) g_camera.ProcessKeyboard(FORWARD, dt);
        if (glfwGetKey(w, GLFW_KEY_S) == GLFW_PRESS) g_camera.ProcessKeyboard(BACKWARD, dt);
        if (glfwGetKey(w, GLFW_KEY_A) == GLFW_PRESS) g_camera.ProcessKeyboard(LEFT, dt);
        if (glfwGetKey(w, GLFW_KEY_D) == GLFW_PRESS) g_camera.ProcessKeyboard(RIGHT, dt);
    }
}

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(kWidth, kHeight, "Underwater World", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, onResize);
    glfwSetCursorPosCallback(window, onMouse);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);          // if a shape disappears or looks inside-out, its winding is wrong

    {   // scope: GPU objects must be destroyed before glfwTerminate()
        Shader shader("./shaders/vs/basic.vs", "./shaders/fs/basic.fs");

        Mesh cube     = ShapeFactory::cube();
        Mesh sphere   = ShapeFactory::sphere();
        Mesh cylinder = ShapeFactory::cylinder();
        Mesh cone     = ShapeFactory::cone();

        Transform tCube, tSphere, tCylinder, tCone;
        tCube.position     = {-3.0f, 0.0f, 0.0f};
        tSphere.position   = {-1.0f, 0.0f, 0.0f};
        tCylinder.position = { 1.0f, 0.0f, 0.0f};
        tCone.position     = { 3.0f, 0.0f, 0.0f};

        const glm::mat4 projection = glm::perspective(glm::radians(45.0f),
                                                      (float)kWidth / kHeight, 0.1f, 100.0f);
        float lastFrame = 0.0f;

        while (!glfwWindowShouldClose(window)) {
            const float now = (float)glfwGetTime();
            const float dt = now - lastFrame;
            lastFrame = now;
            processInput(window, dt);

            glClearColor(0.0f, 0.2f, 0.4f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            shader.use();
            shader.setMat4("projection", projection);
            shader.setMat4("view", g_camera.GetViewMatrix());
            shader.setVec3("lightDir", glm::normalize(glm::vec3(-0.4f, -1.0f, -0.6f)));
            shader.setVec3("lightColor", glm::vec3(1.0f));

            for (Transform* t : {&tCube, &tCylinder, &tCone}) t->rotation.y = now;

            auto drawShape = [&](const Mesh& m, const Transform& t, const glm::vec3& color) {
                shader.setMat4("model", t.matrix());
                shader.setVec3("objectColor", color);
                m.draw();
            };
            drawShape(cube,     tCube,     {1.0f, 0.4f, 0.4f});
            drawShape(sphere,   tSphere,   {0.4f, 1.0f, 0.5f});
            drawShape(cylinder, tCylinder, {1.0f, 0.9f, 0.3f});
            drawShape(cone,     tCone,     {0.8f, 0.5f, 1.0f});

            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    }

    glfwTerminate();
    return 0;
}
