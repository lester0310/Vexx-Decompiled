// Initialize__13CPlayerObjectFv (0x80182988): sets every member of a new player to its first value.
// PS2 name suggestion (high): CPlayerObject::Initialize. The unit name is historical.

#include "game/player_types.hpp"

struct CGameControllers;

struct CGame {
    char field0[212];
    CGameControllers* controllers;  // 212
};

extern "C" {
extern CGame* _g_JinxedGame;

void AddFloatingPhysics__6CActor(CActor*);
void CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(CPlayerObject*, int, const vector3&);  // CalculateUnitForwardAlongGround
void SetCollision__6CActorFfi(CActor*, float, int);
void InitializeCollisionSpheres__13CPlayerObjectFv(CPlayerObject*);                      // InitializeCollisionSpheres
void* x_memset__FPvii(void*, int, int);
void SetRadius__18CCollisionGeometryFv(void*);                               // CCollisionGeometry::SetRadius
int link__t8safe_ptr1Z6CActorP6CActor(safe_ptr*, CActor*);
void reserve__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FUi(void*, unsigned);                     // vector<PendingButtonPress>::reserve
void UseStep__6CActorFi(CActor*, int);                        // CActor::UseStep
int FindController__16CGameControllersFUi(CGameControllers*);                    // CGameControllers::FindController
void SetJoystick__6CActorFRC9CJoystick(CActor*, const CJoystick&);           // CActor::SetJoystick
void SetJoystickNumber__6CActorFi(CActor*, int);                        // CActor::SetJoystickNumber
}

static inline void SetController(CPlayerObject* self, int number) {
    SetJoystick__6CActorFRC9CJoystick(self, CJoystick(number));
    self->controls.SetJoystick(CJoystick(number));
    SetJoystickNumber__6CActorFi(self, number + 1);
    CJoystick unused(number);
}

