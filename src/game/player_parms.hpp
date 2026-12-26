#ifndef GAME_PLAYER_PARMS_HPP
#define GAME_PLAYER_PARMS_HPP
#pragma interface
// CPlayerParameters: the settings of the player. The level files can change them (property table 0x8027B5E0, which has the names of the developers).
// The angles are in degrees. A setting unknownN (N is its byte offset in CPlayerObject) has no property.
// INFERRED: the names of the groups. Each group is a struct with its own constructor in retail.
#include "game/actor_math.hpp"

struct CPlayerRunParameters {
    CPlayerRunParameters();

    float unknown656;                                // 656
    float fMaxHVelocitySneak;                        // 660
    float fMaxHVelocityWalk;                         // 664
    float fMaxHVelocityJog;                          // 668
    float fMaxHVelocityRun;                          // 672
    float fTurnSpeed;                                // 676
    float fAccelerateToFullRunTime;                  // 680
    float fDecelerateFromFullRunTime;                // 684
    float unknown688;                                // 688
};

struct CPlayerJumpParameters {
    CPlayerJumpParameters();

    float fJumpInitialYVelocity;                     // 692
    float fLongJumpInitialYVelocity;                 // 696
    float fLongJumpInitialZVelocity;                 // 700
    float fCancelJumpInitialYVelocity;               // 704
    float fDoubleJumpInitialYVelocity;               // 708
    float fWallJumpInitialYVelocity;                 // 712
    float fWallJumpInitialZVelocity;                 // 716
    float fPulseJumpInitialYVelocity;                // 720
    float fDoubleJumpTimeThresholdTime;              // 724
    float fSuppressGroundPoundTime;                  // 728
    float fYVelocityScaleJumpButtReleased;           // 732
    float fTurnRateWhileJumping;                     // 736
    float fWallGrabTime;                             // 740
    float fWallJumpUserTweakMaxDiffFromWallNormal;   // 744
    float unknown748;                                // 748
    float fWallJumpMaxAllowedAngleFromWallNormal;    // 752
    float fWallJumpMinVelocityToExecute;             // 756
    float fWallJumpMaxYVelocity;                     // 760
    float fUpwardSpeedToStartSlowingTransition;      // 764
    float unknown768;                                // 768
};

struct CPlayerAirControlParameters {
    CPlayerAirControlParameters();

    float fAirControlAccelerateToMaxTime;            // 772
    float fAirControlLockoutTime;                    // 776
    float fAirControlFadeInTime;                     // 780
};

struct CPlayerLandingParameters {
    CPlayerLandingParameters();

    float fTimeBeforeLandingJumpRegisterWindow;      // 784
    float fTimeBeforePanicBegin;                     // 788
    float fMinTimeBeforeSwanDiveAllowed;             // 792
    float fTimeToProduceLandingReaction;             // 796
    float fTimeToProduceHardLanding;                 // 800
    float fTimeToProduceSplatLanding;                // 804
    float unknown808;                                // 808
    float fMinFallVelocityToTriggerDamage;           // 812
    float unknown816[2];                             // 816
};

struct CPlayerAttackParameters {
    CPlayerAttackParameters();

    float fFlareKickInitialYVelocity;                // 824
    float fDashUCInitialForward;                     // 828
    float fDashUCInitialAccTime;                     // 832
    float fDashUCDecelTime;                          // 836
    float fSlash1NoCancelTime;                       // 840
    float fSlash2NoCancelTime;                       // 844
    float fSlash3NoCancelTime;                       // 848
    float fSlash2ToRegularSlash3Window;              // 852
    float fSlash3AltNoCancelTime;                    // 856
    float fMaxTurnBetweenSlashes;                    // 860
    float unknown864;                                // 864
    float fMaxYVelToCancelUppercut;                  // 868
    float unknown872;                                // 872
    float fGroundBlastHorzVelocityScale;             // 876
    float fGroundBlastYVelocityScale;                // 880
    float unknown884;                                // 884
    float fPunch3AltMinChargeTime;                   // 888
    float fPunch3AltMaxChargeTime;                   // 892
    float fFuryButtonTimeout;                        // 896
    float fFuryPunchEndHoldTime;                     // 900
    int fFuryMaxPunches;                             // 904
    float unknown908[3];                             // 908
};

