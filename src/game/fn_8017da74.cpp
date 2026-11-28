// Vexx (GJXP51) - Span Area 1: fn_8017da74
// Address: 0x8017DA74 - 0x8017DF58 (size 0x4E4)
// Symbol: fn_8017DA74 (fn_8017DA74)

struct vector3 {
    float x, y, z;
};

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

struct CCollision {
    char data[104];
};

struct ModeEntry {
    int id;
    int pad[4];
};

extern "C" {
extern const float lbl_8027A710; // 1.0f
extern const float lbl_8027A714; // 0.0f
extern const float lbl_8027A718; // 3.14159f
extern const float lbl_8027A71C; // 5.0f
extern ModeEntry lbl_8031D470[194];

int HasAnyModeFlags__6CActorCFi(void*, int);
int fn_80175754(void*, void*, void*, float);
int fn_8017CC58(void*, void*, void*);
void fn_8017C76C(void*, void*);
void ForwardInWorld__6CActorCFv(vector3*, void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion*);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
void fn_80197A34(void*);
void AddPhysics__6CActorFv(void*);
float x_sqrt__Ff(float);
void fn_80197548(void*, float);
int InGroundWalkingMode__13CPlayerObjectCFv(void*);
int fn_8017D67C(void*, void*, void*);
int fn_8017D990(void*, void*, void*);
int fn_80179970(void*, void*, void*);
void SetPosition__6CActorFRC7vector3(void*, const vector3*);
int fn_8017D100(void*, void*, void*);
void fn_8017D548(void*, void*);
}

static inline void callVirtual(char* self, int state) {
    typedef void (*Virt)(void*, int);
    char* vtbl = *(char**)(self + 608);
    short adj = *(short*)(vtbl + 608);
    Virt fn = *(Virt*)(vtbl + 612);
    fn(self + adj, state);
}

extern "C" int fn_8017DA74(char* self, char* arg1, char* arg2) {
    int r27 = 0;
    if (*(int*)(arg1 + 80) != 0) {
        *(int*)(self + 2608) = *(int*)(arg1 + 84);
    } else {
        *(int*)(self + 2608) = 0;
    }

    if (HasAnyModeFlags__6CActorCFi(self, 0x40000) != 0) {
        char* r9 = *(char**)(arg1 + 52);
        int r0 = *(int*)(r9 + 52);
        bool match = (r0 & 2) || (r0 & 256);
        if (match) {
            if (fn_80175754(self, arg2, arg1, lbl_8027A710) != 0) {
                return 1;
            }
        }
    }

    if (HasAnyModeFlags__6CActorCFi(self, 0x20000) != 0) {
        if (fn_8017CC58(self, arg1, arg2) != 0) {
            fn_8017C76C(self, arg1);
            return 1;
        }
    }

    char* pMode = *(char**)(self + 324);
    int modeId = pMode ? *(int*)pMode : 0;
    if (modeId >= 33 && modeId <= 35) {
        char* r9 = *(char**)arg1;
        int r26 = (r9 == 0) ? 1 : ((*(unsigned char*)(r9 + 25) & 32) != 0 ? 0 : 1);

        vector3 fwd;
        ForwardInWorld__6CActorCFv(&fwd, self);

        vector3* pArgVec = (vector3*)(arg1 + 36);
        float dot = fwd.x * pArgVec->x + fwd.y * pArgVec->y + fwd.z * pArgVec->z;
        int r28 = 0;
        if (dot < lbl_8027A714) {
            int flags = *(int*)(arg2 + 52);
            if ((flags & 2) || (flags & 256)) {
                r28 = 1;
            }
        }

        if (r28 != 0) {
            radian3 rot;
            if (*(int*)(self + 244) != 0) {
                BuildAngles__15CSchizoRotationFRC10quaternion(&rot, (const quaternion*)(self + 248));
            } else {
                rot = *(radian3*)(self + 264);
            }
            rot.y += lbl_8027A718;
            SetRotations__6CActorFRC7radian3(self, &rot);

            if (r26 != 0) {
                fn_80197A34(self);
                if (*(void**)(self + 276) == 0) {
                    AddPhysics__6CActorFv(self);
                }
                char* phys = *(char**)(self + 276);
                vector3* vel = (vector3*)(phys + 28);
                vel->x = -vel->x;
                vel->y = -vel->y;
                vel->z = -vel->z;

                if (*(void**)(self + 276) == 0) {
                    AddPhysics__6CActorFv(self);
                }
                phys = *(char**)(self + 276);
                vel = (vector3*)(phys + 28);
                float len = x_sqrt__Ff(vel->x * vel->x + vel->y * vel->y + vel->z * vel->z);
                float scale;
                if (len > lbl_8027A714) {
                    scale = lbl_8027A71C / len;
                } else {
                    scale = lbl_8027A714;
                }
                vel->x *= scale;
                vel->y *= scale;
                vel->z *= scale;

                callVirtual(self, 129);
                callVirtual(self, 98);

                if (*(void**)(self + 276) == 0) {
                    AddPhysics__6CActorFv(self);
                }
                phys = *(char**)(self + 276);
                *(float*)(phys + 32) = lbl_8027A714;
                *(int*)(self + 2220) = 0;

                ModeEntry* found = 0;
                for (int i = 0; i < 194; i++) {
                    if (lbl_8031D470[i].id == 33) {
                        found = &lbl_8031D470[i];
                        break;
                    }
                }
                float val = *(float*)((char*)found + 4);
                fn_80197548(self, val);
            }
            *(int*)(self + 2668) = 0;
            r27 = 1;
        }
    } else {
        if (InGroundWalkingMode__13CPlayerObjectCFv(self) != 0) {
            if (fn_8017D67C(self, arg1, arg2) != 0) {
                callVirtual(self, 96);
                r27 = 1;
            } else if (fn_8017D990(self, arg1, arg2) != 0) {
                fn_80179970(self, arg1, arg2);
                SetPosition__6CActorFRC7vector3(self, (const vector3*)(self + 2204));
                r27 = 1;
            } else {
                CCollision col = *(CCollision*)arg1;
                if (fn_8017D100(self, &col, arg2) != 0) {
                    fn_8017D548(self, &col);
                    r27 = 1;
                }
            }
        }
    }

    return r27;
}
