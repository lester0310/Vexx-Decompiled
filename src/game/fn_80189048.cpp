// MATCHING
// Vexx (GJXP51) - Span Area 1: fn_80189048
// Address: 0x80189048 - 0x80189190 (size 0x148)
// Symbol: fn_80189048 (fn_80189048)

extern "C" {
extern const float lbl_8027C304;
extern const float lbl_8027C308;
extern const float lbl_802A7AA0;

void fn_8016B124(void*, int);
int fn_80251790(void*, int);
int AttemptCliffGrab__13CPlayerObjectFv(void*);
void fn_8017A820(void*, int);
int fn_801892EC(void*);
int fn_80188234(void*, float);
void BuildAngles__15CSchizoRotationFRC10quaternion(float*, const void*);

static inline void CallUpdate(char* self, int mode) {
    char* table = *(char**)(self + 0x260);
    short offset = *(short*)(table + 0x260);
    void (*method)(void*, int) = *(void (**)(void*, int))(table + 0x264);
    method(self + offset, mode);
}

void fn_80189048(char* self, float dt) {
    fn_8016B124(self, 1);

    if (fn_80251790(self + 0x530, 0) == 0) {
        float zero = lbl_8027C304;
        *(float*)(self + 0x894) = zero;
        if (AttemptCliffGrab__13CPlayerObjectFv(self) == 0) {
            float val = *(float*)(self + 0xFB4);
            if (val <= zero) {
                fn_8017A820(self, 1);
            } else {
                *(float*)(self + 0xFB4) = val - dt;
            }
        }
    }

    if (fn_801892EC(self) != 0) {
        *(float*)(self + 0xFB4) = lbl_802A7AA0;
    }

    if (fn_80188234(self, lbl_8027C304) != 0) {
        *(unsigned char*)(self + 0x32) |= 2;
        float* pRot = (float*)(self + 0x108);
        const float f31 = lbl_8027C308;
        if (*(int*)(self + 0xF4) != 0) {
            *(int*)(self + 0xF4) = 0;
            struct { int a, b, c; } angles;
            BuildAngles__15CSchizoRotationFRC10quaternion((float*)&angles, self + 0xF8);
            *(int*)pRot = angles.a;
            *(int*)(pRot + 1) = angles.b;
            *(int*)(pRot + 2) = angles.c;
        }
        pRot[1] += f31;
        CallUpdate(self, 1);
    }
}
}
