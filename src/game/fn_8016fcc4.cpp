// Vexx (GJXP51) - Span Area 1: fn_8016fcc4
// Address: 0x8016FCC4 - 0x8017019C (size 0x4D8)
// Symbol: fn_8016FCC4 (fn_8016FCC4)

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8026D6B8; // 0.0166667f
extern const float lbl_8027A234; // 0.0f
extern const float lbl_8027A238; // 0.02f
extern const float lbl_8027A23C; // -1.39626f
extern const float lbl_8027A240; // -80.0f
extern const float lbl_8027A244; // 80.0f
extern const float lbl_8027A248; // 1.0f
extern const float lbl_8027A24C; // 0.5f
extern const float lbl_8027A250; // 0.0174533f
extern const float lbl_8027A254; // 0.1f
extern const float lbl_8027A258; // 0.03f

void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion*);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
float fn_80196C08(void*);
void fn_80117474(float*, int, float, float, float);
float fn_80196C28(void*);
float x_ModAngle2__Ff(float);
void fn_80178900(void*, float, float, float);
void fn_80178A20(void*);
void ForwardInWorld__6CActorCFv(vector3*, void*);
int fn_80196C74(void*);
int fn_80178B20(void*);
}

static inline void callVirtual(char* self, int state) {
    typedef void (*Virt)(void*, int);
    char* vtbl = *(char**)(self + 608);
    short adj = *(short*)(vtbl + 608);
    Virt fn = *(Virt*)(vtbl + 612);
    fn(self + adj, state);
}

extern "C" void fn_8016FCC4(char* self, float dt) {
    char* pState = *(char**)(self + 324);
    if ((pState != 0 ? *(int*)(pState + 4) : 0) == 92) {
        float f13 = (pState != 0) ? *(float*)(pState + 16) : lbl_8027A234;
        if (f13 < lbl_8027A238) {
            radian3 rot;
            if (*(int*)(self + 244) != 0) {
                BuildAngles__15CSchizoRotationFRC10quaternion(&rot, (const quaternion*)(self + 248));
            } else {
                rot = *(radian3*)(self + 264);
            }
            rot.x = lbl_8027A23C;
            SetRotations__6CActorFRC7radian3(self, &rot);
        }
    }

    float f28 = (((*(float*)(self + 1448) + lbl_8027A248) * lbl_8027A24C) * (lbl_8027A244 - lbl_8027A240) + lbl_8027A240) * lbl_8027A250;

    radian3 rot2;
    if (*(int*)(self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot2, (const quaternion*)(self + 248));
    } else {
        rot2 = *(radian3*)(self + 264);
    }

    float f29 = rot2.x;
    float targetX;
    bool isMode3 = (*(int*)(self + 2220) == 3);
    float low = isMode3 ? *(float*)(self + 996) : *(float*)(self + 960);
    float high = isMode3 ? *(float*)(self + 1000) : *(float*)(self + 964);
    targetX = low + (high - low) * fn_80196C08(self);

    float angleParam = f29;
    fn_80117474(&angleParam, (int)(dt / lbl_8026D6B8), f29, f28, targetX);
    rot2.x = angleParam;
    SetRotations__6CActorFRC7radian3(self, &rot2);

    float absF28 = (f28 >= lbl_8027A234) ? f28 : -f28;
    if (absF28 < lbl_8027A254) {
        int state = isMode3 ? 216 : 66;
        char* curState = *(char**)(self + 324);
        int curId = curState ? *(int*)curState : 0;
        if (curId != state) {
            callVirtual(self, state);
        }
    } else if (f28 < lbl_8027A234) {
        int state = isMode3 ? 218 : 67;
        char* curState = *(char**)(self + 324);
        int curId = curState ? *(int*)curState : 0;
        if (curId != state) {
            callVirtual(self, state);
        }
    } else {
        int state = isMode3 ? 217 : 68;
        char* curState = *(char**)(self + 324);
        int curId = curState ? *(int*)curState : 0;
        if (curId != state) {
            callVirtual(self, state);
        }
    }

    float rate = fn_80196C28(self);
    if (*(float*)(self + 1444) != lbl_8027A234) {
        *(float*)(self + 1436) = -*(float*)(self + 1444) * rate * lbl_8027A250 * dt;
    }

    float f30 = lbl_8027A234;
    if (*(float*)(self + 1436) != lbl_8027A234) {
        radian3 rot3;
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot3, (const quaternion*)(self + 248));
        } else {
            rot3 = *(radian3*)(self + 264);
        }

        float diff = x_ModAngle2__Ff(*(float*)(self + 1436));
        *(float*)(self + 1436) = diff;
        if (f30 != lbl_8027A234) {
            float absDiff = (diff >= lbl_8027A234) ? diff : -diff;
            if (absDiff > f30) {
                if (diff < lbl_8027A234) {
                    f30 = -f30;
                }
                *(float*)(self + 1436) = diff - f30;
                rot3.y += f30;
            } else {
                rot3.y += diff;
                *(float*)(self + 1436) = lbl_8027A234;
            }
        } else {
            rot3.y += diff;
        }
        SetRotations__6CActorFRC7radian3(self, &rot3);
    }

    fn_80178900(self, *(float*)(self + 956), lbl_8027A258, dt);
    fn_80178A20(self);

    if (*(float*)(self + 3236) != lbl_8027A234) {
        char* phys = *(char**)(self + 276);
        vector3 fwd;
        ForwardInWorld__6CActorCFv(&fwd, self);
        float speed = *(float*)(self + 3236);
        vector3 impulse;
        impulse.x = fwd.x * speed;
        impulse.y = fwd.y * speed;
        impulse.z = fwd.z * speed;
        *(float*)(phys + 40) += impulse.x;
        *(float*)(phys + 44) += impulse.y;
        *(float*)(phys + 48) += impulse.z;
    } else {
        int state = isMode3 ? 219 : 65;
        callVirtual(self, state);
    }

    if (fn_80196C74(self) != 0) {
        if (isMode3) {
            *(int*)(self + 3144) = 1;
            callVirtual(self, 70);
        } else {
            callVirtual(self, 63);
        }
    } else {
        fn_80178B20(self);
    }
}
