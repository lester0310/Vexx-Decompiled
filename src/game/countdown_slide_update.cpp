// Vexx (GJXP51) - Countdown display: the slide in and out
// Range: 0x801E6E58 - 0x801E6F30 (216 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80287308-0x80287310, so the constants must stay literals.
#include "game/countdown_display.hpp"

extern "C" {
// 0x801E6E58 (216 bytes)
void Update__Q217CCountdownDisplay17CSlideInBehaviourFf(CSlide* self, float dt) {
    self->time += dt;
    switch (self->state) {
    case 0: {
        // INFERRED: nothing reads this. The constant 0 comes before 1 in retail, so something here used it first and left no code.
        float part = 0.0f;
        break;
    }
    case 1:
        if (self->time >= self->timeIn) {
            self->state = 2;
            self->part = 1.0f;
            self->time = 0.0f;
        } else {
            self->part = self->time / self->timeIn;
        }
        break;
    case 2:
        if (self->time >= self->timeToStay) {
            self->state = 3;
            self->part = 1.0f;
            self->time = 0.0f;
        }
        break;
    case 3:
        if (self->time >= self->timeOut) {
            self->state = 0;
            self->part = 0.0f;
            self->time = 0.0f;
        } else {
            self->part = 1.0f - self->time / self->timeOut;
        }
        break;
    }
}
}
