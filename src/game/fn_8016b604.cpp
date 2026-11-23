struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A04C;
extern const float lbl_8027A050;
extern const float lbl_8027A054;
extern const float lbl_8027A058;
float x_sqrt__Ff(float);

static inline bool HasTarget(const void* p) {
    return p != 0;
}

float fn_8016B604(const char* self) {
    const char* target = *(const char* const*)(self + 0x288);
    if (HasTarget(target)) {
        return *(const float*)(target + 0x2A0);
    }

    Vec3 v;
    volatile char pad[4];
    Vec3* pv = &v;
    float zero = lbl_8027A04C;
    v.x = *(const float*)(self + 1444);
    v.y = *(const float*)(self + 1448);
    v.z = zero;

    float len = x_sqrt__Ff(v.x * v.x + pv->y * pv->y + pv->z * pv->z);
    const float min_val = lbl_8027A050;
    if (len < min_val) {
        return zero;
    }
    if (len > lbl_8027A054) {
        len = lbl_8027A054;
    }
    return (len - min_val) * lbl_8027A058;
}
}
