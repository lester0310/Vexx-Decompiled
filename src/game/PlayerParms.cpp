// Vexx (GJXP51) - the settings of the player and their default values
// The file name is from the PS2 build. Range: 0x80199674 - 0x8019A1C0 (2892 bytes, 23 functions). Built with -mps-float.
// Owns .rodata 0x8027D010-0x8027D340 and .bss 0x8031E39C-0x8031E740.
#include "game/player_parms.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8027CFC8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027CFF4[] = "OS HALTED in DebugHalt()\n";
}

extern "C" {
float x_sin__Ff(float);
extern float fPLAYER_MIN_WALL_SLOPE;  // the steepest slopes, as angles
extern float fPLAYER_MIN_GRAB_WALL_SLOPE;
}

struct vector2 {
    float x, y;
    vector2(float newX, float newY) : x(newX), y(newY) {}
};

// 0x80199674
CPlayerAttackParameters::CPlayerAttackParameters() {
    fFlareKickInitialYVelocity = 18.0f;
    fDashUCInitialForward = 35.0f;
    fDashUCInitialAccTime = 0.2f;
    fDashUCDecelTime = 0.1f;
    fSlash1NoCancelTime = 0.15f;
    fSlash2NoCancelTime = 0.15f;
    fSlash3NoCancelTime = 0.6f;
    fSlash2ToRegularSlash3Window = 0.45f;
    fSlash3AltNoCancelTime = 0.5f;
    fMaxTurnBetweenSlashes = 50.0f;
    unknown864 = 0.25f;
    fMaxYVelToCancelUppercut = 5.0f;
    unknown872 = 0.5f;
    fGroundBlastHorzVelocityScale = 0.98f;
    fGroundBlastYVelocityScale = 0.6f;
    unknown884 = 0.35f;
    fPunch3AltMinChargeTime = 1.0f;
    fPunch3AltMaxChargeTime = 2.0f;
    fFuryButtonTimeout = 0.25f;
    fFuryPunchEndHoldTime = 0.1f;
    fFuryMaxPunches = 12;
    unknown908[0] = 3.0f;
    unknown908[1] = 2880.0f;
    unknown908[2] = 3.0f;
}

// 0x80199780
CPlayerSwimParameters::CPlayerSwimParameters() {
    fMaxHVelocityUnderwaterSwim = 10.0f;
    fShoreLeapFinalVelocityPush = 4.0f;
    fShoreLeapFinalVelocityDecelerateTime = 0.3f;
    fWaterBurstLeapInitialYVelocity = 25.5f;
    fBurstLeapNoHorzVelocityPitch = 45.0f;
    fMaxUnderwaterSwimForce = 3800.0f;
    fMaxWaterSurfaceSwimForce = 200.0f;
    fUnderwaterTurnRate = 125.0f;
    fUnderwaterMaxTurnRate = 350.0f;
    fUnderwaterTurnMaxBank = 37.0f;
    fUnderwaterPitchBlend = 0.009f;
    fUnderwaterMaxPitchBlend = 0.1f;
    unknown968 = 367.0f;
    fSurfaceTurnSpeed = 125.0f;
    unknown976[0] = 30.0f;
    unknown976[1] = 9.0f;
    fPowerupMaxUnderwaterSwimForce = 3800.0f;
    fPowerupUnderwaterTurnRate = 125.0f;
    fPowerupUnderwaterMaxTurnRate = 350.0f;
    fPowerupUnderwaterPitchBlend = 0.009f;
    fPowerupUnderwaterMaxPitchBlend = 0.1f;
    fBurstLeapYVelocityStartSlowingAnim = 12.0f;
}

