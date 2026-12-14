extern "C" {
extern const float lbl_8027BFBC;
extern const float lbl_8027BFC0;
extern const float lbl_8027BFC4;
extern const float lbl_8027BFC8;
extern const float lbl_8027BFCC;
extern const float lbl_8027BFD0;
extern const float lbl_8027BFD4;

float fn_80181F74(char* self, float value) {
    float fraction = lbl_8027BFBC;
    float result = lbl_8027BFBC;
    float scale = lbl_8027BFBC;
    int* state = *(int**)(self + 324);
    int mode = state ? *state : 0;
    if (mode == 56) {
        result = lbl_8027BFC0;
    } else {
        if (value > lbl_8027BFBC) {
            if (value > lbl_8027BFC8) {
                scale = lbl_8027BFCC;
                float delta = value - lbl_8027BFC8;
                fraction = delta / lbl_8027BFC8;
                result = scale <= fraction ? scale : fraction;
                fraction = result;
            }
        } else if (value < lbl_8027BFD0) {
            scale = lbl_8027BFD4;
            fraction = value - lbl_8027BFD0;
            float neg = -lbl_8027BFD0;
            float span = lbl_8027BFC4 - neg;
            if (fraction < lbl_8027BFBC)
                fraction = -fraction;
            fraction /= span;
            result = lbl_8027BFCC <= fraction ? lbl_8027BFCC : fraction;
            fraction = result;
        }
        result = scale * fraction;
    }
    return result;
}
}
