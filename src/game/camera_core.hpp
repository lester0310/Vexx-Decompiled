#ifndef GAME_CAMERA_CORE_HPP
#define GAME_CAMERA_CORE_HPP

// Shared by CBlendedCamera and CCameraBehavior. Member names are descriptive.
#include "game/camera_math.hpp"

struct CCameraSettings {
    char pad0[16];
    unsigned char m_noCollisionFaceFlags; // 16
    char pad17[3];
    int m_collisionMask;                  // 20
    char pad24[40];
    float m_stiffness;                    // 64
    float m_damping;                      // 68
};
struct CGame {
    char pad0[156];
    CCameraSettings* m_cameraSettings; // 156
};

struct CProperty {
    const char* m_name;
    int m_kind;
    int m_offset;
    const float* m_scale;
};

extern "C" {
unsigned char NonCollidingFaceFlags__15CollisionOctreev();
void SetNonCollidingFaceFlags__15CollisionOctreeUc(unsigned char flags);
extern CGame* _g_Game;
}

inline float Smallest(float a, float b) { return a <= b ? a : b; }
inline float Largest(float a, float b) { return a >= b ? a : b; }

#endif
