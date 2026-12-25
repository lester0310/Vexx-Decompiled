// Vexx (GJXP51) - Span Area 1: fn_8018f2d0
// Address: 0x8018F2D0 - 0x8018F564 (size 0x294)
// Symbol: RenderMatrix__13CPlayerObjectCFR7matrix4 (RenderMatrix__13CPlayerObjectCFR7matrix4)

struct matrix4 {
    float M[4][4];
};

extern float lbl_8027C4D0;   // 0.0f
extern float lbl_8027C4D4;   // 2*pi
extern float lbl_8027C4D8;   // 1.0f
extern float lbl_8027C4DC;   // 0.5f
extern float lbl_8027C4E0;   // 0.08f

extern "C" {
    matrix4* RenderMatrix__6CActorCFR7matrix4(void*, matrix4*);
    float x_cos__Ff(float);
    float x_sin__Ff(float);
}

// Single-pass loops control ProDG scheduling and register allocation.
// The second pointer starts at Y so the compiler reloads Z from the stack.
static inline void scaleRows(matrix4* m, float x, const float* p, const float* q) {
    float y, z;
    do {
        z = q[1];
        do {
            y = p[1];
            m->M[0][0] *= x;
            m->M[0][1] *= x;
            m->M[0][2] *= x;
            m->M[0][3] *= x;
            m->M[1][0] *= y;
            m->M[1][1] *= y;
            m->M[1][2] *= y;
            m->M[1][3] *= y;
            m->M[2][0] *= z;
            m->M[2][1] *= z;
            m->M[2][2] *= z;
            m->M[2][3] *= z;
        } while (0);
    } while (0);
}

extern "C" {
    matrix4* RenderMatrix__13CPlayerObjectCFR7matrix4(void* self, matrix4* out) {
        matrix4 mat;
        *out = *RenderMatrix__6CActorCFR7matrix4(self, &mat);

        float val = *(float*)((char*)self + 3484);
        if (val > lbl_8027C4D0) {
            float period = *(float*)((char*)self + 820);
            float cosVal = x_cos__Ff(val / period * lbl_8027C4D4);
            float base = *(float*)((char*)self + 816);
            float scale = (cosVal + lbl_8027C4D8) * lbl_8027C4DC * (lbl_8027C4D8 - base) + base;
            float scaleVec[3];
            const float* p = scaleVec;
            const float* q = &scaleVec[1];
            scaleVec[1] = scale;
            scaleVec[2] = lbl_8027C4D8;
            scaleVec[0] = lbl_8027C4D8;
            scaleRows(out, scaleVec[0], p, q);
        } else {
            int** slot = (int**)((char*)self + 320);
            int* ptr = *(int**)((char*)self + 324);
            int mode = 0;
            int* use = slot[1];
            int isNull = ptr == 0;
            if (!isNull) mode = *use;
            if (mode != 64) {
                int next = 0;
                if (!isNull) do {
                    next = *ptr;
                } while (0);
                if (next != 63) return out;
            }
            {
                float angle = *(float*)((char*)self + 3240);
                const float* amount = &lbl_8027C4E0;
                float s = x_sin__Ff(angle);
                float zero = lbl_8027C4D0;
                float column0 = out->M[1][0];
                float shear = s * *amount;
                float offset[3];
                // Separate pointers keep all three loads until register allocation.
                // Reload replaces Y and Z with moves and drops X, already in f13.
                const float* p = offset;
                const float* q = &offset[1];
                const float* w = &offset[2];
                do {
                    float y;
                    do {
                        offset[1] = shear;
                        offset[2] = zero;
                        do {} while (0);
                        offset[0] = zero;
                        y = p[1];
                    } while (0);
                    // Keep the Y product before the remaining loads. Reusing
                    // column0 for the X product lets ProDG fuse it into the sum.
                    float y0 = column0 * y;
                    float x = w[-2];
                    column0 = out->M[0][0] * x;
                    float xy0 = column0 + y0;
                    float b2 = out->M[1][2];
                    float b3 = out->M[1][3];
                    float b1 = out->M[1][1];
                    float z = q[1];
                    float xy1 = out->M[0][1] * x + b1 * y;
                    float xy2 = out->M[0][2] * x + b2 * y;
                    float xy3 = out->M[0][3] * x + b3 * y;
                    float delta0 = out->M[2][0] * z + xy0;
                    float delta1 = out->M[2][1] * z + xy1;
                    float delta2 = out->M[2][2] * z + xy2;
                    float delta3 = out->M[2][3] * z + xy3;
                    out->M[3][0] += delta0;
                    out->M[3][1] += delta1;
                    out->M[3][2] += delta2;
                    out->M[3][3] += delta3;
                } while (0);
            }
        }
        return out;
    }
}