struct CPlayerSwimParameters {
    CPlayerSwimParameters();

    float fMaxHVelocityUnderwaterSwim;               // 920
    float fShoreLeapFinalVelocityPush;               // 924
    float fShoreLeapFinalVelocityDecelerateTime;     // 928
    float fWaterBurstLeapInitialYVelocity;           // 932
    float fBurstLeapNoHorzVelocityPitch;             // 936
    float fMaxUnderwaterSwimForce;                   // 940
    float fMaxWaterSurfaceSwimForce;                 // 944
    float fUnderwaterTurnRate;                       // 948
    float fUnderwaterMaxTurnRate;                    // 952
    float fUnderwaterTurnMaxBank;                    // 956
    float fUnderwaterPitchBlend;                     // 960
    float fUnderwaterMaxPitchBlend;                  // 964
    float unknown968;                                // 968
    float fSurfaceTurnSpeed;                         // 972
    float unknown976[2];                             // 976
    float fPowerupMaxUnderwaterSwimForce;            // 984
    float fPowerupUnderwaterTurnRate;                // 988
    float fPowerupUnderwaterMaxTurnRate;             // 992
    float fPowerupUnderwaterPitchBlend;              // 996
    float fPowerupUnderwaterMaxPitchBlend;           // 1000
    float fBurstLeapYVelocityStartSlowingAnim;       // 1004
};

struct CPlayerClimbLeapParameters {
    CPlayerClimbLeapParameters();

    float fClimbLeapDiagonalInitialXVelocity;        // 1008
    float fClimbLeapDiagonaInitialYVelocity;         // 1012
    float fClimbLeapUpInitialYVelocity;              // 1016
    float fClimbLeapLeftRightInitialXVelocity;       // 1020
    float fClimbLeapLeftRightInitialYVelocity;       // 1024
    float fClimbLeapUpLeftInitialXVelocity;          // 1028
    float fClimbLeapUpLeftInitialYVelocity;          // 1032
};

struct CPlayerPoleLeapParameters {
    CPlayerPoleLeapParameters();

    float fPoleSitLeapInitialYVelocity;              // 1036
    float fPoleSitLeapInitialZVelocity;              // 1040
    float fPoleClimbLeapInitialYVelocity;            // 1044
    float fPoleClimbLeapInitialZVelocity;            // 1048
};

struct CPlayerFlyParameters {
    CPlayerFlyParameters();

    float fFlyVerticalVelocity;                      // 1052
    float fMaxHVelocityFly;                          // 1056
};

struct CPlayerWallParameters {
    CPlayerWallParameters();

    float fWallFacingAngle;                          // 1088
    float fMinVelocity;                              // 1092
    float fWallKnockbackInitialZVelocity;            // 1096
    float fWallKnockbackTimeToDecelerate;            // 1100
};

struct CPlayerFlinchParameters {
    CPlayerFlinchParameters();

    float fFlinchInitialZVelocity;                   // 1104
    float fFlinchTimeToDecelerate;                   // 1108
};

struct CPlayerCarryParameters {
    CPlayerCarryParameters();

    float unknown1112;                               // 1112
    float fMaxHVelocityWalkingCarryingActor;         // 1116
    float fJumpCarryingActorInitialYVelocity;        // 1120
    float unknown1124;                               // 1124
};

struct CPlayerSlideParameters {
    CPlayerSlideParameters();

    float fMinSpeed;                                 // 1128
    float fMaxSpeed;                                 // 1132
    float fSlidingForceScale;                        // 1136
    float fSlidingSlopeForceScale;                   // 1140
    float fSlidingAutoTurnRate;                      // 1144
    float fSlidingTurnSpeed;                         // 1148
    float fCarvingScaleA;                            // 1152
    float fCarvingScaleB;                            // 1156
    float fBrakingScale;                             // 1160
    float unknown1164[2];                            // 1164
};

struct CPlayerStoneAndGlideParameters {
    CPlayerStoneAndGlideParameters();

