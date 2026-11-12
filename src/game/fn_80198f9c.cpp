// NONMATCHING: 180/184 instructions (+16 bytes)
// BLOCKER: frame-size
// NOTES: fn_80198f9c | FAIL size 180/184 | 0 | retail frame 48 vs compiled 40, same saved regs (f31,r31)

extern "C" {
extern const float lbl_8027CF8C;
extern const float lbl_8027CF90;

void BuildAngles__15CSchizoRotationFRC10quaternion(void* out, const void* q);

void fn_80198F9C(void* self) {
    char* c = (char*)self;
    *(unsigned char*)(c + 0x32) |= 2;
    float f = lbl_8027CF8C;
    unsigned int* flag = (unsigned int*)(c + 0xF4);
    if (*flag) {
        *flag = 0;
        struct Quat { float x, y, z, w; };
        Quat q;
        BuildAngles__15CSchizoRotationFRC10quaternion(&q, c + 0xF8);
        float* dst = (float*)(c + 0x108);
        dst[0] = q.x;
        dst[1] = q.y;
        dst[2] = q.z;
    }
    *(float*)(c + 0x10C) += f;

    void* o = *(void**)(c + 0x260);
    short adj = *(short*)((char*)o + 0x260);
    void (*fn)(void*, int) = *(void (**)(void*, int))((char*)o + 0x264);
    fn(c + adj, 83);

    *(float*)(c + 0x894) = lbl_8027CF90;
}
}
