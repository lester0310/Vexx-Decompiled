// Initialize__13CPlayerObjectFv (0x80182988): sets every member of a new player to its first value.
// PS2 name suggestion (high): CPlayerObject::Initialize. The unit name is historical.

#include "game/player.hpp"

struct CJoystick {
    int field0;
    int number;  // 4

    CJoystick(int n) : number(n) {}
    CJoystick() {}
};

struct CControls {
    char field0[36];
    CJoystick joystick;  // 36
    char field44[8];

    void SetJoystick(CJoystick j) { joystick = j; }
};

extern "C" {
void x_sincos__FfRfRf(float, float&, float&);
float x_sqrt__Ff(float);
}

static inline void SetController(CPlayerObject* self, int number) {
    self->SetJoystick(CJoystick(number));
    reinterpret_cast<CControls*>(self->unknown1328)[0].SetJoystick(CJoystick(number));
    self->SetJoystickNumber(number + 1);
    CJoystick unused(number);
}

static inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }

static inline void Clear(CSwing* part) { Clear(part->unknown4); part->m_isUsed = 0; part->unknown4.x = 0.0f; }

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

struct CGameControllers;

struct CGame {
    char field0[212];
    CGameControllers* controllers;  // 212
};

extern "C" {
extern CGame* _g_JinxedGame;

void AddFloatingPhysics__6CActor(CActor*);
void* x_memset__FPvii(void*, int, int);
void SetRadius__18CCollisionGeometryFv(void*);                               // CCollisionGeometry::SetRadius
int link__t8safe_ptr1Z6CActorP6CActor(ActorRef*, CActor*);
void reserve__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FUi(void*, unsigned);                     // vector<PendingButtonPress>::reserve
void UseStep__6CActorFi(CActor*, int);                        // CActor::UseStep
int FindController__16CGameControllersFUi(CGameControllers*);                    // CGameControllers::FindController
void SetJoystick__6CActorFRC9CJoystick(CActor*, const CJoystick&);           // CActor::SetJoystick
void SetJoystickNumber__6CActorFi(CActor*, int);                        // CActor::SetJoystickNumber
}

