// ============================================================================
//  المطعم البحري والساحة - implementation
//  AI disclosure: generated with the help of an AI assistant (Claude).
//
//  Contents:
//    1. materials and helpers      5. Kitchen, Fridge, Grill
//    2. SolidPart (base class)     6. Plaza, ManagerOffice
//    3. Building, Doors            7. RoofDecor (burger, claws, bubbles)
//    4. DiningHall, Cashier        8. RestaurantScene + CrabRestaurant
//
//  Local axes (metres): +Z = front. Hall: x -10..10, z -12..4.
//  Kitchen z -12..-5, dining room z -5..4, plaza in front up to z = 18.
//  Manager office: x 10..16, z -5..2 (door from the dining room).
// ============================================================================
#include "restaurant/CrabRestaurant.h"

#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include "physics/Solids.h"                  // localBox()
#include "amusement/engine/Behaviors.h"
#include "amusement/engine/Collidable.h"
#include "amusement/engine/Interactable.h"
#include "amusement/engine/PartBuilder.h"
#include "amusement/engine/PixelText.h"

namespace restaurant {

using namespace amusement;   // the project's small scene engine

namespace {
// ---------------------------------------------------------------- 1. materials
const Material kPlanks   = textured({0.85f, 1.45f, 1.90f}, TextureId::Wood);   // blue-green walls
const Material kFloor    = textured({1.00f, 0.90f, 0.75f}, TextureId::Wood);
const Material kPaving   = textured({1.00f, 0.95f, 0.85f}, TextureId::Paving);
const Material kWood     = textured({0.95f, 0.75f, 0.55f}, TextureId::Wood);
const Material kTrim     = solid({0.95f, 0.85f, 0.55f});
const Material kRed      = solid({0.85f, 0.16f, 0.12f});
const Material kBlue     = solid({0.15f, 0.40f, 0.70f});
const Material kWhite    = textured({1.00f, 1.00f, 1.00f}, TextureId::Ceramic);
const Material kDark     = solid({0.10f, 0.11f, 0.14f});
const Material kSteel    = Material{{0.85f, 0.90f, 0.95f}, 1.0f, false, TextureId::Steel, 0.5f, 60.0f};
const Material kGlass    = glass({0.70f, 0.90f, 1.00f}, 0.24f);
const Material kWater    = glass({0.80f, 0.95f, 1.00f}, 0.35f);
const Material kBun      = solid({0.90f, 0.60f, 0.22f});
const Material kPatty    = solid({0.36f, 0.17f, 0.08f});
const Material kCheese   = solid({1.00f, 0.80f, 0.12f});
const Material kLettuce  = solid({0.35f, 0.75f, 0.20f});
const Material kTomato   = solid({0.90f, 0.20f, 0.10f});
const Material kSeed     = solid({1.00f, 0.95f, 0.80f});
const Material kLamp     = light({1.00f, 0.88f, 0.58f});
const Material kFlame    = light({1.00f, 0.48f, 0.08f});
const Material kScreen   = light({0.30f, 1.00f, 0.60f});

constexpr float kBase = 0.15f;      // top of the plaza paving
constexpr float kFloorY = 0.20f;    // top of the hall floor
constexpr float kWallTop = 5.2f;
constexpr float kReach = 3.6f;
constexpr float kSeatReach = 2.2f;

// a box given by its centre and size
MeshObject& box(SceneObject& p, const ShapeLibrary& lib, const Material& m,
                const glm::vec3& c, const glm::vec3& size, const glm::vec3& rot = glm::vec3(0.0f))
{
    return addPart(p, lib.cube, m, c, size, rot);
}

// a word made of pixel letters, facing +Z
void label(SceneObject& p, const std::string& text, const Material& m, const glm::vec3& at, float pixel)
{
    const MeshPtr mesh = std::make_shared<Mesh>(makeTextMesh(text, pixel, 0.04f));
    addPart(p, mesh, m, at);
}

// a small burger standing on `at` (s = size factor)
void burger(SceneObject& p, const ShapeLibrary& lib, const glm::vec3& at, float s)
{
    auto layer = [&](const Material& m, float y, float w, float h) {
        addPart(p, lib.cylinder, m, at + glm::vec3(0.0f, y * s, 0.0f), {w * s, h * s, w * s});
    };
    layer(kBun, 0.08f, 0.90f, 0.16f);
    layer(kPatty, 0.23f, 0.96f, 0.14f);
    box(p, lib, kCheese, at + glm::vec3(0.0f, 0.32f * s, 0.0f), {0.76f * s, 0.04f * s, 0.76f * s}, {0.0f, 0.6f, 0.0f});
    layer(kTomato, 0.38f, 0.82f, 0.08f);
    layer(kLettuce, 0.45f, 1.04f, 0.06f);
    addPart(p, lib.sphere, kBun, at + glm::vec3(0.0f, 0.52f * s, 0.0f), {0.92f * s, 0.52f * s, 0.92f * s});
    for (int i = 0; i < 9; ++i) {
        const float a = i * 2.4f, r = 0.08f + 0.03f * i;
        const float y = 0.52f + 0.26f * std::sqrt(std::max(0.0f, 1.0f - (r / 0.46f) * (r / 0.46f)));
        addPart(p, lib.sphere, kSeed, at + glm::vec3(std::cos(a) * r, y, std::sin(a) * r) * s,
                glm::vec3(0.06f * s, 0.03f * s, 0.04f * s));
    }
}

// ---------------------------------------------------------- 2. base classes
// A piece of the restaurant the camera cannot walk through.
class SolidPart : public SceneObject, public Collidable {
public:
    std::vector<Collider> colliders() const override { return m_walls; }

protected:
    void block(const glm::vec3& c, const glm::vec3& size) { m_walls.push_back({c, size}); }

    // visible box + collider in one call
    void wall(const ShapeLibrary& lib, const Material& m, const glm::vec3& c, const glm::vec3& size)
    {
        box(*this, lib, m, c, size);
        block(c, size);
    }

