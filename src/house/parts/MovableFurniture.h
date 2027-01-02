#pragma once
#include <vector>
#include <glm/glm.hpp>
#include <glad/glad.h>   // must come before Camera.h (GLFW pulls in OpenGL)
#include "core/Camera.h"   // Box
#include "house/core/HouseCanvas.h"

namespace house {

// Table, chair and stool that the player can grab and drag.
class MovableFurniture {
public:
    bool holding() const { return m_held >= 0; }
    void grab(int index) { m_held = index; }
    void release() { m_held = -1; }

    void update(glm::vec3 eye, glm::vec3 forward);                        // drags the held piece
    int aimedAt(glm::vec3 eye, glm::vec3 forward, float& best) const;     // -1 = none closer than `best`
    void draw(HouseCanvas& canvas) const;
    void addColliders(std::vector<Box>& out, const glm::mat4& place) const;

private:
    enum class Kind { Chair, Table, Stool };
    struct Item { Kind kind; glm::vec3 pos; float radius; };

    std::vector<Item> m_items = {
        {Kind::Table, {-2.2f, 0.0f, -2.2f}, 0.65f},
        {Kind::Chair, { 2.0f, 0.0f, -3.0f}, 0.45f},
        {Kind::Stool, { 2.2f, 0.0f,  2.6f}, 0.35f},
    };
    int m_held = -1;

    bool fits(int index, glm::vec3 p, glm::vec3 eye) const;
    void drawItem(HouseCanvas& canvas, const Item& item, float lift) const;
};

} // namespace house
