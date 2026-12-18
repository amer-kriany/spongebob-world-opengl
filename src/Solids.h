#pragma once
#include "Camera.h"

// boxes the camera can't walk through (min corner, max corner)
inline std::vector<Box> harborSolids() {
    return {
        {{-6.0f, 1.8f, -1.5f},  {6.0f, 2.2f, 1.5f}},    // main deck
        {{-6.0f, 1.8f, -7.5f},  {-3.0f, 2.2f, -1.5f}},  // left arm
        {{3.0f, 1.8f, -7.5f},   {6.0f, 2.2f, -1.5f}},   // right arm
        {{-5.5f, 2.0f, -1.5f},  {-2.5f, 5.0f, 1.5f}},   // barrel kiosk
        {{-5.7f, 2.0f, 0.8f},   {-5.3f, 7.0f, 1.2f}},   // left lamp post
        {{5.3f, 2.0f, 0.8f},    {5.7f, 7.0f, 1.2f}},    // right lamp post
        {{4.8f, 2.0f, -3.2f},   {5.2f, 7.0f, -2.8f}},   // crane post
        {{-1.2f, 2.0f, 1.6f},   {1.2f, 4.7f, 2.0f}},    // sign
    };
}