    std::vector<Collider> m_walls;
};

// ---------------------------------------------------------------- 3. building
// Floor, walls, glass windows, roof and the facade sign.
class Building : public SolidPart {
public:
    explicit Building(const ShapeLibrary& lib)
    {
        box(*this, lib, kFloor, {0.0f, kFloorY - 0.05f, -4.0f}, {19.9f, 0.10f, 15.9f});

        // back wall and the two kitchen side walls
        wall(lib, kPlanks, {0.0f, 2.675f, -12.0f}, {20.3f, 5.05f, 0.3f});
        for (float x : {-10.0f, 10.0f})
            wall(lib, kPlanks, {x, 2.675f, -8.5f}, {0.3f, 5.05f, 7.0f});
        glazedZ(lib, -10.0f, -5.0f, 4.0f);
        // right side: the manager's door (z -2.6..-0.4), then a window
        wall(lib, kPlanks, {10.0f, 2.675f, -3.8f}, {0.3f, 5.05f, 2.4f});
        wall(lib, kPlanks, {10.0f, 4.175f, -1.5f}, {0.3f, 2.05f, 2.2f});
        wall(lib, kPlanks, {10.0f, 2.675f, 0.8f}, {0.3f, 5.05f, 2.4f});
        glazedZ(lib, 10.0f, 2.0f, 4.0f);
        addPart(*this, lib.cube, kRed, {9.8f, 3.65f, -1.5f}, {0.08f, 0.55f, 2.6f});
        addPart(*this, std::make_shared<Mesh>(makeTextMesh("MANAGER", 0.055f, 0.04f)), kSeed,
                {9.72f, 3.65f, -1.5f}, glm::vec3(1.0f), {0.0f, -1.5708f, 0.0f});

        // front: two glazed pieces and the lintel over the entrance
        glazedX(lib, -10.0f, -1.7f, 4.0f);
        glazedX(lib, 1.7f, 10.0f, 4.0f);
        wall(lib, kPlanks, {0.0f, 4.225f, 4.0f}, {3.4f, 1.95f, 0.3f});
        for (float x : {-1.72f, 1.72f}) box(*this, lib, kTrim, {x, 1.725f, 4.05f}, {0.16f, 3.05f, 0.36f});

        // wall between kitchen and dining room: serving window + door opening
        wall(lib, kPlanks, {-6.75f, 2.675f, -5.0f}, {6.5f, 5.05f, 0.3f});
        wall(lib, kPlanks, {0.0f, 0.75f, -5.0f}, {7.0f, 1.2f, 0.3f});
        wall(lib, kPlanks, {0.0f, 4.0f, -5.0f}, {7.0f, 2.4f, 0.3f});
        box(*this, lib, kSteel, {0.0f, 1.39f, -5.0f}, {7.0f, 0.08f, 0.8f});          // pass-through ledge
        wall(lib, kPlanks, {4.75f, 2.675f, -5.0f}, {2.5f, 5.05f, 0.3f});
        wall(lib, kPlanks, {7.1f, 4.175f, -5.0f}, {2.2f, 2.05f, 0.3f});              // above the kitchen door
        wall(lib, kPlanks, {9.1f, 2.675f, -5.0f}, {1.8f, 5.05f, 0.3f});
        label(*this, "KITCHEN", kSeed, {7.1f, 3.6f, -4.8f}, 0.055f);

        // wooden ceiling under the roof, then the roof with a red rim
        box(*this, lib, kWood, {0.0f, kWallTop - 0.03f, -4.0f}, {19.8f, 0.04f, 15.8f});
        wall(lib, kBlue, {0.0f, kWallTop + 0.15f, -4.0f}, {20.8f, 0.3f, 16.8f});
        for (float z : {-12.45f, 4.45f}) box(*this, lib, kRed, {0.0f, 5.35f, z}, {21.0f, 0.44f, 0.14f});
        for (float x : {-10.45f, 10.45f}) box(*this, lib, kRed, {x, 5.35f, -4.0f}, {0.14f, 0.44f, 16.8f});

        // corner posts and the facade sign
        for (float x : {-10.0f, 10.0f})
            for (float z : {-12.0f, 4.0f})
                addPart(*this, lib.cylinder, kWood, {x, 2.7f, z}, {0.55f, 5.2f, 0.55f});
        box(*this, lib, kRed, {0.0f, 4.25f, 4.2f}, {7.4f, 1.1f, 0.12f});
        label(*this, "CRAB BURGER", kSeed, {0.0f, 4.25f, 4.29f}, 0.1f);

        // ceiling lamps (the light itself comes from the shader, see lightPositions())
        for (const glm::vec3& p : {glm::vec3(-5.0f, 0, 0), glm::vec3(5.0f, 0, 0),
                                   glm::vec3(0, 0, -3.4f), glm::vec3(0, 0, -8.5f)}) {
            addPart(*this, lib.cylinder, kDark, {p.x, 4.95f, p.z}, {0.05f, 0.5f, 0.05f});
            addPart(*this, lib.cone, kRed, {p.x, 4.62f, p.z}, {0.9f, 0.35f, 0.9f});
            addPart(*this, lib.sphere, kLamp, {p.x, 4.45f, p.z}, glm::vec3(0.28f));
        }
    }

private:
    // a wall along X with a long window: low wall, glass, top wall, posts
    void glazedX(const ShapeLibrary& lib, float x0, float x1, float z)
    {
        const float w = x1 - x0, mid = (x0 + x1) * 0.5f;
        box(*this, lib, kPlanks, {mid, 0.675f, z}, {w, 1.05f, 0.3f});
        box(*this, lib, kPlanks, {mid, 4.5f, z}, {w, 1.4f, 0.3f});
        box(*this, lib, kGlass, {mid, 2.5f, z}, {w, 2.6f, 0.05f});
        box(*this, lib, kTrim, {mid, 1.22f, z}, {w, 0.1f, 0.42f});
        box(*this, lib, kTrim, {mid, 3.78f, z}, {w, 0.1f, 0.36f});
        for (int i = 0; i <= 3; ++i)
            box(*this, lib, kTrim, {x0 + w * i / 3.0f, 2.5f, z}, {0.14f, 2.6f, 0.34f});
        block({mid, 2.675f, z}, {w, 5.05f, 0.3f});
    }

    void glazedZ(const ShapeLibrary& lib, float x, float z0, float z1)
    {
        const float w = z1 - z0, mid = (z0 + z1) * 0.5f;
        box(*this, lib, kPlanks, {x, 0.675f, mid}, {0.3f, 1.05f, w});
        box(*this, lib, kPlanks, {x, 4.5f, mid}, {0.3f, 1.4f, w});
        box(*this, lib, kGlass, {x, 2.5f, mid}, {0.05f, 2.6f, w});
        box(*this, lib, kTrim, {x, 1.22f, mid}, {0.42f, 0.1f, w});
        box(*this, lib, kTrim, {x, 3.78f, mid}, {0.36f, 0.1f, w});
        for (int i = 0; i <= 3; ++i)
            box(*this, lib, kTrim, {x, 2.5f, z0 + w * i / 3.0f}, {0.34f, 2.6f, 0.14f});
        block({x, 2.675f, mid}, {0.3f, 5.05f, w});
    }
};

// One or two hinged glass doors. They swing AWAY from the player and
// close by themselves when the player walks far off.
class Doors : public SceneObject, public Collidable, public Interactable {
public:
    // centre: middle of the opening on the floor. wallYaw: 0 = wall along X, 90 deg = wall along Z.
    Doors(const ShapeLibrary& lib, const glm::vec3& centre, float wallYaw, float width, int leaves)
        : m_leafWidth(width / leaves)
    {
        transform().position = centre;
        transform().rotation.y = wallYaw;
        for (int i = 0; i < leaves; ++i) {
            const float side = (leaves == 1 || i == 1) ? 1.0f : -1.0f;      // which jamb holds the hinge
            auto& leaf = addChild<SceneObject>();
            leaf.transform().position = {side * width * 0.5f, 0.0f, 0.0f};
            const float cx = -side * m_leafWidth * 0.5f;
            box(leaf, lib, kGlass, {cx, kHeight * 0.5f, 0.0f}, {m_leafWidth - 0.1f, kHeight - 0.1f, 0.04f});
            for (float y : {0.08f, 1.15f, kHeight - 0.08f})
                box(leaf, lib, kWood, {cx, y, 0.0f}, {m_leafWidth - 0.04f, 0.16f, 0.1f});
            for (float x : {-0.08f, -m_leafWidth + 0.08f})
                box(leaf, lib, kWood, {side * x, kHeight * 0.5f, 0.0f}, {0.13f, kHeight, 0.1f});
            for (float z : {-0.1f, 0.1f})                                    // handles
                box(leaf, lib, kCheese, {-side * (m_leafWidth - 0.28f), 1.45f, z}, {0.08f, 0.35f, 0.08f});
            m_leaves.push_back({&leaf, side});
        }
    }

