#include "amusement/AmusementZone.h"

#include <vector>
#include "amusement/Layout.h"
#include "amusement/engine/Math.h"
#include "amusement/nature/CoralGarden.h"
#include "amusement/nature/CoralReef.h"
#include "amusement/nature/Grassland.h"
#include "amusement/nature/Wildlife.h"
#include "amusement/rides/Carousel.h"
#include "amusement/rides/FerrisWheel.h"
#include "amusement/structures/EntranceGate.h"
#include "amusement/structures/Fence.h"
#include "amusement/structures/Fountain.h"
#include "amusement/structures/BoothDimensions.h"
#include "amusement/structures/TicketBooth.h"
#include "amusement/structures/Walkways.h"

namespace amusement {
namespace {
    constexpr float kInteractReach = 4.5f;   // metres from the door's interaction point
}

AmusementZone::AmusementZone(const ShapeLibrary& lib)
{
    using namespace layout;

    // ground, paving and boundary
    addComponent<Grassland>(lib);
    m_walkways = &addComponent<Walkways>(lib);
    addComponent<Fence>(lib);

    // the roundabout fountain in the middle: nothing else stands in the centre
    addComponent<Fountain>(lib).transform().position = {0.0f, kPavedTop, 0.0f};

    // one ride at the end of each side path
    auto& wheel = addComponent<FerrisWheel>(lib, 6.0f, 8);
    wheel.transform().position = kWheelPosition;
    wheel.transform().rotation.y = math::kHalfPi;      // its face looks along the path, towards the fountain
    addComponent<Carousel>(lib, 4.5f, 8).transform().position = kCarouselPosition;
    addComponent<CoralGarden>(lib, kSeed + 4);

    // entrance: the gate and two glass ticket rooms, their glass fronts facing the avenue
    addComponent<EntranceGate>(lib).transform().position = {0.0f, 0.0f, kHalfSize};
    for (float side : {-1.0f, 1.0f}) {
        auto& ticketRoom = addComponent<TicketBooth>(lib, -side);   // door on the side towards the roundabout
        ticketRoom.transform().position = {side * kBoothX, kGroundTop, kBoothZ};
        ticketRoom.transform().rotation.y = -side * math::kHalfPi;
    }

    // reef in the four corners, between the paths
    const std::vector<CoralReef::Area> corners = {
        {{11.0f, 9.5f}, {26.0f, 26.0f}},
        {{-26.0f, 9.5f}, {-11.0f, 26.0f}},
        {{9.5f, -26.0f}, {26.0f, -9.5f}},
        {{-26.0f, -26.0f}, {-9.5f, -9.5f}},
    };
    addComponent<CoralReef>(lib, corners, kSeed, 0.03f);

    addComponent<Wildlife>(lib, kSeed + 1);
}

std::vector<Collider> AmusementZone::colliders() const
{
    std::vector<Collider> out;
    for (const Solid& solid : m_solids)
        appendColliders(out, *solid.collidable, solid.object->transform().position,
                        solid.object->transform().rotation.y);
    return out;
}

std::vector<Collider> AmusementZone::dynamicColliders() const
{
    std::vector<Collider> out;
    for (const Solid& solid : m_solids)
        appendDynamicColliders(out, *solid.collidable, solid.object->transform().position,
                               solid.object->transform().rotation.y);
    return out;
}

std::vector<glm::vec3> AmusementZone::lightPositions() const
{
    std::vector<glm::vec3> positions = m_walkways->lightPositions();
    for (float side : {-1.0f, 1.0f})
        positions.push_back({side * 2.0f, layout::kGateLampHeight, layout::kHalfSize + 0.65f});
    for (float side : {-1.0f, 1.0f})
        positions.push_back({side * layout::kBoothX,
                             layout::kGroundTop + booth::kHeight - booth::kLampSourceDrop,
                             layout::kBoothZ});
    return positions;
}

bool AmusementZone::interact(const glm::vec3& position)
{
    Interactable* nearest = nullptr;
    float best = kInteractReach;
    for (Interactable* item : m_interactables) {
        const float distance = glm::distance(position, item->interactionPoint());
        if (distance < best) {
            best = distance;
            nearest = item;
        }
    }
    if (nearest) nearest->interact();
    return nearest != nullptr;
}

} // namespace amusement