// 0x80199878
CPlayerJumpParameters::CPlayerJumpParameters() {
    fJumpInitialYVelocity = 11.0f;
    fLongJumpInitialYVelocity = 10.0f;
    fLongJumpInitialZVelocity = 11.0f;
    fCancelJumpInitialYVelocity = 11.5f;
    fDoubleJumpInitialYVelocity = 13.0f;
    fWallJumpInitialYVelocity = 12.0f;
    fWallJumpInitialZVelocity = 6.0f;
    fPulseJumpInitialYVelocity = 15.5f;
    fDoubleJumpTimeThresholdTime = 0.2f;
    fSuppressGroundPoundTime = 0.1f;
    fYVelocityScaleJumpButtReleased = 0.875f;
    fTurnRateWhileJumping = 30.0f;
    fWallGrabTime = 0.25f;
    fWallJumpUserTweakMaxDiffFromWallNormal = 45.0f;
    unknown748 = 0.1f;
    fWallJumpMaxAllowedAngleFromWallNormal = 60.0f;
    fWallJumpMinVelocityToExecute = 2.0f;
    fWallJumpMaxYVelocity = 4.0f;
    fUpwardSpeedToStartSlowingTransition = 5.0f;
    unknown768 = 12.0f;
}

// The constants of the full constructor of CPlayerParameters. Retail has this function elsewhere; the linker removed the copy of this file.
extern "C" const float lbl_8027D0D8[] = {
    0.01f, 1.5f, 3.0f, 4.5f, 6.0f, 300.0f, 0.4f, 0.25f, 0.1f, 2.0f, 1.0f, 0.5f, 10.0f, 0.85f, 0.15f, 5.0f, 4.0f, 11.0f, 15.0f, 40.0f, 0.05f,
    0.001f, 0.03f, 0.9f, 1.2f, 0.3f, -8.0f, 80.0f, 8.0f, -2.0f, 100.0f, 60.0f, -60.0f, 120.0f, 90.0f, 25.0f, 1.0471976f, 20.0f, 50.0f, 45.0f, 75.0f,
};

static inline float Cos(float angle) { return x_sin__Ff(1.5707964f - angle); }
static inline float Square(float v) { return v * v; }

// INFERRED: the type and the purpose. Retail sets this word to 0 at the start of the program, as the constructor of a small object does; nothing
// else in the game uses it.
struct CEmptyOwner {
    CEmptyOwner() : m_object(0) {}

    int unknown0;  // INFERRED: nothing reads it
    void* m_object;
};
static CEmptyOwner staticObject;  // 0x8031E398

// The names with a prefix are from the PS2 build.
vector2 fPLAYER_INTEREST_FOV(90.0f, 100.0f);
vector3 vPLAYER_COLL_SPHERE_FEET_POS(0.0f, -0.32f, 0.0f);
vector3 vPLAYER_COLL_SPHERE_MIDDLE_POS(0.0f, -0.02f, 0.0f);
vector3 vPLAYER_COLL_SPHERE_HEAD_POS(0.0f, 0.26f, 0.0f);
vector3 vPLAYER_COLL_SPHERE_GRABTEST_POS(0.0f, 0.51f, 0.0f);
vector3 vPLAYER_COLL_SPHERE_LEDGETEST_POS(0.0f, 0.16f, 0.16f);
vector3 vPLAYER_COLL_SPHERE_CROUCHEDMID_POS(0.0f, -0.14f, 0.0f);
float fPLAYER_COLL_SPHERE_KNOCKEDBACK_RADIUS = -vPLAYER_COLL_SPHERE_FEET_POS.y + 0.3f;
vector3 vPLAYER_COLL_SPHERE_KNOCKEDBACK_POS(0.0f, 0.0f, 0.0f);
float fPLAYER_MIN_WALL_SLOPE_NORMAL_Y = Cos(fPLAYER_MIN_WALL_SLOPE);
float fPLAYER_MIN_GRAB_WALL_SLOPE_NORMAL_Y = Cos(fPLAYER_MIN_GRAB_WALL_SLOPE);
float fPLAYER_MAX_HAND_EXTENSION_DISTANCE_SQR = Square(1.1f);
float fPLAYER_MIN_HAND_CLOSURE_DISTANCE_SQR = Square(0.4f);
vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT(0.0f, -0.85f, 0.4f);
vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_SHIMMY(0.0f, -0.5f, 0.25f);
vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_LR(0.0f, -0.5f, 0.2f);
vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_UP(0.0f, -0.35f, 0.2f);
vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_MONKEYBAR(0.0f, -0.35f, 0.0f);
vector3 fPLAYER_POS_RELATIVE_TO_HAND_DANGLING(0.0f, -0.95f, 0.0f);
vector3 vPLAYER_OFFSET_FROM_HAND_MIDPT_WHEN_ON_POLE(0.0f, -0.3f, 0.07f);
vector3 vPLAYER_CARRIED_ACTOR_RELATIVE_POSITION(0.0f, 0.901352f, -0.219518f);
vector3 vPLAYER_CARRIED_ACTOR_INITIAL_THROW_VELOCITY(0.0f, 3.0f, -6.0f);
vector3 vPLAYER_MINIGAME_CARRIED_ACTOR_INITIAL_THROW_VELOCITY(0.0f, 3.0f, -16.0f);
vector3 vACTOR_RELATIVE_TO_PLAYER_WHEN_GRASPED(0.0f, 0.5f, -0.5f);
vector3 vACTOR_VELOCITY_WHEN_TOSSED(0.0f, 8.0f, -8.0f);
CPlayerParameters g_PlayerParameters;

