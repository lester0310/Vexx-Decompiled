// Vexx (GJXP51) - Span Area 1: fn_8019ba54
// Address: 0x8019BA54 - 0x8019BB04 (size 0xB0)
// Symbol: MoveTo__11CBaseVexxAIFRC7vector3 (MoveTo__11CBaseVexxAIFRC7vector3)



#include "game/view.hpp"

extern "C" {
extern const float lbl_8027D588;
extern const float lbl_8027D58C;

void MoveTo__11CBaseVexxAIFRC7vector3(void *self, const vector3 *position) {
    void *reference = *(void **)((char *)self + 0x268);
    vector3 *direction = (vector3 *)((char *)self + 0x288);

    float x=position->X-*(float*)((char*)reference+0x48);
    float z=position->Z-*(float*)((char*)reference+0x50);
    direction->X=x;direction->Y=lbl_8027D588; const float* threshold=&lbl_8027D58C; direction->Z=z;
    float lengthSquared=direction->Z*direction->Z+(direction->X*direction->X+direction->Y);
    bool normalize=lengthSquared >= *threshold;
    if (normalize) {
        float inverseLength = x_1oversqrt(lengthSquared);
        direction->X *= inverseLength;
        direction->Y *= inverseLength;
        direction->Z *= inverseLength;
    }
}
}
