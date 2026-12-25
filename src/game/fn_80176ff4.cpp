inline void* operator new(unsigned int,void* p) {return p;}

struct Vec3 {
    float x, y, z;
 inline void subtract(const Vec3* other,float zero) {x-=other->x; z-=other->z; y=zero; }
};

struct WorkFrame { Vec3 normal; int pad0; Vec3 diff; int pad1; };
extern "C" {
extern const float lbl_8027A510;
extern const float lbl_8027A514;

Vec3 FaceNormal__10CCollisionCFv(const void* col);

static inline bool HasFlag(const char* p, unsigned int mask) {
    return (*(const unsigned int*)(p + 0x34) & mask) != 0;
}

int NonFootSphereHittingGround__13CPlayerObjectCFRC10CCollision(const char* self, const char* col) {
    WorkFrame frame;
    int ret = 0;
    int ok = 0;
    unsigned int type = *(const unsigned int*)(col + 0x60);
    if (type >= 1 && type <= 2) {
        new (&frame.normal) Vec3(FaceNormal__10CCollisionCFv(col));
        if (frame.normal.y > lbl_8027A510) {
            const char* obj = *(const char* const*)(col + 0x34);
            if (HasFlag(obj, 2) || HasFlag(obj, 0x100)) {
                ok = 1;
            }
        }
    }

    if (ok != 0) {
        new (&frame.diff) Vec3(*(const Vec3*)(col + 0x18));
        float zero = lbl_8027A510;
        frame.diff.subtract((const Vec3*)(self + 0x48),zero);
        if (frame.diff.x * frame.diff.x + zero + frame.diff.z * frame.diff.z < lbl_8027A514) {
            ret = 1;
        }
    }
    return ret;
}
}
