#include "amusement/nature/CoralGarden.h"

#include "amusement/Layout.h"
#include "amusement/Palette.h"
#include "amusement/engine/PartBuilder.h"
#include "amusement/nature/CoralReef.h"

namespace amusement {
namespace {
    constexpr float kBedTop = 0.12f;
    constexpr float kCurb = 0.5f;          // curb thickness and height
    constexpr float kInset = 1.5f;         // corals keep this far from the curb
    constexpr float kDensity = 0.13f;      // clusters per m^2

    const Material kSandBed = textured({1.0f, 1.0f, 1.0f}, TextureId::Sand);
}

CoralGarden::CoralGarden(const ShapeLibrary& lib, unsigned seed)
{
    const layout::Rect& bed = layout::kGardenBed;

    addPart(*this, lib.cube, kSandBed, {bed.cx, kBedTop * 0.5f, bed.cz}, {2.0f * bed.hx, kBedTop, 2.0f * bed.hz});

    // stone curb on the four sides
    for (float side : {-1.0f, 1.0f}) {
        addPart(*this, lib.cube, palette::stone, {bed.cx, kCurb * 0.5f, bed.cz + side * (bed.hz + kCurb * 0.5f)},
                {2.0f * bed.hx + 2.0f * kCurb, kCurb, kCurb});
        addPart(*this, lib.cube, palette::stone, {bed.cx + side * (bed.hx + kCurb * 0.5f), kCurb * 0.5f, bed.cz},
                {kCurb, kCurb, 2.0f * bed.hz});
    }

    const CoralReef::Area area{{bed.cx - bed.hx + kInset, bed.cz - bed.hz + kInset},
                               {bed.cx + bed.hx - kInset, bed.cz + bed.hz - kInset}};
    auto& reef = addChild<CoralReef>(lib, std::vector<CoralReef::Area>{area}, seed, kDensity);
    reef.transform().position = {0.0f, kBedTop, 0.0f};
}

} // namespace amusement
