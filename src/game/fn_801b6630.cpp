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
void fn_801D3550(void* sub, const Vec3* vec);

void fn_801B6630(char* self) {
    char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    Vec3 dir = *(const Vec3*)(player + 0x48);
    float zero = lbl_80282120;
    dir.x -= *(float*)(self + 0x48);
    dir.y = zero;
    dir.z -= *(float*)(self + 0x50);

    float sq = dir.z * dir.z + dir.x * dir.x;
    bool ok = (sq >= lbl_80282124);
    if (ok) {
        float inv = x_1oversqrt__Ff(sq);
        dir.x *= inv;
        dir.z *= inv;
    }

    float scale = lbl_8028211C;
    dir.x *= scale;
    dir.y *= scale;
    dir.z *= scale;

    float ang = x_frand__Fff(lbl_80282128, lbl_80282114);
    if (ang > lbl_8028212C && ang < lbl_80282118) {
        if (ang < zero) {
            ang = lbl_8028212C;
        } else {
            ang = lbl_80282118;
        }
    }

    float s, c;
    volatile char pad[4];
    x_sincos__FfRfRf(ang, s, c);

    float rx = c * dir.x + s * dir.z;
    float rz = c * dir.z - s * dir.x;
    dir.z = rz;
    dir.x = rx;

    const Vec3* pos = (const Vec3*)(self + 0x48);
    dir.x += pos->x;
    dir.y += pos->y;
    dir.z += pos->z;

    fn_801D3550(self + 0x53C, &dir);
    fn_801D3550(self + 0x558, &dir);
    *(unsigned char*)(self + 0x3AF) = 0;
}
}