    float fStoneDensity;                             // 1172
    float fStoneDrag;                                // 1176
    float fStoneMaxHVelocity;                        // 1180
    float fStoneAccelerateToFullRunTime;             // 1184
    float fStoneGravityScale;                        // 1188
    float fStoneSideAirContAttenuate;                // 1192
    float fMaxGlideFallSpeed;                        // 1196
    float fGlidingMaxPitch;                          // 1200
    float fGlidingMaximumForwardSpeed;               // 1204
    float fGlidingForwardAcceleration;               // 1208
    float fGlidingMinFallSpeed;                      // 1212
    float fGlidingMaxTurnRate;                       // 1216
    float fGlidingMinGroundClearance;                // 1220
    float unknown1224;                               // 1224
};

struct CPlayerLookParameters {
    CPlayerLookParameters();

    float fPitchUpMax;                               // 1228
    float fPitchDownMax;                             // 1232
    float fPitchRate;                                // 1236
    float fYawOffsetMax;                             // 1240
    float fYawRate;                                  // 1244
};

struct CPlayerTargetParameters {
    CPlayerTargetParameters();

    float fMaxTimeUntilTargetsCleared;               // 1248
    float fMaxTargetRadius;                          // 1252
    float fRange;                                    // 1256
};

struct CPlayerThrowParameters {
    CPlayerThrowParameters();

    float fMinInitVerticalSpeed;                     // 1260
    float fMaxInitVerticalSpeed;                     // 1264
    float fMinInitHorizontalSpeed;                   // 1268
    float fMaxInitHorizontalSpeed;                   // 1272
};

struct CPlayerTwitchParameters {
    CPlayerTwitchParameters();

    float fMinTimeBetweenIdleTwitches;               // 1276
    float fMaxTimeBetweenIdleTwitches;               // 1280
    float fWorldSpecificTwitchPercentChance;         // 1284
};

struct CPlayerShockParameters {
    CPlayerShockParameters();

    float fShockedTime;                              // 1288
};

struct CPlayerBreakParameters {
    CPlayerBreakParameters();

    float fInhibitedTimeScale;                       // 1292
    float fBreakValue;                               // 1296
    float fBreakDecreaseTimeout;                     // 1300
    float fBreakIncrease;                            // 1304
    float fBreakDecrease;                            // 1308
    float fBreakValueToBeginShakeMode;               // 1312
};

struct CPlayerLastParameters {
    CPlayerLastParameters();

    float unknown1316[3];                            // 1316
};

struct CPlayerSlowParameters {
    float unknown1060;                               // 1060
    float fMaxHVelocityCrouchedCrawling;             // 1064
    float fMaxHVelocityPushing;                      // 1068
    float fMaxHVelocityWallShimmying;                // 1072
    vector3 unknown1076;                             // 1076
};

struct CPlayerParameters {
    CPlayerParameters() __asm__("__ct__17CPlayerParametersFv");

    CPlayerRunParameters m_run;                         // 656
    CPlayerJumpParameters m_jump;                       // 692
    CPlayerAirControlParameters m_airControl;           // 772
    CPlayerLandingParameters m_landing;                 // 784
    CPlayerAttackParameters m_attack;                   // 824
    CPlayerSwimParameters m_swim;                       // 920
    CPlayerClimbLeapParameters m_climbLeap;             // 1008
    CPlayerPoleLeapParameters m_poleLeap;               // 1036
    CPlayerFlyParameters m_fly;                         // 1052
    CPlayerSlowParameters m_slow;                       // 1060
    CPlayerWallParameters m_wall;                       // 1088
    CPlayerFlinchParameters m_flinch;                   // 1104
    CPlayerCarryParameters m_carry;                     // 1112
    CPlayerSlideParameters m_slide;                     // 1128
    CPlayerStoneAndGlideParameters m_stoneAndGlide;     // 1172
    CPlayerLookParameters m_look;                       // 1228
    CPlayerTargetParameters m_target;                   // 1248
    CPlayerThrowParameters m_throw;                     // 1260
    CPlayerTwitchParameters m_twitch;                   // 1276
    CPlayerShockParameters m_shock;                     // 1288
    CPlayerBreakParameters m_break;                     // 1292
    CPlayerLastParameters m_last;                       // 1316
};

#endif
