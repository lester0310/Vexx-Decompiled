// Vexx (GJXP51) - Span Area 1: cjinxedcamera_addfollowadditionalmovement
// Address: 0x801AC65C - 0x801AC6D0 (size 0x74)
// Symbol: CJinxedCamera::AddFollowAdditionalMovement (AddFollowAdditionalMovement)

extern "C" {
void* fn_801ACA04(void* self);

void AddFollowAdditionalMovement(void* self, const float* delta) {
    if (fn_801ACA04(self) != 0) {
        float* v = (float*)((char*)fn_801ACA04(self) + 0x700);
        v[0] += delta[0];
        v[1] += delta[1];
        v[2] += delta[2];
    }
}
}
