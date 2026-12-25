#include "game/player.hpp"

extern "C" {
extern const float lbl_8027BFBC;
extern const float lbl_8027BFC0;
extern const float lbl_8027BFC4;
extern const float lbl_8027BFC8;
extern const float lbl_8027BFCC;
extern const float lbl_8027BFD0;
extern const float lbl_8027BFD4;

}

float CPlayerObject::DesiredLookAtYCoordinateOffset(float value) const {
    const float* base = &lbl_8027BFC4;
    float delta;
    float fraction = lbl_8027BFBC;
    float result = lbl_8027BFBC;
    float scale = lbl_8027BFBC;
    CActorMode* state = m_mode.Get();
    int mode = state ? state->m_current : 0;
    if (mode == 56) {
        result = lbl_8027BFC0;
    } else {
        if (value > lbl_8027BFBC) {
            if (value > lbl_8027BFC8) {
                scale = lbl_8027BFCC;
                delta = value - lbl_8027BFC8;
                fraction = delta / lbl_8027BFC8;
                result = scale <= fraction ? scale : fraction;
                fraction = result;
            }
        } else if (value < lbl_8027BFD0) {
            scale = lbl_8027BFD4;
            delta = value - lbl_8027BFD0;
            float neg = -lbl_8027BFD0;
            float span = *base - neg;
            if (delta < lbl_8027BFBC)
                delta = -delta;
            fraction = delta / span;
            result = lbl_8027BFCC <= fraction ? lbl_8027BFCC : fraction;
            fraction = result;
        }
        result = scale * fraction;
    }
    return result;
}