    std::vector<Collider> colliders() const override { return {}; }
    std::vector<Collider> dynamicColliders() const override
    {
        std::vector<Collider> inWall, out;
        for (const Leaf& l : m_leaves)
            detail::appendTransformed(inWall,
                {Collider{{-l.side * m_leafWidth * 0.5f, kHeight * 0.5f, 0.0f}, {m_leafWidth, kHeight, 0.2f}}},
                l.object->transform().position, l.object->transform().rotation.y);
        detail::appendTransformed(out, inWall, transform().position, transform().rotation.y);
        return out;
    }

    glm::vec3 interactionPoint() const override { return transform().position + glm::vec3(0.0f, 1.5f, 0.0f); }

    void interact() override
    {
        if (!m_open) {   // open away from whoever is pressing F
            const glm::vec3 d = m_player - transform().position;
            const float yaw = transform().rotation.y;
            const float inFront = d.x * std::sin(yaw) + d.z * std::cos(yaw);
            m_direction = inFront > 0.0f ? -1.0f : 1.0f;
        }
        m_open = !m_open;
    }

    void setPlayer(const glm::vec3& p) { m_player = p; }

protected:
    void onUpdate(float dt) override
    {
        if (m_open && glm::distance(m_player, interactionPoint()) > 18.0f) m_open = false;
        const float target = m_open ? 1.65f : 0.0f;
        const float step = 2.4f * dt;
        m_angle = m_angle < target ? std::min(m_angle + step, target) : std::max(m_angle - step, target);
        for (const Leaf& l : m_leaves)
            l.object->transform().rotation.y = l.side * m_direction * m_angle;
    }

private:
    static constexpr float kHeight = 2.95f;
    struct Leaf { SceneObject* object; float side; };
    std::vector<Leaf> m_leaves;
    float m_leafWidth;
    float m_angle = 0.0f;
    float m_direction = 1.0f;
    bool m_open = false;
    glm::vec3 m_player{0.0f};
};

// ------------------------------------------------------------ 4. dining hall
// A place to sit: where the eyes are and which way they look (zone-local).
struct Seat {
    glm::vec3 eye;
    glm::vec3 look;
};

// A solid part that also has chairs.
class Seating : public SolidPart {
public:
    const std::vector<Seat>& seats() const { return m_seats; }

protected:
    void seat(float x, float z, float towardsX, float towardsZ)
    {
        m_seats.push_back({{x, 1.95f, z}, glm::normalize(glm::vec3(towardsX - x, 0.0f, towardsZ - z))});
    }

private:
    std::vector<Seat> m_seats;
};

class DiningHall : public Seating {
public:
    explicit DiningHall(const ShapeLibrary& lib)
    {
        for (const glm::vec2& p : {glm::vec2(-7.0f, 1.6f), glm::vec2(-3.9f, 1.2f), glm::vec2(3.9f, 1.2f),
                                   glm::vec2(7.0f, 1.6f), glm::vec2(-7.0f, -2.3f)})
            table(lib, p.x, p.y);

        // round "porthole" decorations on the dining side of the kitchen wall
        for (float x : {-8.0f, -5.5f}) {
            addPart(*this, lib.disc, kWater, {x, 3.0f, -4.82f}, {1.3f, 0.04f, 1.3f}, {1.5708f, 0.0f, 0.0f});
            addPart(*this, lib.torus, kTrim, {x, 3.0f, -4.8f}, {0.68f, 3.0f, 0.68f}, {1.5708f, 0.0f, 0.0f});
        }
    }

private:
    void table(const ShapeLibrary& lib, float x, float z)
    {
        addPart(*this, lib.cylinder, kSteel, {x, 0.65f, z}, {0.18f, 0.9f, 0.18f});
        addPart(*this, lib.cylinder, kSteel, {x, 0.23f, z}, {0.8f, 0.06f, 0.8f});
        addPart(*this, lib.disc, kWood, {x, 1.14f, z}, {1.5f, 0.1f, 1.5f});
        burger(*this, lib, {x - 0.3f, 1.19f, z}, 0.4f);
        addPart(*this, lib.cylinder, kRed, {x + 0.3f, 1.35f, z + 0.15f}, {0.18f, 0.32f, 0.18f});
        addPart(*this, lib.cylinder, kWhite, {x + 0.33f, 1.58f, z + 0.15f}, {0.03f, 0.24f, 0.03f}, {0.0f, 0.0f, -0.3f});
        block({x, 0.7f, z}, {1.5f, 1.2f, 1.5f});

        for (float side : {-1.0f, 1.0f}) {                       // two chairs
            const float cx = x + side * 1.15f;
            box(*this, lib, kRed, {cx, 0.75f, z}, {0.6f, 0.1f, 0.6f});
            box(*this, lib, kRed, {cx + side * 0.27f, 1.25f, z}, {0.08f, 0.9f, 0.6f});
            for (float lx : {-0.23f, 0.23f})
                for (float lz : {-0.23f, 0.23f})
                    box(*this, lib, kDark, {cx + lx, 0.45f, z + lz}, {0.07f, 0.5f, 0.07f});
            block({cx, 0.8f, z}, {0.6f, 1.2f, 0.6f});
            seat(cx, z, x, z);
        }
    }
};

// Counter, menu board and a cash register whose drawer opens with F.
class Cashier : public SolidPart, public Interactable {
public:
    explicit Cashier(const ShapeLibrary& lib)
    {
        wall(lib, kBlue, {0.0f, 0.75f, -2.9f}, {6.0f, 1.1f, 0.8f});
        box(*this, lib, kWood, {0.0f, 1.36f, -2.9f}, {6.3f, 0.12f, 1.05f});
        for (int i = 0; i < 6; ++i)
            box(*this, lib, i % 2 ? kRed : kWhite, {-2.5f + i, 0.75f, -2.48f}, {0.5f, 0.9f, 0.05f});

        // register (screen faces the cashier, keys on top)
        box(*this, lib, kDark, {1.6f, 1.57f, -2.9f}, {0.9f, 0.3f, 0.7f});
        box(*this, lib, kSteel, {1.6f, 1.93f, -2.75f}, {0.7f, 0.45f, 0.1f});
        box(*this, lib, kScreen, {1.6f, 1.93f, -2.81f}, {0.56f, 0.32f, 0.02f});
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 4; ++c)
                box(*this, lib, kSeed, {1.33f + 0.18f * c, 1.74f, -3.15f + 0.11f * r}, {0.11f, 0.04f, 0.07f});

