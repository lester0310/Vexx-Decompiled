struct Vec3 {
    float x, y, z;
};

struct Mat4 {
    float m[4][4];
};

extern "C" {
extern const float lbl_8027A72C;
extern const float lbl_8027A730;
extern const float lbl_8027A734;

void GetHotPoint__6CActorCFiR7matrix4(const void* self, int id, Mat4* out);
void x_sincos__FfRfRf(float angle, float& s, float& c);
// Returns dst (operator*= style); the call_value form fixes r3/r4 arg scheduling.
Mat4* fn_80244798(Mat4* dst, const Mat4* rhs);
void SetObjectToWorld__6CActorFRC7matrix4(void* actor, const Mat4* mat);

void SetCarriedActorPositionRotation__13CPlayerObjectFv(const char* self) {
    // Locals in one struct: frame layout mat@8 scale@72 rot@88 s/c@152, 192-byte frame.
    struct { Mat4 mat; Vec3 scale; float p0; Mat4 rot; float s, c; float pad[1]; } L;
    L.scale = *(const Vec3*)(*(const char* const*)(self + 0xD30) + 0x94);
    GetHotPoint__6CActorCFiR7matrix4(self, *(const int*)(self + 0xD34), &L.mat);
    Mat4* pm = &L.mat;

    float zero = lbl_8027A730;
    x_sincos__FfRfRf(lbl_8027A72C, L.s, L.c);

    float one = lbl_8027A734;
    // Store order drives sched1 register-weight ties (dying uses first).
    L.rot.m[3][2] = zero;
    L.rot.m[3][1] = zero;
    L.rot.m[3][0] = zero;
    L.rot.m[2][3] = zero;
    L.rot.m[3][3] = one;
    L.rot.m[1][1] = L.c;
    L.rot.m[2][0] = zero;
    L.rot.m[1][3] = zero;
    L.rot.m[0][0] = one;
    L.rot.m[2][1] = -L.s;
    L.rot.m[1][0] = zero;
    L.rot.m[0][3] = zero;
    L.rot.m[0][2] = zero;
    L.rot.m[0][1] = zero;
    L.rot.m[1][2] = L.s;
    L.rot.m[2][2] = L.c;

    fn_80244798(pm, &L.rot);

    L.mat.m[0][0] *= L.scale.x;
    pm->m[0][1] *= L.scale.x;
    pm->m[0][2] *= L.scale.x;
    pm->m[0][3] *= L.scale.x;
    pm->m[1][0] *= L.scale.y;
    pm->m[1][1] *= L.scale.y;
    pm->m[1][2] *= L.scale.y;
    pm->m[1][3] *= L.scale.y;
    pm->m[2][0] *= L.scale.z;
    pm->m[2][1] *= L.scale.z;
    pm->m[2][2] *= L.scale.z;
    pm->m[2][3] *= L.scale.z;

    SetObjectToWorld__6CActorFRC7matrix4(*(void* const*)(self + 0xD30), &L.mat);
}
}
