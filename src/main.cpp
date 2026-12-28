#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include "core/Camera.h"
#include "core/Terrain.h"
#include "core/Mesh.h"
#include "core/Texture.h"
#include "physics/Solids.h"
#include "core/Shader.h"
#include "vehicles/Submarine.h"
#include "vehicles/Puffer.h"
#include "vehicles/ShellBoat.h"
#include "vehicles/Ships.h"
#include "harbor/Props.h"
#include "harbor/Buoys.h"
#include "harbor/Dock.h"
#include "world/Particles.h"
#include "world/Sun.h"
#include "world/Jellyfish.h"
#include "amusement/AmusementPark.h"

// angle that turns a boat's front (+x) toward its direction of travel (dx, dz)
static float heading(float dx, float dz) { return (float)std::atan2(-dz, dx); }

// a place in the world with a direction to face
static glm::mat4 placeAt(glm::vec3 pos, float angle) {
    return glm::rotate(glm::translate(glm::mat4(1.0f), pos), angle, glm::vec3(0, 1, 0));
}

int main() {
    // ---------- window ----------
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

    // ---------- things we draw ----------
    Shader shader("shaders/basic.vert", "shaders/basic.frag");
    Mesh ground = makeGround(), sea = makeSea(), lagoon = makeLagoonWater();
    Mesh cube = makeCube(), ball = makeSphere(), cyl = makeCylinder();
    Texture sand(Texture::SAND), wood(Texture::WOOD);

    Dock dock;
    Props props;
    Buoys buoys;
    Submarine sub;
    Puffer puffer;
    ShellBoat shellBoat;
    CargoShip cargo;
    Galleon galleon;
    Jellyfish jellyfish;

    Camera camera;
    camera.solids = harborSolids();

    // zone 3: fenced amusement park, inland and away from the harbor.
    // yaw decides where the gate (zone +Z) looks. Use multiples of 90 degrees only:
    //     0 -> world +Z     1.5708 -> world +X (towards the middle of the world)
    //     3.1416 -> world -Z (towards the lagoon)     4.7124 -> world -X
    // To move the whole park change only x and z below:
    //     smaller x = farther from the harbor,  bigger z = farther inland.
    amusement::AmusementPark park({-76.0f, GROUND_Y, 82.0f}, 1.5708f);
    for (const Box& b : park.solids()) camera.solids.push_back(b);

    float hatch = 0.0f;
    bool interactWasDown = false;   // F key edge detection
    float lastTime = (float)glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        // ---------- time and input ----------
        float now = (float)glfwGetTime();
        float dt = now - lastTime;
        lastTime = now;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);
        camera.update(window, dt);
        camera.movers.clear();
        buoys.update(camera.position, dt);
        park.update(dt);
        for (const Box& b : park.movers()) camera.movers.push_back(b);   // doors

        float target = glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS ? 100.0f : 0.0f;   // E opens the hatch
        hatch += (target - hatch) * glm::min(1.0f, 4.0f * dt);

        // F opens / closes the nearest park door within reach
        bool interactDown = glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS;
        if (interactDown && !interactWasDown) park.interact(camera.position);
        interactWasDown = interactDown;

        // ---------- where the boats are right now ----------
        // every boat sails an oval: center (cx, cz), half-sizes (rx, rz), speed (negative = other way)
        glm::vec3 fishPos, subPos, shellPos, cargoPos, galleonPos;
        float fishAng, subAng, shellAng, cargoAng, galleonAng;
        auto oval = [&](glm::vec3& pos, float& angle, float cx, float cz, float rx, float rz,
                        float speed, float lift, float phase) {
            float s = now * speed + phase;
            pos = glm::vec3(cx + rx * std::cos(s), LAGOON_Y + lift + 0.1f * std::sin(now * 2 + phase), cz + rz * std::sin(s));
            angle = heading(-rx * std::sin(s) * speed, rz * std::cos(s) * speed);
        };
        // 5 lanes around the same center: they never cross, so boats never meet.
        // inner lane = small boat, outer lane = biggest ship. (center x, center z, half-width, half-length, speed, lift, start)
        oval(fishPos,    fishAng,    0, -100,  30, 10,  0.10f,   0.4f, 0);
        oval(subPos,     subAng,     0, -100,  50, 18,  0.06f,   0.1f, 2);
        oval(shellPos,   shellAng,   0, -100,  70, 26,  0.045f,  0.3f, 3);
        oval(galleonPos, galleonAng, 0, -100,  95, 36, -0.03f,   1.0f, 4);
        oval(cargoPos,   cargoAng,   0, -100, 135, 50,  0.02f,   1.2f, 1);

        glm::mat4 fishPlace    = placeAt(fishPos, fishAng),       subPlace     = placeAt(subPos, subAng);
        glm::mat4 shellPlace   = placeAt(shellPos, shellAng),     cargoPlace   = placeAt(cargoPos, cargoAng);
        glm::mat4 galleonPlace = placeAt(galleonPos, galleonAng);

        auto addSolids = [&](const std::vector<Box>& boxes) {
            camera.movers.insert(camera.movers.end(), boxes.begin(), boxes.end());
        };
        addSolids(submarineSolids(subPlace, hatch));
        addSolids(pufferSolids(fishPlace));
        addSolids(shellSolids(shellPlace));
        addSolids(cargoSolids(cargoPlace));
        addSolids(galleonSolids(galleonPlace));

        // ---------- screen ----------
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        if (height == 0) height = 1;
        glViewport(0, 0, width, height);

        bool under = camera.position.y < SURFACE;     // inside the ocean, or above it?
        glClearColor(under ? 0.10f : 0.30f, under ? 0.45f : 0.50f, 0.65f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(glm::radians(60.0f), float(width) / height, 0.3f, 800.0f);
        shader.use();
        shader.set("viewProj", projection * camera.view());
        shader.set("cameraPos", camera.position);
        shader.set("time", now);
        shader.set("surfaceY", SURFACE);
        shader.setInt("tex", 0);
        shader.setInt("useTex", 0);
        shader.setInt("glow", 0);
        shader.set("waves", 0.0f);
        shader.set("alpha", 1.0f);

        glm::vec3 lights[3] = {{-5.5f, 7.2f, 1.0f}, {5.5f, 7.2f, 1.0f}, subPos};
        shader.setArray("lightPos", lights, 3);
        const auto& parkLights = park.lightPositions();
        shader.setArray("parkLightPos", parkLights.data(), static_cast<int>(parkLights.size()));

        // ---------- solid things ----------
        shader.set("model", glm::mat4(1.0f));                    // sand
        shader.set("color", glm::vec3(0.85f, 0.75f, 0.50f));
        sand.bind(0);
        shader.setInt("useTex", 1);
        ground.draw();

        wood.bind(0);                                            // dock
        dock.draw(shader, cube);
        shader.setInt("useTex", 0);

        props.draw(shader, cube, ball, cyl, now, buoys.pos);
        sub.draw(shader, cube, ball, cyl, subPlace, now, hatch);
        puffer.draw(shader, cube, ball, fishPlace, now);
        shellBoat.draw(shader, cube, ball, shellPlace, now);
        cargo.draw(shader, cube, cyl, cargoPlace, now);
        galleon.draw(shader, cube, cyl, ball, galleonPlace, now);
        park.drawSolid(shader);

        // ---------- see-through things ----------
        jellyfish.draw(shader, ball, now);
        park.drawTransparent(shader);
        if (under) drawParticles(shader, cube, camera.position, now);
        drawSun(shader, ball, camera.position);

        glm::vec3 waterColor = under ? glm::vec3(0.3f, 0.7f, 0.9f) : glm::vec3(0.08f, 0.35f, 0.55f);
        float waterAlpha = under ? 0.35f : 0.8f;
        glDepthMask(GL_FALSE);

        shader.set("model", glm::translate(glm::mat4(1.0f), glm::vec3(0, LAGOON_Y, 0)));   // inner sea
        shader.set("color", waterColor);
        shader.set("alpha", waterAlpha);
        shader.set("waves", 0.04f);
        lagoon.draw();

        shader.set("model", glm::translate(glm::mat4(1.0f), glm::vec3(0, SURFACE, 0)));    // outer sea
        shader.set("waves", 0.4f);
        sea.draw();

        glDepthMask(GL_TRUE);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
