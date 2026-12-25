// Vexx (GJXP51) - Span Area 1: fn_80194af0
// Address: 0x80194AF0 - 0x80194B74 (size 0x84)
// Symbol: TestForGoingToPoleSit__13CPlayerObjectFv (TestForGoingToPoleSit__13CPlayerObjectFv)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CD6C;
extern const float lbl_8027CD70;

}

int CPlayerObject::TestForGoingToPoleSit() {
    CActor* p = m_pole;
    float limit = p->m_scale.y * lbl_8027CD6C - lbl_8027CD70;
    if (!(unknown2712[0].y >= limit)) {
        return 0;
    }
    if (!(unknown2712[1].y >= limit)) {
        return 0;
    }

    typedef int (*VFn)(void*, int);
    struct Entry { short delta; short pad; VFn fn; };
    SetMode(76);
    return 1;
}
