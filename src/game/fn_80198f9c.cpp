// MATCHING: 46/46 instructions (184 B). Two levers were needed:
// 1. The 12-byte rotation copy from the local quaternion to the actor is a raw
//    word copy (lwz/stw) in retail, so the temporary is declared with int
//    fields; float fields would emit lfs/stfs.
// 2. Retail's `y += f` re-materialises the base pointer (addi r11,r31,264;
//    lfs/stfs 4(r11)) instead of folding the displacement into 268(r31). Using
//    a Vector3* introduced while entering that statement reproduces it.
// The `volatile float qp[2]` slot only reserves the extra 8 bytes of retail
// stack frame (48 vs 40); it is never accessed.

extern "C" {
extern const float lbl_8027CF8C;
extern const float lbl_8027CF90;

void BuildAngles__15CSchizoRotationFRC10quaternion(void* out, const void* q);

struct Vector3 {
    float x;
    float y;
    float z;
};

void fn_80198F9C(void* self) {
    char* c = (char*)self;
    *(unsigned char*)(c + 0x32) |= 2;
    float f = lbl_8027CF8C;
    unsigned int* flag = (unsigned int*)(c + 0xF4);
    if (*flag) {
        *flag = 0;
        struct Quat { int x, y, z, w; };
        Quat q;
        BuildAngles__15CSchizoRotationFRC10quaternion(&q, c + 0xF8);
        int* dst = (int*)(c + 0x108);
        dst[0] = q.x;
        dst[1] = q.y;
        dst[2] = q.z;
        volatile float qp[2];
        (void)qp;
    }
    Vector3* p = (Vector3*)(c + 0x108);
    p->y += f;

    void* o = *(void**)(c + 0x260);
    short adj = *(short*)((char*)o + 0x260);
    void (*fn)(void*, int) = *(void (**)(void*, int))((char*)o + 0x264);
    fn(c + adj, 83);

    *(float*)(c + 0x894) = lbl_8027CF90;
}
}
