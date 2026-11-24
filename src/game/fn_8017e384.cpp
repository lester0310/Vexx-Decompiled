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
void fn_80244798(Mat4* dst, const Mat4* rhs);
void fn_800BB824(void* actor, const Mat4* mat);

void fn_8017E384(const char* self) {
    Mat4 mat;       // 8(r1)..71(r1)
    Vec3 scale;     // 72(r1)..83(r1)
    Mat4 rot;       // 88(r1)..151(r1)
    float s, c;     // 152(r1), 156(r1)

    scale = *(const Vec3*)(*(const char* const*)(self + 0xD30) + 0x94);
    GetHotPoint__6CActorCFiR7matrix4(self, *(const int*)(self + 0xD34), &mat);

    float zero = lbl_8027A730;
    x_sincos__FfRfRf(lbl_8027A72C, s, c);

    float one = lbl_8027A734;
    rot.m[0][0] = one;
    rot.m[2][1] = -s;
    rot.m[1][2] = s;
    rot.m[2][2] = c;
    rot.m[3][3] = one;
    rot.m[1][1] = c;
    rot.m[0][1] = zero;
    rot.m[3][2] = zero;
    rot.m[3][1] = zero;
    rot.m[3][0] = zero;
    rot.m[2][3] = zero;
    rot.m[2][0] = zero;
    rot.m[1][3] = zero;
    rot.m[1][0] = zero;
    rot.m[0][3] = zero;
    rot.m[0][2] = zero;

    fn_80244798(&mat, &rot);

    mat.m[0][0] *= scale.x;
    mat.m[0][1] *= scale.x;
    mat.m[0][2] *= scale.x;
    mat.m[0][3] *= scale.x;
    mat.m[1][0] *= scale.y;
    mat.m[1][1] *= scale.y;
    mat.m[1][2] *= scale.y;
    mat.m[1][3] *= scale.y;
    mat.m[2][0] *= scale.z;
    mat.m[2][1] *= scale.z;
    mat.m[2][2] *= scale.z;
    mat.m[2][3] *= scale.z;

    fn_800BB824(*(void* const*)(self + 0xD30), &mat);
}
}
