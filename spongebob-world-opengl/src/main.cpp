#include <glad/glad.h>
#include <GLFW/glfw3.h>

int main() {
    // 1. start GLFW and ask for OpenGL 3.3 Core
    if (!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 2. open the window
    GLFWwindow* window = glfwCreateWindow(1280, 720, "SpongeBob World", nullptr, nullptr);
    if (!window) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);

    // 3. load OpenGL functions
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return 1;

    // 4. draw loop
    while (!glfwWindowShouldClose(window)) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        glClearColor(0.5f, 0.5f, 0.5f, 1.0f); // sea blue
        glClear(GL_COLOR_BUFFER_BIT);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
