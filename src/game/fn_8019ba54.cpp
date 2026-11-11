// Vexx (GJXP51) - Span Area 1: fn_8019ba54
// Address: 0x8019BA54 - 0x8019BB04 (size 0xB0)
// Symbol: fn_8019BA54 (fn_8019BA54)



#include "game/view.hpp"

extern "C" {
extern const float lbl_8027D588;
extern const float lbl_8027D58C;

void fn_8019BA54(void *self, const vector3 *position) {
    void *reference = *(void **)((char *)self + 0x268);
    vector3 *direction = (vector3 *)((char *)self + 0x288);

    direction->X = position->X - *(float *)((char *)reference + 0x48);
    direction->Y = lbl_8027D588;
    direction->Z = position->Z - *(float *)((char *)reference + 0x50);

    float lengthSquared = direction->X * direction->X;
    lengthSquared += direction->Y * direction->Y;
    lengthSquared += direction->Z * direction->Z;
    if (!(lengthSquared < lbl_8027D58C)) {
        float inverseLength = x_1oversqrt(lengthSquared);
        direction->X *= inverseLength;
        direction->Y *= inverseLength;
        direction->Z *= inverseLength;
    }
}
}
