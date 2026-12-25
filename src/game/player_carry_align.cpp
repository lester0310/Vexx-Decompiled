// Vexx (GJXP51) - player_carry_align
// Address: 0x801847CC - 0x80184B88 (size 0x3BC)
// Symbol: InitializeBoneOverrides__13CPlayerObjectFv
//
// Player setup: registers the action handlers and the limits for bending the upper body.
// Owns .rodata 0x8027C1DC-0x8027C200, so those float constants must stay literals.
// Compiled with -mps-float. Member names are descriptive.

#include "game/player.hpp"

typedef void (*ActionHandler)(CPlayerObject*);

struct CPlayerClimb {
    char pad0[9708];
    int m_climberCount; // 9708

    void Setup(CPlayerObject* player);
    void SetClimberCount(int count);
};

extern "C" {
void fn_800D62B8(CPlayerObject*, int action, ActionHandler handler, CPlayerObject* owner, int); // register
void InitializeClimbAnimationHandPositionsSlotsForIK__12CPlayerClimbFv(CPlayerClimb*); // apply the climber count
float x_ModAngle2__Ff(float);

// Defined in player_interact_switch.cpp.
extern const float lbl_8027C200; // 20 degrees
extern const float lbl_8027C204; // -20 degrees
extern const float lbl_8027C208; // 1.0f
}

static inline void Zero(vector3& v) { v.Set(0.0f, 0.0f, 0.0f); }

inline void CPlayerClimb::SetClimberCount(int count) {
    m_climberCount = count;
    InitializeClimbAnimationHandPositionsSlotsForIK__12CPlayerClimbFv(this);
}

// Sets up the carry, climb and pole actions of the player.
void CPlayerObject::InitializeBoneOverrides() {
    reinterpret_cast<CPlayerClimb*>(m_climb)[0].Setup(this);
    m_interests.m_isActive = 1;
    AddPublicSetting(static_cast<CActor::PublicSettingType>(0x2000000));
    m_hasAutoTarget = 0;
    m_autoTarget = vector3(0.0f, 0.0f, 0.0f);

    fn_800D62B8(this, 4, reinterpret_cast<ActionHandler>(&CPlayerObject::HeadTrackCallBack), this, 0);
    fn_800D62B8(this, 3, reinterpret_cast<ActionHandler>(&CPlayerObject::HeadTrackCallBack), this, 0);
    fn_800D62B8(this, 2, reinterpret_cast<ActionHandler>(&CPlayerObject::HeadTrackCallBack), this, 0);
    fn_800D62B8(this, 9, reinterpret_cast<ActionHandler>(&CPlayerObject::IdentityBoneCallBack), this, 0);
    fn_800D62B8(this, 10, reinterpret_cast<ActionHandler>(&CPlayerObject::IdentityBoneCallBack), this, 0);
    fn_800D62B8(this, 29, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingLeftHandBoneCallBack), this, 0);
    fn_800D62B8(this, 30, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingLeftHandBoneCallBack), this, 0);
    fn_800D62B8(this, 31, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingLeftHandBoneCallBack), this, 0);
    fn_800D62B8(this, 32, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingLeftHandBoneCallBack), this, 0);
    fn_800D62B8(this, 16, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingRightHandBoneCallBack), this, 0);
    fn_800D62B8(this, 17, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingRightHandBoneCallBack), this, 0);
    fn_800D62B8(this, 18, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingRightHandBoneCallBack), this, 0);
    fn_800D62B8(this, 19, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingRightHandBoneCallBack), this, 0);
    fn_800D62B8(this, 49, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingLegsBoneCallBack), this, 0);
    fn_800D62B8(this, 45, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingLegsBoneCallBack), this, 0);
    fn_800D62B8(this, 51, reinterpret_cast<ActionHandler>(&CPlayerObject::FootTrackingBoneCallBack), this, 0);
    fn_800D62B8(this, 47, reinterpret_cast<ActionHandler>(&CPlayerObject::FootTrackingBoneCallBack), this, 0);
    fn_800D62B8(this, 0, reinterpret_cast<ActionHandler>(&CPlayerObject::LeaningRootBoneCallBack), this, 0);
    fn_800D62B8(this, 1, reinterpret_cast<ActionHandler>(&CPlayerObject::LeaningSpineBoneCallBack), this, 0);

    for (int i = 0; i < 4; i++) {
        Zero(m_bones[i].m_angles);
    }
    m_headLimits.m_max.x = x_ModAngle2__Ff(1.3962634f);
    m_headLimits.m_max.y = x_ModAngle2__Ff(1.0471976f);
    m_headLimits.m_min.x = x_ModAngle2__Ff(-0.5235988f);
    m_headLimits.m_min.y = x_ModAngle2__Ff(-1.0471976f);
    m_bones[0].m_max.Set(1.2217305f, 0.5235988f, 0.0f);
    m_bones[0].m_min.Set(-0.87266463f, -0.5235988f, 0.0f);
    m_bones[1].m_max.Set(1.0471976f, 0.5235988f, 0.0f);
    m_bones[1].m_min.Set(-0.6981317f, -0.5235988f, 0.0f);
    m_bones[2].m_max.Set(lbl_8027C200, 0.5235988f, 0.0f);
    m_bones[2].m_min.Set(lbl_8027C204, -0.5235988f, 0.0f);

    reinterpret_cast<CPlayerClimb*>(m_climb)[0].SetClimberCount(5);
    unknown14424.Set(0.0f, lbl_8027C208, 0.0f);
    unknown14436 = 0.0f;
    unknown14440 = 0.0f;
    Zero(unknown14444);
    unknown14456 = 0.0f;
}
