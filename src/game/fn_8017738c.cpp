

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A520;
extern const float lbl_8027A524;
extern const float lbl_8027A528;
float x_sqrt__Ff(float);
int fn_801982B8(CPlayerObject*);

static inline float ReadSpeed(CPlayerObject* self) {
    CActorMode* m = self->m_mode.Get();
    int missing = m == 0;
    float v;
    if (!missing) v = m->m_time;
    else v = lbl_8027A520;
    return v;
}

static inline int ReadMode(CPlayerObject* self) {
    CActorMode* m = self->m_mode.Get();
    int missing = m == 0;
    int value = 0;
    if (!missing) value = m->m_current;
    return value;
}

}

int CPlayerObject::AttemptToHandleCrouchButtonPress() {
    int old = ReadMode(this);
    int changed = 0;
    int active = 1;
    if (!(m_allowedActions & 128)) active = 0;
    if (active) {
        int mode;
        char* table;
        switch (ReadMode(this)) {
        case 230: case 231: case 232: case 233: case 234:
        case 1: case 2: case 3:
            table = *(char**)(reinterpret_cast<char*>(this) + 608);
            mode = 24;
            goto dispatch;
        case 4: case 5: case 36:
            table = *(char**)(reinterpret_cast<char*>(this) + 608);
            mode = 25;
            goto dispatch;
        case 37:
            if (!(ReadSpeed(this) >= lbl_8027A524)) break;
            goto check;
        case 28: case 29: {
            if (m_powerup == 2) break;
            if (!(ReadSpeed(this) <= m_parameters.fSuppressGroundPoundTime)) goto check;
            CBasicPhysics* phys = m_physics;
            int next = 85;
            const vector3* velocity = phys ? &phys->m_velocity : &CActor::m_ZeroVector;
            vector3 vel = *velocity;
            vector3* p = &vel;
            vel.y = lbl_8027A520;
            int idle = 0;
            if (m_stickX == lbl_8027A520)
                idle = m_stickY == lbl_8027A520;
            if (!idle) {
                float x = vel.x;
                float y = p->y;
                float z = p->z;
                if (x_sqrt__Ff(x*x + y*y + z*z) > lbl_8027A528) next = 37;
            }
            table = *(char**)(reinterpret_cast<char*>(this) + 608);
            // Keep the argument move after the table load.
            do { mode = next; } while (0);
            goto dispatch;
        }
        case 48: case 30: case 33: case 34: case 35: case 56: case 70: case 92:
            if (!fn_801982B8(this)) break;
            ZeroPitchAndRoll();
            goto switchMode;
        case 91:
            if (!(ReadSpeed(this) > m_parameters.unknown884)) break;
            // Fall through to the common check.
        case 79: case 81: case 83: case 84:
        check:
            if (!fn_801982B8(this)) break;
        switchMode:
            table = *(char**)(reinterpret_cast<char*>(this) + 608);
            mode = 56;
        dispatch:
            (*(void (**)(void*, int))(table + 612))(reinterpret_cast<char*>(this) + *(short*)(table + 608), mode);
            break;
        case 63: case 64:
            DiveFromWaterSurface();
            break;
        }
    }
    if (ReadMode(this) != old) changed = 1;
    return changed;
}
