// Vexx (GJXP51) - Span Area 1: fn_8016f5fc
// Address: 0x8016F5FC - 0x8016F868 (size 0x26C)
// Symbol: WaterSurfaceSwimAdvance__13CPlayerObjectFR6CActorf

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
extern const float lbl_8027A204; // 0.0174533f
extern float lbl_8027A208; // 0.0f

void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
float x_ModAngle2__Ff(float);
void SetRotations__6CActorFRC7radian3(void*, const radian3&);
void UpdateSwimStrokes__13CPlayerObjectFf(void*, float);
void ForwardInWorld__6CActorCFv(vector3*, void*);
int GoFromSwimmingToStanding__13CPlayerObjectFv(void*);
int fn_80196C74(void*);
void EnsureMinimumDistanceBelowWaterSurface__13CPlayerObjectFv(void*);
int PointIsInFluidRegion__13CPlayerObjectCFRC7vector3(void*, void*);
void AdvanceSwimBob__13CPlayerObjectFf(void*, float);

static inline void applyTurn(char* self, float turnStep) {
    float maxTurn = turnStep;
    if (*(float*)(self + 1436) != lbl_8027A208) {
        radian3 rot;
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
        if (maxTurn != lbl_8027A208) {
            float absDiff = (diff < lbl_8027A208) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A208) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                *(float*)(self + 1436) = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                *(float*)(self + 1436) = lbl_8027A208;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        SetRotations__6CActorFRC7radian3(self, rot);
    }
}

void WaterSurfaceSwimAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);

    float turnStep = *(float*)(self + 972) * lbl_8027A204 * dt;
    applyTurn(self, turnStep);
    UpdateSwimStrokes__13CPlayerObjectFf(self, dt);

    float zero = lbl_8027A208;
    if (*(float*)(self + 3236) != zero) {
        char* phys = *(char**)(self + 276);
        vector3 delta;
        vector3 fwd;
        ForwardInWorld__6CActorCFv(&fwd, self);
        float speed = *(float*)(self + 3236);
        vector3* accel = (vector3*)(phys + 40);
        vector3* d = &delta;
        delta.x = fwd.x * speed;
        delta.y = fwd.y * speed;
        delta.z = fwd.z * speed;
        accel->x += delta.x;
        accel->y += d->y;
        accel->z += d->z;
    }

    if (*(float*)(self + 3236) == zero) {
        typedef void (*Virt)(void*, int);
        char* vtbl = *(char**)(self + 608);
        short adj = *(short*)(vtbl + 608);
        Virt fn = *(Virt*)(vtbl + 612);
        fn(self + adj, 63);
    }

    if (GoFromSwimmingToStanding__13CPlayerObjectFv(self) != 0) {
        return;
    }

    if (fn_80196C74(self) == 0) {
        int state = (*(int*)(self + 2220) == 3) ? 219 : 65;
        typedef void (*Virt)(void*, int);
        char* vtbl = *(char**)(self + 608);
        short adj = *(short*)(vtbl + 608);
        Virt fn = *(Virt*)(vtbl + 612);
        fn(self + adj, state);
    } else {
        EnsureMinimumDistanceBelowWaterSurface__13CPlayerObjectFv(self);
        if (PointIsInFluidRegion__13CPlayerObjectCFRC7vector3(self, self + 72) == 0) {
            typedef void (*Virt)(void*, int);
            char* vtbl = *(char**)(self + 608);
            short adj = *(short*)(vtbl + 608);
            Virt fn = *(Virt*)(vtbl + 612);
            fn(self + adj, 1);
        }
        AdvanceSwimBob__13CPlayerObjectFf(self, dt);
    }
}
}
