
struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A510;
extern const float lbl_8027A514;

Vec3 FaceNormal__10CCollisionCFv(const void* col);

static inline bool HasFlag(const char* p, unsigned int mask) {
    return (*(const unsigned int*)(p + 0x34) & mask) != 0;
}

int fn_80176FF4(const char* self, const char* col) {
    int ret = 0;
    int ok = 0;
    unsigned int type = *(const unsigned int*)(col + 0x60);
    if (type >= 1 && type <= 2) {
        Vec3 normal = FaceNormal__10CCollisionCFv(col);
        if (normal.y > lbl_8027A510) {
            const char* obj = *(const char* const*)(col + 0x34);
            if (HasFlag(obj, 2) || HasFlag(obj, 0x100)) {
                ok = 1;
            }
        }
    }

    if (ok != 0) {
        Vec3 diff = *(const Vec3*)(col + 0x18);
        float zero = lbl_8027A510;
        diff.x -= *(const float*)(self + 0x48);
        diff.y = zero;
        diff.z -= *(const float*)(self + 0x50);
        if (diff.x * diff.x + zero + diff.z * diff.z < lbl_8027A514) {
            ret = 1;
        }
    }
    return ret;
}
}
