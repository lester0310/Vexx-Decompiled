struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const double lbl_8027A7A0; // 0.0
extern const float lbl_8027A7A8;  // 29.0f
extern const float lbl_8027A7AC;  // 0.0f
extern const double lbl_8027A7B0; // 29.0
extern const double lbl_8027A7B8; // 1.0

double fn_801357B8(double* outInt, double val);

Vec3 GetLiftActorPositionForTime__13CPlayerObjectFf(const char* self, float t) {
    Vec3 result, a, b, d;
    float scaled = t * lbl_8027A7A8;
    struct { double value, unused; } parts;
    parts.value = lbl_8027A7A0;
    double frac = fn_801357B8(&parts.value, scaled);
    if (t < lbl_8027A7AC || parts.value >= lbl_8027A7B0) {
        result = *(const Vec3*)(self + 0x738);
    } else {
        float f = (float)frac;
        a = *(const Vec3*)(self + (int)parts.value * 12 + 1500);
        b = *(const Vec3*)(self + (int)(parts.value + lbl_8027A7B8) * 12 + 1500);
        d = b;
        d.x = (d.x - a.x) * f;
        d.y = (d.y - a.y) * f;
        d.z = (d.z - a.z) * f;
        a.x += d.x;
        a.y += d.y;
        a.z += d.z;
        result = a;
    }
    return result;
}
}