void CPlayerObject::Initialize() {
    m_flashInterval = 0;
    m_flashOn = 0;
    m_flashOff = 0;
    m_flashTexture = -1;
    AddFloatingPhysics__6CActor(this);
    AddPhysics();
    m_groundFriction = 1.0f;
    unknown2380 = 0;
    unknown3036 = 0;
    unknown2468 = 0;
    m_furyPunches = 0;
    m_desiredSpeed = 0.0f;
    m_swingTime = 0.0f;
    unknown2656 = 0.0f;
    // Set twice in the original: the compiler drops one store, but the order around it shows it.
    m_groundFriction = 1.0f;
    for (int i = 0; i < 5; i++) Clear(&m_swings[i]);
    unknown2624 = 0;
    m_trackingRate = 1.0f;
    unknown3144 = 0;
    unknown2608 = 0;
    m_isDead = 0;
    unknown3248 = 0;
    unknown2708 = 0.0f;
    m_fireCount = 0;
    unknown3484 = 0.0f;
    unknown2204 = PositionOf(this);
    m_wasInhibited = 0;
    unknown2800 = 0;
    m_walkPair = 0;
    for (int j = 0; j < 25; j++) m_speedHistory[j] = 0.0f;
    m_averageGroundNormal.Set(0.0f, 1.0f, 0.0f);
    for (int k = 0; k < 5; k++) m_groundNormals[k].Set(0.0f, 1.0f, 0.0f);
    Clear(m_velocityOverride);
    unknown2880 = -1.0f;
    m_playerIndex = -1;
    m_velocityOverrideTime = 0.0f;
    m_velocityOverrideKind = 0;
    m_velocityOverrideDeceleration = 0.0f;
    m_inhibitorDecayTime = 0.0f;
    m_inhibitorBreakValue = 0.0f;
    unknown2804 = 0;
    m_miniGameAI = 0;
    unknown652 = 0;
    m_livesItem = 0;
    m_grabDelay = 0.0f;
    unknown3360 = 0;
    m_slowTrackingTime = 0.0f;
    m_groundCollision = 0;
    CalculateUnitForwardAlongGround(0, vector3(0.0f, 1.0f, 0.0f));
    m_groundForward.Set(0.0f, 1.0f, 0.0f);
    m_drowningRate = 1.0f;
    unknown3024 = 0;
    unknown3028 = 0.0f;
    unknown1980 = 0;
    unknown1984 = 0;
    unknown1988 = 0;
    unknown644 = 0.0f;
    m_drowningTimer = 0.0f;
    unknown2096 = 0.0f;
    m_isDying = 0;
    unknown2616 = 0;
    m_animationMode = 0;
    m_crushTimer = 0.0f;
    unknown2100 = 0.0f;
    m_velocityOverrideTime = 0.0f;
    m_velocityOverrideKind = 0;
    unknown2464 = 0;
    unknown2108 = 108;
    unknown2104 = 0.1f;
    m_allowedActions = 0x7fffffff;
    SetCollision(0.6f, 0);
    InitializeCollisionSpheres();
    x_memset__FPvii(unknown2472, 0, 12);
    m_touches = 0;
    m_blockingTouches = 0;
    SetRadius__18CCollisionGeometryFv(m_collision.Get());
    unknown2672 = 1;
    unknown2668 = 15;
    unknown2200 = 0.0f;
    unknown1452 = 0;
    m_pole = 0;
    m_cliffGrabDelay = 0.0f;
    unknown1432 = 0;
    unknown2128 = 0;
    Clear(unknown2136);
    unknown2612 = 0;
    m_touchedSolid = 0;
    unknown2460 = 0;
    unknown3368 = 0.0f;
    unknown3364 = 0.0f;
    unknown2216 = 0.0f;
    m_isCarrying = 0;
    m_carried = 0;
    m_pushedActor = 0;
    link__t8safe_ptr1Z6CActorP6CActor(&unknown2788, 0);
    m_swimForce = 0.0f;
    unknown3232 = 0.0f;
    Clear(m_heading);
    unknown2808 = -1.0f;
    m_airControl = 1.0f;
    m_stickAngle = 0.0f;
    m_airControlLockoutTime = 0.0f;
    unknown2824 = 0.0f;
    reserve__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FUi(m_pendingButtonPresses, 10);
    m_powerup = 0;
    Clear(m_trackingOffset);
    m_trackingY = PositionOf(this).y;
    m_carryOffset = 0.75f;
    m_lookAtOffset = 0.0f;
    m_touchFrame = 0;
    Clear(unknown2584);
    Clear(unknown2596);
    unknown2832 = 1;
    unknown2836 = 1;
    unknown2828 = 0;
    UseStep__6CActorFi(this, 0);
    m_battleCamIsOn = 1;
    unknown620 = 1;
    unknown3452 = 0.0f;
    link__t8safe_ptr1Z6CActorP6CActor(&m_camera, 0);
    m_climbOffsets[0].Set(0.0f, 0.0f, -0.868869f);
    m_climbOffsets[1].Set(0.0f, 0.0f, -0.868869f);
    m_climbOffsets[2].Set(0.0f, 0.0f, -0.868869f);
    m_climbOffsets[3].Set(0.0f, 0.0f, -0.868869f);
    m_climbOffsets[4].Set(0.0f, 0.0f, -0.868869f);
    m_climbOffsets[5].Set(0.0f, 0.0f, -0.868869f);
    m_climbOffsets[6].Set(0.0f, 0.0f, -0.868869f);
    m_climbOffsets[7].Set(0.0f, 0.0f, -0.868869f);
    m_climbOffsets[8].Set(0.0f, 0.0f, -0.868869f);
    m_climbOffsets[9].Set(0.0f, 0.130222f, -0.848284f);
    m_climbOffsets[10].Set(0.0f, 0.332461f, -0.813363f);
    m_climbOffsets[11].Set(0.0f, 0.516737f, -0.791944f);
    m_climbOffsets[12].Set(0.0f, 0.884186f, -0.612295f);
    m_climbOffsets[13].Set(0.0f, 1.346429f, -0.325044f);
    m_climbOffsets[14].Set(0.0f, 1.618767f, -0.148507f);
    m_climbOffsets[15].Set(0.0f, 1.695159f, -0.093621f);
    m_climbOffsets[16].Set(0.0f, 1.679196f, -0.077609f);
    m_climbOffsets[17].Set(0.0f, 1.640927f, -0.037186f);
    m_climbOffsets[18].Set(0.0f, 1.523843f, -0.017875f);
    m_climbOffsets[19].Set(0.0f, 1.273881f, -0.0511f);
    m_climbOffsets[20].Set(0.0f, 0.972469f, -0.133121f);
    m_climbOffsets[21].Set(0.0f, 0.942737f, -0.148382f);
    m_climbOffsets[22].Set(0.0f, 0.885322f, -0.168424f);
    m_climbOffsets[23].Set(0.0f, 0.829609f, -0.187462f);
    m_climbOffsets[24].Set(0.0f, 0.790864f, -0.19512f);
    m_climbOffsets[25].Set(0.0f, 0.779832f, -0.211102f);
    m_climbOffsets[26].Set(0.0f, 0.796078f, -0.218853f);
    m_climbOffsets[27].Set(0.0f, 0.819723f, -0.218913f);
    m_climbOffsets[28].Set(0.0f, 0.854938f, -0.218904f);
    m_climbOffsets[29].Set(0.0f, 0.901352f, -0.219518f);
    m_climbLeans[0] = 0.0f;
    m_climbLeans[1] = 0.0f;
    m_climbLeans[2] = 0.0f;
    m_climbLeans[3] = 0.0f;
    m_climbLeans[4] = 0.0f;
    m_climbLeans[5] = 0.0f;
    m_climbLeans[6] = 0.0f;
    m_climbLeans[7] = 0.0f;
    m_climbLeans[8] = -0.000894f;
    m_climbLeans[9] = -0.020406f;
    m_climbLeans[10] = -0.085604f;
    m_climbLeans[11] = -0.141346f;
    m_climbLeans[12] = -0.153f;
    m_climbLeans[13] = -0.133726f;
    m_climbLeans[14] = -0.100077f;
    m_climbLeans[15] = -0.05546f;
    m_climbLeans[16] = -0.007151f;
    m_climbLeans[17] = 0.036963f;
    m_climbLeans[18] = 0.069653f;
    m_climbLeans[19] = 0.094206f;
    m_climbLeans[20] = 0.090926f;
    m_climbLeans[21] = 0.016054f;
    m_climbLeans[22] = -0.046748f;
    m_climbLeans[23] = -0.02993f;
    m_climbLeans[24] = -0.008453f;
    m_climbLeans[25] = 0.021386f;
    m_climbLeans[26] = 0.04809f;
    m_climbLeans[27] = 0.057578f;
    m_climbLeans[28] = 0.046513f;
    m_climbLeans[29] = 0.03153f;
    m_leftClimber = 0;
    m_rightClimber = 0;
    link__t8safe_ptr1Z6CActorP6CActor(&m_message, 0);
    int number = FindController__16CGameControllersFUi(_g_JinxedGame->controllers);
    if (number == 8) SetController(this, 0);
    else SetController(this, number);
}
