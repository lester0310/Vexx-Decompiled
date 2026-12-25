

#include "game/player.hpp"

extern "C" {
extern const float fPLAYER_SKID_TO_LONGJUMP_VELOCITY_THRESHOLD; // 0.0f

static inline int ReadMode(const CActorMode* m, int isNull) {
    int v = 0;
    if (!isNull)
        v = m->m_current;
    return v;
}

}

int CPlayerObject::AttemptToHandlePulseJump() {
    CActorMode* pMode = m_mode.Get();
    int isNull = (pMode == 0);
    int startMode = ReadMode(pMode, isNull);
    int changed = 0;

    if (m_powerup != 2) {
        switch (ReadMode(pMode, isNull)) {
        case 24:
        case 57:
        case 58:
        case 59:
        case 60:
        case 62:
        case 80:
        case 213:
        case 220:
        case 223:
        case 224:
        case 230:
        case 231:
        case 232:
        case 233:
        case 234: {
            const char* phys = *(const char* const*)(&m_physics);
            const vector3* vel = (phys != 0) ? (const vector3*)(phys + 0x1C) : &CActor::m_ZeroVector;
            vector3 v = *vel;
            float zero = fPLAYER_SKID_TO_LONGJUMP_VELOCITY_THRESHOLD;
            v.y = zero;
            int atRest = 0;
            if (m_stickX == zero) {
                atRest = (m_stickY == zero);
            }
            vector3* pv = &v;
            if (atRest == 0 && (pv->x * pv->x + pv->y * pv->y + pv->z * pv->z) != zero) {
                SetMode(37);
            } else {
                SetMode(85);
            }
            break;
        }
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 25: {
            if (unknown2828 == 0) {
                float zero = fPLAYER_SKID_TO_LONGJUMP_VELOCITY_THRESHOLD;
                int atRest = 0;
                if (m_stickX == zero) {
                    atRest = (m_stickY == zero);
                }
                if (atRest == 0) {
                    SetMode(37);
                    break;
                }
            }
            SetMode(85);
            break;
        }
        case 38: {
            SetMode(41);
            break;
        }
        }
    }

    CActorMode* curPtr = m_mode.Get();
    int curMode = curPtr ? curPtr->m_current : 0;
    if (curMode != startMode)
        changed = 1;
    return changed;
}
