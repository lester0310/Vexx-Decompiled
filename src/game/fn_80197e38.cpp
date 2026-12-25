// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF00;

}

void CPlayerObject::HandleBeingCrushed(CActor* actor) {
    if (!(m_crushTimer <= lbl_8027CF00)) {
        return;
    }
    StartCrushResponse(actor);
}
