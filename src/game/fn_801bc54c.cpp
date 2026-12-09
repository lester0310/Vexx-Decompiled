struct Vec3 {
    float x, y, z;
    inline Vec3& operator-=(const Vec3& rhs) {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }
    inline Vec3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    inline float lenSq() const { return x * x + y * y + z * z; }
    inline Vec3& operator+=(const Vec3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

extern "C" {
extern int lbl_8031EB3C;
extern float lbl_8031EB38;
extern const float lbl_80282CAC; // 8.0f
extern const float lbl_80282CB0; // 0.0f
extern const float lbl_80282CB4; // 1e-25f

void* Player__6CLevelCFi(void* level, int index);
float x_1oversqrt__Ff(float x);

void fn_801BC54C(char* self) {
    if (lbl_8031EB3C == 0) {
        lbl_8031EB3C = 1;
        lbl_8031EB38 = lbl_80282CAC * lbl_80282CAC;
    }

    char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    char* target = *(char**)(*(char**)(self + 0x620) + 4);

    float dz = *(float*)(target + 0x50) - *(float*)(player + 0x50);
    float dx = *(float*)(target + 0x48) - *(float*)(player + 0x48);
    float distSq = dx * dx + dz * dz;

    float thr = lbl_8031EB38;
    if (distSq < thr) {
        Vec3 dir = *(Vec3*)(player + 0x48);
        Vec3 unused;
        dir -= *(Vec3*)(target + 0x48);
        dir.y = lbl_80282CB0;

        float lenSq = dir.lenSq();
        bool ok = (lenSq >= lbl_80282CB4);
        if (ok) {
            float inv = x_1oversqrt__Ff(lenSq);
            dir *= inv;
        }

        float factor = (thr - distSq) / thr;
        dir *= factor;

        *(Vec3*)(player + 0x11C) += dir;
    }
}
}
