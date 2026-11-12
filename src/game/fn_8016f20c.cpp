// NONMATCHING: 78/77 instructions (-4 bytes)
// BLOCKER: frame-size
// NOTES: frame 48 vs 40, same saved set

// Vexx (GJXP51) - Span Area 1: fn_8016f20c
// Address: 0x8016F20C - 0x8016F340 (size 0x134)
// Symbol: fn_8016F20C (fn_8016F20C)

struct radian3 {
    float x;
    float y;
    float z;
};

extern "C" {
extern const float lbl_8027A1F0;
extern const float lbl_8027A1F4;
extern const float lbl_8027A1F8;

void AddPhysics__6CActorFv(void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3* out, const void* quat);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
char* fn_80197AB0(void*);
void fn_801AC824(void*, float);
void fn_8019863C(void*);
int fn_801782D8(void*);
void UseUnderwaterSwimCam__13CJinxedCameraFi(void*, int);

void fn_8016F20C(void* self) {
    char* p = (char*)self;

    if (*(void**)(p + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }
    *(float*)(*(char**)(p + 0x114) + 0x20) = lbl_8027A1F0;

    radian3 angles;
    if (*(int*)(p + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, p + 0xF8);
    } else {
        angles = *(radian3*)(p + 0x108);
    }

    angles.z = lbl_8027A1F0;
    angles.x = lbl_8027A1F0;
    SetRotations__6CActorFRC7radian3(self, &angles);

    char* obj = fn_80197AB0(self);
    char* vtable = *(char**)(obj + 0x260);
    short offset = *(short*)(vtable + 0x368);
    void (*method)(void*, float, float) =
        *(void (**)(void*, float, float))(vtable + 0x36C);
    method(obj + offset, lbl_8027A1F4, lbl_8027A1F8);

    fn_801AC824(fn_80197AB0(self), lbl_8027A1F0);

    char* sub = *(char**)(p + 0x144);
    int value = 0;
    if (sub != 0) {
        value = *(int*)(sub + 4);
    }
    if (value != 0x40) {
        *(float*)(p + 0xCA8) = lbl_8027A1F0;
        fn_8019863C(self);
    }

    if (fn_801782D8(self) != 0) {
        char* camera = fn_80197AB0(self);
        if (camera != 0) {
            UseUnderwaterSwimCam__13CJinxedCameraFi(camera, 0);
        }
    }
}
}
