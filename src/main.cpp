#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Camera.h"
#include "Mesh.h"
#include "Texture.h"
#include "Solids.h"
#include "Shader.h"
#include "Submarine.h"
#include "Puffer.h"
#include "ShellBoat.h"
#include "Props.h"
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
    Mesh ball = makeSphere();
    Mesh cyl = makeCylinder();
    Submarine sub;
    Puffer puffer;
    ShellBoat shellBoat;
    Props props;
    Dock dock;
    Camera camera;
    camera.solids = harborSolids();
    Texture sand(Texture::SAND), wood(Texture::WOOD);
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
        shader.setInt("tex", 0);
        shader.setInt("useTex", 0);

        // solid things first
        shader.set("waves", 0.0f);
        shader.set("alpha", 1.0f);
        shader.set("model", glm::mat4(1.0f));
        shader.set("color", glm::vec3(0.85f, 0.75f, 0.50f));
        sand.bind(0); shader.setInt("useTex", 1);
        grid.draw();

        shader.setInt("useTex", 0);
        // floating ship: sails in a circle and bobs
        float t = now * 0.2f;
        glm::vec3 pos(14 * cos(t), 1.3f + 0.1f * sin(now * 2), -28 + 12 * sin(t));
        glm::vec3 lights[3] = {{-5.5f, 7.2f, 1.0f}, {5.5f, 7.2f, 1.0f}, pos};
        shader.setArray("lightPos", lights, 3);
        glm::mat4 place = glm::translate(glm::mat4(1.0f), pos);
        place = glm::rotate(place, -t - glm::radians(90.0f), glm::vec3(0, 1, 0));
        sub.draw(shader, cube, ball, cyl, place, now);


        // puffer boat: swims in a flat oval in front of the dock
        float a = now * 0.3f;
        glm::mat4 fish = glm::translate(glm::mat4(1.0f), glm::vec3(9 * cos(a), 1.6f + 0.15f * sin(now * 2), -12 + 2 * sin(a)));
        fish = glm::rotate(fish, static_cast<float>(atan2(-2 * cos(a), -9 * sin(a))), glm::vec3(0, 1, 0));
        puffer.draw(shader, cube, ball, fish, now);

        // shell ride: big oval, far side of the lagoon
        float b = now * 0.25f + 3.0f;
        glm::mat4 shellPos = glm::translate(glm::mat4(1.0f), glm::vec3(20 * cos(b), 1.5f + 0.15f * sin(now * 2), -32 + 6 * sin(b)));
        shellPos = glm::rotate(shellPos, (float)atan2(-6 * cos(b), -20 * sin(b)), glm::vec3(0, 1, 0));
        shellBoat.draw(shader, cube, ball, shellPos, now);
        props.draw(shader, cube, ball, cyl, now);

        wood.bind(0); shader.setInt("useTex", 1);
        dock.draw(shader, cube);
        shader.setInt("useTex", 0);

        // lagoon: the small sea inside the ocean
        shader.set("model", glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(0, 1.2f, -25)), glm::vec3(0.95f, 0.1f, 0.5f)));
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
