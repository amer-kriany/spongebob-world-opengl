#pragma once
#include <random>

namespace amusement {

// Seeded random helper: the same seed always builds the same park.
struct Random {
    std::mt19937 gen;
    explicit Random(unsigned seed) : gen(seed) {}

    float range(float lo, float hi) { return std::uniform_real_distribution<float>(lo, hi)(gen); }
    int index(int count) { return std::uniform_int_distribution<int>(0, count - 1)(gen); }
};

} // namespace amusement
