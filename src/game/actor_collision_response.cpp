// Vexx (GJXP51): actor_collision_response
// Range: 0x800BA00C - 0x800C23E4 (33752 bytes, 42 functions). An empty body is a stub: that function is not written yet.
#include "game/actor_hierarchy_behavior_decls.hpp"

extern "C" {
// 0x800BA00C (340 bytes): fn_800BA00C
void fn_800BA00C() {
}
}

extern "C" {
extern const float lbl_8026758C, lbl_80267590, lbl_80267594;

// 0x800BA160 (100 bytes): fn_800BA160
// Scales a vector by 1/s. A non-positive s zeroes the result.
void fn_800BA160(vector3* out, const vector3* v, float s, float t) {
    if (s <= lbl_8026758C) {
        float zero = lbl_80267590;
        out->z = zero;
        out->y = zero;
        out->x = zero;
    } else {
        out->x = v->x / s;
        out->z = v->z / s;
        out->y = t * s * lbl_80267594 + v->y / s;
    }
}
}

extern "C" {
// 0x800BA1C4 (272 bytes): __ct__6CActorFv
void __ct__6CActorFv() {
}
}

extern "C" {
// 0x800BA2D4 (332 bytes): __ct__6CActorFPCcPCcPCc
void __ct__6CActorFPCcPCcPCc() {
}
}

extern "C" {
// 0x800BA420 (620 bytes): Initialize__6CActorFv
void Initialize__6CActorFv() {
}
}

extern "C" {
// 0x800BA68C (748 bytes): __dt__6CActorFv
void __dt__6CActorFv() {
}
}

extern "C" {
// 0x800BA978 (256 bytes): fn_800BA978
void fn_800BA978() {
}
}

extern "C" {
// 0x800BAA78 (624 bytes): fn_800BAA78
void fn_800BAA78() {
}
}

extern "C" {
// 0x800BACE8 (2876 bytes): fn_800BACE8
void fn_800BACE8() {
}
}

extern "C" {
// 0x800BB824 (832 bytes): fn_800BB824
void fn_800BB824() {
}
}

extern "C" {
// 0x800BBB64 (388 bytes): WorldPosition__6CActorCFRC7vector3
void WorldPosition__6CActorCFRC7vector3() {
}
}

extern "C" {
// 0x800BBCE8 (508 bytes): UnscaledWorldPosition__6CActorCFRC7vector3
void UnscaledWorldPosition__6CActorCFRC7vector3() {
}
}

extern "C" {
// 0x800BBEE4 (436 bytes): UnscaledWorldDirection__6CActorCFRC7vector3
void UnscaledWorldDirection__6CActorCFRC7vector3() {
}
}

extern "C" {
// 0x800BC098 (316 bytes): GetWorldPosition__6CActorCFR7vector3
void GetWorldPosition__6CActorCFR7vector3() {
}
}

extern "C" {
// 0x800BC1D4 (300 bytes): WorldDirection__6CActorCFRC7vector3
void WorldDirection__6CActorCFRC7vector3() {
}
}

extern "C" {
// 0x800BC300 (388 bytes): LocalPosition__6CActorCFRC7vector3
void LocalPosition__6CActorCFRC7vector3() {
}
}

extern "C" {
// 0x800BC484 (448 bytes): UnscaledLocalPosition__6CActorCFRC7vector3
void UnscaledLocalPosition__6CActorCFRC7vector3() {
}
}

extern "C" {
// 0x800BC644 (300 bytes): LocalDirection__6CActorCFRC7vector3
void LocalDirection__6CActorCFRC7vector3() {
}
}

extern "C" {
// 0x800BC770 (372 bytes): UnscaledLocalDirection__6CActorCFRC7vector3
void UnscaledLocalDirection__6CActorCFRC7vector3() {
}
}

extern "C" {
// 0x800BC8E4 (360 bytes): fn_800BC8E4
void fn_800BC8E4() {
}
}

extern "C" {
// 0x800BCA4C (688 bytes): fn_800BCA4C
void fn_800BCA4C() {
}
}

extern "C" {
// 0x800BCCFC (228 bytes): fn_800BCCFC
void fn_800BCCFC() {
}
}

extern "C" {
// 0x800BCDE0 (2552 bytes): Setup__6CActorFv
void Setup__6CActorFv() {
}
}

extern "C" {
// 0x800BD7D8 (496 bytes): fn_800BD7D8
void fn_800BD7D8() {
}
}

extern "C" {
// 0x800BD9C8 (6396 bytes): Update__6CActorFf
void Update__6CActorFf() {
}
}

extern "C" {
// 0x800BF2C4 (300 bytes): SetupUpdateFunctions__6CActorFv
void SetupUpdateFunctions__6CActorFv() {
}
}

extern "C" {
// 0x800BF3F0 (304 bytes): fn_800BF3F0
void fn_800BF3F0() {
}
}

extern "C" {
// 0x800BF520 (368 bytes): fn_800BF520
void fn_800BF520() {
}
}

extern "C" {
// 0x800BF690 (240 bytes): fn_800BF690
void fn_800BF690() {
}
}

extern "C" {
// 0x800BF780 (180 bytes): ApplyPlatformSag__6CActorFR6CActorf
void ApplyPlatformSag__6CActorFR6CActorf() {
}
}

extern "C" {
// 0x800BF834 (1732 bytes): UpdateBasicPhysics__6CActorFR6CActorf
void UpdateBasicPhysics__6CActorFR6CActorf() {
}
}

extern "C" {
// 0x800BFEF8 (476 bytes): fn_800BFEF8
void fn_800BFEF8() {
}
}

extern "C" {
// 0x800C00D4 (232 bytes): fn_800C00D4
void fn_800C00D4() {
}
}

extern "C" {
// 0x800C01BC (216 bytes): fn_800C01BC
void fn_800C01BC() {
}
}

extern "C" {
// 0x800C0294 (336 bytes): fn_800C0294
void fn_800C0294() {
}
}

extern "C" {
// 0x800C03E4 (2444 bytes): HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse
void HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse() {
}
}

extern "C" {
// 0x800C0D70 (788 bytes): fn_800C0D70
void fn_800C0D70() {
}
}

extern "C" {
// 0x800C1084 (276 bytes): XAxisInWorld__6CActorCFv
void XAxisInWorld__6CActorCFv() {
}
}

extern "C" {
// 0x800C1198 (276 bytes): YAxisInWorld__6CActorCFv
void YAxisInWorld__6CActorCFv() {
}
}

extern "C" {
// 0x800C12AC (276 bytes): ZAxisInWorld__6CActorCFv
void ZAxisInWorld__6CActorCFv() {
}
}

extern "C" {
// 0x800C13C0 (1832 bytes): fn_800C13C0
void fn_800C13C0() {
}
}

extern "C" {
// 0x800C1AE8 (2300 bytes): fn_800C1AE8
void fn_800C1AE8() {
}
}

