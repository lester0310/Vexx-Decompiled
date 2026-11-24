struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        y = f;
        z = f;
        x = f;
    }
    inline float Length() const;
    inline Vec3& operator+=(const Vec3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

static inline Vec3 operator*(const Vec3& v, float s) {
    Vec3 r;
    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    return r;
}

extern "C" {
extern float lbl_8027C4CC;
float x_sqrt__Ff(float x);
}

inline float Vec3::Length() const {
    return x_sqrt__Ff(y * y + x * x + z * z);
}

extern "C" void fn_8018F14C(char* self, float dt) {
    volatile char pad[24];
    float zero = lbl_8027C4CC;
    float timer = *(float*)(self + 0x814);
    if (timer <= zero)
        return;

    timer -= dt;
    *(float*)(self + 0x814) = timer;
    if (*(int*)(self + 0x818) != 0) {
        if (timer <= zero) {
            ((Vec3*)(self + 0x808))->Zero(zero);
            *(int*)(self + 0x818) = 0;
        } else {
            Vec3* v = (Vec3*)(self + 0x808);
            float newLen = v->Length() - *(float*)(self + 0x81C) * dt;
            float curLen = v->Length();
            if (curLen > zero) {
                curLen = newLen / curLen;
            } else {
                curLen = zero;
            }
            v->x *= curLen;
            v->y *= curLen;
            v->z *= curLen;
        }
    }

    if (*(float*)(self + 0x814) > lbl_8027C4CC) {
        Vec3 scaled = *(Vec3*)(self + 0x808) * dt;
        *(Vec3*)(self + 0x11C) += scaled;
    }
}
