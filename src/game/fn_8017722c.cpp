struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        z = f;
        y = f;
        x = f;
    }
    inline void Set(float _x, float _y, float _z) {
        x = _x;
        z = _z;
        y = _y;
    }
};

extern "C" {
extern const float lbl_8027A518;
extern const float lbl_8027A51C;

float x_sqrt__Ff(float x);
float x_atan2__Fff(float x, float z);
void* GetJinxedCamera__13CPlayerObjectFv(void* self);
float InputRotationAdjust__18CThirdPersonCameraCFv(void* target);
float x_ModAngle2__Ff(float angle);
void x_sincos__FfRfRf(float angle, float& s, float& c);

void HandleJoystickMovementAxes__13CPlayerObjectFff(char* self) {
    float zero = lbl_8027A51C;
    Vec3 v;
    struct { float s, c; int pad[4]; } sc;
    float inZ0 = *(float*)(self + 0x5A8);
    v.Set(*(float*)(self + 0x5A4), zero, inZ0);
    const float& minLen = lbl_8027A518;
    float len = x_sqrt__Ff(v.x * v.x + zero + inZ0 * inZ0);
    if (len < minLen) {
        *(float*)(self + 0x5A4) = zero;
        *(float*)(self + 0x5A8) = zero;
        ((Vec3*)(self + 0x5C0))->Zero(zero);
        *(float*)(self + 0x5D8) = zero;
        return;
    }

    Vec3* dir = (Vec3*)(self + 0x5C0);
    float inX = *(float*)(self + 0x5A4);
    float inZ = -*(float*)(self + 0x5A8);
    *(float*)(self + 0x5C4) = zero;
    *(float*)(self + 0x5C8) = inZ;
    dir->x = inX;
    *(float*)(self + 0x5D8) = -x_atan2__Fff(inX, dir->z);

    if (GetJinxedCamera__13CPlayerObjectFv(self) != 0) {
        *(float*)(self + 0x5D8) += InputRotationAdjust__18CThirdPersonCameraCFv(GetJinxedCamera__13CPlayerObjectFv(self));
    }
    *(float*)(self + 0x5D8) = x_ModAngle2__Ff(*(float*)(self + 0x5D8));

    dir->x = zero;
    dir->y = zero;
    dir->z = -len;

    if (*(int*)(self + 0xE20) != 0) {
        *(float*)(self + 0x5D8) = -*(float*)(self + 0x5D8);
    }

    x_sincos__FfRfRf(*(float*)(self + 0x5D8), sc.s, sc.c);

    float oldX = dir->x;
    float oldZ = dir->z;
    dir->x = sc.c * oldX + sc.s * oldZ;
    dir->z = sc.c * oldZ - sc.s * oldX;
}
}
