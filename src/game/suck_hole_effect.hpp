#ifndef GAME_SUCK_HOLE_EFFECT_HPP
#define GAME_SUCK_HOLE_EFFECT_HPP
// CSuckHoleFullscreenEffect: the screen is drawn into a hole

#pragma interface

#include "game/materials_effects_types.hpp"

struct Color;
struct TexCoord;

struct CSuckHoleFullscreenEffect : CFullscreenEffect {
    int depth;                  // 36
    x_bitmap* oldTarget;        // 40
    Vec3* points;               // 44: a grid of 9 by 9
    TexCoord* texCoords;        // 48
    Color* colors;              // 52
    Vec3* stripPoints;          // 56
    TexCoord* stripTexCoords;   // 60
    Color* stripColors;         // 64
    Vec3* offsets;              // 68: from a point to the target
    float* unknown72;           // 72
    float* unknown76;           // 76
    int unknown80;
    int quadCount;              // 84
    float unknown88;
    float unknown92;
    float unknown96;
    float unknown100;
    float unknown104;
    Vec3 target;                // 108
    int inward;                 // 120, INFERRED
    int unknown124;
    int unknown128;
    int unknown132;
    int unknown136;
    CSuckHoleFullscreenEffect(float radius, float unused);
    ~CSuckHoleFullscreenEffect();
    void Reset();
    void SetCoordinateTarget(float x, float y, int inward_);
    void PreRender();
    void PostRender();
    void Set(int state_);
    void Display();
    void Clear();
};

#endif
