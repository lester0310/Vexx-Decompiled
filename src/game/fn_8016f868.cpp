// Vexx (GJXP51) - Span Area 1: fn_8016f868
// Address: 0x8016F868 - 0x8016FCC4 (size 0x45C)
// Symbol: fn_8016F868 (fn_8016F868)

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

struct vector3 {
    float x, y, z;
};

class CActor {
public:
    void SetAnimationMultiplier(float mult, int flag);
};

extern "C" {
extern const float lbl_8026D6B8; // 0.0166667f
extern const float lbl_8027A20C; // 0.0f
extern const float lbl_8027A210; // 0.02f
extern const float lbl_8027A214; // -1.39626f
extern const float lbl_8027A218; // -80.0f
extern const float lbl_8027A21C; // 80.0f
extern const float lbl_8027A220; // 1.0f
extern const float lbl_8027A224; // 0.5f
extern const float lbl_8027A228; // 0.0174533f
extern const float lbl_8027A22C; // 0.03f
extern const float lbl_8027A230; // 0.4f
extern const vector3 m_ZeroVector__6CActor;

void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const void*);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
float fn_80196C08(void*);
void fn_80117474(float*, int, float, float, float);
float fn_80196C28(void*);
float x_ModAngle2__Ff(float);
void fn_80178900(void*, float, float, float);
int fn_80196C74(void*);
void fn_80178A20(void*);
int fn_80178B20(void*);
float x_sqrt__Ff(float);

struct PlayerSub {
    int mode;
    int pad4;
    int pad8;
    int padC;
    float value; // +0x10
};

struct Player {
    char pad[324];
    PlayerSub* sub;

    inline bool IsNull() const {
        return sub == 0;
    }

    inline int GetMode() const {
        return !IsNull() ? sub->mode : 0;
    }

    inline float GetSubFloat() const {
        return !IsNull() ? sub->value : lbl_8027A20C;
    }
};

static inline void callVirtual(char* self, int state) {
    typedef void (*Virt)(void*, int);
    char* vtbl = *(char**)(self + 608);
    short adj = *(short*)(vtbl + 608);
    Virt fn = *(Virt*)(vtbl + 612);
    fn(self + adj, state);
}

void fn_8016F868(Player* player, float dt) {
    char* self = (char*)player;
    char* pState = *(char**)(self + 324);
    if ((pState != 0 ? *(int*)(pState + 4) : 0) == 92) {
        float f13 = (pState != 0) ? *(float*)(pState + 16) : lbl_8027A20C;
        if (f13 < lbl_8027A210) {
            radian3 rot;
            if (*(int*)(self + 244) != 0) {
                BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 248);
            } else {
                rot = *(radian3*)(self + 264);
            }
            rot.x = lbl_8027A214;
            SetRotations__6CActorFRC7radian3(self, &rot);
        }
    }

    float f28 = (((*(float*)(self + 1448) + lbl_8027A220) * lbl_8027A224) * (lbl_8027A21C - lbl_8027A218) + lbl_8027A218) * lbl_8027A228;

    radian3 rot2;
    if (*(int*)(self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot2, self + 248);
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

    float rate = fn_80196C28(self);
    if (*(float*)(self + 1444) != lbl_8027A20C) {
        *(float*)(self + 1436) = -*(float*)(self + 1444) * rate * lbl_8027A228 * dt;
    }

    float f30 = lbl_8027A20C;
    if (*(float*)(self + 1436) != lbl_8027A20C) {
        radian3 rot3;
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot3, self + 248);
        } else {
            rot3 = *(radian3*)(self + 264);
        }

        float diff = x_ModAngle2__Ff(*(float*)(self + 1436));
        *(float*)(self + 1436) = diff;
        if (f30 != lbl_8027A20C) {
            float absDiff = (diff >= lbl_8027A20C) ? diff : -diff;
            if (absDiff > f30) {
                if (diff < lbl_8027A20C) {
                    f30 = -f30;
                }
                *(float*)(self + 1436) = diff - f30;
                rot3.y += f30;
            } else {
                rot3.y += diff;
                *(float*)(self + 1436) = lbl_8027A20C;
            }
        } else {
            rot3.y += diff;
        }
        SetRotations__6CActorFRC7radian3(self, &rot3);
    }

    fn_80178900(self, *(float*)(self + 956), lbl_8027A22C, dt);

    if (fn_80196C74(self) != 0) {
        float f13 = (player->sub != 0) ? player->sub->value : lbl_8027A20C;
        if (f13 > lbl_8027A224) {
            radian3 rot4;
            if (*(int*)(self + 244) != 0) {
                BuildAngles__15CSchizoRotationFRC10quaternion(&rot4, self + 248);
            } else {
                rot4 = *(radian3*)(self + 264);
            }
            rot4.x = lbl_8027A20C;
            SetRotations__6CActorFRC7radian3(self, &rot4);
            callVirtual(self, 63);
            return;
        }
    } else {
        fn_80178A20(self);
        if (*(float*)(self + 3236) != lbl_8027A20C) {
            int state = (*(int*)(self + 2220) == 3) ? 216 : 66;
            callVirtual(self, state);
            return;
        }
    }

    if (fn_80178B20(self) == 0) {
        char* phys = *(char**)(self + 276);
        const vector3* v = (phys != 0) ? (const vector3*)(phys + 28) : &m_ZeroVector__6CActor;
        float speed = x_sqrt__Ff(v->y * v->y + v->x * v->x + v->z * v->z);
        float mult = speed / *(float*)(self + 920) + lbl_8027A230;
        float maxVal = lbl_8027A220;
        float animMult = (mult < maxVal) ? mult : maxVal;
        ((CActor*)self)->SetAnimationMultiplier(animMult, 1);
    }
}
}
