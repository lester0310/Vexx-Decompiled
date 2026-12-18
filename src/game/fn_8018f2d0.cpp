// Vexx (GJXP51) - Span Area 1: fn_8018f2d0
// Address: 0x8018F2D0 - 0x8018F564 (size 0x294)
// Symbol: fn_8018F2D0 (fn_8018F2D0)


struct matrix4 {
    float M[4][4];
};

struct vector3 {
    float X, Y, Z;
    vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    vector3() {}
};

extern float lbl_8027C4D0;   // 0.0f
extern float lbl_8027C4D4;   // 2*pi
extern float lbl_8027C4D8;   // 1.0f
extern float lbl_8027C4DC;   // 0.5f
extern float lbl_8027C4E0;   // 0.08f

extern "C" {
    matrix4* fn_800C8F28(void*, matrix4*);
    float x_cos__Ff(float);
    float x_sin__Ff(float);
}

// Single-pass loops control ProDG scheduling and register allocation.
// The second pointer starts at Y so the compiler reloads Z from the stack.
static inline void scaleRows(matrix4* m, float x, const vector3* p, const float* q) {
    float y, z;
    do {
        z = q[1];
        do {
            do {} while (0);
            y = p->Y;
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

static inline void shearRows(matrix4* m, float x, const vector3* p, const float* q, float b0_in) {
    float y, z, f11, f6, f5, f4, b0, b1, b3, c0;
    b0 = b0_in;
    do {} while (0);
    y = p->Y;
    do {} while (0);
    c0 = b0 * y;
    b0 = m->M[1][2];
    b3 = m->M[1][3];
    f11 = m->M[0][0] * x + c0;
    f4 = m->M[0][3] * x + b3 * y;
    f5 = m->M[0][2] * x + b0 * y;
    b1 = m->M[1][1];
    z = q[1];
    f6 = m->M[0][1] * x + b1 * y;
    float f10 = m->M[2][0] * z + f11;
    float f9  = m->M[2][1] * z + f6;
    float f8  = m->M[2][2] * z + f5;
    float f7  = m->M[2][3] * z + f4;

    m->M[3][0] += f10;
    m->M[3][1] += f9;
    m->M[3][2] += f8;
    m->M[3][3] += f7;
}

extern "C" {
    matrix4* fn_8018F2D0(void* self, matrix4* out) {
        matrix4 mat;
        *out = *fn_800C8F28(self, &mat);

        float val = *(float*)((char*)self + 3484);
        if (val > lbl_8027C4D0) {
            float period = *(float*)((char*)self + 820);
            float cosVal = x_cos__Ff(val / period * lbl_8027C4D4);
            float base = *(float*)((char*)self + 816);
            float scale = (cosVal + lbl_8027C4D8) * lbl_8027C4DC * (lbl_8027C4D8 - base) + base;
            vector3 scaleVec;
            const vector3* p = &scaleVec;
            const float* q = &scaleVec.Y;
            scaleVec.Y = scale;
            scaleVec.Z = lbl_8027C4D8;
            scaleVec.X = lbl_8027C4D8;
            scaleRows(out, scaleVec.X, p, q);
        } else {
            int** slot = (int**)((char*)self + 320);
            int* ptr = *(int**)((char*)self + 324);
            int mode = 0;
            int* use = slot[1];
            int isNull = ptr == 0;
            if (!isNull) mode = *use;
            if (mode != 64) {
                int next;
                next = 0;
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
                float b0 = out->M[1][0];
                float shear = s * *amount;
                vector3 offset;
                // One pointer per component, each used once: combine folds each
                // address back to a stack offset, but CSE does not forward the
                // stored values, so x, y and z stay real loads. Reload turns y and
                // z into fmr; x lands in f13 (the register that stored it) and
                // reload_cse deletes it. Its load still shifts local-alloc.
                const vector3* p = &offset;
                const float* q = &offset.Y;
                const float* w = &offset.Z;
                do {
                    do {
                        offset.Y = shear;
                        offset.Z = zero;
                        do {} while (0);
                        offset.X = zero;
                    } while (0);
                    float y = p->Y;
                    float x = w[-2];
                    // M12 is loaded after the barrier; c0 = M10*y stays a
                    // separate fmuls because combine folds M00*x (computed first).
                    float b2 = out->M[1][2];
                    float b3 = out->M[1][3];
                    float b1 = out->M[1][1];
                    float f11 = out->M[0][0] * x + b0 * y;
                    float z = q[1];
                    float f6 = out->M[0][1] * x + b1 * y;
                    float f5 = out->M[0][2] * x + b2 * y;
                    float f4 = out->M[0][3] * x + b3 * y;
                    float f10 = out->M[2][0] * z + f11;
                    float f9  = out->M[2][1] * z + f6;
                    float f8  = out->M[2][2] * z + f5;
                    float f7  = out->M[2][3] * z + f4;
                    out->M[3][0] += f10;
                    out->M[3][1] += f9;
                    out->M[3][2] += f8;
                    out->M[3][3] += f7;
                } while (0);
            }
        }
        return out;
    }
}
