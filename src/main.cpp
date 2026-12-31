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
#include "vehicles/SubCollision.h"
#include "vehicles/Puffer.h"
#include "vehicles/ShellBoat.h"
#include "vehicles/CargoShip.h"
#include "vehicles/Galleon.h"

#include "harbor/Props.h"
#include "harbor/Buoys.h"
#include "harbor/Dock.h"

#include "world/Particles.h"
#include "world/Sun.h"
#include "world/Jellyfish.h"
#include "world/Reflection.h"
#include "world/Bubbles.h"

#include "amusement/AmusementPark.h"
#include "world/Houses.h"
#include "house/PineappleHouse.h"

#include "world/Audio.h" // keep last
#include <utility>

// Angle that turns a boat's front (+X) toward its direction of travel.
static float heading(float dx, float dz) {
    return (float)std::atan2(-dz, dx);
}

// A place in the world with a direction to face.
static glm::mat4 placeAt(glm::vec3 pos, float angle) {
    return glm::rotate(
        glm::translate(glm::mat4(1.0f), pos),
        angle,
        glm::vec3(0, 1, 0)
    );
}

// The highest sand under the whole submarine.
static float groundUnderSub(glm::vec3 pos, float angle) {
    glm::mat4 place = placeAt(pos, angle);

    float highest = seabedHeight(pos.x, pos.z);

    for (float x : {-2.8f, 0.0f, 2.5f}) {
        for (float z : {-1.2f, 0.0f, 1.2f}) {
            glm::vec3 p(place * glm::vec4(x, 0.0f, z, 1.0f));

            highest = glm::max(
                highest,
                (float)seabedHeight(p.x, p.z)
            );
        }
    }

    return highest;
}

