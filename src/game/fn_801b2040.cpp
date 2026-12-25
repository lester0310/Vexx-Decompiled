struct Vec3 {
    float x, y, z;
    inline Vec3& operator-=(const Vec3& rhs) {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }
    inline Vec3& operator+=(const Vec3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

extern "C" {
extern const float lbl_80281A28; // 10000.0f
extern const float lbl_80281A2C; // 0.0f
extern float lbl_80281A30; // 1e-25f

void UseStep__6CActorFi(void* self, int arg);
void* Player__6CLevelCFi(void* level, int index);
float x_1oversqrt__Ff(float x);
void Set__Q210CGeneralAi7CTargetFRC7vector3(void* sub, const Vec3* vec);

static inline int HasPtr(const void* p) {
    int v = 1;
    if (p == 0)
        v = 0;
    return v;
}

void EnterAttackMode__Q26Bosses5CSumoFv(char* self) {
    UseStep__6CActorFi(self, 0);
    *(float*)(self + 0x388) = *(float*)(self + 0x5BC);

    char* mode = *(char**)(self + 0x144);
    int one = 1;
    if (HasPtr(mode)) {
        *(int*)(mode + 0x24) = one;
    }
    *(int*)(self + 0x630) = one;

    Vec3* dir = (Vec3*)(self + 0x5D8);
    const float* pk = &lbl_80281A28;
    char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    const Vec3* pos = (const Vec3*)(self + 0x48);
    *dir = *(const Vec3*)(player + 0x48);
    *dir -= *pos;
    *(float*)(self + 0x5DC) = lbl_80281A2C;

    float sq = dir->x * dir->x + dir->y * dir->y + dir->z * dir->z;
    bool ok = (sq >= lbl_80281A30);
    if (ok) {
        float inv = x_1oversqrt__Ff(sq);
        dir->x *= inv;
        dir->y *= inv;
        dir->z *= inv;
    }

    float scale = *pk;
    dir->x *= scale;
    dir->y *= scale;
    dir->z *= scale;
    *dir += *pos;

    Set__Q210CGeneralAi7CTargetFRC7vector3(self + 0x53C, dir);
    Set__Q210CGeneralAi7CTargetFRC7vector3(self + 0x558, dir);
}
}
