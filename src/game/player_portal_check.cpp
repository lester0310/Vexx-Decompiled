#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C138;
extern const float lbl_8027C13C;
extern const float lbl_8027C140;

int fn_80178218(CPlayerObject* self);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);

static inline int IsSpecialMode(CPlayerObject* self) {
    int ret = 0;
    int c = fn_80178218(self);
    int* m2 = (int*)c;
    if (c != 0) {
        ret = 1;
    } else {
        CActorMode* m = self->m_mode.Get();
        int either = 0;
        m2 = reinterpret_cast<int*>(m);
        int v1 = 0;
        int isNull = (m == 0);
        if (!isNull)
            v1 = *m2;
        int v2;
        if (v1 == 63 || ((v2 = 0), (m2 = (int*)v2), (!isNull ? (v2 = m->m_current) : 0), (m2 = (int*)v1), v2 == 64))
            either = 1;
        if (either != 0)
            ret = 1;
    }
    return ret;
}

}

void CPlayerObject::SetDrowningTimer(float arg) {
    if (IsSpecialMode(this) != 0) {
        if (arg <= lbl_8027C138) {
            unknown2096 = lbl_8027C13C;
        } else {
            unknown2096 = arg;
        }
        float tmp[3];
        tmp[0] = lbl_8027C140;
        float v = max__H1Zf_5x_stdRCX01T1_RCX01(m_drowningTimer, tmp[0]);
        m_drowningTimer = v;
        float limit = unknown2096;
        if (v < limit) {
            do {
                v += v;
            } while (v < limit);
            m_drowningTimer = v;
        }
    }
}
