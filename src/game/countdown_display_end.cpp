// Vexx (GJXP51) - Countdown display: the end of the count, and the test for the ghost ship
// Range: 0x801E7E7C - 0x801E8140 (708 bytes, 3 functions)
// Built with -mps-float. Owns .rodata 0x80287428-0x8028745C, so the constants must stay literals.
#include "game/countdown_display.hpp"

extern "C" {
extern const char lbl_80287354[];       // "inside_ghost_ship"

// Named, because the unit wall_climber_collision uses them too.
extern const char lbl_80287428[] = "Countdown '%s' expired";
extern const char lbl_80287440[] = "Countup '%s' expired";

inline void EndCountdown(CCountdownDisplay* self) {
    float time = self->time;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, lbl_80287428, self->name.data);
    if (self->owner.IsSet())
        self->owner->HandleEvent(49, 0, self->name.data);
    if (self->time == time)
        self->state = 2;
}
inline void EndCountup(CCountdownDisplay* self) {
    float time = self->time;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, lbl_80287440, self->name.data);
    if (self->owner.IsSet())
        self->owner->HandleEvent(49, 0, self->name.data);
    if (self->time == time)
        self->state = 2;
}

// 0x801E7E7C (376 bytes)
void fn_801E7E7C(CCountdownDisplay* self, float time) {
    bool countsDown = self->CountsDown();
    self->time = time;
    if (countsDown) {
        if (self->time <= 0.0f) {
            self->time = 0.0f;
            EndCountdown(self);
        }
    } else if (self->startTime > 0.0f && self->time >= self->startTime) {
        self->time = self->startTime;
        EndCountup(self);
    }
}

// 0x801E7FF4 (252 bytes)
void __dt__17CCountdownDisplayFv(CCountdownDisplay* self, int flags) {
    self->table = __vt__17CCountdownDisplay;
    RemoveFromList(self);
    delete self->sprite;
    destroyRef(&self->owner, 2);
    self->name.Free();
    __dt__6CActorFv(self, flags);
}

// 0x801E80F0 (80 bytes)
void fn_801E80F0(CCountdownDisplay* self) {
    self->isInGhostShip = x_strstr__FPCcT0(*reinterpret_cast<const char**>(reinterpret_cast<char*>(self->level) + 44), lbl_80287354) != 0;
}
}
