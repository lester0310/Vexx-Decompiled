#ifndef GAME_WATER_WARP_EFFECT_HPP
#define GAME_WATER_WARP_EFFECT_HPP
// CWaterWarpFullscreenEffect: the picture moves like water. WaterWarpFullscreenEffect.cpp writes the class table.
#pragma interface
#include "game/materials_effects_types.hpp"
#pragma interface

struct Ripple;
struct Color;
struct TexCoord;

struct CWaterWarpFullscreenEffect : CFullscreenEffect {
    // INFERRED: const. The grid never changes, and only const members give retail's order in the constructor.
    const int columns, rows;            // 36: squares
    const int pointColumns, pointRows;  // 44
    const int pointCount;               // 52
    const float amount;                 // 56
    const int quadCount;                // 60
    Ripple* ripples;            // 64
    int depth;                  // 68
    x_bitmap* oldTarget;        // 72
    Vec3* points;               // 76
    TexCoord* texCoords;        // 80
    Color* colors;              // 84
    Vec3* stripPoints;          // 88
    TexCoord* stripTexCoords;   // 92
    Color* stripColors;         // 96
    unsigned char red, green, blue; // 100
    float speedScaleX;          // 104
    float speedScaleY;          // 108
    CWaterWarpFullscreenEffect();
    ~CWaterWarpFullscreenEffect();
    void PreRender();
    void PostRender();
    void Clear();
    void Update();
};

#endif
