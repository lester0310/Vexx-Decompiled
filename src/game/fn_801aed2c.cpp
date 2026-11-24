
struct Mat4 {
    float m[4][4];
};

extern "C" {
extern void* _g_JinxedGame;
extern const float lbl_8028153C; // 0.174533f
extern float lbl_80281540;       // 0.0f
extern const float lbl_80281544; // -6.28319f
extern const float lbl_80281548; // 6.28319f
extern const float lbl_8028154C; // 1.0f

int fn_801555B4(void* game);
Mat4* fn_801CC2F4(void* self, Mat4* out);
void x_sincos__FfRfRf(float angle, float& s, float& c);
void fn_80244798(Mat4* dst, const Mat4* rhs);

Mat4* fn_801AED2C(char* self, Mat4* out) {
    if (fn_801555B4(_g_JinxedGame) != 0) {
        return fn_801CC2F4(self, out);
    }

    int* pMode = *(int**)(self + 0x144);
    int mode = pMode ? *pMode : 0;
    if (mode != 0) {
        char* p1F4 = *(char**)(self + 0x1F4);
        float step = (p1F4 != 0) ? *(float*)(p1F4 + 0x18) : lbl_8028153C;
        *(float*)(self + 0x598) -= step;
    } else {
        *(float*)(self + 0x598) = lbl_80281540;
    }

    if (*(float*)(self + 0x598) < lbl_80281544) {
        *(float*)(self + 0x598) += lbl_80281548;
    }

    Mat4 localMat = *fn_801CC2F4(self, out);
    float zero = lbl_80281540;
    float ang = *(float*)(self + 0x598);
    if (ang != zero) {
        Mat4 rot;
        float s, c;
        x_sincos__FfRfRf(ang, s, c);

        float one = lbl_8028154C;
        rot.m[0][1] = zero;
        rot.m[0][0] = one;
        rot.m[2][1] = -s;
        rot.m[1][2] = s;
        rot.m[2][2] = c;
        rot.m[3][2] = zero;
        rot.m[3][1] = zero;
        rot.m[3][0] = zero;
        rot.m[2][3] = zero;
        rot.m[2][0] = zero;
        rot.m[1][3] = zero;
        rot.m[1][0] = zero;
        rot.m[0][3] = zero;
        rot.m[0][2] = zero;
        rot.m[3][3] = one;
        rot.m[1][1] = c;

        fn_80244798(&localMat, &rot);
    }

    *out = localMat;
    return out;
}
}
