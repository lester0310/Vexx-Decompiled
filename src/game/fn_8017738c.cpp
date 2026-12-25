struct Vec3 { float x, y, z; };

extern "C" {
extern const Vec3 m_ZeroVector__6CActor;
extern const float lbl_8027A520;
extern const float lbl_8027A524;
extern const float lbl_8027A528;
float x_sqrt__Ff(float);
int fn_801982B8(void*);
void ZeroPitchAndRoll__13CPlayerObjectFv(void*);
void DiveFromWaterSurface__13CPlayerObjectFv(void*);

static inline int ReadMode(char* self) {
    int* m = *(int**)(self + 324);
    int missing = m == 0;
    int value = 0;
    if (!missing) value = *m;
    return value;
}

static inline float ReadSpeed(char* self) {
    int* m = *(int**)(self + 324);
    int missing = m == 0;
    float v;
    if (!missing) v = *(float*)(m + 4);
    else v = lbl_8027A520;
    return v;
}

int AttemptToHandleCrouchButtonPress__13CPlayerObjectFv(char* self) {
    int old = ReadMode(self);
    int changed = 0;
    int active = 1;
    if (!(*(int*)(self + 2652) & 128)) active = 0;
    if (active) {
        int mode;
        char* table;
        switch (ReadMode(self)) {
        case 230: case 231: case 232: case 233: case 234:
        case 1: case 2: case 3:
            table = *(char**)(self + 608);
            mode = 24;
            goto dispatch;
        case 4: case 5: case 36:
            table = *(char**)(self + 608);
            mode = 25;
            goto dispatch;
        case 37:
            if (!(ReadSpeed(self) >= lbl_8027A524)) break;
            goto check;
        case 28: case 29: {
            if (*(int*)(self + 2220) == 2) break;
            if (!(ReadSpeed(self) <= *(float*)(self + 728))) goto check;
            char* phys = *(char**)(self + 276);
            int next = 85;
            const Vec3* velocity = phys ? (Vec3*)(phys + 28) : &m_ZeroVector__6CActor;
            Vec3 vel = *velocity;
            Vec3* p = &vel;
            vel.y = lbl_8027A520;
            int idle = 0;
            if (*(float*)(self + 1444) == lbl_8027A520)
                idle = *(float*)(self + 1448) == lbl_8027A520;
            if (!idle) {
                float x = vel.x;
                float y = p->y;
                float z = p->z;
                if (x_sqrt__Ff(x*x + y*y + z*z) > lbl_8027A528) next = 37;
            }
            table = *(char**)(self + 608);
            // Keep the argument move after the table load.
            do { mode = next; } while (0);
            goto dispatch;
        }
        case 48: case 30: case 33: case 34: case 35: case 56: case 70: case 92:
            if (!fn_801982B8(self)) break;
            ZeroPitchAndRoll__13CPlayerObjectFv(self);
            goto switchMode;
        case 91:
            if (!(ReadSpeed(self) > *(float*)(self + 884))) break;
            // Fall through to the common check.
        case 79: case 81: case 83: case 84:
        check:
            if (!fn_801982B8(self)) break;
        switchMode:
            table = *(char**)(self + 608);
            mode = 56;
        dispatch:
            (*(void (**)(void*, int))(table + 612))(self + *(short*)(table + 608), mode);
            break;
        case 63: case 64:
            DiveFromWaterSurface__13CPlayerObjectFv(self);
            break;
        }
    }
    if (ReadMode(self) != old) changed = 1;
    return changed;
}
}
