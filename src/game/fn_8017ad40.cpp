struct Vec3 {
    float x, y, z;
    inline Vec3& operator-=(const Vec3& rhs) {
        // Cache rhs.y/rhs.z before storing to this: removes the alias
        // dependency so both loads issue before the x store (retail order).
        float oy = rhs.y;
        float oz = rhs.z;
        x -= rhs.x;
        y -= oy;
        z -= oz;
        return *this;
    }
    inline Vec3& operator+=(const Vec3& rhs) {
        // Cache rhs.y/rhs.z before storing to this: removes the alias
        // dependency so both loads issue before the x store (retail order).
        float oy = rhs.y;
        float oz = rhs.z;
        x += rhs.x;
        y += oy;
        z += oz;
        return *this;
    }
};

extern "C" {
extern const float lbl_8027A66C;
extern const float lbl_8027A670;
float x_sqrt__Ff(float x);

void HandleFeetHangingOverEdge__13CPlayerObjectFRC10CCollision(char* self, const char* col) {
    int mode = 0;
    int* pMode = *(int**)(self + 0x144);
    if (pMode != 0)
        mode = *pMode;

    switch (mode) {
    case 1:
    case 109:
    case 112: {
        Vec3 v = *(const Vec3*)(col + 0x18);
        Vec3* pv = &v;
        float zero = lbl_8027A66C;
        float targetLen = lbl_8027A670;
        *pv -= *(const Vec3*)(self + 0x48);
        v.y = zero;
        v.x = -v.x;
        pv->y = -pv->y;
        pv->z = -pv->z;

        float len = x_sqrt__Ff(pv->x * pv->x + pv->y * pv->y + pv->z * pv->z);
        if (len > zero) {
            len = targetLen / len;
        } else {
            len = zero;
        }
        pv->x *= len;
        pv->y *= len;
        pv->z *= len;
        *(Vec3*)(self + 0x11C) += v;
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
}
}
