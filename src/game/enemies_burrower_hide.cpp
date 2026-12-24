// Vexx (GJXP51) - Enemy that hides in the ground: time in the ground
// Range: 0x801C0E5C - 0x801C0F74 (280 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80282E20-0x80282E28, so the constants must stay literals.
#include "game/enemies_electricute.hpp"

extern "C" {
// 0x801C0E5C (280 bytes)
void fn_801C0E5C(Burrower* self, float time) {
    if (self->animationDone) {
        SetRendered__6CActorFi(self, 0);
        self->settings548 |= 0x28;
        if (!self->lowered) {
            self->lowered = 1;
            Vec3 place = CopyOf(self->Position());
            place.y -= 3.0f;
            SetPosition__6CActorFRC7vector3(self, place);
        }
        self->hiddenTime -= time;
        if (self->hiddenTime < 0.0f) {
            Vec3 place = CopyOf(self->Position());
            place.y += 3.0f;
            SetPosition__6CActorFRC7vector3(self, place);
            self->V76(25);
        }
    }
}
}
