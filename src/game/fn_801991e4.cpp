// Vexx (GJXP51) - Span Area 1: fn_801991e4
// Address: 0x801991E4 - 0x80199248 (size 0x64)
// Symbol: MonkeyBarIdleAdvance__13CPlayerObjectFR6CActorf

#include "game/player.hpp"

extern "C" {
void fn_8018988C(CPlayerObject* self, float f);

}

void CPlayerObject::MonkeyBarIdleAdvance(CActor& actor, float f) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    short pad; (void)&pad;
    if (self->CheckForDropFromWall() == 0)
    {
        if (self->unknown3036 != 0)
        {
            fn_8018988C(self, f);
        }
        else
        {
            self->m_climb.MonkeyBarIdleAdvance();
        }
    }
}
