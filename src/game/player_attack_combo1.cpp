

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027BEB8; // 0.0f
extern const float lbl_8027BEBC; // 0.5f

static inline float ReadModeTime(const char* m, int isNull) {
    if (!isNull)
        return *(const float*)(m + 0x10);
    return lbl_8027BEB8;
}

static inline int ReadMode(const CActorMode* m, int isNull) {
    int v = 0;
    if (!isNull)
        v = m->m_current;
    return v;
}

}

int CPlayerObject::AttemptToHandleUppercut() {
    CActorMode* pMode = m_mode.Get();
    int isNull = (pMode == 0);
    int startMode = ReadMode(pMode, isNull);
    int changed = 0;

    if (m_powerup != 2) {
        switch (ReadMode(pMode, isNull)) {
        case 4:
        case 5:
        case 25:
        case 224: {
            float zero = lbl_8027BEB8;
            int atRest = 0;
            if (m_stickX == zero) {
                atRest = (m_stickY == zero);
            }
            if (atRest == 0) {
                SetMode(191);
            } else {
                SetMode(61);
            }
            break;
        }
        case 57:
            if (ReadModeTime((const char*)pMode, isNull) > m_parameters.fSlash1NoCancelTime) {
                SetMode(61);
            }
            break;
        case 58:
            if (ReadModeTime((const char*)pMode, isNull) > m_parameters.fSlash2NoCancelTime) {
                SetMode(61);
            }
            break;
        case 1:
        case 24: {
            SetMode(61);
            break;
        }
        case 220:
        case 223: {
            float zero = lbl_8027BEB8;
            int nextMode = 61;
            int atRest = 0;
            if (m_stickX == zero) {
                atRest = (m_stickY == zero);
            }
            if (atRest == 0) {
                vector3 fwd = ForwardInWorld();
                const vector3* dir = &m_heading;
                const vector3* pf = &fwd;
                float dot = dir->x * fwd.x + dir->y * pf->y + dir->z * pf->z;
                if (dot > lbl_8027BEBC) {
                    nextMode = 191;
                }
            }
            SetMode(nextMode);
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
