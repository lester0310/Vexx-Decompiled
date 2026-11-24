struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const double lbl_8027A7A0; // 0.0
extern const float lbl_8027A7A8;  // 29.0f
extern const float lbl_8027A7AC;  // 0.0f
extern const double lbl_8027A7B0; // 29.0
extern const double lbl_8027A7B8; // 1.0

double fn_801357B8(double* outInt, float val);

Vec3 fn_8017F180(const char* self, float t) {
    double intpart = lbl_8027A7A0;
    double frac = fn_801357B8(&intpart, t * lbl_8027A7A8);
    if (t < lbl_8027A7AC || intpart >= lbl_8027A7B0) {
        return *(const Vec3*)(self + 0x738);
    }

    const Vec3* table = (const Vec3*)(self + 0x5DC);
    float f = (float)frac;
    Vec3 a = table[(int)intpart];
    Vec3 b = table[(int)(intpart + lbl_8027A7B8)];
    Vec3 d = b;
    d.x = (d.x - a.x) * f;
    d.y = (d.y - a.y) * f;
    d.z = (d.z - a.z) * f;
    a.x += d.x;
    a.y += d.y;
    a.z += d.z;
    return a;
}
}
