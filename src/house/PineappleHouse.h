#pragma once
#include <glad/glad.h>   // must come before anything that includes GLFW
#include <vector>
#include <glm/glm.hpp>
#include "core/Camera.h"      // Box
#include "core/Shader.h"
#include "house/HouseRenderer.h"
#include "house/core/HouseCanvas.h"
#include "house/parts/Doors.h"
#include "house/parts/GardenDog.h"
#include "house/parts/HouseLights.h"
#include "house/parts/Kitchen.h"
#include "house/parts/LivingRoom.h"
#include "house/parts/MovableFurniture.h"
#include "house/parts/Windows.h"

// The pineapple house as the rest of the world sees it. It only coordinates its parts:
//   core/      dimensions, floor plan, materials, hinge, drawing canvas
//   geometry/  generated meshes (skin, windows, lawn)
//   parts/     one file per room or object
//   HouseRenderer  OpenGL passes
// Local space: origin = centre of the floor, front door faces -Z, units = metres.
class PineappleHouse {
public:
    enum class Action { None, OpenDoor, CloseDoor, OpenGate, CloseGate, Grab, Release,
                        TurnOnTV, TurnOffTV, OpenFridge, CloseFridge, OpenCabinets, CloseCabinets };

    explicit PineappleHouse(glm::vec3 origin);     // needs a live OpenGL context

    // Animates everything, then picks the single nearest interaction.
    void update(float dt, float time, glm::vec3 eye, glm::vec3 forward);

    Action action() const { return m_action; }     // what E would do right now
    void interact();                               // does it
    void dropHeld() { m_furniture.release(); }

    std::vector<Box> solids() const;               // never move
    std::vector<Box> movers() const;               // doors, furniture and the dog, every frame

    void drawSolid(const Shader& shader) const;    // also sends the house lamps to the shader
    void drawTransparent(const Shader& shader, glm::vec3 eye) const;
    void drawMirror(const Shader& shader) const;   // caller sets up the reflection texture
    void drawHint(const Shader& shader, float aspect) const;

    bool mirrorVisible(glm::vec3 eye) const;
    float mirrorPlaneX() const;
    glm::vec3 origin() const { return m_origin; }

private:
    glm::vec3 m_origin;
    house::HouseCanvas m_canvas;
    house::HouseRenderer m_renderer;
    house::HouseLights m_lights;
    house::Windows m_windows;
    house::Doors m_doors;
    house::LivingRoom m_livingRoom;
    house::Kitchen m_kitchen;
    house::MovableFurniture m_furniture;
    house::GardenDog m_dog;
    Action m_action = Action::None;
    int m_target = -1;

    void chooseAction(glm::vec3 eye, glm::vec3 forward);
    void compose(float time);                      // fills the canvas for this frame
};
