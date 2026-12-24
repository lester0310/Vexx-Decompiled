// Span 3: 0x800BA00C - 0x800D221C
#include "actor_behavior.hpp"

struct vector3 { float x; float y; float z; };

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

extern "C" {
// 0x800C23E4 (1976 bytes): fn_800C23E4
void fn_800C23E4() {
}
}

extern "C" {
// 0x800C2B9C (196 bytes): fn_800C2B9C
void fn_800C2B9C() {
}
}

extern "C" {
// 0x800C2C60 (300 bytes): fn_800C2C60
void fn_800C2C60() {
}
}

extern "C" {
// 0x800C2D8C (188 bytes): fn_800C2D8C
void fn_800C2D8C() {
}
}

extern "C" {
// 0x800C2E48 (236 bytes): UseGroundInfo__6CActorFi
void UseGroundInfo__6CActorFi() {
}
}

extern "C" {
// 0x800C2F34 (388 bytes): fn_800C2F34
void fn_800C2F34() {
}
}

extern "C" {
// 0x800C30B8 (3476 bytes): MoveWithStepping__6CActorFR18CCollisionSubspace
void MoveWithStepping__6CActorFR18CCollisionSubspace() {
}
}

extern "C" {
// 0x800C3E4C (1756 bytes): MoveWithoutStepping__6CActorFR18CCollisionSubspace
void MoveWithoutStepping__6CActorFR18CCollisionSubspace() {
}
}

extern "C" {
// 0x800C4528 (300 bytes): Move__6CActorFR18CCollisionSubspace
void Move__6CActorFR18CCollisionSubspace() {
}
}

extern "C" {
// 0x800C4654 (2408 bytes): Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace
void Move__6CActorFRC7vector3R10CCollisionR18CCollisionResponseP18CCollisionSubspace() {
}
}

extern "C" {
// 0x800C4FBC (600 bytes): GetShoved__6CActorFRC7vector3P6CActorPC7vector3
void GetShoved__6CActorFRC7vector3P6CActorPC7vector3() {
}
}

extern "C" {
// 0x800C5214 (6652 bytes): Turn__6CActorFPC10quaternionPC7radian3P18CCollisionSubspaceiP10CCollisionPi
void Turn__6CActorFPC10quaternionPC7radian3P18CCollisionSubspaceiP10CCollisionPi() {
}
}

extern "C" {
// 0x800C6C10 (1472 bytes): Scale__6CActorFRC7vector3iP10CCollision
void Scale__6CActorFRC7vector3iP10CCollision() {
}
}

extern "C" {
// 0x800C71D0 (1576 bytes): CheckForSpecialRegionConsiderations__6CActorFRC7vector3PCPC6CActorPCPC6CActor
void CheckForSpecialRegionConsiderations__6CActorFRC7vector3PCPC6CActorPCPC6CActor() {
}
}

extern "C" {
// 0x800C77F8 (532 bytes): fn_800C77F8
void fn_800C77F8() {
}
}

extern "C" {
// 0x800C7A0C (1200 bytes): fn_800C7A0C
void fn_800C7A0C() {
}
}

extern "C" {
// 0x800C7EBC (240 bytes): fn_800C7EBC
void fn_800C7EBC() {
}
}

extern "C" {
// 0x800C7FAC (384 bytes): SuppressParticles__6CActorFi
void SuppressParticles__6CActorFi() {
}
}

extern "C" {
// 0x800C812C (1284 bytes): fn_800C812C
void fn_800C812C() {
}
}

extern "C" {
// 0x800C8630 (860 bytes): fn_800C8630
void fn_800C8630() {
}
}

extern "C" {
// 0x800C898C (892 bytes): fn_800C898C
void fn_800C898C() {
}
}

extern "C" {
// 0x800C8D08 (544 bytes): fn_800C8D08
void fn_800C8D08() {
}
}

extern "C" {
// 0x800C8F28 (348 bytes): fn_800C8F28
void fn_800C8F28() {
}
}

extern "C" {
// 0x800C9084 (272 bytes): fn_800C9084
void fn_800C9084() {
}
}

// 0x800C9194 (6636 bytes): CActor::ParseProperty
void CActor::ParseProperty() {
}

extern "C" {
// 0x800CAB80 (1448 bytes): FindPartCollisionToActor__6CActorCFR10CCollisioniiiRC6CActorRC7vector3
void FindPartCollisionToActor__6CActorCFR10CCollisioniiiRC6CActorRC7vector3() {
}
}

