// Vexx (GJXP51) - Span Area 1: fn_8016f340
// Address: 0x8016F340 - 0x8016F5FC (size 0x2BC)
// Symbol: WaterSurfaceIdleAdvance__13CPlayerObjectFR6CActorf (WaterSurfaceIdleAdvance__13CPlayerObjectFR6CActorf)

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

struct vector3 {
    float x, y, z;
    void operator+=(const vector3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
    }
};

extern "C" {
extern const float lbl_8027A1FC; // 0.017453292f
extern float lbl_8027A200; // 0.0f

void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
float x_ModAngle2__Ff(float);
void SetRotations__6CActorFRC7radian3(void*, const radian3&);
void PlayAnyModeAnimationFrom__6CActorFi(void*, int);
void UpdateSwimStrokes__13CPlayerObjectFf(void*, float);
void ForwardInWorld__6CActorCFv(vector3*, void*);
int GoFromSwimmingToStanding__13CPlayerObjectFv(void*);
int fn_80196C74(void*);
void AdvanceSwimBob__13CPlayerObjectFf(void*, float);
void EnsureMinimumDistanceBelowWaterSurface__13CPlayerObjectFv(void*);
int PointIsInFluidRegion__13CPlayerObjectCFRC7vector3(void*, void*);
void AddPhysics__6CActorFv(void*);

static inline void applyTurn(char* self, float turnStep) {
    float maxTurn = turnStep;
    if (*(float*)(self + 1436) != lbl_8027A200) {
        radian3 rot;
        radian3 unused;  // INFERRED: retail keeps 12 to 16 more bytes here; what used them left no instructions
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, *(quaternion*)(self + 248));
        } else {
            const int* src = (const int*)(self + 264);
            *(int*)&rot.x = *(int*)(self + 264);
            *(int*)&rot.y = src[1];
            *(int*)&rot.z = src[2];
        }
        float yaw = rot.y;
        float diff = x_ModAngle2__Ff(*(float*)(self + 1436));
        *(float*)(self + 1436) = diff;
        if (maxTurn != lbl_8027A200) {
            float absDiff = (diff < lbl_8027A200) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A200) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                *(float*)(self + 1436) = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                *(float*)(self + 1436) = lbl_8027A200;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        SetRotations__6CActorFRC7radian3(self, rot);
    }
}

void WaterSurfaceIdleAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);

    float turnStep = *(float*)(self + 972) * lbl_8027A1FC * dt;
    applyTurn(self, turnStep);

    if (*(float*)(self + 1436) != lbl_8027A200) {
        if (*(int*)(self + 2620) != 64) {
            *(int*)(self + 2620) = 64;
            PlayAnyModeAnimationFrom__6CActorFi(self, 64);
        }
    } else {
        if (*(int*)(self + 2620) != 63) {
            *(int*)(self + 2620) = 63;
            PlayAnyModeAnimationFrom__6CActorFi(self, 63);
        }
    }

    UpdateSwimStrokes__13CPlayerObjectFf(self, dt);

    if (*(float*)(self + 3236) != lbl_8027A200) {
        char* phys = *(char**)(self + 276);
        struct {
            vector3 delta;
            int gap;
            vector3 fwd;
        } v;
        ForwardInWorld__6CActorCFv(&v.fwd, self);
        float speed = *(float*)(self + 3236);
        v.delta.x = v.fwd.x * speed;
        v.delta.y = v.fwd.y * speed;
        v.delta.z = v.fwd.z * speed;
        *(vector3*)(phys + 40) += v.delta;
    }

    if (GoFromSwimmingToStanding__13CPlayerObjectFv(self) != 0) {
        return;
    }

    if (fn_80196C74(self) == 0) {
        int state = (*(int*)(self + 2220) == 3) ? 219 : 65;
        char* vtbl = *(char**)(self + 608);
        char* desc = vtbl + 608;
        char* adj = self + *(short*)desc;
        (*(void (**)(void*, int))(desc + 4))(adj, state);
    }

    AdvanceSwimBob__13CPlayerObjectFf(self, dt);
    EnsureMinimumDistanceBelowWaterSurface__13CPlayerObjectFv(self);

    if (PointIsInFluidRegion__13CPlayerObjectCFRC7vector3(self, self + 72) == 0) {
        char* vtbl = *(char**)(self + 608);
        char* desc = vtbl + 608;
        char* adj = self + *(short*)desc;
        (*(void (**)(void*, int))(desc + 4))(adj, 1);
    }

    if (*(void**)(self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    char* phys = *(char**)(self + 276);
    *(float*)(phys + 32) = lbl_8027A200;
}
}
