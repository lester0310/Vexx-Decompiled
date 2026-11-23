extern "C" {
extern const double lbl_8027CEB8;
extern const float lbl_8027CEC0;
extern const float lbl_8027CEC4;
extern const double lbl_8027CEC8;
extern const double lbl_8027CED0;

double fn_801357B8(double* outInt, float val);

float fn_801976A0(const char* self, float t) {
    double intpart = lbl_8027CEB8;
    double frac = fn_801357B8(&intpart, t * lbl_8027CEC0);
    if (t < lbl_8027CEC4 || intpart >= lbl_8027CEC8) {
        return *(const float*)(self + 0x7B8);
    }

    const float* table = (const float*)(self + 0x744);
    int i0 = (int)intpart;
    int i1 = (int)(intpart + lbl_8027CED0);
    float a = table[i0];
    float b = table[i1];
    float f = (float)frac;
    return a + (b - a) * f;
}
}
