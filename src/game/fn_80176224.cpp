

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A4E8;

static inline bool HasPtr(const CActorMode* p) {
    return p != 0;
}

}

void CPlayerObject::HandleKnockedBackSphereCollision(CActor& unused, CCollision& arg2, CCollisionResponse&) {
    (void)&unused;
    int canTransition = 0;
    int c = SurfaceIsWall(arg2.m_contact.m_normal);
    int* m2 = (int*)c;
    if (c == 0) {
        CActorMode* m = m_mode.Get();
        int isNull = (m == 0);
        int v1 = 0;
        m2 = reinterpret_cast<int*>(m);
        if (!isNull)
            v1 = *m2;
        if (v1 != 103) {
            int v2 = 0;
            if (!isNull)
                v2 = *m2;
            if (v2 != 100) {
                int v3 = 0;
                m2 = (int*)v3;
                if (!isNull)
                    v3 = m->m_current;
                m2 = (int*)v1;
                if (v3 != 101) {
                    canTransition = 1;
                }
            }
        }
    }

    if (canTransition != 0) {
        CActorHealth* p512 = m_health.Get();
        int dead = (p512 == 0 || p512->m_health <= lbl_8027A4E8);
        if (dead != 0) {
            CActorMode* mode = m_mode.Get();
            if (HasPtr(mode)) {
                mode->m_isLocked = 0;
            }
            SetMode(190);
            CActorMode* mode2 = m_mode.Get();
            if (HasPtr(mode2)) {
                mode2->m_isLocked = 1;
            }
        } else {
            SetMode(103);
        }
    }
}
