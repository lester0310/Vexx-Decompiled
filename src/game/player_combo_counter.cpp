
extern "C" {
extern const float lbl_8027BFBC;
extern const float lbl_8027BFC0;
extern const float lbl_8027BFC4;
extern const float lbl_8027BFC8;
extern const float lbl_8027BFCC;
extern const float lbl_8027BFD0;
extern const float lbl_8027BFD4;

float fn_80181F74(char* self, float f1) {
    char* r11 = *(char**)(self + 324);
    int r0 = 0;
    if (r11 != 0) {
        r0 = *(int*)r11;
    }
    if (r0 == 56) {
        return lbl_8027BFC0;
    }
    if (f1 > lbl_8027BFBC) {
        if (f1 > lbl_8027BFC8) {
            float diff = (f1 - lbl_8027BFC8) / lbl_8027BFC8;
            if (diff > lbl_8027BFCC) {
                diff = lbl_8027BFCC;
            }
            return lbl_8027BFBC * diff;
        }
        return lbl_8027BFBC * lbl_8027BFBC;
    } else {
        if (f1 < lbl_8027BFD0) {
            float d = (f1 - lbl_8027BFD0);
            if (d < lbl_8027BFBC) {
                d = -d;
            }
            float denom = lbl_8027BFC4 - (-lbl_8027BFD0);
            float diff = d / denom;
            if (diff > lbl_8027BFCC) {
                diff = lbl_8027BFCC;
            }
            return lbl_8027BFD4 * diff;
        }
        return lbl_8027BFD4 * lbl_8027BFBC;
    }
}
}
