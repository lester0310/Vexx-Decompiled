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
extern const float lbl_8027A208; // 0.0f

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

void fn_8016F5FC(char* self, float dt) {
    fn_8016A638(self);

    float f30 = *(float*)(self + 972) * lbl_8027A204 * dt;
    float f29 = f30;
    if (*(float*)(self + 1436) != lbl_8027A208) {
        radian3 rot;
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, *(quaternion*)(self + 248));
        } else {
            rot = *(radian3*)(self + 264);
        }
        float diff = x_ModAngle2__Ff(*(float*)(self + 1436));
        *(float*)(self + 1436) = diff;
        if (f29 != lbl_8027A208) {
            float absDiff = (diff < lbl_8027A208) ? -diff : diff;
            if (absDiff > f29) {
                if (diff < lbl_8027A208) {
                    f30 = -f29;
                }
                *(float*)(self + 1436) = diff - f30;
                rot.y += f30;
            } else {
                rot.y += diff;
                *(float*)(self + 1436) = lbl_8027A208;
            }
        } else {
            rot.y += diff;
        }
        SetRotations__6CActorFRC7radian3(self, rot);
    }

    fn_80196B8C(self, dt);

    if (*(float*)(self + 3236) != lbl_8027A208) {
        char* phys = *(char**)(self + 276);
        vector3 fwd;
        ForwardInWorld__6CActorCFv(&fwd, self);
        float speed = *(float*)(self + 3236);
        *(float*)(phys + 40) += fwd.x * speed;
        *(float*)(phys + 44) += fwd.y * speed;
        *(float*)(phys + 48) += fwd.z * speed;
    }

    if (*(float*)(self + 3236) == lbl_8027A208) {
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
