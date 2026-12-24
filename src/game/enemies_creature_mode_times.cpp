// Vexx (GJXP51) - Base creature: time ranges of the modes
// Range: 0x801C356C - 0x801C35DC (112 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80283298-0x8028329C, so the constants must stay literals.
#include "game/enemies_snuffle.hpp"

extern "C" {
// 0x801C356C (112 bytes)
ModeTimeRanges* fn_801C356C(ModeTimeRanges* self) {
    reinterpret_cast<ModeTimes*>(self)->values[0] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[1] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[2] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[3] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[4] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[5] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[6] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[7] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[8] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[9] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[10] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[11] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[12] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[13] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[14] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[15] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[16] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[17] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[18] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[19] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[20] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[21] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[22] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[23] = 0.0f;
    return self;
}
}
