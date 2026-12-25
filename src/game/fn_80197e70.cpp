#include "game/CDamageInfo.hpp"

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF04;
extern const float lbl_8027CF08;

void link__t8safe_ptr1Z6CActorP6CActor(void*);

}

void CPlayerObject::StartCrushResponse(CActor*) {
    const float* pDmg = &lbl_8027CF08;
    m_crushTimer = lbl_8027CF04;
    link__t8safe_ptr1Z6CActorP6CActor(&unknown3472);
    float dmg = *pDmg;
    m_privateSettings |= 2;
    CDamageInfo damage(dmg, 2);
    HandleDamage(damage, 1);
    ClearShove();
}
