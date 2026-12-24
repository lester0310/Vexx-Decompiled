// Vexx (GJXP51) - Wall climber: position and normals
// Range: 0x801E92B8 - 0x801E94B4 (508 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x8028758C-0x80287594, so the constants must stay literals.
#include "game/countdown_display.hpp"

extern "C" {
// 0x801E92B8 (64 bytes)
void fn_801E92B8(int isStart, int priority) {
    if (priority != 65535)
        return;
    if (isStart == 0)
        return;
    lbl_8031ECF4.x = 0.0f;
    lbl_8031ECF4.y = 1.0f;
    lbl_8031ECF4.z = 0.0f;
}

// 0x801E92F8 (148 bytes)
vector3 sym_CWallClimber_Normal(const CWallClimber* self) {
    vector3 v = self->normal;
    if (self->actor.IsSet())
        self->actor->GetUnscaledWorldDirection(v);
    return v;
}

// 0x801E938C (148 bytes)
vector3 sym_CWallClimber_FaceNormal(const CWallClimber* self) {
    vector3 v = self->faceNormal;
    if (self->actor.IsSet())
        self->actor->GetUnscaledWorldDirection(v);
    return v;
}

// 0x801E9420 (148 bytes)
vector3 sym_CWallClimber_Position(const CWallClimber* self) {
    vector3 v = self->position;
    if (self->actor.IsSet())
        self->actor->GetWorldPosition(v);
    return v;
}
}
