// IdleAdvance__13CPlayerObjectFR6CActorf — CPlayerObject::IdleAdvance(CActor&, float) (PS2 name match, high).
// Built with -mps-float: retail reserves the paired-single halves of f28-f31.
struct Vec3 {
    float x, y, z;
};

struct AnimParams {
    int f00;
    int f04;
    int f08;
    float f0c;
    int f10;
    float f14;
    int f18;
};

extern "C" {
extern const float lbl_8027A05C; // 0.0f
extern const float lbl_8027A060; // 0.174533f
extern const float lbl_8027A064; // 0.0174533f
extern const float lbl_8027A068; // 0.25f
extern const float lbl_8027A06C; // 0.5f
extern const float lbl_8027A070; // 3.14159f
extern const float lbl_8027A074; // 1.0f
extern const float lbl_8027A078; // 1.91986f
extern const float lbl_8027A07C; // 2.0f
extern const float lbl_8027A080; // 0.15f

void Fall__13CPlayerObjectFi(void* self, int flag);
int EnterWater__13CPlayerObjectFv(void* self);
int BeginIdleTwitchAnim__13CPlayerObjectFf(void* self, float dt);
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void* self);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* outAngles, const void* quat);
float x_ModAngle2__Ff(float angle);
void SetRotations__6CActorFRC7radian3(void* self, const Vec3* rot);
void* ModeInfo__6CActorCFi(void* self, int id);
char* GetModeAnimation__6CActorCFPC14CActorModeInfo(void* self, void* anim);
char* Mesh__6CActorFv(void* self);
void PlayAnyModeAnimationFrom__6CActorFi(void* self, int state);
float ReduceVelocity__13CPlayerObjectFf(void* self, float dt);
float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(void* self);
float CurrentRateOfDeceleration__13CPlayerObjectCFv(void* self);
void AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(void* self, float dt, float arg);
int DetermineCurrentWalkMode__13CPlayerObjectCFv(void* self);

static inline void TurnTowards(char* self, float step) {
    float maxStep = step;
    if (*(float*)(self + 1436) != lbl_8027A05C) {
        Vec3 rot;
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 248);
        } else {
            rot = *(Vec3*)(self + 264);
        }
        float y = rot.y;
        float d = x_ModAngle2__Ff(*(float*)(self + 1436));
        *(float*)(self + 1436) = d;
        if (maxStep != lbl_8027A05C) {
            float a = d;
            do {
                if (d < lbl_8027A05C) a = -d;
                if (a > maxStep) {
                    if (d < lbl_8027A05C) step = -maxStep;
                    *(float*)(self + 1436) = d - step;
                    y += step;
                } else {
                    y += d;
                    *(float*)(self + 1436) = lbl_8027A05C;
                }
            } while (0);
        } else {
            y += d;
        }
        rot.y = y;
        SetRotations__6CActorFRC7radian3(self, &rot);
    }
}

static inline void Reset680(char* self) {
    char* vt = *(char**)(self + 608);
    ((void (*)(void*))*(void**)(vt + 684))(self + *(short*)(vt + 680));
}

static inline int GetMode(char* self) {
    int* p = *(int**)(self + 324);
    int mode = 0;
    if (p != 0) mode = *p;
    return mode;
}

void IdleAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    if (*(int*)(self + 2124) == 0) {
        Fall__13CPlayerObjectFi(self, 1);
        return;
    }
    if ((*(unsigned char*)(self + 105) & 32) != 0) {
        if (EnterWater__13CPlayerObjectFv(self) != 0) {
            return;
        }
    }
    int r = BeginIdleTwitchAnim__13CPlayerObjectFf(self, dt);
    if (r != 0) {
        return;
    }

    if (*(float*)(self + 1436) == lbl_8027A05C) {
        CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
    }

    float diff = *(float*)(self + 1436);
    if (diff != lbl_8027A05C) {
        float a = diff;
        if (diff < lbl_8027A05C) a = -diff;
        if (a < lbl_8027A060) {
            TurnTowards(self, *(float*)(self + 676) * lbl_8027A064 * dt);
        } else {
            int target = 228;
            if (x_ModAngle2__Ff(diff) < lbl_8027A05C) target = 227;
            TurnTowards(self, *(float*)(self + 676) * lbl_8027A064 * dt);
            const float* pq = &lbl_8027A068;
            int cur = *(int*)(self + 2620);
            if (cur != target && cur != 225) {
                float d = *(float*)(self + 1436);
                if (d < lbl_8027A05C) d = -d;
                typedef void (*VFnAnim)(void*, const AnimParams*);
                struct {
                    AnimParams params;
                } loc;
                float blend = (lbl_8027A074 - d / lbl_8027A070) * *pq + *pq;
                *(int*)(self + 2620) = target;
                void* animId = ModeInfo__6CActorCFi(self, target);
                int mode = 4;
                AnimParams* p = &loc.params;
                char* info = GetModeAnimation__6CActorCFPC14CActorModeInfo(self, animId);

                int f00 = *(int*)(info + 4);
                int f04 = *(int*)(info + 8);
                loc.params.f00 = f00;
                loc.params.f04 = f04;
                p->f08 = 0;
                loc.params.f0c = lbl_8027A074;
                p->f10 = mode;
                loc.params.f14 = blend;
                p->f18 = 2;

                char* mgr = Mesh__6CActorFv(self);
                char* vt = *(char**)(mgr + 88);
                ((VFnAnim)*(void**)(vt + 132))(mgr + *(short*)(vt + 128), p);
                *(int*)(self + 2624) = 1;
            }
        }
    } else {
        int anim = *(int*)(self + 2620);
        if ((unsigned int)(anim - 227) <= 1 || anim == 225) {
            *(int*)(self + 2620) = 226;
            PlayAnyModeAnimationFrom__6CActorFi(self, 226);
            *(int*)(self + 2624) = r;
        }
    }

    int anim = *(int*)(self + 2620);
    if ((unsigned int)(anim - 227) <= 1 && *(float*)(self + 2120) == lbl_8027A05C && anim != 225) {
        float d = *(float*)(self + 1436);
        if (d < lbl_8027A05C) d = -d;
        if (d < lbl_8027A078) {
            typedef void (*VFnAnim)(void*, const AnimParams*);
            struct {
                AnimParams params;
            } loc;
            *(int*)(self + 2620) = 225;
            float blend = lbl_8027A06C;
            void* animId = ModeInfo__6CActorCFi(self, 225);
            int mode = 4;
            AnimParams* p = &loc.params;
            char* info = GetModeAnimation__6CActorCFPC14CActorModeInfo(self, animId);

            int f00 = *(int*)(info + 4);
            int f04 = *(int*)(info + 8);
            loc.params.f00 = f00;
            loc.params.f04 = f04;
            p->f08 = 0;
            loc.params.f0c = lbl_8027A074;
            p->f10 = mode;
            p->f14 = blend;
            p->f18 = 2;

            char* mgr = Mesh__6CActorFv(self);
            char* vt = *(char**)(mgr + 88);
            ((VFnAnim)*(void**)(vt + 132))(mgr + *(short*)(vt + 128), p);
            *(int*)(self + 2624) = 1;
        }
    }

    int busy = *(int*)(self + 2624);
    if (busy == 0 && *(unsigned char*)(self + 108) != 0) {
        Reset680(self);
        *(int*)(self + 2620) = busy;
        *(int*)(self + 3924) = 1;
    }

    if (*(int*)(self + 2620) == 113) {
        char* p324 = *(char**)(self + 324);
        float t;
        if (p324 != 0) t = *(float*)(p324 + 16);
        else t = lbl_8027A05C;
        if (t >= lbl_8027A07C) {
            *(int*)(self + 2620) = 0;
            Reset680(self);
            *(int*)(self + 3924) = 1;
        }
    }

    if (*(int*)(self + 3360) != 0) {
        return;
    }

    float f30 = ReduceVelocity__13CPlayerObjectFf(self, dt);
    *(float*)(self + 2120) = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(self);
    *(float*)(self + 2120) *= CurrentRateOfDeceleration__13CPlayerObjectCFv(self);

    if (*(float*)(self + 2120) == lbl_8027A05C) {
        AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(self, dt, f30);
        *(float*)(self + 2628) = lbl_8027A05C;
        return;
    }

    *(float*)(self + 2628) += dt;
    if (*(float*)(self + 2628) > lbl_8027A080) {
        goto change;
    } else {
        float d = *(float*)(self + 1436);
        if (d < lbl_8027A05C) d = -d;
        if (d < lbl_8027A060) {
            goto change;
        }
    }
    return;
change:
    int next = DetermineCurrentWalkMode__13CPlayerObjectCFv(self);
    if (next != GetMode(self)) {
        char* vt = *(char**)(self + 608);
        ((void (*)(void*, int))*(void**)(vt + 612))(self + *(short*)(vt + 608), next);
    }
}
}
