#include "game/player.hpp"

struct Sub {
    int pad;
    int val;
};

extern "C" {
int fn_80178218(const CPlayerObject*);

}

int CPlayerObject::IsOnWaterSurface() const {
    int ret = 0;
    int c = fn_80178218(this);
    Sub* s2 = (Sub*)c;
    if (c != 0) {
        ret = 1;
    } else {
        Sub* s = reinterpret_cast<Sub*>(m_mode.Get());

        int either = 0;
        int v = 0;
        int b = (s == 0);
        s2 = s;
        if (!b) v = s2->pad;
        if (v == 0x3F) goto hit;
        {
            int v2 = 0;
            s2 = (Sub*)v2;
            if (!b) v2 = s->pad;
            s2 = (Sub*)v;
            if (v2 != 0x40) goto miss;
        }
    hit:
        either = 1;
    miss:
        if (either) ret = 1;
    }
    return ret;
}
