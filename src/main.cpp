#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Camera.h"
#include "Mesh.h"
#include "Shader.h"
#include "Ship.h"
#include "Dock.h"

int main() {
    if (!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "SpongeBob World", nullptr, nullptr);
    if (!window) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return 1;
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    Shader shader("shaders/basic.vert", "shaders/basic.frag");
    Mesh grid = makeGrid();
    Mesh cube = makeCube();
    Ship ship;
    Dock dock;
    Camera camera;
    const float surface = 12.0f;
    float lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        float now = glfwGetTime();
        float dt = now - lastTime;
        lastTime = now;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);
        camera.update(window, dt);

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        if (height == 0) height = 1;
        glViewport(0, 0, width, height);
        glClearColor(0.0f, 0.3f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(glm::radians(60.0f), float(width) / height, 0.1f, 200.0f);
        shader.use();
        shader.set("viewProj", projection * camera.view());
        shader.set("cameraPos", camera.position);
        shader.set("time", now);

        // solid things first
        shader.set("waves", 0.0f);
        shader.set("alpha", 1.0f);
        shader.set("model", glm::mat4(1.0f));
        shader.set("color", glm::vec3(0.85f, 0.75f, 0.50f));
        grid.draw();

        // floating ship: sails in a circle and bobs
        float t = now * 0.2f;
        glm::vec3 pos(5 * cos(t), 1.3f + 0.1f * sin(now * 2), -16 + 5 * sin(t));
        glm::mat4 place = glm::translate(glm::mat4(1.0f), pos);
        place = glm::rotate(place, -t - glm::radians(90.0f), glm::vec3(0, 1, 0));
        ship.draw(shader, cube, place);


        dock.draw(shader, cube);

        // lagoon: the small sea inside the ocean
        shader.set("model", glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(0, 1.2f, -12)), glm::vec3(0.3f, 0.1f, 0.24f)));
        shader.set("color", glm::vec3(0.1f, 0.85f, 0.75f));
        shader.set("alpha", 0.6f);
        shader.set("waves", 0.1f);
        glDepthMask(GL_FALSE);
        grid.draw();
        glDepthMask(GL_TRUE);

        // see-through water last
        shader.set("model", glm::translate(glm::mat4(1.0f), glm::vec3(0, surface, 0)));
        shader.set("color", glm::vec3(0.3f, 0.7f, 0.9f));
        shader.set("alpha", 0.35f);
        shader.set("waves", 0.4f);
        glDepthMask(GL_FALSE);
        grid.draw();
        glDepthMask(GL_TRUE);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