// The other groups are inline functions, which retail emits after the static initializer.
#pragma implementation
#pragma interface

// 0x80199CA8
inline CPlayerWallParameters::CPlayerWallParameters() {
    fWallFacingAngle = 15.0f;
    fMinVelocity = 6.0f;
    fWallKnockbackInitialZVelocity = 10.0f;
    fWallKnockbackTimeToDecelerate = 0.5f;
}

// 0x80199CE0
inline CPlayerLastParameters::CPlayerLastParameters() {
    unknown1316[0] = 45.0f;
    unknown1316[1] = 75.0f;
    unknown1316[2] = 2.0f;
}

// 0x80199D0C
inline CPlayerFlinchParameters::CPlayerFlinchParameters() {
    fFlinchInitialZVelocity = 10.0f;
    fFlinchTimeToDecelerate = 0.25f;
}

// 0x80199D2C
inline CPlayerClimbLeapParameters::CPlayerClimbLeapParameters() {
    fClimbLeapDiagonalInitialXVelocity = 6.0f;
    fClimbLeapDiagonaInitialYVelocity = 10.0f;
    fClimbLeapUpInitialYVelocity = 10.0f;
    fClimbLeapLeftRightInitialXVelocity = 10.0f;
    fClimbLeapLeftRightInitialYVelocity = 5.0f;
    fClimbLeapUpLeftInitialXVelocity = 4.0f;
    fClimbLeapUpLeftInitialYVelocity = 10.0f;
}

// 0x80199D70
inline CPlayerCarryParameters::CPlayerCarryParameters() {
    unknown1112 = 0.01f;
    fMaxHVelocityWalkingCarryingActor = 3.0f;
    fJumpCarryingActorInitialYVelocity = 11.0f;
    unknown1124 = 5.0f;
}

// 0x80199DA8
inline CPlayerPoleLeapParameters::CPlayerPoleLeapParameters() {
    fPoleSitLeapInitialYVelocity = 6.0f;
    fPoleSitLeapInitialZVelocity = 10.0f;
    fPoleClimbLeapInitialYVelocity = 11.0f;
    fPoleClimbLeapInitialZVelocity = 6.0f;
}

// 0x80199DD8
inline CPlayerFlyParameters::CPlayerFlyParameters() {
    fFlyVerticalVelocity = 10.0f;
    fMaxHVelocityFly = 15.0f;
}

// 0x80199DF8
inline CPlayerRunParameters::CPlayerRunParameters() {
    unknown656 = 0.01f;
    fMaxHVelocitySneak = 1.5f;
    fMaxHVelocityWalk = 3.0f;
    fMaxHVelocityJog = 4.5f;
    fMaxHVelocityRun = 6.0f;
    fTurnSpeed = 300.0f;
    fAccelerateToFullRunTime = 0.4f;
    fDecelerateFromFullRunTime = 0.25f;
    unknown688 = 0.1f;
}

