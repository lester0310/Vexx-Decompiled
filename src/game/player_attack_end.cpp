

#include "game/player.hpp"

extern "C" float lbl_802A7B10;
extern "C" float lbl_802A7B14;

int CPlayerObject::CheckForCarriedActorDisappearing() {
    if (m_isCarrying != 0 &&
        m_carried == 0)
    {
        m_isCarrying = 0;
        m_privateSettings &= ~0x01000000U;
        SetMode(1);
        return 1;
    }
    return 0;
}

int CPlayerObject::ActorProximityAllowsActivation(const CActor& actor) const {
    vector3 delta;
    vector3* d = &delta;
    *d = actor.m_position;
    const vector3* base = &m_position;
    d->x -= base->x;
    d->y -= base->y;
    d->z -= base->z;
    if (x_sqrt__Ff(d->x * d->x + d->y * d->y + d->z * d->z) < lbl_802A7B10)
        if (fn_800D5650(actor) < lbl_802A7B14) return 1;
    return 0;
}

// Begin an attack and clear the tracked actor except in two player modes.
void CPlayerObject::StartAttack(CPlayerAttack::PlayerAttackType attack) {
    unknown1980 = attack;
    ++unknown1984;
    unknown1988 = 0;
    const int* mode = *reinterpret_cast<const int* const*>(&m_mode);
    bool missing=mode==0;
    int current = !missing ? *mode : 0;
    if(current!=0xDC) { int second=0; if(!missing)second=*mode; if(second!=0xDF) m_target.Link(0); }
}

// EndAttack writes state 4; the remaining attack-state meanings are unknown.
extern "C" void fn_80197478(CPlayerObject* player) {
    player->unknown1988 = 4;
}