int main() {

    // ---------- window ----------

    if (!glfwInit())
        return 1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        1280,
        720,
        "SpongeBob World",
        nullptr,
        nullptr
    );

    if (!window) {
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        return 1;

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


    // ---------- things we draw ----------

    Shader shader("shaders/basic.vert", "shaders/basic.frag");

    Mesh ground = makeGround();
    Mesh sea = makeSea();
    Mesh lagoon = makeLagoonWater();

    Mesh cube = makeCube();
    Mesh ball = makeSphere();
    Mesh cyl = makeCylinder();

    Texture sand(Texture::SAND);
    Texture wood(Texture::WOOD);

    Dock dock;
    Props props;
    Buoys buoys;

    Submarine sub;
    Puffer puffer;
    ShellBoat shellBoat;
    CargoShip cargo;
    Galleon galleon;

    Jellyfish jellyfish;

    Reflection reflection;
    Reflection houseMirror;

    Bubbles bubbles;
    Audio audio;


    // ---------- camera ----------

    Camera camera;
    camera.solids = harborSolids();


    // ---------- amusement park ----------

    amusement::AmusementPark park(
        {-76.0f, GROUND_Y, 82.0f},
        1.5708f
    );

    for (const Box& b : park.solids())
        camera.solids.push_back(b);


    // ---------- three houses ----------

    Houses houses(park.solids());

    for (const Box& b : houses.solids())
        camera.solids.push_back(b);


    // ---------- pineapple house ----------

    PineappleHouse house({30.0f, GROUND_Y, 40.0f});

    for (const Box& b : house.solids())
        camera.solids.push_back(b);

    bool eWasDown = false;
    bool houseOwnsE = false;


    // ---------- gameplay state ----------

    float hatch = 0.0f;

    bool sitting = false;
    float lastSubAng = 0.0f;

    glm::vec3 manualSubPos(0.0f);
    glm::vec3 subVelocity(0.0f);

    float manualSubAng = 0.0f;
    bool manualSubInitialized = false;

    float night = 0.0f;
    bool nWasDown = false;

    bool headlights = false;
    bool lWasDown = false;

    bool interactWasDown = false;

    float lastTime = (float)glfwGetTime();


    // ============================================================
    // MAIN LOOP
    // ============================================================

    while (!glfwWindowShouldClose(window)) {

        // ---------- time and input ----------

        float now = (float)glfwGetTime();
        float dt = now - lastTime;
        lastTime = now;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        camera.update(window, dt, !sitting);

        bool nDown = glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS;

        if (nDown && !nWasDown)
            night = 1.0f - night;

        nWasDown = nDown;

        bool lDown = glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS;

        if (lDown && !lWasDown)
            headlights = !headlights;

        lWasDown = lDown;


        // ---------- update moving objects ----------

        camera.movers.clear();

        buoys.update(camera.position, dt);

        park.update(dt);

        for (const Box& b : park.movers())
            camera.movers.push_back(b);

        houses.update(dt, camera.position);

        for (const Box& b : houses.movers())
            camera.movers.push_back(b);


        // ---------- Pineapple House ----------

        if (sitting)
            house.dropHeld();

        house.update(
            dt,
            now,
            camera.position,
            camera.forward()
        );

        bool eDown = glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS;

        // E interacts with the Pineapple House when an action is available.
        // Otherwise, E controls the submarine hatch.

        if (eDown &&
            !eWasDown &&
            !sitting &&
            house.action() != PineappleHouse::Action::None) {

            house.interact();
            houseOwnsE = true;
        }

        if (!eDown)
            houseOwnsE = false;

        eWasDown = eDown;

        for (const Box& b : house.movers())
            camera.movers.push_back(b);


        // E opens the submarine hatch only when the house does not own E.

        float target = (eDown && !houseOwnsE)
            ? 100.0f
            : 0.0f;

        hatch += (target - hatch) * glm::min(1.0f, 4.0f * dt);


        // ---------- F opens / closes nearby park or house doors ----------

        bool interactDown = glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS;

        bool pressedF = interactDown && !interactWasDown;

        if (pressedF) {
            park.interact(camera.position);
            houses.interact(camera.position);
        }

        interactWasDown = interactDown;


        // ---------- where the boats are right now ----------

        glm::vec3 fishPos, subPos, shellPos, cargoPos, galleonPos;

        float fishAng, subAng, shellAng, cargoAng, galleonAng;

        auto oval = [&](
            glm::vec3& pos,
            float& angle,
            float cx,
            float cz,
            float rx,
            float rz,
            float speed,
            float lift,
            float phase
        ) {
            float s = now * speed + phase;

            pos = glm::vec3(
                cx + rx * std::cos(s),
                LAGOON_Y + lift + 0.1f * std::sin(now * 2 + phase),
                cz + rz * std::sin(s)
            );

            angle = heading(
                -rx * std::sin(s) * speed,
                rz * std::cos(s) * speed
            );
        };


        // Five lanes around the same center.

        oval(fishPos, fishAng, 0, -100, 30, 10, 0.10f, 0.4f, 0);

        oval(subPos, subAng, 0, -100, 50, 18, 0.06f, -3.5f, 2);

        oval(shellPos, shellAng, 0, -100, 70, 26, 0.045f, 0.3f, 3);

        oval(galleonPos, galleonAng, 0, -100, 95, 36, -0.03f, 1.0f, 4);

        oval(cargoPos, cargoAng, 0, -100, 135, 50, 0.02f, 1.2f, 1);


        // ---------- manual submarine controls ----------

        if (sitting) {

            if (!manualSubInitialized) {
                manualSubPos = subPos;
                manualSubAng = subAng;
                manualSubInitialized = true;
            }

            auto down = [&](int key) {
                return glfwGetKey(window, key) == GLFW_PRESS;
            };

            float driveDt = glm::min(dt, 0.05f);

            float speed = down(GLFW_KEY_LEFT_SHIFT) ? 18.0f : 10.0f;

            bool drifting = down(GLFW_KEY_Q);

            float throttle =
                (down(GLFW_KEY_W) ? 1.0f : 0.0f) -
                (down(GLFW_KEY_S) ? 1.0f : 0.0f);

            float steering =
                (down(GLFW_KEY_D) ? 1.0f : 0.0f) -
                (down(GLFW_KEY_A) ? 1.0f : 0.0f);

            float vertical =
                (down(GLFW_KEY_SPACE) ? 1.0f : 0.0f) -
                (down(GLFW_KEY_LEFT_CONTROL) ? 1.0f : 0.0f);


            // Remember the last safe spot.

            glm::vec3 oldPos = manualSubPos;
            float oldAng = manualSubAng;


            // Drifting turns faster.

            manualSubAng -= steering *
                (drifting ? 2.2f : 1.0f) *
                driveDt;


            // Submarine nose is local +X.

            glm::vec3 forward(
                std::cos(manualSubAng),
                0.0f,
                -std::sin(manualSubAng)
            );


            // Split the speed into forward and sideways.

            float ahead = glm::dot(subVelocity, forward);

            glm::vec3 sideways = subVelocity - forward * ahead;

            ahead +=
                (throttle * speed - ahead) *
                glm::min(1.0f, 2.0f * driveDt);

            float grip = drifting ? 0.4f : 4.0f;

            sideways *= std::exp(-grip * driveDt);

            subVelocity = forward * ahead + sideways;

            manualSubPos += subVelocity * driveDt;

            manualSubPos.y += vertical * 7.0f * driveDt;


            // Bump into the boats.

            for (const Hull& h : {
                Hull{fishPos, fishAng, -2.0f, 2.0f, 1.5f},
                Hull{shellPos, shellAng, -3.0f, 3.0f, 2.0f},
                Hull{galleonPos, galleonAng, -9.5f, 13.0f, 3.7f},
                Hull{cargoPos, cargoAng, -15.0f, 19.0f, 5.2f}
            }) {
                collide(manualSubPos, manualSubAng, subVelocity, h);
            }


            // Never go through the sand.

            float floorY =
                groundUnderSub(manualSubPos, manualSubAng) + 1.5f;

            bool tooShallow =
                floorY > LAGOON_Y - 1.0f &&
                floorY > groundUnderSub(oldPos, oldAng) + 1.5f;

            if (tooShallow) {

                manualSubPos = oldPos;
                manualSubAng = oldAng;

                subVelocity = glm::vec3(0.0f);

                floorY = groundUnderSub(oldPos, oldAng) + 1.5f;
            }

            manualSubPos.y = glm::max(
                glm::min(manualSubPos.y, LAGOON_Y - 1.0f),
                floorY
            );

            subPos = manualSubPos;
            subAng = manualSubAng;
        }


        // ---------- boat transforms ----------

        glm::mat4 fishPlace = placeAt(fishPos, fishAng);

        glm::mat4 subPlace = placeAt(subPos, subAng);

        glm::mat4 shellPlace = placeAt(shellPos, shellAng);

        glm::mat4 cargoPlace = placeAt(cargoPos, cargoAng);

        glm::mat4 galleonPlace = placeAt(galleonPos, galleonAng);


        // ---------- submarine cabin interaction ----------

        glm::vec3 localCamera = glm::vec3(
            glm::inverse(subPlace) *
            glm::vec4(camera.position, 1.0f)
        );

        bool insideSub =
            std::abs(localCamera.x) < 1.35f &&
            localCamera.y > -0.65f &&
            localCamera.y < 1.15f &&
            std::abs(localCamera.z) < 0.68f;

        if (pressedF && !sitting && insideSub) {

            sitting = true;

            manualSubPos = subPos;
            manualSubAng = subAng;

            subVelocity = glm::vec3(0.0f);

            manualSubInitialized = true;

            camera.lookAt(-glm::degrees(subAng), -10.0f);

            lastSubAng = subAng;

        } else if (pressedF && sitting) {

            sitting = false;

            manualSubInitialized = false;

            camera.position = glm::vec3(
                subPlace *
                glm::vec4(-0.65f, -0.15f, 0.0f, 1.0f)
            );
        }


        if (sitting) {

            glm::vec3 seat(
                subPlace *
                glm::vec4(0.2f, 0.5f, -0.35f, 1)
            );

            camera.sit(
                seat,
                -glm::degrees(subAng - lastSubAng)
            );

            lastSubAng = subAng;
        }


        // ---------- bubbles and sound ----------

        float subSpeed = sitting
            ? glm::length(subVelocity)
            : 0.0f;

        bubbles.update(subPlace, subSpeed, dt, LAGOON_Y);

        audio.underwater = camera.position.y < SURFACE;
        audio.driving = sitting;
        audio.speed = subSpeed;


        // ---------- big ships roll gently on the water ----------

        cargoPlace = glm::rotate(
            cargoPlace,
            0.012f * std::sin(now * 0.7f),
            glm::vec3(1, 0, 0)
        );

        galleonPlace = glm::rotate(
            galleonPlace,
            0.035f * std::sin(now * 0.9f),
            glm::vec3(1, 0, 0)
        );


        // ---------- ships shove the buoys away ----------

        buoys.pushByShip(
            cargoPlace,
            -15.0f,
            19.0f,
            5.2f,
            dt
        );

        buoys.pushByShip(
            galleonPlace,
            -9.5f,
            13.0f,
            3.7f,
            dt
        );


        // ---------- collision solids ----------

        auto addSolids = [&](const std::vector<Box>& boxes) {
            camera.movers.insert(
                camera.movers.end(),
                boxes.begin(),
                boxes.end()
            );
        };

        addSolids(submarineSolids(subPlace, hatch));
        addSolids(pufferSolids(fishPlace));
        addSolids(shellSolids(shellPlace));
        addSolids(cargoSolids(cargoPlace));
        addSolids(galleonSolids(galleonPlace));


        // ---------- screen ----------

        int width, height;

        glfwGetFramebufferSize(window, &width, &height);

        if (height == 0)
            height = 1;

        glViewport(0, 0, width, height);

        bool under = camera.position.y < SURFACE;

        float dim = 1.0f - 0.85f * night;

        glClearColor(
            (under ? 0.10f : 0.30f) * dim,
            (under ? 0.45f : 0.50f) * dim,
            0.65f * dim,
            1.0f
        );


        // ---------- camera matrices ----------

        glm::mat4 projection = glm::perspective(
            glm::radians(60.0f),
            float(width) / height,
            0.3f,
            800.0f
        );


        // ---------- shader setup ----------

        shader.use();

        shader.set("time", now);
        shader.set("surfaceY", SURFACE);

        shader.setInt("tex", 0);
        shader.setInt("useTex", 0);
        shader.setInt("glow", 0);
        shader.setInt("useLocalTex", 0);

        shader.set("specularStrength", 0.0f);
        shader.set("shininess", 32.0f);

        shader.setInt("underwater", under);

        shader.setInt("cutSub", 0);

        shader.set("toSub", glm::inverse(subPlace));

        shader.setInt("mirror", 0);
        shader.setInt("reflection", 1);

        shader.set("waves", 0.0f);
        shader.set("alpha", 1.0f);


        // ---------- lights ----------

        glm::vec3 lights[3] = {
            {-5.5f, 7.2f, 1.0f},
            {5.5f, 7.2f, 1.0f},
            subPos
        };

        shader.setArray("lightPos", lights, 3);

        const auto& parkLights = park.lightPositions();

        shader.setArray(
            "parkLightPos",
            parkLights.data(),
            static_cast<int>(parkLights.size())
        );


        // ---------- submarine headlights ----------

        glm::vec3 headPos[2] = {
            glm::vec3(
                subPlace *
                glm::vec4(2.6f, -0.45f, -0.7f, 1.0f)
            ),

            glm::vec3(
                subPlace *
                glm::vec4(2.6f, -0.45f, 0.7f, 1.0f)
            )
        };

        shader.setInt("headOn", headlights);

        shader.setArray("headPos", headPos, 2);

        shader.set(
            "headDir",
            glm::normalize(
                glm::vec3(
                    subPlace *
                    glm::vec4(1.0f, -0.12f, 0.0f, 0.0f)
                )
            )
        );


        // ---------- ship lights ----------

        ShipPainter cargoPaint{
            shader,
            cube,
            cyl,
            ball,
            cargoPlace
        };

        ShipPainter galleonPaint{
            shader,
            cube,
            cyl,
            ball,
            galleonPlace
        };

        ShipLamp lamps[8];

        cargo.addLamps(cargoPaint, lamps);

        galleon.addLamps(galleonPaint, lamps + 4, now);

        glm::vec3 lampPos[8];
        glm::vec3 lampColor[8];

        for (int i = 0; i < 8; i++) {
            lampPos[i] = lamps[i].pos;
            lampColor[i] = lamps[i].color;
        }

        shader.setArray("shipPos", lampPos, 8);
        shader.setArray("shipColor", lampColor, 8);

        shader.set("spotPos", cargo.spotPos(cargoPaint));
        shader.set("spotDir", cargo.spotDir(cargoPaint, now));

        shader.set("night", night);
        shader.setInt("detail", 0);


        // ---------- hide submarine during porthole capture ----------

        bool hideSubmarine = false;


        // ============================================================
        // DRAW WORLD
        // ============================================================

        auto drawWorld = [&]() {

            shader.set("alpha", 1.0f);
            shader.set("waves", 0.0f);


            // ---------- solid things ----------

            shader.set("model", glm::mat4(1.0f));

            shader.set(
                "color",
                glm::vec3(0.85f, 0.75f, 0.50f)
            );

            sand.bind(0);

            shader.setInt("useTex", 1);

            ground.draw();


            // ---------- dock ----------

            wood.bind(0);

            dock.draw(shader, cube);

            shader.setInt("useTex", 0);


            // ---------- vehicles and harbor ----------

            props.draw(
                shader,
                cube,
                ball,
                cyl,
                now,
                buoys.pos
            );

            if (!hideSubmarine) {
                sub.draw(
                    shader,
                    cube,
                    ball,
                    cyl,
                    subPlace,
                    now,
                    hatch,
                    headlights
                );
            }

            puffer.draw(
                shader,
                cube,
                ball,
                fishPlace,
                now
            );

            shellBoat.draw(
                shader,
                cube,
                ball,
                shellPlace,
                now
            );

            cargo.draw(cargoPaint, now, night);

            galleon.draw(galleonPaint, now, night);


            // ---------- park and houses ----------

            park.drawSolid(shader);

            houses.draw(
                shader,
                cube,
                ball,
                cyl,
                sand,
                wood
            );

            house.drawSolid(shader);


            // ---------- transparent things ----------

            jellyfish.draw(shader, ball, now);

            park.drawTransparent(shader);

            house.drawTransparent(shader, camera.position);

            if (night < 0.5f)
                drawSun(shader, ball, camera.position);

            shader.set("alpha", 1.0f);
        };


        // ---------- camera matrix ----------

        glm::mat4 camMatrix = projection * camera.view();

        bool mirrorOn = under && camera.position.y > LAGOON_Y;


        // ============================================================
        // 1. SUBMARINE PORTHOLE REFLECTION
        // ============================================================

        if (sitting) {

            reflection.begin(width, height);

            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            shader.set("viewProj", camMatrix);
            shader.set("cameraPos", camera.position);

            shader.set("clipY", -1000.0f);

            shader.setInt("mirror", 0);
            shader.setInt("cutSub", 0);

            hideSubmarine = true;

            drawWorld();

            hideSubmarine = false;

            reflection.end(width, height);
        }


        // ============================================================
        // 2. UNDERWATER MIRROR
        // ============================================================

        if (mirrorOn) {

            glm::mat4 flip = glm::translate(
                glm::mat4(1.0f),
                glm::vec3(0, 2 * LAGOON_Y, 0)
            );

            flip = glm::scale(
                flip,
                glm::vec3(1, -1, 1)
            );

            reflection.begin(width, height);

            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            shader.set("viewProj", camMatrix * flip);

            shader.set(
                "cameraPos",
                glm::vec3(
                    camera.position.x,
                    2 * LAGOON_Y - camera.position.y,
                    camera.position.z
                )
            );

            shader.set("clipY", LAGOON_Y);

            drawWorld();

            reflection.end(width, height);
        }


        // ============================================================
        // 3. PINEAPPLE HOUSE MIRROR
        // ============================================================

        const bool mirrorInRoom =
            !sitting &&
            house.mirrorVisible(camera.position);

        if (mirrorInRoom) {

            const float X = house.mirrorPlaneX();

            glm::mat4 flip = glm::translate(
                glm::mat4(1.0f),
                glm::vec3(2.0f * X, 0.0f, 0.0f)
            );

            flip = glm::scale(
                flip,
                glm::vec3(-1.0f, 1.0f, 1.0f)
            );

            houseMirror.begin(width, height);

            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            shader.set("viewProj", camMatrix * flip);

            shader.set(
                "cameraPos",
                glm::vec3(
                    2.0f * X - camera.position.x,
                    camera.position.y,
                    camera.position.z
                )
            );

            shader.set("clipY", -1000.0f);

            glUniform4f(
                shader.location("clipPlane"),
                -1.0f,
                0.0f,
                0.0f,
                X
            );

            drawWorld();

            glUniform4f(
                shader.location("clipPlane"),
                0.0f,
                0.0f,
                0.0f,
                0.0f
            );

            houseMirror.end(width, height);
        }


        // ============================================================
        // 4. NORMAL PASS
        // ============================================================

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.set("viewProj", camMatrix);

        shader.set("cameraPos", camera.position);

        shader.set("clipY", -1000.0f);

        reflection.bind(1);

        glUniform2f(
            shader.location("screenSize"),
            float(width),
            float(height)
        );

        drawWorld();


        // ---------- Pineapple House mirror surface ----------

        if (mirrorInRoom) {

            houseMirror.bind(1);

            glUniform2f(
                shader.location("screenSize"),
                float(width),
                float(height)
            );

            shader.setInt("mirror", 2);

            house.drawMirror(shader);

            shader.setInt("mirror", 0);

            // Restore the normal reflection texture for the water.
            reflection.bind(1);
        }


        // ---------- Pineapple House interaction hint ----------

        house.drawHint(
            shader,
            float(width) / height
        );


        // ---------- bubbles ----------

        bubbles.draw(shader, ball);


        // No floating water bits while inside the submarine.

        glm::vec3 inSub = glm::vec3(
            glm::inverse(subPlace) *
            glm::vec4(camera.position, 1.0f)
        );

        bool dry =
            glm::length(
                inSub / glm::vec3(2.5f, 1.2f, 1.2f)
            ) < 1.0f;

        if (under && !dry) {
            drawParticles(
                shader,
                cube,
                camera.position,
                now
            );
        }


        // ============================================================
        // WATER
        // ============================================================

        glm::vec3 waterColor = under
            ? glm::vec3(0.3f, 0.7f, 0.9f)
            : glm::vec3(0.08f, 0.35f, 0.55f);

        float waterAlpha = under ? 0.35f : 0.8f;

        glDepthMask(GL_FALSE);


        // ---------- inner sea ----------

        shader.set(
            "model",
            glm::translate(
                glm::mat4(1.0f),
                glm::vec3(0, LAGOON_Y, 0)
            )
        );

        shader.set("color", waterColor * dim);

        shader.set("alpha", waterAlpha);

        shader.set("waves", 0.04f);

        reflection.bind(1);

        shader.setInt("mirror", mirrorOn);

        shader.setInt("cutSub", 1);

        glUniform2f(
            shader.location("screenSize"),
            float(width),
            float(height)
        );

        lagoon.draw();

        shader.setInt("mirror", 0);

        shader.setInt("cutSub", 0);


        // ---------- outer sea ----------

        shader.set(
            "model",
            glm::translate(
                glm::mat4(1.0f),
                glm::vec3(0, SURFACE, 0)
            )
        );

        shader.set("waves", 0.4f);

        sea.draw();


        // ---------- smoke, foam and light beams ----------

        shader.set("waves", 0.0f);

        cargo.drawEffects(cargoPaint, now, night);

        galleon.drawEffects(galleonPaint, now, night);


        glDepthMask(GL_TRUE);


        // ---------- finish frame ----------

        glfwSwapBuffers(window);

        glfwPollEvents();
    }


    // ---------- shutdown ----------

    glfwTerminate();

    return 0;
}