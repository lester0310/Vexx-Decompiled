// NONMATCHING: 68/78 instructions (+40 bytes)
// BLOCKER: frame-size
// NOTES: retail 48 B vs ours 32 B; 16 B unreferenced frame

// Vexx (GJXP51) - Span Area 1: fn_80172058
// Address: 0x80172058 - 0x80172190 (size 0x138)

extern "C" {
extern const float lbl_8027A33C;

void fn_8016A638(void* self);
void fn_801934FC(void* self, float value);
void fn_8016A2E8(void* self, int a, void* b);
float fn_8016A064(void* self, float dt);
float fn_8016B604(void* self);
float fn_8017F8D8(void* self);
void fn_80169CA0(void* self, float dt, float a);
void fn_8017A820(void* self, int a);
void fn_8017E384(void* self);

void fn_80172058(void* self, float dt) {
    char* s = (char*)self;
    if (*(int*)(s + 0xd30) == 0) {
        *(unsigned*)(s + 0x44) &= ~0x01000000u;
        void* vt = *(void**)(s + 0x260);
        ((void (*)(void*, int))(*(void**)((char*)vt + 0x264)))(
            s + *(short*)((char*)vt + 0x260), 1);
        return;
    }

    fn_8016A638(s);
    fn_801934FC(s, *(float*)(s + 0x2a4) * lbl_8027A33C * dt);
    fn_8016A2E8(s, 0, s + 0x940);
    float a = fn_8016A064(s, dt);
    *(float*)(s + 0x848) = fn_8016B604(s);
    *(float*)(s + 0x848) *= fn_8017F8D8(s);
    fn_80169CA0(s, dt, a);
    if (*(float*)(s + 0x848) > *(float*)(s + 0x458)) {
        void* vt = *(void**)(s + 0x260);
        ((void (*)(void*, int))(*(void**)((char*)vt + 0x264)))(
            s + *(short*)((char*)vt + 0x260), 9);
    }
    if (*(int*)(s + 0x84c) == 0) {
        fn_8017A820(s, 0);
    } else {
        fn_8017E384(s);
    }
}
}
