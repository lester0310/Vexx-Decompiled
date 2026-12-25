// Vexx (GJXP51) - Span Area 1: fn_80196b10
// Address: 0x80196B10 - 0x80196B8C (size 0x7C)
// Symbol: WasInWater__13CPlayerObjectCFv (WasInWater__13CPlayerObjectCFv)

#include "game/player.hpp"

struct Sub {
    int pad;
    int val;
};

extern "C" {
int fn_801782D8(const CPlayerObject*);

}

int CPlayerObject::WasInWater() const {
    int ret = 0;
    int c = fn_801782D8(this);
    Sub* s2 = (Sub*)c;
    if (c != 0) {
        ret = 1;
    } else {
        Sub* s = reinterpret_cast<Sub*>(m_mode.Get());
        int v = 0;
        int b = (s == 0);
        s2 = s;
        if (!b) v = s2->val;
        if (v == 0x3F) {
            ret = 1;
        } else {
            int v2 = 0;
            s2 = (Sub*)v2;
            if (!b) v2 = s->val;
            s2 = (Sub*)v;
            if (v2 == 0x40) {
                ret = 1;
            }
        }
    }
    return ret;
}
