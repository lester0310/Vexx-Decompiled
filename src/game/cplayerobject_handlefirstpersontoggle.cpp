// Vexx (GJXP51) - Span Area 1: cplayerobject_handlefirstpersontoggle
// Address: 0x80196990 - 0x80196A20 (size 0x90)
// Symbol: CPlayerObject::HandleFirstPersonToggle (HandleFirstPersonToggle)

#include "game/player.hpp"

extern "C" {
void FirstPersonOff__13CPlayerObject(void*);

void HandleFirstPersonToggle__13CPlayerObject(CPlayerObject* self) {
    CActorMode* p = self->m_mode.Get();
    bool isNull = (p == 0);
    int t1 = 0;
    int t2;
    if (!isNull) t1 = p->m_current;
    if (t1 == 26) goto off;
    t2 = 0;
    if (!isNull) t2 = p->m_current;
    if (t2 == 215) goto off;
    if (self->unknown3036 == 0) goto cont;
off:
    FirstPersonOff__13CPlayerObject(self);
    goto end;
cont:
    if (self->CanGoToFirstPersonMode()) self->FirstPersonOn();
end:
    ;
}
}
