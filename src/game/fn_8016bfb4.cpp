// Vexx (GJXP51) - Span Area 1: fn_8016bfb4
// Address: 0x8016BFB4 - 0x8016C218 (size 0x264)
// Symbol: fn_8016BFB4

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

extern "C" {
extern const float lbl_8027A0A4; // 0.0f
extern const float lbl_8027A0A8; // 1.0f
extern const float lbl_8027A0AC; // 2.35619f
extern const float lbl_8027A0B0; // 0.0174533f
extern const float lbl_8027A0B4; // 3.0f

void fn_8017A820(void*, int);
void fn_8016A638(void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
float x_ModAngle2__Ff(float);
void SetRotations__6CActorFRC7radian3(void*, const radian3&);
void fn_8016A2E8(void*, int, void*);
float fn_8016A064(void*, float);
float fn_8016B604(void*);
float fn_8017F8D8(void*);
void fn_80169CA0(void*, float, float);
int fn_801970A8(void*);

void fn_8016BFB4(char* self, float dt) {
    char* p324 = *(char**)(self + 324);
    float f13 = p324 ? *(float*)(p324 + 16) : lbl_8027A0A4;
    *(int*)(self + 3924) = (f13 >= lbl_8027A0A8) ? 1 : 0;

    if (*(int*)(self + 2124) == 0) {
        fn_8017A820(self, 1);
        return;
    }

    fn_8016A638(self);
    if (*(float*)(self + 1436) > lbl_8027A0AC) {
        typedef void (*Virt)(void*, int);
        char* vtbl = *(char**)(self + 608);
        short adj = *(short*)(vtbl + 608);
        Virt fn = *(Virt*)(vtbl + 612);
        fn(self + adj, 224);
        return;
    }

    float f30 = *(float*)(self + 676) * lbl_8027A0B0 * dt;
    float f29 = f30;
    if (*(float*)(self + 1436) != lbl_8027A0A4) {
        radian3 rot;
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, *(quaternion*)(self + 248));
        } else {
            rot = *(radian3*)(self + 264);
        }
        float diff = x_ModAngle2__Ff(*(float*)(self + 1436));
        *(float*)(self + 1436) = diff;
        if (f29 != lbl_8027A0A4) {
            float absDiff = (diff < lbl_8027A0A4) ? -diff : diff;
            if (absDiff > f29) {
                if (diff < lbl_8027A0A4) {
                    f30 = -f29;
                }
                *(float*)(self + 1436) = diff - f30;
                rot.y += f30;
            } else {
                rot.y += diff;
                *(float*)(self + 1436) = lbl_8027A0A4;
            }
        } else {
            rot.y += diff;
        }
        SetRotations__6CActorFRC7radian3(self, rot);
    }

    fn_8016A2E8(self, 1, self + 2368);
    float f31 = fn_8016A064(self, dt);
    float speed = fn_8016B604(self);
    *(float*)(self + 2120) = speed;
    float rate = fn_8017F8D8(self);
    *(float*)(self + 2120) = *(float*)(self + 2120) * rate;
    fn_80169CA0(self, dt, f31);

    if (*(float*)(self + 2120) == lbl_8027A0A4 && *(float*)(self + 1428) > lbl_8027A0B4) {
        typedef void (*Virt)(void*, int);
        char* vtbl = *(char**)(self + 608);
        short adj = *(short*)(vtbl + 608);
        Virt fn = *(Virt*)(vtbl + 612);
        fn(self + adj, 224);
        return;
    }

    int res = fn_801970A8(self);
    char* p324_2 = *(char**)(self + 324);
    int curState = p324_2 ? *(int*)p324_2 : 0;
    if (res != curState) {
        typedef void (*Virt)(void*, int);
        char* vtbl = *(char**)(self + 608);
        short adj = *(short*)(vtbl + 608);
        Virt fn = *(Virt*)(vtbl + 612);
        fn(self + adj, res);
    }
}
}
