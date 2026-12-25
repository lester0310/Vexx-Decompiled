// Vexx (GJXP51) - Span Area 1: fn_801995ac
// Address: 0x801995AC - 0x8019961C (size 0x70)
// Symbol: CanPickUp__13CPlayerObjectCFRC6CActor (CanPickUp__13CPlayerObjectCFRC6CActor)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CFB4;

}

int CPlayerObject::CanPickUp(const CActor& other) const {
    int ret = 0;
    CActorHealth* state = m_health.Get();
    int cond = 0;
    if (state == 0 || state->m_health <= lbl_8027CFB4) {
        cond = 1;
    }
    if (cond == 0) {
        if (CActor::CanPickUp(other) != 0) {
            ret = 1;
        }
    }
    return ret;
}