extern "C" {
// 0x800CB128 (612 bytes): FindClosestBlockingPartCollisionToActor__6CActorCFR10CCollisionRC6CActorRC7vector3
void FindClosestBlockingPartCollisionToActor__6CActorCFR10CCollisionRC6CActorRC7vector3() {
}
}

extern "C" {
// 0x800CB38C (424 bytes): EndFollowingParticles__6CActorFv
void EndFollowingParticles__6CActorFv() {
}
}

extern "C" {
// 0x800CB534 (232 bytes): fn_800CB534
void fn_800CB534() {
}
}

extern "C" {
// 0x800CB61C (260 bytes): fn_800CB61C
void fn_800CB61C() {
}
}

extern "C" {
// 0x800CB720 (324 bytes): SetAnimationLinksList__6CActorFP19CAnimationLinksList
void SetAnimationLinksList__6CActorFP19CAnimationLinksList() {
}
}

extern "C" {
// 0x800CB864 (316 bytes): fn_800CB864
void fn_800CB864() {
}
}

extern "C" {
// 0x800CB9A0 (512 bytes): fn_800CB9A0
void fn_800CB9A0() {
}
}

extern "C" {
// 0x800CBBA0 (536 bytes): fn_800CBBA0
void fn_800CBBA0() {
}
}

extern "C" {
// 0x800CBDB8 (260 bytes): Release__6CActorFv
void Release__6CActorFv() {
}
}

extern "C" {
// 0x800CBEBC (280 bytes): fn_800CBEBC
void fn_800CBEBC() {
}
}

extern "C" {
// 0x800CBFD4 (232 bytes): fn_800CBFD4
void fn_800CBFD4() {
}
}

extern "C" {
// 0x800CC0BC (804 bytes): fn_800CC0BC
void fn_800CC0BC() {
}
}

extern "C" {
// 0x800CC3E0 (232 bytes): fn_800CC3E0
void fn_800CC3E0() {
}
}

extern "C" {
// 0x800CC4C8 (312 bytes): fn_800CC4C8
void fn_800CC4C8() {
}
}

extern "C" {
// 0x800CC600 (344 bytes): fn_800CC600
void fn_800CC600() {
}
}

extern "C" {
// 0x800CC758 (1008 bytes): fn_800CC758
void fn_800CC758() {
}
}

extern "C" {
// 0x800CCB48 (372 bytes): fn_800CCB48
void fn_800CCB48() {
}
}

extern "C" {
// 0x800CCCBC (260 bytes): fn_800CCCBC
void fn_800CCCBC() {
}
}

extern "C" {
// 0x800CCDC0 (240 bytes): fn_800CCDC0
void fn_800CCDC0() {
}
}

extern "C" {
// 0x800CCEB0 (220 bytes): fn_800CCEB0
void fn_800CCEB0() {
}
}

extern "C" {
// 0x800CCF8C (224 bytes): fn_800CCF8C
void fn_800CCF8C() {
}
}

extern "C" {
// 0x800CD06C (232 bytes): fn_800CD06C
void fn_800CD06C() {
}
}

extern "C" {
// 0x800CD154 (228 bytes): fn_800CD154
void fn_800CD154() {
}
}

extern "C" {
// 0x800CD238 (376 bytes): SetBehaviours__6CActorFv
void SetBehaviours__6CActorFv() {
}
}

extern "C" {
// 0x800CD3B0 (184 bytes): AddPassenger__6CActorFP6CActor
void AddPassenger__6CActorFP6CActor() {
}
}

extern "C" {
// 0x800CD468 (352 bytes): RemovePassenger__6CActorFP6CActor
void RemovePassenger__6CActorFP6CActor() {
}
}

extern "C" {
// 0x800CD5C8 (376 bytes): fn_800CD5C8
void fn_800CD5C8() {
}
}

extern "C" {
// 0x800CD740 (292 bytes): fn_800CD740
void fn_800CD740() {
}
}

extern "C" {
// 0x800CD864 (2632 bytes): SpawnParticle__6CActorFPCcQ26CActor24ParticleRelationshipTypeiiiiRC7vector3RC7radian3iUi
void SpawnParticle__6CActorFPCcQ26CActor24ParticleRelationshipTypeiiiiRC7vector3RC7radian3iUi() {
}
}

extern "C" {
// 0x800CE2AC (284 bytes): fn_800CE2AC
void fn_800CE2AC() {
}
}

extern "C" {
// 0x800CE3C8 (2304 bytes): GetHotPoint__6CActorCFiR7matrix4
void GetHotPoint__6CActorCFiR7matrix4() {
}
}

extern "C" {
// 0x800CECC8 (2280 bytes): GetCollisionHotPoint__6CActorCFiR7matrix4
void GetCollisionHotPoint__6CActorCFiR7matrix4() {
}
}

