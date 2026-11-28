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

extern "C" {
    matrix4* fn_800C8F28(void*, matrix4*);
    float x_cos__Ff(float);
    float x_sin__Ff(float);
}

extern "C" {
matrix4* fn_8018F2D0(void* self, matrix4* out) {
    matrix4 mat;
    fn_800C8F28(self, &mat);
    *out = mat;

    float val = *(float*)((char*)self + 3484);
    if (val > 0.0f) {
        float period = *(float*)((char*)self + 820);
        float cosVal = x_cos__Ff(val / period * 6.2831855f);
        float base = *(float*)((char*)self + 816);
        float scale = (cosVal + 1.0f) * 0.5f * (1.0f - base) + base;
        vector3 scaleVec(1.0f, scale, 1.0f);

        out->M[0][0] *= scaleVec.X;
        out->M[0][1] *= scaleVec.X;
        out->M[0][2] *= scaleVec.X;
        out->M[0][3] *= scaleVec.X;

        out->M[1][0] *= scaleVec.Y;
        out->M[1][1] *= scaleVec.Y;
        out->M[1][2] *= scaleVec.Y;
        out->M[1][3] *= scaleVec.Y;

        out->M[2][0] *= scaleVec.Z;
        out->M[2][1] *= scaleVec.Z;
        out->M[2][2] *= scaleVec.Z;
        out->M[2][3] *= scaleVec.Z;
    } else {
        int* ptr = *(int**)((char*)self + 324);
        int state = ptr ? *ptr : 0;
        if (state == 64 || state == 63) {
            float angle = *(float*)((char*)self + 3240);
            float shear = x_sin__Ff(angle) * 0.08f;
            vector3 offset(0.0f, shear, 0.0f);

            float f11 = out->M[0][0] * offset.X + out->M[1][0] * offset.Y;
            float f6  = out->M[0][1] * offset.X + out->M[1][1] * offset.Y;
            float f5  = out->M[0][2] * offset.X + out->M[1][2] * offset.Y;
            float f4  = out->M[0][3] * offset.X + out->M[1][3] * offset.Y;

            float f10 = out->M[2][0] * offset.Z + f11;
            float f9  = out->M[2][1] * offset.Z + f6;
            float f8  = out->M[2][2] * offset.Z + f5;
            float f7  = out->M[2][3] * offset.Z + f4;

            out->M[3][0] += f10;
            out->M[3][1] += f9;
            out->M[3][2] += f8;
            out->M[3][3] += f7;
        }
    }
    return out;
}
}
