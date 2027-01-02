#include "amusement/structures/BoothInterior.h"

#include <cmath>
#include <memory>
#include "amusement/Palette.h"
#include "amusement/engine/Math.h"
#include "amusement/engine/PartBuilder.h"
#include "amusement/engine/PixelText.h"
#include "amusement/structures/BoothDimensions.h"

namespace amusement {
namespace {
    using namespace booth;

    constexpr float kHalfD = kDepth * 0.5f;

    const Material kWood = textured({1.0f, 0.95f, 0.88f}, TextureId::Wood);
    const Material kCounterSurface = textured({0.82f, 0.68f, 0.48f}, TextureId::Wood);
    const Material kCounterEdge = metal({0.32f, 0.38f, 0.44f}, 0.55f, 56.0f);
    const Material kDark = solid({0.12f, 0.13f, 0.16f});
    const Material kSteel = solid({0.62f, 0.66f, 0.72f});
    const Material kPrinterBody = metal({0.13f, 0.17f, 0.22f}, 0.42f, 48.0f);
    const Material kPrinterBase = metal({0.38f, 0.43f, 0.48f}, 0.38f, 44.0f);
    const Material kReceipt = solid({0.94f, 0.90f, 0.78f});
    const Material kReceiptInk = solid({0.08f, 0.13f, 0.18f});
    const Material kPrinterStatus = light({0.22f, 0.88f, 0.48f});
    const Material kRug = solid({0.55f, 0.12f, 0.19f});
    const Material kRugPile = solid({0.78f, 0.22f, 0.29f});
    const Material kRugTrim = solid({0.92f, 0.68f, 0.34f});
    const Material kChairFrame = metal({0.34f, 0.40f, 0.46f}, 0.48f, 56.0f);
    const Material kChairUpholstery = solid({0.08f, 0.27f, 0.32f});
    const Material kChairPad = solid({0.14f, 0.39f, 0.43f});
    const Material kPot = solid({0.78f, 0.42f, 0.28f});
    const Material kLeaf = solid({0.20f, 0.65f, 0.28f});
    const Material kLampHousing = metal({0.16f, 0.22f, 0.28f}, 0.62f, 80.0f);
    const Material kLampTrim = metal({0.80f, 0.65f, 0.34f}, 0.58f, 72.0f);
    const Material kLampDiffuser = light({0.72f, 0.62f, 0.45f});