        m_drawer = &addChild<SceneObject>();
        box(*m_drawer, lib, kSteel, {1.6f, 1.52f, -2.92f}, {0.75f, 0.12f, 0.6f});
        for (int i = 0; i < 4; ++i)
            addPart(*m_drawer, lib.cylinder, kCheese, {1.36f + 0.16f * i, 1.6f, -3.08f}, {0.12f, 0.04f, 0.12f});

        // bell and sauce bottles
        addPart(*this, lib.sphere, kCheese, {-0.2f, 1.43f, -2.7f}, {0.3f, 0.22f, 0.3f});
        for (int i = 0; i < 3; ++i)
            addPart(*this, lib.cylinder, i == 1 ? kCheese : kRed, {-2.4f + 0.3f * i, 1.62f, -2.8f}, {0.18f, 0.4f, 0.18f});

        // menu board above the serving window
        box(*this, lib, kDark, {0.0f, 3.75f, -4.8f}, {5.4f, 1.75f, 0.08f});
        label(*this, "MENU", kCheese, {0.0f, 4.35f, -4.73f}, 0.085f);
        label(*this, "CRAB BURGER", kSeed, {0.0f, 3.85f, -4.73f}, 0.055f);
        label(*this, "SEA FRIES", kSeed, {0.0f, 3.45f, -4.73f}, 0.055f);
        label(*this, "BUBBLE COLA", kSeed, {0.0f, 3.05f, -4.73f}, 0.055f);
    }

    glm::vec3 interactionPoint() const override { return {1.6f, 1.7f, -3.6f}; }
    void interact() override { m_open = !m_open; }

protected:
    void onUpdate(float dt) override
    {
        const float target = m_open ? -0.5f : 0.0f;          // slides towards the cashier
        float& z = m_drawer->transform().position.z;
        z += (target - z) * std::min(1.0f, 8.0f * dt);
    }

private:
    SceneObject* m_drawer = nullptr;
    bool m_open = false;
};

// ---------------------------------------------------------------- 5. kitchen
class Kitchen : public SolidPart {
public:
    explicit Kitchen(const ShapeLibrary& lib)
    {
        // deep fryer with two baskets of fries
        wall(lib, kSteel, {0.9f, 0.75f, -11.3f}, {1.6f, 1.1f, 1.0f});
        for (float x : {0.52f, 1.28f}) {
            box(*this, lib, kCheese, {x, 1.31f, -11.25f}, {0.62f, 0.03f, 0.7f});
            box(*this, lib, kDark, {x, 1.55f, -10.75f}, {0.07f, 0.07f, 0.55f}, {-0.4f, 0.0f, 0.0f});
            for (int i = 0; i < 8; ++i)
                box(*this, lib, kBun, {x - 0.2f + 0.057f * i, 1.42f, -11.3f + 0.08f * (i % 3)},
                    {0.045f, 0.3f, 0.045f}, {0.15f * (i % 3 - 1), 0.0f, 0.12f * (i % 2 ? 1 : -1)});
        }

        // sink with tap, and shelves with jars above it
        wall(lib, kWhite, {4.0f, 0.75f, -11.3f}, {2.4f, 1.1f, 1.0f});
        box(*this, lib, kSteel, {4.0f, 1.31f, -11.25f}, {1.5f, 0.03f, 0.7f});
        box(*this, lib, kWater, {4.0f, 1.34f, -11.25f}, {1.3f, 0.02f, 0.55f});
        addPart(*this, lib.cylinder, kSteel, {4.0f, 1.65f, -11.65f}, {0.09f, 0.7f, 0.09f});
        box(*this, lib, kSteel, {4.0f, 2.0f, -11.45f}, {0.09f, 0.09f, 0.45f});
        for (float y : {2.6f, 3.4f}) {
            box(*this, lib, kWood, {4.0f, y, -11.65f}, {3.0f, 0.08f, 0.4f});
            for (int i = 0; i < 6; ++i) {
                const Material& m = i % 3 == 0 ? kTomato : (i % 3 == 1 ? kCheese : kLettuce);
                addPart(*this, lib.cylinder, m, {2.8f + 0.48f * i, y + 0.24f, -11.65f}, {0.28f, 0.4f, 0.28f});
                addPart(*this, lib.cylinder, kDark, {2.8f + 0.48f * i, y + 0.47f, -11.65f}, {0.3f, 0.07f, 0.3f});
            }
        }

        // preparation island: buns, ingredients, cutting board and pot
        wall(lib, kBlue, {-1.0f, 0.7f, -8.0f}, {4.4f, 1.0f, 1.3f});
        box(*this, lib, kSteel, {-1.0f, 1.25f, -8.0f}, {4.6f, 0.1f, 1.5f});
        burger(*this, lib, {-2.6f, 1.3f, -8.0f}, 0.55f);
        burger(*this, lib, {-1.8f, 1.3f, -7.7f}, 0.55f);
        box(*this, lib, kWood, {-0.5f, 1.33f, -8.0f}, {1.0f, 0.06f, 0.7f});
        for (int i = 0; i < 4; ++i)
            addPart(*this, lib.cylinder, kTomato, {-0.8f + 0.2f * i, 1.39f, -8.0f}, {0.3f, 0.06f, 0.3f});
        addPart(*this, lib.sphere, kLettuce, {0.45f, 1.52f, -8.2f}, {0.5f, 0.45f, 0.5f});
        addPart(*this, lib.cylinder, kSteel, {0.75f, 1.55f, -7.7f}, {0.6f, 0.5f, 0.6f});
        addPart(*this, lib.sphere, kDark, {0.75f, 1.84f, -7.7f}, glm::vec3(0.14f));

        // hanging pans on the left wall and barrels in the right corner
        box(*this, lib, kDark, {-9.78f, 3.2f, -8.0f}, {0.08f, 0.08f, 3.0f});
        for (int i = 0; i < 4; ++i) {
            const float z = -9.2f + 0.8f * i;
            box(*this, lib, kDark, {-9.72f, 2.9f, z}, {0.05f, 0.55f, 0.07f});
            addPart(*this, lib.cylinder, kSteel, {-9.7f, 2.45f, z}, {0.55f, 0.1f, 0.55f}, {0.0f, 0.0f, 1.5708f});
        }
        for (float z : {-11.0f, -9.7f}) {
            addPart(*this, lib.cylinder, kWood, {9.1f, 0.85f, z}, {1.1f, 1.3f, 1.1f});
            for (float y : {0.45f, 1.25f})
                addPart(*this, lib.cylinder, kDark, {9.1f, y, z}, {1.14f, 0.08f, 1.14f});
            block({9.1f, 0.85f, z}, {1.1f, 1.3f, 1.1f});
        }
    }
};

// Hollow fridge: the door swings open and shows the food inside.
class Fridge : public SolidPart, public Interactable {
public:
    explicit Fridge(const ShapeLibrary& lib)
    {
        constexpr float x = -8.5f, z = -11.35f;
        box(*this, lib, kWhite, {x, 1.75f, z - 0.45f}, {1.8f, 3.1f, 0.1f});          // back
        for (float s : {-0.85f, 0.85f}) box(*this, lib, kWhite, {x + s, 1.75f, z}, {0.1f, 3.1f, 1.0f});
        for (float y : {0.25f, 3.25f}) box(*this, lib, kWhite, {x, y, z}, {1.8f, 0.1f, 1.0f});
        for (int level = 0; level < 3; ++level) {
            const float y = 0.95f + 0.75f * level;
            box(*this, lib, kSteel, {x, y, z}, {1.6f, 0.04f, 0.85f});
            for (int i = 0; i < 3; ++i) {
                const Material& m = level == 0 ? kLettuce : (level == 1 ? kPatty : kTomato);
                addPart(*this, lib.sphere, m, {x - 0.5f + 0.5f * i, y + 0.22f, z}, {0.4f, 0.4f, 0.4f});
            }
        }
        block({x, 1.75f, z}, {1.8f, 3.1f, 1.0f});

        m_door = &addChild<SceneObject>();                      // origin = hinge
        m_door->transform().position = {x - 0.9f, 0.0f, z + 0.55f};
        box(*m_door, lib, kSteel, {0.9f, 1.75f, 0.0f}, {1.78f, 3.08f, 0.09f});
        box(*m_door, lib, kDark, {1.6f, 1.9f, 0.09f}, {0.08f, 0.9f, 0.08f});
    }

