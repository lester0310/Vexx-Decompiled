// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
void HaltYTravel__13CJinxedCameraFv(void*);

}

void CPlayerObject::DeathSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->m_isDying = 1;
    CActorMode* ptr = self->m_mode.Get();
    int type = ptr ? ptr->m_current : 0;
    if (type == 0x7c) {
        HaltYTravel__13CJinxedCameraFv(self->GetJinxedCamera());
    }
}
