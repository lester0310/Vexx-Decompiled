// Vexx (GJXP51) - Countdown display: fade and render
// Range: 0x801E8140 - 0x801E8308 (456 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x802874A8-0x802874B4, so the constants must stay literals.
#include "game/countdown_display.hpp"

extern "C" {
// 0x801E8140 (244 bytes)
void Update__17CCountdownDisplayFf(CCountdownDisplay* self, float dt) {
    if (!self->isPaused && self->state == 1) {
        bool countsDown = self->CountsDown();
        self->time -= dt * self->rate;
        if (countsDown && self->time < 0.0f) {
            self->time = 0.0f;
            HandleCountdownExpiration__17CCountdownDisplayFv(self);
        } else if (!countsDown && self->startTime > 0.0f && self->time > self->startTime) {
            self->time = self->startTime;
            HandleCountupExpiration__17CCountdownDisplayFv(self);
        }
    }
    if (self->HasSprite())
        Update__Q217CCountdownDisplay17CSlideInBehaviourFf(&self->slide, dt);
    UpdateState__17CCountdownDisplayFf(self, dt);
}

// 0x801E8234 (212 bytes)
void sym_CCountdownDisplay_Render(CCountdownDisplay* self) {
    char text[24];
    RenderSprite__17CCountdownDisplayFv(self);
    int number = sym_CCountdownDisplay_BuildText(self, text);
    if (number != self->shown) {
        self->shown = number;
        self->pulse = 0.1f;
        if (!self->isInGhostShip && self->sound && self->sound->number >= 0 && self->state == 1) {
            LoadSound__6CActorFRC10CSoundInfoi(self, self->sound, 0);
            SetSoundDistance__7CSoundsFRC10CSoundInfoii(self->sounds, self->sound, -1, 0);
            PlayASound__7CSoundsFRC10CSoundInfoP6CLevel(self->sounds, self->sound, 0);
        }
    }
    if (self->alpha > 0.0f)
        RenderText__17CCountdownDisplayFPCc(self, text);
}
}