    glm::vec3 interactionPoint() const override { return {-8.5f, 1.5f, -10.2f}; }
    void interact() override { m_open = !m_open; }

protected:
    void onUpdate(float dt) override
    {
        const float target = m_open ? -1.8f : 0.0f;
        float& a = m_door->transform().rotation.y;
        a += (target - a) * std::min(1.0f, 5.0f * dt);
    }

private:
    SceneObject* m_door = nullptr;
    bool m_open = false;
};

// Grill: F lights the fire; the patties flip and steam rises into the hood.
class Grill : public SolidPart, public Interactable {
public:
    explicit Grill(const ShapeLibrary& lib)
    {
        wall(lib, kSteel, {-3.0f, 0.7f, -11.3f}, {3.4f, 1.0f, 1.1f});
        box(*this, lib, kDark, {-3.0f, 1.24f, -11.3f}, {3.2f, 0.08f, 1.0f});
        box(*this, lib, kDark, {-3.0f, 0.75f, -10.73f}, {2.8f, 0.4f, 0.04f});        // fire window

        for (int i = 0; i < 4; ++i) {
            auto& patty = addChild<SceneObject>();
            patty.transform().position = {-4.15f + 0.77f * i, 1.35f, -11.25f};
            addPart(patty, lib.cylinder, kPatty, {0.0f, 0.0f, 0.0f}, {0.6f, 0.13f, 0.6f});
            box(patty, lib, kDark, {0.0f, 0.07f, 0.0f}, {0.45f, 0.01f, 0.05f});
            m_patties.push_back(&patty);
        }
        for (int i = 0; i < 10; ++i) {
            auto& f = addPart(*this, lib.cone, kFlame, {-4.25f + 0.28f * i, 0.73f, -10.69f}, glm::vec3(0.0f));
            m_flames.push_back(&f);
        }
        for (int i = 0; i < 8; ++i) {
            auto& s = addPart(*this, lib.sphere, glass({0.95f, 0.97f, 1.0f}, 0.3f), {0, 0, 0}, glm::vec3(0.0f));
            m_steam.push_back(&s);
        }

        // hood and chimney
        box(*this, lib, kSteel, {-3.0f, 3.3f, -11.25f}, {3.8f, 0.5f, 1.3f});
        box(*this, lib, kSteel, {-3.0f, 3.85f, -11.45f}, {2.4f, 0.6f, 0.9f});
        box(*this, lib, kSteel, {-3.0f, 4.7f, -11.55f}, {0.8f, 1.1f, 0.6f});
    }