// 0x80199E7C
inline CPlayerLandingParameters::CPlayerLandingParameters() {
    fTimeBeforeLandingJumpRegisterWindow = 0.1f;
    fTimeBeforePanicBegin = 3.0f;
    fMinTimeBeforeSwanDiveAllowed = 2.0f;
    fTimeToProduceLandingReaction = 0.25f;
    fTimeToProduceHardLanding = 1.0f;
    fTimeToProduceSplatLanding = 3.0f;
    unknown808 = 0.5f;
    fMinFallVelocityToTriggerDamage = 10.0f;
    unknown816[0] = 0.85f;
    unknown816[1] = 0.15f;
}

// 0x80199F04
inline CPlayerStoneAndGlideParameters::CPlayerStoneAndGlideParameters() {
    fStoneDensity = 5.0f;
    fStoneDrag = 0.5f;
    fStoneMaxHVelocity = 10.0f;
    fStoneAccelerateToFullRunTime = 1.0f;
    fStoneGravityScale = 2.0f;
    fStoneSideAirContAttenuate = 0.25f;
    fMaxGlideFallSpeed = -8.0f;
    fGlidingMaxPitch = 80.0f;
    fGlidingMaximumForwardSpeed = 15.0f;
    fGlidingForwardAcceleration = 8.0f;
    fGlidingMinFallSpeed = -2.0f;
    fGlidingMaxTurnRate = 100.0f;
    fGlidingMinGroundClearance = 3.0f;
    unknown1224 = 2.0f;
}

// 0x80199FBC
inline CPlayerSlideParameters::CPlayerSlideParameters() {
    fMinSpeed = 2.0f;
    fMaxSpeed = 40.0f;
    fSlidingForceScale = 0.05f;
    fSlidingSlopeForceScale = 0.05f;
    fSlidingAutoTurnRate = 0.001f;
    fSlidingTurnSpeed = 0.03f;
    fCarvingScaleA = 1.0f;
    fCarvingScaleB = 1.0f;
    fBrakingScale = 0.9f;
    unknown1164[0] = 1.2f;
    unknown1164[1] = 0.3f;
}

// 0x8019A048
inline CPlayerAirControlParameters::CPlayerAirControlParameters() {
    fAirControlAccelerateToMaxTime = 0.4f;
    fAirControlLockoutTime = 2.0f;
    fAirControlFadeInTime = 1.0f;
}

// 0x8019A074
inline CPlayerLookParameters::CPlayerLookParameters() {
    fPitchUpMax = 60.0f;
    fPitchDownMax = -60.0f;
    fPitchRate = 120.0f;
    fYawOffsetMax = 90.0f;
    fYawRate = 90.0f;
}

// 0x8019A0B0
inline CPlayerTargetParameters::CPlayerTargetParameters() {
    fMaxTimeUntilTargetsCleared = 1.5f;
    fMaxTargetRadius = 25.0f;
    fRange = 1.0471976f;
}

// 0x8019A0DC
inline CPlayerThrowParameters::CPlayerThrowParameters() {
    fMinInitVerticalSpeed = 10.0f;
    fMaxInitVerticalSpeed = 20.0f;
    fMinInitHorizontalSpeed = 5.0f;
    fMaxInitHorizontalSpeed = 10.0f;
}

// 0x8019A10C
inline CPlayerTwitchParameters::CPlayerTwitchParameters() {
    fMinTimeBetweenIdleTwitches = 10.0f;
    fMaxTimeBetweenIdleTwitches = 15.0f;
    fWorldSpecificTwitchPercentChance = 50.0f;
}

// 0x8019A138
inline CPlayerShockParameters::CPlayerShockParameters() {
    fShockedTime = 1.0f;
}

// 0x8019A14C
inline CPlayerBreakParameters::CPlayerBreakParameters() {
    fInhibitedTimeScale = 0.3f;
    fBreakValue = 10.0f;
    fBreakDecreaseTimeout = 0.5f;
    fBreakIncrease = 1.0f;
    fBreakDecrease = 3.0f;
    fBreakValueToBeginShakeMode = 3.0f;
}

