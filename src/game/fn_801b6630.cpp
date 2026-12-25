struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80282114; // 1.39626f (80 deg)
extern const float lbl_80282118; // 0.523599f (30 deg)
extern const float lbl_8028211C; // 100.0f
extern const float lbl_80282120; // 0.0f
extern const float lbl_80282124; // 1e-25f
extern const float lbl_80282128; // -1.39626f (-80 deg)
extern const float lbl_8028212C; // -0.523599f (-30 deg)

void* Player__6CLevelCFi(void* level, int index);
float x_1oversqrt__Ff(float x);
float x_frand__Fff(float lo, float hi);
void x_sincos__FfRfRf(float angle, float& s, float& c);
void Set__Q210CGeneralAi7CTargetFRC7vector3(void* sub, const Vec3* vec);

void EnterFlankMode__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFv(char* self) {
    char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    const float* pZero = &lbl_80282120;
    const float* epsilon = &lbl_80282124;
    const float* mag = &lbl_8028211C;
    // Taking the upper bound address here keeps the scale products in retail FPR order.
    const float* hi = &lbl_80282114;
    (void)hi;
    Vec3 dir;
    Vec3* d = &dir;
    dir = *(const Vec3*)(player + 0x48);
    float zero = *pZero;
    dir.x -= *(float*)(self + 0x48);
    d->y = zero;
    d->z -= *(float*)(self + 0x50);

    float sq = dir.x * dir.x + d->z * d->z;
    bool ok = (sq >= *epsilon);
    if (ok) {
        float inv = x_1oversqrt__Ff(sq);
        float nx = dir.x * inv;
        float nz = d->z * inv;
        dir.x = nx;
        d->z = nz;
    }

    float scale = *mag;
    float dx = dir.x;
    float dy = d->y;
    float dz = d->z;
    dx *= scale;
    dy *= scale;
    dz *= scale;
    dir.x = dx;
    d->y = dy;
    d->z = dz;

    float temp;
    float ang = x_frand__Fff(lbl_80282128, lbl_80282114);
    if (ang > lbl_8028212C && ang < lbl_80282118) {
        if (ang < zero) {
            temp = lbl_8028212C;
            ang = temp;
        } else {
            ang = lbl_80282118;
        }
    }

    temp = ang;
    struct { float s, c, pad[2]; } trig;
    x_sincos__FfRfRf(temp, trig.s, trig.c);

    float s = trig.s, c = trig.c;
    Vec3* d2 = &dir;
    float x = dir.x, z = d2->z;
    float rx = c * x + s * z;
    float rz = c * z - s * x;
    d2->z = rz;
    *(volatile float*)&dir.x = rx;

    const Vec3* pos = (const Vec3*)(self + 0x48);
    float ax = *(float*)(self + 0x48);
    float ay = pos->y;
    float az = pos->z;
    float px = rx + ax;
    float py = d2->y + ay;
    float pz = ((volatile Vec3*)d2)->z + az;
    ((volatile Vec3*)d2)->z = pz;
    *(volatile float*)&dir.x = px;
    ((volatile Vec3*)d2)->y = py;
    Set__Q210CGeneralAi7CTargetFRC7vector3(self + 0x53C, &dir);
    Set__Q210CGeneralAi7CTargetFRC7vector3(self + 0x558, &dir);
    *(unsigned char*)(self + 0x3AF) = 0;
}
}