    glm::vec3 interactionPoint() const override { return {-3.0f, 1.5f, -10.0f}; }
    void interact() override { m_on = !m_on; }

protected:
    void onUpdate(float dt) override
    {
        m_time += dt;
        for (std::size_t i = 0; i < m_patties.size(); ++i) {
            const float phase = std::fmod(m_time * 0.45f + 0.25f * i, 1.0f);
            const float jump = m_on && phase < 0.25f ? std::sin(phase * 4.0f * 3.14159f) : 0.0f;
            m_patties[i]->transform().position.y = 1.35f + 0.5f * jump;
            m_patties[i]->transform().rotation.x = m_on && phase < 0.25f ? phase * 4.0f * 6.28318f : 0.0f;
        }
        for (std::size_t i = 0; i < m_flames.size(); ++i) {
            const float h = 0.24f + 0.1f * std::sin(m_time * 11.0f + 1.7f * i);
            m_flames[i]->transform().scale = m_on ? glm::vec3(0.2f, h, 0.06f) : glm::vec3(0.0f);
        }
        for (std::size_t i = 0; i < m_steam.size(); ++i) {
            const float t = std::fmod(m_time * 0.5f + 0.125f * i, 1.0f);
            m_steam[i]->transform().position = {-4.2f + 0.34f * i + 0.1f * std::sin(m_time * 2.0f + i),
                                                1.5f + 1.5f * t, -11.2f};
            m_steam[i]->transform().scale = glm::vec3(m_on ? 0.1f + 0.18f * t : 0.0f);
        }
    }

private:
    std::vector<SceneObject*> m_patties, m_flames, m_steam;
    bool m_on = false;
    float m_time = 0.0f;
};

// ------------------------------------------------------------------ 6. plaza
class Plaza : public Seating {
public:
    explicit Plaza(const ShapeLibrary& lib)
    {
        box(*this, lib, kPaving, {1.5f, kBase * 0.5f, 2.0f}, {33.0f, kBase, 32.0f});

        for (float x : {-9.5f, 9.5f})
            for (float z : {8.5f, 14.5f})
                umbrellaTable(lib, x, z, (x < 0) == (z < 10.0f) ? kRed : kBlue);

        // lamp posts
        for (float x : {-4.5f, 4.5f}) {
            addPart(*this, lib.cylinder, kDark, {x, 2.0f, 11.0f}, {0.18f, 3.7f, 0.18f});
            addPart(*this, lib.sphere, kLamp, {x, 4.0f, 11.0f}, glm::vec3(0.55f));
            addPart(*this, lib.cone, kDark, {x, 4.35f, 11.0f}, {0.75f, 0.3f, 0.75f});
            block({x, 2.0f, 11.0f}, {0.3f, 4.0f, 0.3f});
        }

        // entrance arch with the sign
        for (float x : {-4.0f, 4.0f}) wall(lib, kWood, {x, 2.3f, 17.2f}, {0.5f, 4.4f, 0.5f});
        wall(lib, kWood, {0.0f, 4.9f, 17.2f}, {9.0f, 1.0f, 0.4f});
        label(*this, "CRAB BURGER", kSeed, {0.0f, 4.9f, 17.45f}, 0.11f);

        // planters with swaying seaweed, both sides of the door
        for (float x : {-8.0f, -4.0f, 4.0f, 8.0f}) {
            wall(lib, kWood, {x, 0.45f, 5.0f}, {1.8f, 0.6f, 0.8f});
            for (int i = 0; i < 4; ++i) {
                auto& weed = addChild<Swayer>(glm::vec3(0.0f, 0.0f, 0.18f), 1.4f, x + 0.8f * i);
                weed.transform().position = {x - 0.6f + 0.4f * i, 0.75f, 5.0f};
                const float h = 0.7f + 0.25f * ((i * 7) % 3);
                addPart(weed, lib.cone, kLettuce, {0.0f, h * 0.5f, 0.0f}, {0.24f, h, 0.24f});
            }
        }

        // benches along the sides
        for (float x : {-14.0f})
            for (float z : {-6.0f, 2.0f}) {
                box(*this, lib, kWood, {x, 0.75f, z}, {0.8f, 0.14f, 2.8f});
                box(*this, lib, kWood, {x + (x < 0 ? -0.36f : 0.36f), 1.25f, z}, {0.1f, 0.7f, 2.8f});
                for (float dz : {-1.2f, 1.2f}) box(*this, lib, kDark, {x, 0.42f, z + dz}, {0.6f, 0.55f, 0.14f});
                block({x, 0.8f, z}, {0.9f, 1.4f, 2.8f});
            }
    }

private:
    void umbrellaTable(const ShapeLibrary& lib, float x, float z, const Material& cloth)
    {
        addPart(*this, lib.cylinder, kSteel, {x, 1.75f, z}, {0.12f, 3.2f, 0.12f});
        addPart(*this, lib.disc, kWhite, {x, 1.1f, z}, {1.7f, 0.1f, 1.7f});
        addPart(*this, lib.cone, cloth, {x, 3.55f, z}, {3.6f, 0.9f, 3.6f});
        addPart(*this, lib.sphere, kCheese, {x, 4.05f, z}, glm::vec3(0.22f));
        burger(*this, lib, {x + 0.45f, 1.15f, z}, 0.4f);
        block({x, 0.8f, z}, {1.7f, 1.3f, 1.7f});
        for (float dz : {-1.4f, 1.4f}) {                        // stools
            addPart(*this, lib.cylinder, kWood, {x, 0.5f, z + dz}, {0.7f, 0.7f, 0.7f});
            block({x, 0.5f, z + dz}, {0.7f, 0.7f, 0.7f});
            seat(x, z + dz, x, z);
        }
    }
};

// --------------------------------------------------------- manager's office
class ManagerOffice : public Seating, public Interactable {
public:
    explicit ManagerOffice(const ShapeLibrary& lib)
    {
        box(*this, lib, kFloor, {13.05f, kFloorY - 0.05f, -1.5f}, {5.9f, 0.10f, 7.0f});
        wall(lib, kPlanks, {13.1f, 2.675f, -5.0f}, {5.9f, 5.05f, 0.3f});          // back
        windowWall(lib, {13.1f, 0.0f, 2.0f}, 5.9f, true);                          // front
        windowWall(lib, {16.0f, 0.0f, -1.5f}, 7.0f, false);                        // right
        box(*this, lib, kWood, {13.05f, kWallTop - 0.03f, -1.5f}, {5.8f, 0.04f, 6.9f});
        wall(lib, kBlue, {13.3f, kWallTop + 0.14f, -1.5f}, {6.0f, 0.3f, 7.4f});
        box(*this, lib, kRed, {13.1f, 0.22f, -1.5f}, {3.6f, 0.02f, 4.6f});         // carpet

        // desk with computer, papers and lamp (the manager faces the door)
        wall(lib, kWood, {13.6f, 0.7f, -1.5f}, {1.0f, 1.0f, 2.6f});
        box(*this, lib, kWood, {13.6f, 1.24f, -1.5f}, {1.3f, 0.1f, 2.9f});
        box(*this, lib, kDark, {13.75f, 1.62f, -1.0f}, {0.08f, 0.55f, 0.85f});
        box(*this, lib, kScreen, {13.8f, 1.62f, -1.0f}, {0.02f, 0.45f, 0.75f});
        box(*this, lib, kDark, {13.75f, 1.33f, -1.0f}, {0.3f, 0.08f, 0.3f});
        for (int i = 0; i < 3; ++i)
            box(*this, lib, kWhite, {13.45f, 1.3f + 0.012f * i, -1.9f}, {0.45f, 0.01f, 0.6f}, {0.0f, 0.15f * i, 0.0f});
        addPart(*this, lib.cylinder, kDark, {13.6f, 1.55f, -2.6f}, {0.07f, 0.55f, 0.07f});
        addPart(*this, lib.cone, kCheese, {13.6f, 1.88f, -2.6f}, {0.5f, 0.3f, 0.5f});

        // manager's chair and two guest chairs
        chair(lib, 14.9f, -1.5f, +1.0f, kDark);
        for (float z : {-2.2f, -0.6f}) chair(lib, 12.2f, z, -1.0f, kBlue);

        // bookshelf on the back wall
        wall(lib, kWood, {12.0f, 1.8f, -4.65f}, {2.4f, 3.2f, 0.4f});
        for (int level = 0; level < 3; ++level)
            for (int i = 0; i < 9; ++i) {
                const Material& m = i % 3 == 0 ? kRed : (i % 3 == 1 ? kBlue : kCheese);
                box(*this, lib, m, {11.05f + 0.235f * i, 0.95f + 0.95f * level, -4.43f},
                    {0.17f, 0.55f + 0.08f * ((i + level) % 3), 0.06f});
            }

        // framed sea map, potted seaweed, ceiling lamp
        box(*this, lib, kCheese, {14.4f, 3.3f, -4.82f}, {1.9f, 1.3f, 0.06f});
        box(*this, lib, kBlue, {14.4f, 3.3f, -4.78f}, {1.7f, 1.1f, 0.04f});
        box(*this, lib, kLettuce, {14.1f, 3.4f, -4.75f}, {0.5f, 0.35f, 0.02f}, {0.0f, 0.0f, 0.3f});
        box(*this, lib, kTrim, {14.8f, 3.05f, -4.75f}, {0.4f, 0.25f, 0.02f}, {0.0f, 0.0f, -0.4f});
        addPart(*this, lib.cylinder, kRed, {15.3f, 0.5f, 1.3f}, {0.7f, 0.6f, 0.7f});
        for (int i = 0; i < 5; ++i)
            addPart(*this, lib.cone, kLettuce, {15.3f + 0.18f * std::cos(i * 1.26f), 1.25f, 1.3f + 0.18f * std::sin(i * 1.26f)},
                    {0.2f, 1.0f + 0.15f * (i % 3), 0.2f});
        block({15.3f, 0.8f, 1.3f}, {0.8f, 1.4f, 0.8f});
        addPart(*this, lib.sphere, kLamp, {13.0f, 4.75f, -1.5f}, glm::vec3(0.5f));

        // safe: F opens its door and shows the coins
        constexpr float x = 15.3f, z = -4.25f;
        box(*this, lib, kSteel, {x, 0.95f, z - 0.45f}, {1.0f, 1.5f, 0.08f});
        for (float s : {-0.46f, 0.46f}) box(*this, lib, kSteel, {x + s, 0.95f, z}, {0.08f, 1.5f, 0.9f});
        for (float y : {0.24f, 0.95f, 1.66f}) box(*this, lib, kSteel, {x, y, z}, {1.0f, 0.08f, 0.9f});
        for (int i = 0; i < 9; ++i)
            addPart(*this, lib.cylinder, kCheese, {x - 0.3f + 0.3f * (i % 3), 1.02f + 0.06f * (i / 3), z},
                    {0.22f, 0.06f, 0.22f});
        block({x, 0.95f, z}, {1.0f, 1.5f, 0.9f});
        m_safeDoor = &addChild<SceneObject>();                          // origin = hinge
        m_safeDoor->transform().position = {x - 0.5f, 0.0f, z + 0.49f};
        box(*m_safeDoor, lib, kDark, {0.5f, 0.95f, 0.0f}, {0.98f, 1.48f, 0.08f});
        addPart(*m_safeDoor, lib.torus, kCheese, {0.55f, 0.95f, 0.08f}, {0.2f, 3.0f, 0.2f}, {1.5708f, 0.0f, 0.0f});
    }

