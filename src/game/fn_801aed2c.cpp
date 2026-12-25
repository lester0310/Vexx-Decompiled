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
Mat4* RenderMatrix__9CCreatureCFR7matrix4(void* self, Mat4* out);
void x_sincos__FfRfRf(float angle, float& s, float& c);
void fn_80244798(Mat4* dst, const Mat4* rhs);

Mat4* RenderMatrix__Q26Bosses10CMummyBallCFR7matrix4(char* self, Mat4* out) {
    if (fn_801555B4(_g_JinxedGame) == 0) {
        // Locals in one struct: mat@8 rot@72 s/c@136 + pad, 176-byte frame.
        struct { Mat4 mat; Mat4 rot; float s, c; float pad[2]; } L;
        int* pMode = *(int**)(self + 0x144);
        int mode = pMode ? *pMode : 0;
        if (mode != 0) {
            // Read before the step select: retail loads 0x598 ahead of the branch.
            float cur = *(float*)(self + 0x598);
            char* p1F4 = *(char**)(self + 0x1F4);
            float step = (p1F4 != 0) ? *(float*)(p1F4 + 0x18) : lbl_8028153C;
            *(float*)(self + 0x598) = cur - step;
        } else {
            *(float*)(self + 0x598) = lbl_80281540;
        }

        if (*(float*)(self + 0x598) < lbl_80281544) {
            *(float*)(self + 0x598) += lbl_80281548;
        }

        L.mat = *RenderMatrix__9CCreatureCFR7matrix4(self, out);
        Mat4* pm = &L.mat;
        float zero = lbl_80281540;
        float ang = *(float*)(self + 0x598);
        if (ang != zero) {
            x_sincos__FfRfRf(ang, L.s, L.c);

            float one = lbl_8028154C;
            // Store order drives sched1 ties (zeros first, then one/-s/s/c).
L.rot.m[3][2] = zero;
            L.rot.m[3][1] = zero;
            L.rot.m[3][0] = zero;
            L.rot.m[2][3] = zero;
            L.rot.m[2][0] = zero;
            L.rot.m[1][3] = zero;
            L.rot.m[1][0] = zero;
            L.rot.m[0][3] = zero;
            L.rot.m[0][2] = zero;
            L.rot.m[0][1] = zero;
            L.rot.m[3][3] = one;
            L.rot.m[0][0] = one;
            L.rot.m[2][1] = -L.s;
            L.rot.m[1][2] = L.s;
            L.rot.m[1][1] = L.c;
            L.rot.m[2][2] = L.c;

            fn_80244798(pm, &L.rot);
        }

        *out = *pm;
        return out;
    } else {
        return RenderMatrix__9CCreatureCFR7matrix4(self, out);
    }
}
}
