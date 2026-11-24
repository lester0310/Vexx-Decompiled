struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        y = f;
        z = f;
        x = f;
    }
};

extern "C" {
extern const float lbl_8027A518;
extern const float lbl_8027A51C;

float x_sqrt__Ff(float x);
float x_atan2__Fff(float x, float z);
void* fn_80197AB0(void* self);
float fn_80119EA8(void* target);
float x_ModAngle2__Ff(float angle);
void x_sincos__FfRfRf(float angle, float& s, float& c);

void fn_8017722C(char* self) {
    float zero = lbl_8027A51C;
    Vec3 v;
    v.x = *(float*)(self + 0x5A4);
    v.z = *(float*)(self + 0x5A8);
    v.y = zero;

    float len = x_sqrt__Ff(v.x * v.x + zero + v.z * v.z);
    if (len < lbl_8027A518) {
        *(float*)(self + 0x5A4) = zero;
        *(float*)(self + 0x5A8) = zero;
        ((Vec3*)(self + 0x5C0))->Zero(zero);
        *(float*)(self + 0x5D8) = zero;
        return;
    }

    Vec3* dir = (Vec3*)(self + 0x5C0);
    float inX = *(float*)(self + 0x5A4);
    float inZ = -*(float*)(self + 0x5A8);
    dir->y = zero;
    dir->z = inZ;
    dir->x = inX;
    *(float*)(self + 0x5D8) = -x_atan2__Fff(inX, dir->z);

    if (fn_80197AB0(self) != 0) {
        *(float*)(self + 0x5D8) += fn_80119EA8(fn_80197AB0(self));
    }
    *(float*)(self + 0x5D8) = x_ModAngle2__Ff(*(float*)(self + 0x5D8));

    dir->x = zero;
    dir->y = zero;
    dir->z = -len;

    if (*(int*)(self + 0xE20) != 0) {
        *(float*)(self + 0x5D8) = -*(float*)(self + 0x5D8);
    }

    float s, c;
    volatile char pad[12];
    x_sincos__FfRfRf(*(float*)(self + 0x5D8), s, c);

    float oldX = dir->x;
    float oldZ = dir->z;
    dir->x = c * oldX + s * oldZ;
    dir->z = c * oldZ - s * oldX;
}
}