    glm::vec3 interactionPoint() const override { return {15.3f, 1.4f, -3.3f}; }
    void interact() override { m_open = !m_open; }

protected:
    void onUpdate(float dt) override
    {
        const float target = m_open ? -1.7f : 0.0f;
        float& a = m_safeDoor->transform().rotation.y;
        a += (target - a) * std::min(1.0f, 5.0f * dt);
    }

private:
    // back = +1 / -1: the side (along X) of the backrest; the sitter looks the other way
    void chair(const ShapeLibrary& lib, float x, float z, float back, const Material& m)
    {
        box(*this, lib, m, {x, 0.75f, z}, {0.7f, 0.14f, 0.7f});
        box(*this, lib, m, {x + back * 0.32f, 1.35f, z}, {0.12f, 1.1f, 0.7f});
        addPart(*this, lib.cylinder, kSteel, {x, 0.45f, z}, {0.14f, 0.5f, 0.14f});
        addPart(*this, lib.cylinder, kDark, {x, 0.25f, z}, {0.7f, 0.08f, 0.7f});
        block({x, 0.8f, z}, {0.7f, 1.2f, 0.7f});
        seat(x, z, x - back, z);
    }

    // wall with a wide window; alongX: the wall runs along X, otherwise along Z
    void windowWall(const ShapeLibrary& lib, const glm::vec3& c, float length, bool alongX)
    {
        auto part = [&](const Material& m, float y, float h, float thick, float len) {
            box(*this, lib, m, {c.x, y, c.z}, alongX ? glm::vec3(len, h, thick) : glm::vec3(thick, h, len));
        };
        part(kPlanks, 0.675f, 1.05f, 0.3f, length);
        part(kPlanks, 4.5f, 1.4f, 0.3f, length);
        part(kGlass, 2.5f, 2.6f, 0.05f, length);
        part(kTrim, 1.22f, 0.1f, 0.4f, length);
        part(kTrim, 3.78f, 0.1f, 0.36f, length);
        for (float t : {-0.5f, 0.0f, 0.5f}) {
            const glm::vec3 at(c.x + (alongX ? t * length : 0.0f), 2.5f, c.z + (alongX ? 0.0f : t * length));
            box(*this, lib, kTrim, at, {0.34f, 2.6f, 0.34f});
        }
        block({c.x, 2.675f, c.z}, alongX ? glm::vec3(length, 5.05f, 0.3f) : glm::vec3(0.3f, 5.05f, length));
    }

    SceneObject* m_safeDoor = nullptr;
    bool m_open = false;
};

// ------------------------------------------------------------- 7. roof decor
// A sphere that rises from the chimney and starts again (a bubble).
class Bubble : public SceneObject {
public:
    explicit Bubble(float phase) : m_t(phase) {}

protected:
    void onUpdate(float dt) override
    {
        m_t = std::fmod(m_t + dt * 0.16f, 1.0f);
        transform().position = {-3.0f + 0.5f * std::sin(m_t * 14.0f), 6.5f + 7.0f * m_t, -11.55f};
        transform().scale = glm::vec3(0.25f + 0.6f * m_t);
    }

private:
    float m_t;
};

class RoofDecor : public SceneObject {
public:
    explicit RoofDecor(const ShapeLibrary& lib)
    {
        // giant rotating burger
        addPart(*this, lib.cylinder, kSteel, {0.0f, 6.0f, -3.0f}, {0.6f, 1.2f, 0.6f});
        auto& spin = addChild<Rotator>(glm::vec3(0.0f, 0.5f, 0.0f));
        spin.transform().position = {0.0f, 6.55f, -3.0f};
        burger(spin, lib, {0.0f, 0.0f, 0.0f}, 3.6f);

        // two crab claws that snap slowly
        for (float side : {-1.0f, 1.0f}) {
            const glm::vec3 base(side * 7.2f, 5.5f, 1.5f);
            addBeam(*this, lib.cylinder, kRed, base, base + glm::vec3(side * 0.5f, 2.0f, 0.0f), 0.8f);
            const glm::vec3 wrist = base + glm::vec3(side * 0.5f, 2.6f, 0.0f);
            addPart(*this, lib.sphere, kRed, wrist, {2.2f, 1.7f, 1.2f});
            for (float finger : {-1.0f, 1.0f}) {
                auto& jaw = addChild<Swayer>(glm::vec3(0.0f, 0.0f, -finger * 0.22f), 2.0f);
                jaw.transform().position = wrist + glm::vec3(finger * 0.55f, 0.5f, 0.0f);
                addPart(jaw, lib.cone, kRed, {finger * 0.1f, 0.9f, 0.0f}, {0.8f, 2.0f, 0.6f}, {0.0f, 0.0f, finger * 0.1f});
            }
        }

        // chimney and bubbles
        box(*this, lib, kSteel, {-3.0f, 5.95f, -11.55f}, {0.9f, 0.9f, 0.7f});
        for (int i = 0; i < 6; ++i)
            addPart(addChild<Bubble>(i / 6.0f), lib.sphere, kWater, {0.0f, 0.0f, 0.0f});
    }
};
} // namespace

