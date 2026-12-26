// Vexx (GJXP51) - Blending
// Range: 0x80208828 - 0x802088D4 (1 function). Owns .rodata 0x80289B40-0x80289B94. INFERRED: the borders, see BlockPool.cpp.
#include "game/blend_backdrop_hud_types.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build. Retail keeps one copy for each source file.
extern const char lbl_80289B40[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80289B6C[] = "OS HALTED in DebugHalt()\n";

// Constants that no function here reads: they belong to functions that the original linker removed. The first is pi
extern const float lbl_80289B88[] = {3.1415927f, 1.0f, 0.5f};

// 0x80208828: moves each component towards the target
void ConstantBlend__8BlendingFR7vector3RC7vector3ff(vector3* current, const vector3* target, float rate, float time) {
    current->x = StepTowards(current->x, target->x, rate * time);
    current->y = StepTowards(current->y, target->y, rate * time);
    current->z = StepTowards(current->z, target->z, rate * time);
}
}
