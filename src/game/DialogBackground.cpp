// Vexx (GJXP51) - Dialog background: slides in
// INFERRED: the file name, from the class.
// Range: 0x801E6E30 - 0x801E6E58 (40 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x80287290-0x80287298, so the constants must stay literals.
#include "game/dialog_background_slide.hpp"

extern "C" {
// 0x801E6E30 (24 bytes)
void SlideIn__17CDialogBackground(CDialogBackground* self) {
    self->isShown = 1;
    self->time = 1e+30f;
}

// 0x801E6E48 (16 bytes)
void SlideOut__17CDialogBackgroundFv(CDialogBackground* self) {
    self->time = 0.0f;
}
}