extern "C" void Initialize__13CPlayerObjectFv(CPlayerObject* self) {
    self->field632 = 0;
    self->field636 = 0;
    self->field640 = 0;
    self->field628 = -1;
    AddFloatingPhysics__6CActor(self);
    AddPhysics__6CActorFv(self);
    self->field2352 = 1.0f;
    self->field2380 = 0;
    self->field3036 = 0;
    self->field2468 = 0;
    self->field1424 = 0;
    self->speed = 0.0f;
    self->swingTime = 0.0f;
    self->field2656 = 0.0f;
    // Set twice in the original: the compiler drops one store, but the order around it shows it.
    self->field2352 = 1.0f;
    for (int i = 0; i < 5; i++) self->swings[i].Clear();
    self->field2624 = 0;
    self->field2188 = 1.0f;
    self->field3144 = 0;
    self->field2608 = 0;
    self->field3244 = 0;
    self->field3248 = 0;
    self->field2708 = 0.0f;
    self->field616 = 0;
    self->field3484 = 0.0f;
    self->field2204 = self->Position();
    self->field2776 = 0;
    self->field2800 = 0;
    self->walkPair = 0;
    for (int j = 0; j < 25; j++) self->speedHistory[j] = 0.0f;
    self->field2444.Set(0.0f, 1.0f, 0.0f);
    for (int k = 0; k < 5; k++) self->groundNormals[k].Set(0.0f, 1.0f, 0.0f);
    self->field2056.Clear();
    self->field2880 = -1.0f;
    self->field1468 = -1;
    self->field2068 = 0.0f;
    self->field2072 = 0;
    self->field2076 = 0.0f;
    self->field2780 = 0.0f;
    self->field2784 = 0.0f;
    self->field2804 = 0;
    self->field648 = 0;
    self->field652 = 0;
    self->field1456 = 0;
    self->field3252 = 0.0f;
    self->field3360 = 0;
    self->field2184 = 0.0f;
    self->field2244 = 0;
    CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(self, 0, vector3(0.0f, 1.0f, 0.0f));
    self->groundForward.Set(0.0f, 1.0f, 0.0f);
    self->field2092 = 1.0f;
    self->field3024 = 0;
    self->field3028 = 0.0f;
    self->field1980 = 0;
    self->field1984 = 0;
    self->field1988 = 0;
    self->field644 = 0.0f;
    self->field2088 = 0.0f;
    self->field2096 = 0.0f;
    self->field2112 = 0;
    self->field2616 = 0;
    self->field2620 = 0;
    self->field3468 = 0.0f;
    self->field2100 = 0.0f;
    self->field2068 = 0.0f;
    self->field2072 = 0;
    self->field2464 = 0;
    self->field2108 = 108;
    self->field2104 = 0.1f;
    self->field2652 = 0x7fffffff;
    SetCollision__6CActorFfi(self, 0.6f, 0);
    InitializeCollisionSpheres__13CPlayerObjectFv(self);
    x_memset__FPvii(self->field2472, 0, 12);
    self->field3004 = 0;
    self->field3008 = 0;
    SetRadius__18CCollisionGeometryFv(self->collision);
    self->field2672 = 1;
    self->field2668 = 15;
    self->field2200 = 0.0f;
    self->field1452 = 0;
    self->field2704 = 0;
    self->field2196 = 0.0f;
    self->field1432 = 0;
    self->field2128 = 0;
    self->field2136.Clear();
    self->field2612 = 0;
    self->field2456 = 0;
    self->field2460 = 0;
    self->field3368 = 0.0f;
    self->field3364 = 0.0f;
    self->field2216 = 0.0f;
    self->field3372 = 0;
    self->carried = 0;
    self->field2752 = 0;
    link__t8safe_ptr1Z6CActorP6CActor(&self->field2788, 0);
    self->field3236 = 0.0f;
    self->field3232 = 0.0f;
    self->heading.Clear();
    self->jumpSpeed = -1.0f;
    self->field2812 = 1.0f;
    self->field1496 = 0.0f;
    self->field2816 = 0.0f;
    self->field2824 = 0.0f;
    reserve__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FUi(self->pendingButtons, 10);
    self->field2220 = 0;
    self->direction.Clear();
    self->field2180 = self->Position().y;
    self->field2176 = 0.75f;
    self->field2172 = 0.0f;
    self->field2820 = 0;
    self->field2584.Clear();
    self->field2596.Clear();
    self->field2832 = 1;
    self->hasClaws = 1;
    self->field2828 = 0;
    UseStep__6CActorFi(self, 0);
    self->field2192 = 1;
    self->field620 = 1;
    self->field3452 = 0.0f;
    link__t8safe_ptr1Z6CActorP6CActor(&self->camera, 0);
    self->climbOffsets[0].Set(0.0f, 0.0f, -0.868869f);
    self->climbOffsets[1].Set(0.0f, 0.0f, -0.868869f);
    self->climbOffsets[2].Set(0.0f, 0.0f, -0.868869f);
    self->climbOffsets[3].Set(0.0f, 0.0f, -0.868869f);
    self->climbOffsets[4].Set(0.0f, 0.0f, -0.868869f);
    self->climbOffsets[5].Set(0.0f, 0.0f, -0.868869f);
    self->climbOffsets[6].Set(0.0f, 0.0f, -0.868869f);
    self->climbOffsets[7].Set(0.0f, 0.0f, -0.868869f);
    self->climbOffsets[8].Set(0.0f, 0.0f, -0.868869f);
    self->climbOffsets[9].Set(0.0f, 0.130222f, -0.848284f);
    self->climbOffsets[10].Set(0.0f, 0.332461f, -0.813363f);
    self->climbOffsets[11].Set(0.0f, 0.516737f, -0.791944f);
    self->climbOffsets[12].Set(0.0f, 0.884186f, -0.612295f);
    self->climbOffsets[13].Set(0.0f, 1.346429f, -0.325044f);
    self->climbOffsets[14].Set(0.0f, 1.618767f, -0.148507f);
    self->climbOffsets[15].Set(0.0f, 1.695159f, -0.093621f);
    self->climbOffsets[16].Set(0.0f, 1.679196f, -0.077609f);
    self->climbOffsets[17].Set(0.0f, 1.640927f, -0.037186f);
    self->climbOffsets[18].Set(0.0f, 1.523843f, -0.017875f);
    self->climbOffsets[19].Set(0.0f, 1.273881f, -0.0511f);
    self->climbOffsets[20].Set(0.0f, 0.972469f, -0.133121f);
    self->climbOffsets[21].Set(0.0f, 0.942737f, -0.148382f);
    self->climbOffsets[22].Set(0.0f, 0.885322f, -0.168424f);
    self->climbOffsets[23].Set(0.0f, 0.829609f, -0.187462f);
    self->climbOffsets[24].Set(0.0f, 0.790864f, -0.19512f);
    self->climbOffsets[25].Set(0.0f, 0.779832f, -0.211102f);
    self->climbOffsets[26].Set(0.0f, 0.796078f, -0.218853f);
    self->climbOffsets[27].Set(0.0f, 0.819723f, -0.218913f);
    self->climbOffsets[28].Set(0.0f, 0.854938f, -0.218904f);
    self->climbOffsets[29].Set(0.0f, 0.901352f, -0.219518f);
    self->climbLeans[0] = 0.0f;
    self->climbLeans[1] = 0.0f;
    self->climbLeans[2] = 0.0f;
    self->climbLeans[3] = 0.0f;
    self->climbLeans[4] = 0.0f;
    self->climbLeans[5] = 0.0f;
    self->climbLeans[6] = 0.0f;
    self->climbLeans[7] = 0.0f;
    self->climbLeans[8] = -0.000894f;
    self->climbLeans[9] = -0.020406f;
    self->climbLeans[10] = -0.085604f;
    self->climbLeans[11] = -0.141346f;
    self->climbLeans[12] = -0.153f;
    self->climbLeans[13] = -0.133726f;
    self->climbLeans[14] = -0.100077f;
    self->climbLeans[15] = -0.05546f;
    self->climbLeans[16] = -0.007151f;
    self->climbLeans[17] = 0.036963f;
    self->climbLeans[18] = 0.069653f;
    self->climbLeans[19] = 0.094206f;
    self->climbLeans[20] = 0.090926f;
    self->climbLeans[21] = 0.016054f;
    self->climbLeans[22] = -0.046748f;
    self->climbLeans[23] = -0.02993f;
    self->climbLeans[24] = -0.008453f;
    self->climbLeans[25] = 0.021386f;
    self->climbLeans[26] = 0.04809f;
    self->climbLeans[27] = 0.057578f;
    self->climbLeans[28] = 0.046513f;
    self->climbLeans[29] = 0.03153f;
    self->field2484 = 0;
    self->field2488 = 0;
    link__t8safe_ptr1Z6CActorP6CActor(&self->message, 0);
    int number = FindController__16CGameControllersFUi(_g_JinxedGame->controllers);
    if (number == 8) SetController(self, 0);
    else SetController(self, number);
}
