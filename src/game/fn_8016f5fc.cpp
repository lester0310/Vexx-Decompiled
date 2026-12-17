// Vexx (GJXP51) - Span Area 1: fn_8016f5fc
// Address: 0x8016F5FC - 0x8016F868 (size 0x26C)
// Symbol: fn_8016F5FC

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

void fn_8016A638(void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
float x_ModAngle2__Ff(float);
void SetRotations__6CActorFRC7radian3(void*, const radian3&);
void fn_80196B8C(void*, float);
void ForwardInWorld__6CActorCFv(vector3*, void*);
int fn_80178B20(void*);
int fn_80196C74(void*);
void fn_8019863C(void*);
int fn_801985E4(void*, void*);
void fn_80198590(void*, float);

static inline void applyTurn(char* self, float turnStep) {
    float maxTurn = turnStep;
    if (*(float*)(self + 1436) != lbl_8027A208) {
        radian3 rot;
        volatile int pad[12]; // Preserve the 112-byte frame.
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

void fn_8016F5FC(char* self, float dt) {
    fn_8016A638(self);

    float turnStep = *(float*)(self + 972) * lbl_8027A204 * dt;
    applyTurn(self, turnStep);
    fn_80196B8C(self, dt);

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

    if (fn_80178B20(self) != 0) {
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
        fn_8019863C(self);
        if (fn_801985E4(self, self + 72) == 0) {
            typedef void (*Virt)(void*, int);
            char* vtbl = *(char**)(self + 608);
            short adj = *(short*)(vtbl + 608);
            Virt fn = *(Virt*)(vtbl + 612);
            fn(self + adj, 1);
        }
        fn_80198590(self, dt);
    }
}
}