// ------------------------------------------------- 8. scene and facade class
class RestaurantScene : public SceneObject {
public:
    explicit RestaurantScene(const ShapeLibrary& lib)
    {
        add<Plaza>(lib);
        add<Building>(lib);
        add<Doors>(lib, glm::vec3(0.0f, kFloorY, 4.0f), 0.0f, 3.2f, 2);        // entrance
        add<Doors>(lib, glm::vec3(7.1f, kFloorY, -5.0f), 0.0f, 2.2f, 1);       // kitchen
        add<Doors>(lib, glm::vec3(10.0f, kFloorY, -1.5f), 1.5708f, 2.2f, 1);   // manager
        add<DiningHall>(lib);
        add<Cashier>(lib);
        add<Kitchen>(lib);
        add<Fridge>(lib);
        add<Grill>(lib);
        add<ManagerOffice>(lib);
        add<RoofDecor>(lib);
    }

    std::vector<Collider> walls(bool moving) const
    {
        std::vector<Collider> out;
        for (const Collidable* c : m_solids) {
            const auto list = moving ? c->dynamicColliders() : c->colliders();
            out.insert(out.end(), list.begin(), list.end());
        }
        return out;
    }

    void setPlayer(const glm::vec3& position)
    {
        for (Doors* d : m_doors) d->setPlayer(position);
    }

    // Uses the nearest thing in reach. Returns a chair if a chair is the nearest.
    const Seat* interact(const glm::vec3& position)
    {
        Interactable* nearest = nullptr;
        const Seat* chair = nullptr;
        float best = kReach;
        for (Interactable* item : m_usable) {
            const float d = glm::distance(position, item->interactionPoint());
            if (d < best) { best = d; nearest = item; }
        }
        for (const Seating* part : m_seating)
            for (const Seat& s : part->seats()) {
                const float d = glm::distance(position, s.eye);
                if (d < std::min(best, kSeatReach)) { best = d; chair = &s; }
            }
        if (chair) return chair;
        if (nearest) nearest->interact();
        return nullptr;
    }

private:
    // adds a child and remembers whether it is solid and/or usable (all children sit at the origin)
    template <typename T, typename... Args>
    void add(Args&&... args)
    {
        T& part = addChild<T>(std::forward<Args>(args)...);
        if constexpr (std::is_base_of_v<Collidable, T>) m_solids.push_back(&part);
        if constexpr (std::is_base_of_v<Interactable, T>) m_usable.push_back(&part);
        if constexpr (std::is_base_of_v<Seating, T>) m_seating.push_back(&part);
        if constexpr (std::is_same_v<Doors, T>) m_doors.push_back(&part);
    }

    std::vector<const Collidable*> m_solids;
    std::vector<Interactable*> m_usable;
    std::vector<const Seating*> m_seating;
    std::vector<Doors*> m_doors;
};

namespace {
void drawItems(const std::vector<DrawItem>& items, const Shader& shader, const TextureSet& textures)
{
    shader.set("waves", 0.0f);
    for (const DrawItem& item : items) {
        const Material& m = item.material;
        shader.set("model", item.model);
        shader.set("color", m.color);
        shader.set("alpha", m.alpha);
        shader.set("specularStrength", m.specular);
        shader.set("shininess", m.shininess);
        shader.setInt("glow", m.glow ? 1 : 0);
        shader.setInt("useTex", m.texture == TextureId::None ? 0 : 1);
        if (m.texture != TextureId::None) textures.bind(m.texture);
        item.mesh->draw();
    }
    // leave the shader the way the world expects it
    shader.set("alpha", 1.0f);
    shader.set("specularStrength", 0.0f);
    shader.set("shininess", 32.0f);
    shader.setInt("glow", 0);
    shader.setInt("useTex", 0);
}

std::vector<Box> toBoxes(const std::vector<Collider>& list, const glm::mat4& place)
{
    std::vector<Box> out;
    for (const Collider& c : list) {
        const glm::mat4 space = glm::rotate(glm::translate(place, c.center), c.yaw, glm::vec3(0.0f, 1.0f, 0.0f));
        out.push_back(localBox(space, glm::vec3(0.0f), c.size));
    }
    return out;
}
} // namespace

CrabRestaurant::CrabRestaurant(const glm::vec3& position, float yawRadians)
    : m_place(glm::rotate(glm::translate(glm::mat4(1.0f), position), yawRadians, glm::vec3(0.0f, 1.0f, 0.0f))),
      m_lib(ShapeLibrary::create()),
      m_scene(std::make_unique<RestaurantScene>(m_lib))
{
    // 4 lamps inside + 2 lamp posts + the office lamp: the same order and count as restLightPos[] in basic.frag
    for (const glm::vec3& p : {glm::vec3(-5.0f, 4.3f, 0.0f), glm::vec3(5.0f, 4.3f, 0.0f),
                               glm::vec3(0.0f, 4.3f, -3.4f), glm::vec3(0.0f, 4.3f, -8.5f),
                               glm::vec3(-4.5f, 4.0f, 11.0f), glm::vec3(4.5f, 4.0f, 11.0f),
                               glm::vec3(13.0f, 4.3f, -1.5f)})
        m_lights.emplace_back(m_place * glm::vec4(p, 1.0f));
    update(0.0f, position);
}

CrabRestaurant::~CrabRestaurant() = default;

void CrabRestaurant::update(float deltaTime, const glm::vec3& playerPosition)
{
    m_scene->setPlayer(glm::vec3(glm::inverse(m_place) * glm::vec4(playerPosition, 1.0f)));
    m_scene->update(deltaTime);
    m_queue.clear();
    m_scene->draw(m_queue, m_place);
}

void CrabRestaurant::drawSolid(const Shader& shader) const { drawItems(m_queue.opaque(), shader, m_textures); }

void CrabRestaurant::drawTransparent(const Shader& shader) const
{
    glDepthMask(GL_FALSE);
    drawItems(m_queue.transparent(), shader, m_textures);
    glDepthMask(GL_TRUE);
}

std::vector<Box> CrabRestaurant::solids() const { return toBoxes(m_scene->walls(false), m_place); }
std::vector<Box> CrabRestaurant::movers() const { return toBoxes(m_scene->walls(true), m_place); }

void CrabRestaurant::interact(Camera& camera)
{
    if (m_seated) {                                   // stand up
        camera.position = m_standPosition;
        m_seated = false;
        return;
    }
    const glm::vec3 local(glm::inverse(m_place) * glm::vec4(camera.position, 1.0f));
    if (const Seat* seat = m_scene->interact(local)) {
        m_standPosition = camera.position;
        m_seated = true;
        camera.position = glm::vec3(m_place * glm::vec4(seat->eye, 1.0f));
        const glm::vec3 look = glm::mat3(m_place) * seat->look;
        camera.lookAt(glm::degrees(std::atan2(look.z, look.x)), -22.0f);
    }
}

} // namespace restaurant
