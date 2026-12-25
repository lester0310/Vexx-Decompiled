// Vexx (GJXP51) - Base creature: speeds of the modes
// Range: 0x801C3410 - 0x801C356C (348 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x8028317C-0x802831A4, so the constants must stay literals.
#include "game/enemies_snuffle.hpp"

extern "C" {
// 0x801C3410 (180 bytes)
float GetDefaultNudgeBackMultiplier__22_unnamed_Creature_cpp_FQ213CPlayerAttack16PlayerAttackType(int mode) {
    const float slow = 0.3f, walk = 0.7f, full = 1.0f, half = 0.5f;
    switch (mode) {
    case 1:
        return slow;
    case 2:
        return walk;
    case 3:
        return full;
    case 4:
        return full;
    case 5:
        return half;
    case 6:
        return half;
    case 7:
        return full;
    case 8:
        return full;
    case 9:
        return half;
    case 10:
        return 0.0f;
    }
    return 0.0f;
}

// 0x801C34C4 (168 bytes)
float GetDefaultNudgeUpMultiplier__22_unnamed_Creature_cpp_FQ213CPlayerAttack16PlayerAttackType(int mode) {
    const float slow = 0.3f, half = 0.5f, twice = 2.0f, full = 1.0f;
    switch (mode) {
    case 1:
        return slow;
    case 2:
        return half;
    case 3:
        return twice;
    case 4:
        return full;
    case 5:
        return full;
    case 6:
        return half;
    case 7:
        return full;
    case 8:
        return full;
    case 9:
        return full;
    case 10:
        return full;
    }
    return 0.0f;
}
}
