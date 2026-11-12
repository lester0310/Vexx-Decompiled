// NONMATCHING: 256/260 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: ### fn_801607fc — BLOCKED

struct vector3 {
    float x, y, z;
};

extern "C" {
extern int lbl_8030A908[];
extern const float lbl_80275F90;
void ForwardInWorld__6CActorCFv(float* out, const void* actor);

void fn_801607FC(char* self, void* actor, void* param) {
    vector3 step;
    vector3 scaled;
    vector3 forward;
    volatile char range[4];
    if (param == 0) {
        return;
    }
    int ok = 0;
    if (lbl_8030A908[2] != 0 && lbl_8030A908[0] != 0) {
        ok = 1;
    }
    if (ok) {
        range[3] = -1;
        range[0] = -1;
        range[2] = -1;
        range[1] = -1;
    }
    char* phys = *(char**)((char*)param + 0x114);
    float scale = lbl_80275F90;
    ForwardInWorld__6CActorCFv((float*)&forward, param);
    scaled.x = forward.x * scale;
    scaled.y = forward.y * scale;
    scaled.z = forward.z * scale;
    float mul = *(float*)(self + 0x2C);
    step.x = scaled.x * mul;
    step.y = scaled.y * mul;
    step.z = scaled.z * mul;
    *(float*)(phys + 0x28) += step.x;
    *(float*)(phys + 0x2C) += step.y;
    *(float*)(phys + 0x30) += step.z;
}
}
