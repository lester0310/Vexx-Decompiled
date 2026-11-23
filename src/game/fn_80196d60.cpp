// MATCHING: 35/35 instructions (140 B). Exact match.
// Lever:
// 1. Raw word copy (lwz/stw) via Quat struct with int fields.
// 2. Base pointer re-materialization via Vector3* introduced at the += statement.
// 3. Volatile float qp[2] pad declared after the Quat temporary forces 48-byte stack frame.

extern "C" {
void BuildAngles__15CSchizoRotationFRC10quaternion(void* out, const void* q);

struct Vector3 {
    float x;
    float y;
    float z;
};

void fn_80196D60(char* self, float dt) {
    *(unsigned char*)(self + 0x32) |= 2;
    unsigned int* flag = (unsigned int*)(self + 0xF4);
    if (*flag) {
        *flag = 0;
        struct Quat { int x, y, z, w; };
        Quat q;
        BuildAngles__15CSchizoRotationFRC10quaternion(&q, self + 0xF8);
        int* dst = (int*)(self + 0x108);
        dst[0] = q.x;
        dst[1] = q.y;
        dst[2] = q.z;
        volatile float qp[2];
        (void)qp;
    }
    Vector3* p = (Vector3*)(self + 0x108);
    p->y += dt;
}
}