extern "C" {
// 0x800CF5B0 (424 bytes): CreateModeTableLookup__6CActorFv
void CreateModeTableLookup__6CActorFv() {
}
}

extern "C" {
// 0x800CF758 (436 bytes): fn_800CF758
void fn_800CF758() {
}
}

extern "C" {
// 0x800CF90C (268 bytes): fn_800CF90C
void fn_800CF90C() {
}
}

extern "C" {
// 0x800CFA18 (288 bytes): fn_800CFA18
void fn_800CFA18() {
}
}

extern "C" {
// 0x800CFB38 (428 bytes): fn_800CFB38
void fn_800CFB38() {
}
}

extern "C" {
// 0x800CFCE4 (968 bytes): fn_800CFCE4
void fn_800CFCE4() {
}
}

extern "C" {
// 0x800D00AC (272 bytes): fn_800D00AC
void fn_800D00AC() {
}
}

extern "C" {
// 0x800D01BC (200 bytes): fn_800D01BC
void fn_800D01BC() {
}
}

extern "C" {
// 0x800D0284 (204 bytes): fn_800D0284
void fn_800D0284() {
}
}

extern "C" {
// 0x800D0350 (260 bytes): fn_800D0350
void fn_800D0350() {
}
}

extern "C" {
// 0x800D0454 (284 bytes): fn_800D0454
void fn_800D0454() {
}
}

extern "C" {
// 0x800D0570 (392 bytes): fn_800D0570
void fn_800D0570() {
}
}

extern "C" {
// 0x800D06F8 (384 bytes): fn_800D06F8
void fn_800D06F8() {
}
}

extern "C" {
// 0x800D0878 (384 bytes): fn_800D0878
void fn_800D0878() {
}
}

extern "C" {
// 0x800D09F8 (344 bytes): fn_800D09F8
void fn_800D09F8() {
}
}

extern "C" {
// 0x800D0B50 (172 bytes): fn_800D0B50
void fn_800D0B50() {
}
}

extern "C" {
// 0x800D0BFC (268 bytes): SetUpdateGridPlacement__6CActorFv
void SetUpdateGridPlacement__6CActorFv() {
}
}

extern "C" {
// 0x800D0D08 (284 bytes): SetGridPlacements__6CActorFv
void SetGridPlacements__6CActorFv() {
}
}

extern "C" {
// 0x800D0E24 (580 bytes): fn_800D0E24
void fn_800D0E24() {
}
}

extern "C" {
// 0x800D1068 (252 bytes): SetCollides__6CActorFi
void SetCollides__6CActorFi() {
}
}

extern "C" {
// 0x800D1164 (148 bytes): RefreshWorldSphere__6CActorFv
void RefreshWorldSphere__6CActorFv() {
}
}

extern "C" {
// 0x800D11F8 (240 bytes): fn_800D11F8
void fn_800D11F8() {
}
}

extern "C" {
// 0x800D12E8 (348 bytes): fn_800D12E8
void fn_800D12E8() {
}
}

extern "C" {
// 0x800D1444 (496 bytes): fn_800D1444
void fn_800D1444() {
}
}

extern "C" {
// 0x800D1634 (300 bytes): fn_800D1634
void fn_800D1634() {
}
}

extern "C" {
// 0x800D1760 (320 bytes): AddTimers__6CActorFv
void AddTimers__6CActorFv() {
}
}

extern "C" {
// 0x800D18A0 (344 bytes): fn_800D18A0
void fn_800D18A0() {
}
}

extern "C" {
// 0x800D19F8 (296 bytes): fn_800D19F8
void fn_800D19F8() {
}
}

extern "C" {
// 0x800D1B20 (264 bytes): SetActorTypeInfo__6CActorFPC14CActorTypeInfo
void SetActorTypeInfo__6CActorFPC14CActorTypeInfo() {
}
}

extern "C" {
// 0x800D1C28 (476 bytes): fn_800D1C28
void fn_800D1C28() {
}
}

extern "C" {
// 0x800D1E04 (228 bytes): AddPublicSetting__6CActorFQ26CActor17PublicSettingType
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType() {
}
}

extern "C" {
// 0x800D1EE8 (228 bytes): fn_800D1EE8
void fn_800D1EE8() {
}
}

extern "C" {
// 0x800D1FCC (228 bytes): RemovePublicSetting__6CActorFQ26CActor17PublicSettingType
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType() {
}
}

extern "C" {
// 0x800D20B0 (364 bytes): fn_800D20B0
void fn_800D20B0() {
}
}
