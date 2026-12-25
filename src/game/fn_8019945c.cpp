struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027CFAC;
float x_sqrt__Ff(float);

void SetVelocityOverride__13CPlayerObjectFRC7vector3fi(char* self, Vec3* vec, int flag, float f) {
    *(float*)(self + 0x814) = f;
    Vec3* dst = (Vec3*)(self + 0x808);
    *dst = *vec;
    *(int*)(self + 0x818) = flag;
    if (flag != 0) {
        float x = dst->x;
        float y = dst->y;
        float z = dst->z;
        float len = x_sqrt__Ff(x * x + y * y + z * z);
        *(float*)(self + 0x81C) = len / *(float*)(self + 0x814);
    } else {
        *(float*)(self + 0x81C) = lbl_8027CFAC;
    }
}
}
