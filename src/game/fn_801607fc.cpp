struct Vec3 {
    float x, y, z;
    void operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; }
};

extern "C" {
extern int lbl_8030A908[];
extern const float lbl_80275F90;
void ForwardInWorld__6CActorCFv(float* out, const void* actor);

void Apply__28CLinkEventToApplyJinxImpulseCFP6CActorP6CActorP6CActor(char* self, void* actor, void* param) {
    Vec3 step;
    Vec3 scaled;
    Vec3 forward;
    volatile char range[4];
    if (param == 0) {
        return;
    }
    int ok = 0;
    if (lbl_8030A908[2] != 0 && lbl_8030A908[0] != 0) {
        ok = 1;
    }
    if (ok) {
        volatile char* rp = range;
        rp[3] = -1;
        rp[0] = -1;
        rp[2] = -1;
        rp[1] = -1;
    }
    char* phys = *(char**)((char*)param + 0x114);
    const float* pk = &lbl_80275F90;
    ForwardInWorld__6CActorCFv((float*)&forward, param);
    float scale = *pk;
    scaled.x = forward.x * scale;
    scaled.y = forward.y * scale;
    scaled.z = forward.z * scale;
    float mul = *(float*)(self + 0x2C);
    step.x = scaled.x * mul;
    step.y = scaled.y * mul;
    step.z = scaled.z * mul;
    *(Vec3*)(phys + 0x28) += step;
}
}
