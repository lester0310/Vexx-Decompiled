// NONMATCHING: 25/77 instructions (+208 bytes)
// BLOCKER: register-matrix
// NOTES: extra address base; retail loads 264(r31) direct

// Vexx (GJXP51) - Span Area 1: fn_8017d548
// Address: 0x8017D548 - 0x8017D67C (size 0x134)

struct vector3 {
    float x;
    float y;
    float z;
};

struct block104 {
    int words[26];
};

extern "C" {
extern const float lbl_8027A700;
extern const float lbl_8027A704;

void BuildAngles__15CSchizoRotationFRC10quaternion(void* out, const void* src);
float x_atan2__Fff(float y, float x);
void SetRotations__6CActorFRC7radian3(void* self, const void* rot);
void AddPhysics__6CActorFv(void* self);

void fn_8017D548(void* self, void* arg) {
    char* s = (char*)self;
    char* a = (char*)arg;
    vector3 v;
    if (*(int*)(s + 0xf4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&v, s + 0xf8);
    } else {
        *(vector3*)&v = *(vector3*)(s + 0x108);
    }
    v.y = x_atan2__Fff(*(float*)(a + 0x24), *(float*)(a + 0x2c)) + lbl_8027A700;
    SetRotations__6CActorFRC7radian3(s, &v);
    if (*(int*)(s + 0x114) == 0) {
        AddPhysics__6CActorFv(s);
    }
    char* p = *(char**)(s + 0x114);
    *(float*)(p + 0x20) = lbl_8027A704;
    *(float*)(p + 0x24) = lbl_8027A704;
    *(float*)(p + 0x1c) = lbl_8027A704;
    *(block104*)(s + 0xcb8) = *(block104*)a;

    void* vt = *(void**)(s + 0x260);
    ((void (*)(void*, int))(*(void**)((char*)vt + 0x264)))(
        s + *(short*)((char*)vt + 0x260), 230);
}
}