    const glm::vec3 kTicketColors[3] = {{0.90f, 0.25f, 0.25f}, {0.95f, 0.80f, 0.25f}, {0.30f, 0.55f, 0.95f}};
    const glm::vec3 kBoxColors[3] = {{0.85f, 0.35f, 0.30f}, {0.30f, 0.60f, 0.80f}, {0.90f, 0.75f, 0.30f}};
}

BoothInterior::BoothInterior(const ShapeLibrary& lib, float doorSide)
{
    const float s = doorSide;
    const float xc = -s * kWindowCenterX;      // counter: right behind the sales window
    const float zc = kHalfD - 0.5f;
    const MeshPtr ticketLabel = std::make_shared<Mesh>(makeTextMesh("TICKET", 0.008f, 0.003f));

    // Layered rug with a contrasting woven border and a small center motif.
    const float rugZ = -0.2f;
    addPart(*this, lib.cube, kRug, {0.0f, kFloorTop + 0.014f, rugZ}, {2.2f, 0.026f, 1.5f});
    addPart(*this, lib.cube, kRugPile, {0.0f, kFloorTop + 0.031f, rugZ}, {2.04f, 0.01f, 1.34f});
    const float rugTrimY = kFloorTop + 0.038f;
    for (float side : {-1.0f, 1.0f}) {
        addPart(*this, lib.cube, kRugTrim, {0.0f, rugTrimY, rugZ + side * 0.61f},
                {1.94f, 0.008f, 0.025f});
        addPart(*this, lib.cube, kRugTrim, {side * 0.96f, rugTrimY, rugZ},
                {0.025f, 0.008f, 1.22f});
    }
    addPart(*this, lib.cube, kRugTrim, {0.0f, rugTrimY + 0.002f, rugZ},
            {0.25f, 0.008f, 0.25f}, {0.0f, math::kPi * 0.25f, 0.0f});
    addPart(*this, lib.cube, kRug, {0.0f, rugTrimY + 0.008f, rugZ},
            {0.12f, 0.008f, 0.12f}, {0.0f, math::kPi * 0.25f, 0.0f});

    // counter
    const float bodyHeight = kCounterTop - 0.03f - kFloorTop;
    addPart(*this, lib.cube, kWood, {xc, kFloorTop + bodyHeight * 0.5f, zc}, {1.9f, bodyHeight, 0.7f});
    addPart(*this, lib.cube, kCounterSurface, {xc, kCounterTop - 0.03f, zc}, {2.0f, 0.06f, 0.78f});
    for (float side : {-1.0f, 1.0f}) {
        addPart(*this, lib.cube, kCounterEdge, {xc, kCounterTop - 0.045f, zc + side * 0.39f},
                {2.02f, 0.03f, 0.025f});
        addPart(*this, lib.cube, kCounterEdge, {xc + side * 1.0f, kCounterTop - 0.045f, zc},
                {0.025f, 0.03f, 0.78f});
    }
    m_colliders.push_back(Collider{{xc, kFloorTop + 0.48f, zc}, {2.0f, 0.96f, 0.8f}});

    // Compact ticket printer with a front feed slot and a printed receipt.
    const float printerX = xc - s * 0.62f;
    const float printerZ = zc - 0.12f;
    addPart(*this, lib.cube, kPrinterBase, {printerX, kCounterTop + 0.02f, printerZ},
            {0.54f, 0.04f, 0.44f});
    addPart(*this, lib.cube, kPrinterBody, {printerX, kCounterTop + 0.13f, printerZ},
            {0.50f, 0.18f, 0.40f});
    addPart(*this, lib.cube, kDark, {printerX, kCounterTop + 0.225f, printerZ},
            {0.43f, 0.015f, 0.34f});
    addPart(*this, lib.cube, kDark, {printerX, kCounterTop + 0.13f, printerZ + 0.205f},
            {0.34f, 0.025f, 0.012f});
    addPart(*this, lib.cube, kPrinterStatus, {printerX + s * 0.18f, kCounterTop + 0.235f, printerZ + 0.12f},
            {0.035f, 0.012f, 0.035f});
    addPart(*this, lib.cube, kReceipt, {printerX, kCounterTop + 0.31f, printerZ + 0.06f},
            {0.18f, 0.16f, 0.012f});
    const MeshPtr receiptLabel = std::make_shared<Mesh>(makeTextMesh("TKT", 0.009f, 0.003f));
    addPart(*this, receiptLabel, kReceiptInk, {printerX, kCounterTop + 0.31f, printerZ + 0.067f});

    // ticket stacks
    for (int i = 0; i < 3; ++i) {
        const float x = xc + s * (0.16f + 0.34f * i);
        const glm::vec3 paper = glm::mix(kTicketColors[i], glm::vec3(1.0f), 0.38f);
        for (int layer = 0; layer < 4; ++layer) {
            const float offset = (layer % 2 == 0) ? -0.006f : 0.006f;
            addPart(*this, lib.cube, solid(paper),
                    {x + offset, kCounterTop + 0.012f + 0.026f * layer, zc + 0.1f + offset},
                    {0.30f, 0.024f, 0.20f});
        }
        addPart(*this, ticketLabel, kDark, {x, kCounterTop + 0.012f + 3.0f * 0.026f + 0.014f, zc + 0.1f},
                glm::vec3(1.0f), {-math::kHalfPi, 0.0f, 0.0f});
    }
    // Padded swivel chair behind the counter.
    const float chairZ = zc - 1.2f;
    addPart(*this, lib.cube, kDark, {xc, kFloorTop + 0.49f, chairZ}, {0.52f, 0.09f, 0.52f});
    addPart(*this, lib.cube, kChairUpholstery, {xc, kFloorTop + 0.55f, chairZ}, {0.50f, 0.10f, 0.50f});
    addPart(*this, lib.sphere, kChairPad, {xc, kFloorTop + 0.59f, chairZ},
            {0.46f, 0.08f, 0.44f});
    addPart(*this, lib.cube, kDark, {xc, kFloorTop + 0.85f, chairZ - 0.22f},
            {0.52f, 0.62f, 0.08f});
    addPart(*this, lib.sphere, kChairUpholstery, {xc, kFloorTop + 0.86f, chairZ - 0.16f},
            {0.48f, 0.57f, 0.11f});
    for (float side : {-1.0f, 1.0f}) {
        addPart(*this, lib.cube, kChairFrame, {xc + side * 0.30f, kFloorTop + 0.64f, chairZ},
                {0.045f, 0.20f, 0.045f});
        addPart(*this, lib.cube, kChairPad, {xc + side * 0.30f, kFloorTop + 0.75f, chairZ},
                {0.10f, 0.045f, 0.34f});
    }
    addPart(*this, lib.cylinder, kChairFrame, {xc, kFloorTop + 0.29f, chairZ},
            {0.065f, 0.38f, 0.065f});
    addPart(*this, lib.cylinder, kChairFrame, {xc, kFloorTop + 0.11f, chairZ},
            {0.18f, 0.08f, 0.18f});
    for (int spoke = 0; spoke < 5; ++spoke) {
        const float angle = math::kTwoPi * spoke / 5.0f;
        const float endX = xc + 0.38f * std::cos(angle);
        const float endZ = chairZ + 0.38f * std::sin(angle);
        addBeam(*this, lib.cylinder, kChairFrame,
                {xc, kFloorTop + 0.09f, chairZ}, {endX, kFloorTop + 0.09f, endZ}, 0.035f);
        addPart(*this, lib.sphere, kDark, {endX, kFloorTop + 0.055f, endZ},
                {0.10f, 0.08f, 0.10f});
    }

    // shelf on the back wall with labeled, layered ticket stacks
    const float shelfZ = -kHalfD + 0.2f;
    addPart(*this, lib.cube, kWood, {0.0f, 1.75f, shelfZ}, {2.6f, 0.06f, 0.32f});
    for (float x : {-1.2f, 1.2f})
        addPart(*this, lib.cube, kSteel, {x, 1.62f, shelfZ}, {0.05f, 0.2f, 0.05f});
    const float ticketBaseY = 1.792f;
    for (int i = 0; i < 6; ++i) {
        const float x = -1.05f + 0.42f * i;
        const glm::vec3 paper = glm::mix(kBoxColors[i % 3], glm::vec3(1.0f), 0.38f);
        for (int layer = 0; layer < 4; ++layer) {
            const float offset = (layer % 2 == 0) ? -0.008f : 0.008f;
            addPart(*this, lib.cube, solid(paper),
                    {x + offset, ticketBaseY + 0.026f * layer, shelfZ + offset},
                    {0.40f, 0.024f, 0.29f});
        }
        addPart(*this, ticketLabel, kDark, {x, ticketBaseY + 3.0f * 0.026f + 0.014f, shelfZ},
                glm::vec3(1.0f), {-math::kHalfPi, 0.0f, 0.0f});
    }

    // filing cabinet in the back corner next to the door side
    const float cabX = s * 1.55f, cabZ = -kHalfD + 0.45f;
    addPart(*this, lib.cube, kSteel, {cabX, kFloorTop + 0.6f, cabZ}, {0.85f, 1.2f, 0.65f});
    for (int k = 0; k < 3; ++k) {
        const float y = kFloorTop + 0.25f + 0.38f * k;
        addPart(*this, lib.cube, kDark, {cabX, y, cabZ + 0.33f}, {0.75f, 0.3f, 0.03f});
        addPart(*this, lib.cube, palette::gold, {cabX, y, cabZ + 0.36f}, {0.2f, 0.03f, 0.03f});
    }
    m_colliders.push_back(Collider{{cabX, kFloorTop + 0.6f, cabZ}, {0.9f, 1.2f, 0.7f}});

    // potted plant in the other back corner
    const float plantX = -s * 1.65f, plantZ = -kHalfD + 0.5f;
    addPart(*this, lib.cylinder, kPot, {plantX, kFloorTop + 0.18f, plantZ}, {0.42f, 0.36f, 0.42f});
    addPart(*this, lib.sphere, kLeaf, {plantX, kFloorTop + 0.62f, plantZ}, glm::vec3(0.5f));
    addPart(*this, lib.sphere, kLeaf, {plantX + 0.12f, kFloorTop + 0.85f, plantZ + 0.05f}, glm::vec3(0.38f));
    addPart(*this, lib.sphere, kLeaf, {plantX - 0.10f, kFloorTop + 0.95f, plantZ - 0.08f}, glm::vec3(0.32f));

    // A short pendant suspends the soft LED panel below the red ceiling.
    const float lampY = kHeight - kLampSourceDrop;
    addPart(*this, lib.cylinder, kLampHousing, {0.0f, kHeight - 0.01f, 0.0f},
            {0.18f, 0.06f, 0.18f});
    addBeam(*this, lib.cylinder, kLampHousing, {0.0f, kHeight - 0.02f, 0.0f},
            {0.0f, lampY + 0.11f, 0.0f}, 0.045f);
    addPart(*this, lib.cube, kLampHousing, {0.0f, lampY + 0.06f, 0.0f}, {0.62f, 0.10f, 0.42f});
    addPart(*this, lib.cube, kLampTrim, {0.0f, lampY + 0.015f, 0.0f}, {0.56f, 0.025f, 0.36f});
    addPart(*this, lib.cube, kLampDiffuser, {0.0f, lampY, 0.0f}, {0.48f, 0.012f, 0.28f});
}

} // namespace amusement
