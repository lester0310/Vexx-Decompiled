#ifndef GAME_FOLLOW_CAMERA_HPP
#define GAME_FOLLOW_CAMERA_HPP

#include "game/view.hpp"

// Partial GJXP51 layout. Unknown bytes must not be interpreted as recovered fields.
struct CFreeFollowCameraBehavior {
    char unknown000[0x43c];
    int maintainingRelativeVector;       // 0x43c
    vector3 relativeVector;             // 0x440
    float relativeDistance;              // 0x44c
    float parameter450, parameter454, elapsed458, parameter45c, elapsed460;
    int maintainingLookatVector;         // 0x464
    vector3 lookatVector;               // 0x468
    char unknown474[0x22c];
    vector3 lookatCurrent;              // 0x6a0
    vector3 lookatPrevious;             // 0x6ac

    void MaintainVectorRelativeToFocusActor(const vector3&, float, float, float);
    void MaintainLookatVectorRelativeToFocusActor(const vector3&);
    void HaltMaintainingRelativeVector();
    void HaltMaintainingLookatRelativeVector();
};

// Per-component movement limit at 0x80208828; semantic ownership unknown.
extern "C" void fn_80208828(vector3* current, const vector3* target, float rate, float delta);
#endif
