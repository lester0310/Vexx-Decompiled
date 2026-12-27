// Vexx (GJXP51) - CPlayerObject: Vexx himself, with all his modes, moves, climbing, swimming, carrying and fighting
// Range: 0x80167640 - 0x80199674 (204852 bytes, 558 functions with the static initializer). The original file is PlayerObject.cpp; its name and the class are from the PS2 build.
// Built with -mps-float. Owns .rodata 0x80277078-0x8027CC30, .data 0x802A7A00-0x802A7B38 and .bss 0x8031D0D8-0x8031E39C.
//
// Order: the large functions with their constants, the static initializer (0x8018F87C), then the small functions, which are inline in the class.
// The constants of the small functions are in player_object_constants.cpp, because constants that nothing reads stand between them.
#pragma implementation "player_object_class"
#include "game/CDamageInfo.hpp"
#include "game/paired_matrix.hpp"
#include "game/player.hpp"
#include "game/jinxed_game.hpp"

// A value of the level files that goes into a member of an object. The last one has no name.
struct CProperty {
    const char* m_name;
    int m_kind;            // 13: a float
    int m_offset;
    const float* m_scale;
};
struct color {
    unsigned char r, g, b, a;

    color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        a = alpha;
        r = red;
        g = green;
        b = blue;
    }
    // The same value for all four
    explicit color(unsigned char value) {
        a = value;
        b = value;
        g = value;
        r = value;
    }
    color(unsigned char red, unsigned char green, unsigned char blue) {
        a = 0;
        b = blue;
        g = green;
        r = red;
    }
};
// A button that the player pressed before it could have an effect
struct PendingButtonPress {
    int m_action;  // 0: CPlayerObject::ePlayerAction
    float m_age;   // 4
};
// An x_std::list of ActorRef. Its functions are in the containers of the library.
struct CActorNode {
    CActorNode* m_next;      // 0
    CActorNode* m_previous;  // 4
    ActorRef m_value;        // 8
};
struct CActorIterator {
    ActorRef& operator*() const { return m_node->m_value; }
    CActorIterator& operator++() {
        m_node = m_node->m_next;
        return *this;
    }
    bool operator!=(const CActorIterator& other) const { return m_node != other.m_node; }
    bool IsNot(const CActorNode* node) const { return m_node != node; }

    CActorNode* m_node;
};
struct CActorList;
// One hand of the player on a wall.
class CWallClimber {
public:
    vector3 Normal() const;
    vector3 FaceNormal() const;
    vector3 Position() const;
    int Start(const CCollision& wall);
    int Move(float across, float up, const vector3& direction);

    int m_isStarted;
    const CLevel* m_level;       // 4
    int m_mask;                  // 8
    int m_kinds;                 // 12
    unsigned char m_faceKinds;   // 16
    float m_radius;              // 20
    float m_minFloor;            // 24. INFERRED: the names of the four limits
    float m_minSlope;            // 28
    float m_minWall;             // 32
    float m_minCeiling;          // 36
    SafeActor m_carrier;         // 40. INFERRED: the name
    vector3 m_position;          // 52
    vector3 m_normal;            // 64
    vector3 m_faceNormal;        // 76
    CWallClimber(CLevel* level, float radius, float floor, int floorKinds, float slope, int slopeKinds, float wall, int wallKinds, float ceiling) __asm__("__ct__12CWallClimberFPC6CLevelfiUiUcffff");
};
extern "C" {
bool empty__Q25x_std_list(const CActorList* list);
CActorIterator begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(CActorList* list, ...);
CActorIterator SetThickness__4CFogPc(CActorList* list, ...);  // the end of a list has the same code as this function
CActorIterator erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(CActorList* list, CActorIterator position, ...);
}
struct CActorList {
    bool empty() const { return empty__Q25x_std_list(this); }
    CActorIterator begin() { return begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(this); }
    CActorIterator end() { return SetThickness__4CFogPc(this); }
    void erase(CActorIterator position) { erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(this, position); }

    int unknown0[5];
};
extern "C" {
float x_atan2__Fff(float y, float x);
float x_acos__Ff(float value);
float x_sin__Ff(float angle);
float x_cos__Ff(float angle);
void x_sincos__FfRfRf(float angle, float& s, float& c);
float x_1oversqrt__Ff(float value);
float x_ModAngle__Ff(float angle);
float x_ModAngle2__Ff(float angle);
float x_MinAngleDiff__Fff(float a, float b);
float x_frand__Fff(float low, float high);
void* x_memset__FPvii(void* memory, int value, int size);
int x_stricmp__FPCcT0(const char* a, const char* b);
int x_strnicmp__FPCcT0i(const char* a, const char* b, int count);
char* x_strncpy__FPcPCcUi(char* to, const char* from, unsigned int count);
char* x_strupr__FPc(char* text);
char* x_strstr__FPCcT0(const char* text, const char* search);
void FloatBlend__FffRffi(float from, float to, float& value, float rate, int ticks);
float FloatCosBlend__Fffff(float, float, float, float);
vector3 LinearVector3Blend__FRC7vector3RC7vector3fi(const vector3& from, const vector3& to, float rate, int ticks);

int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(const void* handler, int action);
int JustStarted__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(const void* handler, int action);
float Measure__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(const void* handler, int action);
int HistoryItemValue__5CGameFUi(void* game, int item);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void* game, int item, int value, int, int, int, int);
int VexxPowerIsOn__11CJinxedGameCFv(const void* game);
int VexxPowerLevel__11CJinxedGameCFv(const void* game);
int VexxPowerLimit__11CJinxedGameCFv(const void* game);
void SetVexxPowerLevel__11CJinxedGameFi(void* game, int level);
void LogWarning__5CGameFPCce(void* game, const char* format, ...);
void* FluidRegionContaining__6CLevelCFRC7vector3(const void* level, const vector3& position);
int FindController__16CGameControllersFUi(const void* controllers);
int Validate__12CShimmyProbeFv(void* probe);
int GrabTest__12CShimmyProbeFv(void* probe);
void* FindHistoryItem__10CHistoriesCFPCcUs(const void* histories, const char* name, unsigned short id);
void CDebugI_PrintToScreen_802269B0(const void* color, const char* format, float x, float y, ...);
extern PlayerModeDataStruct lbl_8031D470[194];
extern const char GameHistory__13ResourceNames[];
void GetHotPoint__6CActorCFiR7matrix4(const void* actor, int number, matrix4& matrix);
void push_back__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FRCQ213CPlayerObject18PendingButtonPress(void* presses, const PendingButtonPress& press);
void erase__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FPQ213CPlayerObject18PendingButtonPress(void* presses, PendingButtonPress* press);  // erases one

extern const vector3 m_ZeroVector__6CActor;
extern const vector3 m_Upward__6CActor;
extern const vector3 m_Downward__6CActor;
extern const CActorModeInfo m_ModeTable__13CPlayerObject[];

extern float fPLAYER_MIN_GRAB_WALL_SLOPE_NORMAL_Y;
extern float fPLAYER_MIN_WALL_SLOPE_NORMAL_Y;
extern float fPLAYER_COLL_SPHERE_FEET_RADIUS;
extern float fPLAYER_COLL_SPHERE_MIDDLE_RADIUS;
extern float fPLAYER_COLL_SPHERE_HEAD_RADIUS;
extern float fPLAYER_COLL_SPHERE_GRABTEST_RADIUS;
extern float fPLAYER_COLL_SPHERE_CROUCHEDMID_RADIUS;
extern float fPLAYER_MAX_STEP_HEIGHT;
extern float fPLAYER_GRAVITY_EFFECT;
extern float fPLAYER_MIN_WALL_SLOPE;
extern float fPLAYER_MIN_GRAB_WALL_SLOPE;
extern float fPLAYER_TIME_AFTER_LANDING_INCREASED_DECELERATION;
extern float fPLAYER_DECELERATION_AFTER_LANDING;
extern float fPLAYER_MIN_USEFUL_HAND_SEPARATION_ON_LEDGE;
extern float fPLAYER_SHIMMY_INITIAL_HAND_SEPARATION;
extern float fPLAYER_HAND_COLLRADIUS;
extern float fPLAYER_SHIMMY_MOVE_TEST_WALL_CLEARANCE;
extern float fPLAYER_CLIMBING_LEAP_FALL_DELAY;
extern float fPLAYER_RELATIVE_MIDPOINT_BLEND_RATE;
extern float fPLAYER_CLIMB_DOWN_VELOCITY;
extern float fPLAYER_MONKEYBAR_GRAB_LENGTH;
extern float fPLAYER_MONKEYBAR_PROBE_LENGTH;
extern float fPLAYER_MONKEYBAR_Y_DANGLE_OFFSET;
extern float fPLAYER_MONKEYBAR_FORWARD_VELOCITY;
extern float fPLAYER_CLIMBING_REGRAB_DELAY;
extern float fPLAYER_CLIMB_MIN_WALL_SLOPE_DEG;
extern float fPLAYER_CLIMB_MAX_WALL_SLOPE_DEG;
extern float fPLAYER_CLIMB_MIN_INSIDE_CORNER_DEG;
extern float fPLAYER_CLIMB_MAX_OUTSIDE_CORNER_DEG;
extern float fPLAYER_CLIMB_MOVE_TEST_WALL_CLEARANCE;
extern float fPLAYER_TO_POLE_COLLISION_RADIUS;
extern float fPLAYER_POLE_CLIMB_HAND_SPEED_PER_SECOND;
extern float fPLAYER_POLE_CLIMB_TURN_DEGS_PER_SECOND;
extern float fPLAYER_CROUCHED_SKID_DECELERATE_TIME;
extern float fPLAYER_MAX_ACTOR_ACTIVATE_DISTANCE;
extern float rPLAYER_MAX_ACTOR_ACTIVATE_YAW_DIFFERENCE;
extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_LR;
extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_SHIMMY;
extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_UP;
extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_MONKEYBAR;
extern const float fPLAYER_SKID_TO_LONGJUMP_VELOCITY_THRESHOLD;
extern vector3 vPLAYER_CARRIED_ACTOR_INITIAL_THROW_VELOCITY;
extern vector3 vPLAYER_CARRIED_ACTOR_RELATIVE_POSITION;
extern vector3 vPLAYER_COLL_SPHERE_GRABTEST_POS;
extern vector3 vPLAYER_COLL_SPHERE_MIDDLE_POS;
extern vector3 vPLAYER_OFFSET_FROM_HAND_MIDPT_WHEN_ON_POLE;
extern const float lbl_8026D6B8;
extern vector3 vPLAYER_COLL_SPHERE_FEET_POS;
extern vector3 vPLAYER_COLL_SPHERE_HEAD_POS;
extern char Bruce[];
}
namespace x_std {
template <class T> const T& max(const T& a, const T& b);
}
// Small helpers of this file. INFERRED: the names.
static inline bool HasMode(const CActor* actor) { return actor->m_mode.Get() != 0; }
static inline bool HasNoMode(const CActor* actor) { return actor->m_mode.Get() == 0; }
static inline int ModeOf(const CActor* actor) { return HasNoMode(actor) ? 0 : actor->m_mode->m_current; }
static inline int PreviousModeOf(const CActor* actor) { return HasNoMode(actor) ? 0 : actor->m_mode->m_previous; }
// The functions with a value `none` or `zero` get the 0 of the caller
static inline float ModeTime(const CActor* actor, const float& none) { return actor->m_mode.Get() != 0 ? actor->m_mode->m_time : none; }
static inline float ModeTime(const CActor* actor) { return actor->m_mode.Get() != 0 ? actor->m_mode->m_time : 0.0f; }
static inline void LockMode(CActor* actor, int isLocked) {
    if (HasMode(actor)) actor->m_mode->m_isLocked = isLocked;
}
static inline CBasicPhysics* PhysicsOf(CActor* actor) {
    if (actor->m_physics == 0) actor->AddPhysics();
    return actor->m_physics;
}
static inline CFloatingPhysics* FloatingPhysicsOf(CActor* actor) {
    if (actor->m_floatingPhysics.Get() == 0) actor->AddFloatingPhysics();
    return actor->m_floatingPhysics.Get();
}
static inline void SetToZero(vector3& v) { v.x = v.y = v.z = 0.0f; }
static inline void SetToZero(vector3& v, const float& zero) { v.x = v.y = v.z = zero; }
static inline void StopMoving(CActor* actor) {
    SetToZero(PhysicsOf(actor)->m_velocity);
}
// The same, with the 0 of the caller
static inline void StopMoving(CActor* actor, const float& zero) {
    SetToZero(PhysicsOf(actor)->m_velocity, zero);
}
static inline void SetCrouched(CPlayerObject* player, int isCrouched) {
    float height = fPLAYER_MAX_STEP_HEIGHT;
    player->SetStepping(isCrouched, height, height);
}
static inline const vector3& VelocityOf(const CActor* actor) { return actor->m_physics != 0 ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }
static inline bool IsStickCentered(const CPlayerObject* player) { return player->m_stickX == 0.0f && player->m_stickY == 0.0f; }
// Changes the length of a vector. A vector of length 0 stays as it is.
static inline void SetLength(vector3& v, float length, const float& zero) {
    float scale = v.Length();
    if (scale > zero) {
        scale = length / scale;
    } else {
        scale = zero;
    }
    v *= scale;
}
static inline void SetLength(vector3& v, float length) {
    float scale = v.Length();
    scale = scale > 0.0f ? length / scale : 0.0f;
    v *= scale;
}
static inline bool IsStickCentered(const CPlayerObject* player, const float& zero) { return player->m_stickX == zero && player->m_stickY == zero; }
static inline bool IsDead(const CActor* actor) { return actor->m_health.Get() == 0 || actor->m_health->m_health <= 0.0f; }
static inline int IsPressed(const CPlayerObject* player, int action) {
    return IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&player->unknown1328, action);
}
static inline radian3 RotationsOf(const CActor* actor) {
    if (actor->m_rotation.m_isQuaternion) {
        return CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}
static inline void SetVelocity(CActor* actor, const vector3& velocity) { PhysicsOf(actor)->m_velocity = velocity; }
static inline float Abs(float value) { return value < 0.0f ? -value : value; }
static inline float Abs(float value, const float& zero) { return value < zero ? -value : value; }
extern "C" void TurnPlayerToDesiredYawAndMaintainVelocityInDirectionOfTravel__13CPlayerObjectFf(CPlayerObject* self, float limit);
// Turns the player by the wanted change in yaw, but by no more than the limit; 0 for no limit.
static inline void TurnByYawStep(CPlayerObject* player, float limit) {
    float turn = limit;
    if (player->m_yawStep != 0.0f) {
        radian3 angles = RotationsOf(player);
        float yaw = angles.y;
        float change = x_ModAngle2__Ff(player->m_yawStep);
        player->m_yawStep = change;
        if (limit != 0.0f) {
            if (Abs(change) > limit) {
                if (change < 0.0f) {
                    turn = -limit;
                }
                player->m_yawStep = change - turn;
                yaw += turn;
            } else {
                yaw += change;
                player->m_yawStep = 0.0f;
            }
        } else {
            yaw += change;
        }
        angles.y = yaw;
        player->SetRotations(angles);
    }
}
// Turns the horizontal velocity to the direction in which the player looks.
static inline void TurnVelocityForward(CPlayerObject* player) {
    vector3 velocity = VelocityOf(player);
    velocity.y = 0.0f;
    float speed = velocity.Length();
    velocity = player->WorldDirection(vector3(0.0f, 0.0f, -speed));
    PhysicsOf(player)->m_velocity.x = velocity.x;
    PhysicsOf(player)->m_velocity.z = velocity.z;
}
static inline float Clamp(float value, float low, float high) { return value <= low ? low : value >= high ? high : value; }
static inline int IsCarrying(const CPlayerObject* player) { return player->m_carried != 0; }
static inline float Min(float a, float b) { return a <= b ? a : b; }
static inline float Max(float a, float b) { return a >= b ? a : b; }
static inline vector3 Transform(const matrix4& m, const vector3& v) {
    return vector3(m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z + m.M[3][0], m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z + m.M[3][1],
                   m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z + m.M[3][2]);
}
static inline const matrix4* Parent(const CActor* actor) { return actor->m_parent != 0 ? actor->m_parent->Refresh() : 0; }
static inline const matrix4& WorldMatrix(CActor* actor) {
    if (actor->m_oldParts != 0) {
        actor->RecomputeMatrices(Parent(actor));
        actor->m_oldParts = 0;
    }
    return actor->m_objectToWorld;
}
static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }
static inline bool HasPrivateSetting(const CActor* actor, unsigned int mask) { return (actor->m_privateSettings & mask) != 0; }
static inline bool HasSetting(const CActor* actor, unsigned int mask) { return (actor->m_settings & mask) != 0; }
static inline bool HasCollision(const CActor* actor) { return actor->m_collision.Get() != 0; }
static inline bool IsCollidable(const CActor* actor) { return HasSetting(actor, 128) && actor->m_isActive && HasCollision(actor); }
static inline bool HasCategory(const CActor* actor, unsigned int mask) { return (actor->m_kinds & mask) != 0; }
static inline bool CollidesWith(const CActor* actor, const CActor* other) { return HasCategory(actor, other->m_collidesWith); }
static inline ePlayerCurrentlyMovingHand HandOf(const CPlayerObject* player) { return static_cast<ePlayerCurrentlyMovingHand>(player->m_movingHand); }
extern "C" int Flags__6CLevelCFv(const CLevel* level);
// The data of a mode (CActorMode::m_details). INFERRED: the name.
struct CModeDetails {
    int unknown0[3];
    int m_flags;
};
static inline const CModeDetails* DetailsOf(const CActor* actor) { return HasNoMode(actor) ? 0 : static_cast<CModeDetails*>(actor->m_mode->m_details); }
static inline bool HasFlags(const CModeDetails* info, int flags) { return (info->m_flags & flags) != 0; }
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80277078[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802770A4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802770C0[] = "Filename not saved in release builds.";
extern const char lbl_802770E8[] = "";
extern "C" const CActor::dynamic_cast_info_type m_dynamic_cast_info__6CActor;
// Retail aligns the .data of this file to 8 bytes, but the compiler gives this object only 4.
int CPlayerObject::m_bPlayerIsInvincible __attribute__((aligned(8))) = 0;
extern "C" int m_bPlayerCanUseFlyMode__13CPlayerObject = 0;
  // INFERRED: 1 lets the player fly, see fn_80196764
extern "C" int lbl_802A7A08 = 1;
  // nothing reads it
CActor::dynamic_cast_info_type CPlayerObject::m_dynamic_cast_info = {&m_dynamic_cast_info__6CActor};
extern "C" const CActorModeInfo m_ModeTable__13CPlayerObject[] = {
    {1, "IDLE", CPlayerObject::IdleSetup, CPlayerObject::IdleAdvance, CPlayerObject::IdleExit, 0, 0, 0},
    {2, "SNEAK", CPlayerObject::SneakSetup, CPlayerObject::SneakAdvance, CPlayerObject::SneakExit, 0, 0, 0},
    {3, "WALK", CPlayerObject::WalkSetup, CPlayerObject::WalkAdvance, CPlayerObject::WalkExit, 0, 0, 0},
    {4, "JOG", CPlayerObject::JogSetup, CPlayerObject::JogAdvance, CPlayerObject::JogExit, 0, 0, 0},
    {5, "RUN", CPlayerObject::RunSetup, CPlayerObject::RunAdvance, CPlayerObject::RunExit, 0, 0, 0},
    {36, "STONE_RUN", CPlayerObject::StoneRunSetup, CPlayerObject::StoneRunAdvance, CPlayerObject::StoneRunExit, 0, 0, 0},
    {6, "PUSH", CPlayerObject::PushSetup, CPlayerObject::PushAdvance, CPlayerObject::PushExit, 0, 0, 0},
    {7, "LIFT_OBJECT", CPlayerObject::LiftActorSetup, CPlayerObject::LiftActorAdvance, CPlayerObject::LiftActorExit, 0, 0x100000, 0},
    {8, "IDLE_CARRYING_OBJECT", CPlayerObject::IdleCarryingActorSetup, CPlayerObject::IdleCarryingActorAdvance, CPlayerObject::IdleCarryingActorExit, 0, 0, 0},
    {9, "WALK_CARRYING_OBJECT", CPlayerObject::WalkCarryingActorSetup, CPlayerObject::WalkCarryingActorAdvance, CPlayerObject::WalkCarryingActorExit, 0, 0, 0},
    {10, "JUMP_CARRYING_OBJECT", CPlayerObject::JumpCarryingActorSetup, CPlayerObject::JumpCarryingActorAdvance, CPlayerObject::JumpExit, 0, 0x400000, 0},
    {11, "FALL_CARRYING_OBJECT", CPlayerObject::FallCarryingActorSetup, CPlayerObject::FallCarryingActorAdvance, CPlayerObject::FallExit, 0, 0x400000, 0},
    {12, "THROW_OBJECT", CPlayerObject::ThrowActorSetup, CPlayerObject::ThrowActorAdvance, CPlayerObject::ThrowActorExit, 0, 0, 0},
    {13, "THROW_OBJECT_AIR", CPlayerObject::ThrowActorSetup, CPlayerObject::ThrowActorAdvance, CPlayerObject::ThrowActorExit, 0, 0, 0},
    {230, "WALL_SNEAK_IDLE", CPlayerObject::WallSneakIdleSetup, CPlayerObject::WallSneakIdleAdvance, CPlayerObject::WallSneakIdleExit, 0, 0, 0},
    {231, "WALL_SNEAK_MOVE_LEFT", CPlayerObject::WallSneakMoveSetup, CPlayerObject::WallSneakMoveAdvance, CPlayerObject::WallSneakMoveExit, 0, 0x80000, 0},
    {232, "WALL_SNEAK_MOVE_RIGHT", CPlayerObject::WallSneakMoveSetup, CPlayerObject::WallSneakMoveAdvance, CPlayerObject::WallSneakMoveExit, 0, 0x80000, 0},
    {233, "WALL_SNEAK_PEEK_LEFT", CPlayerObject::WallSneakPeekSetup, CPlayerObject::WallSneakPeekAdvance, CPlayerObject::WallSneakPeekExit, 0, 0, 0},
    {234, "WALL_SNEAK_PEEK_RIGHT", CPlayerObject::WallSneakPeekSetup, CPlayerObject::WallSneakPeekAdvance, CPlayerObject::WallSneakPeekExit, 0, 0, 0},
    {24, "CROUCH", CPlayerObject::CrouchedIdleSetup, CPlayerObject::CrouchedIdleAdvance, CPlayerObject::CrouchedIdleExit, 0, 0x100000, 0},
    {25, "CROUCHED_SKID", CPlayerObject::CrouchedSkidSetup, CPlayerObject::CrouchedSkidAdvance, CPlayerObject::CrouchedSkidExit, 0, 0x100000, 0},
    {224, "SKID_TO_STOP", CPlayerObject::SkidToStopSetup, CPlayerObject::SkidToStopAdvance, CPlayerObject::SkidToStopExit, 0, 0, 0},
    {26, "FIRST_PERSON", CPlayerObject::FirstPersonSetup, CPlayerObject::FirstPersonAdvance, CPlayerObject::FirstPersonExit, 0, 0, 0},
    {215, "FIRST_PERSON_WATER", CPlayerObject::FirstPersonWaterSetup, CPlayerObject::FirstPersonWaterAdvance, CPlayerObject::FirstPersonWaterExit, 0, 0, 0},
    {27, "FLY", CPlayerObject::FlySetup, CPlayerObject::FlyAdvance, CPlayerObject::FlyExit, 0, 0x400000, 0},
    {28, "JUMP", CPlayerObject::JumpSetup, CPlayerObject::JumpAdvance, CPlayerObject::JumpExit, 0, 0x1ec00000, 0},
    {29, "DOUBLE_JUMP", CPlayerObject::DoubleJumpSetup, CPlayerObject::JumpAdvance, CPlayerObject::JumpExit, 0, 0x1ec00000, 0},
    {37, "LONG_JUMP", CPlayerObject::LongJumpSetup, CPlayerObject::JumpAdvance, CPlayerObject::JumpExit, 0, 0x1ec00000, 0},
    {30, "FALL", CPlayerObject::FallSetup, CPlayerObject::FallAdvance, CPlayerObject::FallExit, 0, 0x1ec00000, 0},
    {31, "JUMP_FROM_SLIDE", CPlayerObject::JumpSetup, CPlayerObject::JumpAdvance, CPlayerObject::JumpExit, 0, 0x1e800000, 0},
    {32, "FALL_FROM_SLIDE", CPlayerObject::FallSetup, CPlayerObject::FallAdvance, CPlayerObject::FallExit, 0, 0x1e800000, 0},
    {33, "GLIDE", CPlayerObject::GlideSetup, CPlayerObject::GlideAdvance, CPlayerObject::GlideExit, 0, 0x10000000, 0},
    {34, "GLIDE_DIVE", 0, CPlayerObject::GlideAdvance, 0, 0, 0x10000000, 0},
    {35, "GLIDE_BRAKE", 0, CPlayerObject::GlideAdvance, 0, 0, 0x10000000, 0},
    {38, "LEDGE_HANG", CPlayerObject::LedgeHangSetup, CPlayerObject::LedgeHangAdvance, CPlayerObject::LedgeHangExit, 0, 0x600000, 0},
    {39, "LEDGE_SHIMMY_LEFT", CPlayerObject::LedgeShimmyLeftSetup, CPlayerObject::LedgeShimmyLeftAdvance, CPlayerObject::LedgeShimmyExit, 0, 0x600000, 0},
    {40, "LEDGE_SHIMMY_RIGHT", CPlayerObject::LedgeShimmyRightSetup, CPlayerObject::LedgeShimmyRightAdvance, CPlayerObject::LedgeShimmyExit, 0, 0x600000, 0},
    {41, "LEDGE_PULLUP", CPlayerObject::LedgePullupSetup, CPlayerObject::LedgePullupAdvance, CPlayerObject::LedgePullupExit, 0, 0x600000, 0},
    {46, "CLIMB_IDLE", CPlayerObject::ClimbIdleSetup, CPlayerObject::ClimbIdleAdvance, CPlayerObject::ClimbIdleExit, 0, 0x400000, 0},
    {42, "CLIMB", CPlayerObject::ClimbSetup, CPlayerObject::ClimbAdvance, CPlayerObject::ClimbExit, 0, 0x400000, 0},
    {43, "CLIMB_DOWN", CPlayerObject::ClimbDownSetup, CPlayerObject::ClimbDownAdvance, CPlayerObject::ClimbDownExit, 0, 0x400000, 0},
    {44, "CLIMB_LEFT", CPlayerObject::ClimbLeftSetup, CPlayerObject::ClimbLeftAdvance, CPlayerObject::ClimbExit, 0, 0x400000, 0},
    {45, "CLIMB_RIGHT", CPlayerObject::ClimbRightSetup, CPlayerObject::ClimbRightAdvance, CPlayerObject::ClimbExit, 0, 0x400000, 0},
    {47, "CLIMB_LEAP_ANTICIPATE", CPlayerObject::ClimbLeapAnticipateSetup, CPlayerObject::ClimbLeapAnticipateAdvance, CPlayerObject::ClimbLeapAnticipateExit, 0, 0x400000, 0},
    {48, "CLIMB_LEAP_FALL", CPlayerObject::ClimbLeapFallSetup, CPlayerObject::ClimbLeapFallAdvance, CPlayerObject::ClimbLeapFallExit, 0, 0x10400000, 0},
    {49, "CLIMB_LEAP_CATCH", CPlayerObject::ClimbLeapCatchSetup, CPlayerObject::ClimbLeapCatchAdvance, CPlayerObject::ClimbLeapCatchExit, 0, 0x400000, 0},
    {50, "CATCH_TO_SHIMMY", 0, 0, 0, 0, 0x400000, 0},
    {51, "MONKEYBAR_FORWARD", CPlayerObject::MonkeyBarForwardSetup, CPlayerObject::MonkeyBarForwardAdvance, CPlayerObject::MonkeyBarForwardExit, 0, 0x400000, 0},
    {52, "MONKEYBAR_IDLE_LEFT", CPlayerObject::MonkeyBarIdleSetup, CPlayerObject::MonkeyBarIdleAdvance, CPlayerObject::MonkeyBarIdleExit, 0, 0x400000, 0},
    {53, "MONKEYBAR_IDLE_RIGHT", CPlayerObject::MonkeyBarIdleSetup, CPlayerObject::MonkeyBarIdleAdvance, CPlayerObject::MonkeyBarIdleExit, 0, 0x400000, 0},
    {54, "DANGLE_IDLE", CPlayerObject::DangleSetup, CPlayerObject::DangleAdvance, CPlayerObject::DangleExit, 0, 0x400000, 0},
    {55, "DANGLE_BREAK", 0, 0, 0, 0, 0x400000, 0},
    {56, "GROUND_BLAST", CPlayerObject::GroundBlastSetup, CPlayerObject::GroundBlastAdvance, CPlayerObject::GroundBlastExit, 0, 0x100000, 0},
    {57, "PUNCH1", CPlayerObject::PunchAttackSetup, CPlayerObject::PunchAttackAdvance, CPlayerObject::PunchAttackExit, 0, 0x140000, 0},
    {58, "PUNCH2", CPlayerObject::PunchAttackSetup, CPlayerObject::PunchAttackAdvance, CPlayerObject::PunchAttackExit, 0, 0x140000, 0},
    {59, "PUNCH3", CPlayerObject::PunchAttackSetup, CPlayerObject::PunchAttackAdvance, CPlayerObject::PunchAttackExit, 0, 0x140000, 0},
    {212, "PUNCH3_ALT_CHARGE", CPlayerObject::Punch3AltChargeSetup, CPlayerObject::Punch3AltChargeAdvance, CPlayerObject::Punch3AltChargeExit, 0, 0x100000, 0},
    {214, "PUNCH3_ALT_CHARGE_HOLD", CPlayerObject::Punch3AltChargeHoldSetup, CPlayerObject::Punch3AltChargeHoldAdvance, CPlayerObject::Punch3AltChargeHoldExit, 0, 0x100000, 0},
    {60, "PUNCH3_ALT", CPlayerObject::PunchAttackSetup, CPlayerObject::PunchAttackAdvance, CPlayerObject::PunchAttackExit, 0, 0x100000, 0},
    {213, "PUNCH3_ALT_FULL_CHARGE", CPlayerObject::PunchAttackSetup, CPlayerObject::PunchAttackAdvance, CPlayerObject::PunchAttackExit, 0, 0x100000, 0},
    {221, "FURY_STAB_LEFT", 0, 0, 0, 0, 0, 0},
    {222, "FURY_STAB_RIGHT", 0, 0, 0, 0, 0, 0},
    {220, "FURY_STAB_LEFT", CPlayerObject::FuryAttackSetup, CPlayerObject::FuryAttackAdvance, CPlayerObject::FuryAttackExit, 0, 0x100000, 0},
    {223, "FURY_END", CPlayerObject::FuryEndSetup, CPlayerObject::PunchAttackAdvance, CPlayerObject::FuryEndExit, 0, 0x100000, 0},
    {61, "UPPERCUT", CPlayerObject::UppercutSetup, CPlayerObject::UppercutAdvance, 0, 0, 0x100000, 0},
    {191, "DASH_UPPERCUT", CPlayerObject::DashUppercutSetup, CPlayerObject::DashUppercutAdvance, CPlayerObject::DashUppercutExit, 0, 0x100000, 0},
    {62, "UPPERCUT_ALT", CPlayerObject::PunchAttackSetup, CPlayerObject::PunchAttackAdvance, CPlayerObject::PunchAttackExit, 0, 0x100000, 0},
    {210, "FIREBALL_GROUND", CPlayerObject::PunchAttackSetup, CPlayerObject::PunchAttackAdvance, CPlayerObject::PunchAttackExit, 0, 0x100000, 0},
    {211, "FIREBALL_AIR", CPlayerObject::FlareKickSetup, CPlayerObject::FlareKickAdvance, CPlayerObject::FlareKickExit, 0, 0x200000, 0},
    {63, "SURFACE_IDLE", CPlayerObject::WaterSurfaceIdleSetup, CPlayerObject::WaterSurfaceIdleAdvance, CPlayerObject::WaterSurfaceIdleExit, 0, 0x500000, 0},
    {64, "SURFACE_SWIM", CPlayerObject::WaterSurfaceSwimSetup, CPlayerObject::WaterSurfaceSwimAdvance, CPlayerObject::WaterSurfaceSwimExit, 0, 0x400000, 0},
    {65, "UNDERWATER_IDLE", CPlayerObject::UnderwaterIdleSetup, CPlayerObject::UnderwaterIdleAdvance, CPlayerObject::UnderwaterIdleExit, 0, 0x500000, 0},
    {66, "UNDERWATER_SWIM", CPlayerObject::UnderwaterSwimSetup, CPlayerObject::UnderwaterSwimAdvance, CPlayerObject::UnderwaterSwimExit, 0, 0x400000, 0},
    {68, "DUMMY_SWIM_UP", 0, CPlayerObject::UnderwaterSwimAdvance, 0, 0, 0x400000, 0},
    {67, "DUMMY_SWIM_DOWN", 0, CPlayerObject::UnderwaterSwimAdvance, 0, 0, 0x400000, 0},
    {216, "UNDERWATER_SWIM_LEVEL_POWERUP", CPlayerObject::UnderwaterSwimSetup, CPlayerObject::UnderwaterSwimAdvance, CPlayerObject::UnderwaterSwimExit, 0, 0x400000, 0},
    {217, "UNDERWATER_SWIM_UP_POWERUP", CPlayerObject::UnderwaterSwimSetup, CPlayerObject::UnderwaterSwimAdvance, CPlayerObject::UnderwaterSwimExit, 0, 0x400000, 0},
    {218, "UNDERWATER_SWIM_DOWN_POWERUP", CPlayerObject::UnderwaterSwimSetup, CPlayerObject::UnderwaterSwimAdvance, CPlayerObject::UnderwaterSwimExit, 0, 0x400000, 0},
    {219, "UNDERWATER_IDLE_POWERUP", CPlayerObject::UnderwaterIdleSetup, CPlayerObject::UnderwaterIdleAdvance, CPlayerObject::UnderwaterIdleExit, 0, 0x400000, 0},
    {70, "WATER_BURST_LEAP", CPlayerObject::WaterBurstLeapSetup, CPlayerObject::WaterBurstLeapAdvance, CPlayerObject::WaterBurstLeapExit, 0, 0, 0},
    {71, "WATER_NORMAL_LEAP", CPlayerObject::WaterNormalLeapSetup, CPlayerObject::WaterNormalLeapAdvance, CPlayerObject::WaterNormalLeapExit, 0, 0, 0},
    {72, "LEAP_FROM_WATER_TO_SHORE", CPlayerObject::WaterLeapToShoreSetup, CPlayerObject::WaterLeapToShoreAdvance, CPlayerObject::WaterLeapToShoreExit, 0, 0, 0},
    {73, "POLE_CLIMB", CPlayerObject::PoleClimbSetup, CPlayerObject::PoleClimbAdvance, CPlayerObject::PoleClimbExit, 0, 0x400000, 0},
    {74, "POLE_CLIMB_DOWN_LEFT", 0, CPlayerObject::PoleDownAdvance, CPlayerObject::PoleClimbExit, 0, 0x400000, 0},
    {75, "POLE_CLIMB_DOWN_RIGHT", 0, CPlayerObject::PoleDownAdvance, CPlayerObject::PoleClimbExit, 0, 0x400000, 0},
    {76, "POLE_CLIMB_ONTO", CPlayerObject::PoleClimbOnSetup, CPlayerObject::PoleClimbOnAdvance, CPlayerObject::PoleClimbOnExit, 0, 0x400000, 0},
    {77, "POLE_IDLE_LEFT", CPlayerObject::PoleIdleSetup, CPlayerObject::PoleIdleAdvance, CPlayerObject::PoleClimbExit, 0, 0x500000, 0},
    {78, "POLE_IDLE_RIGHT", CPlayerObject::PoleIdleSetup, CPlayerObject::PoleIdleAdvance, CPlayerObject::PoleClimbExit, 0, 0x500000, 0},
    {80, "POLE_SIT", CPlayerObject::PoleSitSetup, CPlayerObject::PoleSitAdvance, CPlayerObject::PoleSitExit, 0, 0x500000, 0},
    {81, "POLE_SIT_LEAP", CPlayerObject::PoleSitLeapSetup, CPlayerObject::JumpAdvance, CPlayerObject::JumpExit, 0, 0x10000000, 0},
    {79, "POLE_CLIMB_LEAP", CPlayerObject::PoleClimbLeapSetup, CPlayerObject::JumpAdvance, CPlayerObject::JumpExit, 0, 0x10000000, 0},
    {82, "WALL_GRAB", CPlayerObject::WallGrabSetup, CPlayerObject::WallGrabAdvance, CPlayerObject::WallGrabExit, 0, 0x10400000, 0},
    {83, "WALL_JUMP", CPlayerObject::WallJumpSetup, CPlayerObject::JumpAdvance, CPlayerObject::JumpExit, 0, 0x16000000, 0},
    {84, "WALL_JUMP_FALL", CPlayerObject::WallJumpFallSetup, CPlayerObject::WallJumpFallAdvance, 0, 0, 0x16400000, 0},
    {85, "PULSE_JUMP", CPlayerObject::PulseJumpSetup, CPlayerObject::JumpAdvance, 0, 0, 0x10900000, 0},
    {88, "SLOPE_SLIDE_BELLY_SPLAT", CPlayerObject::SSlideBellySplatSetup, CPlayerObject::SSlideBellySplatAdvance, CPlayerObject::SSlideBellySplatExit, 0, 0, 0},
    {86, "SLOPE_SLIDE", CPlayerObject::SlopeSlideSetup, CPlayerObject::SlopeSlideAdvance, CPlayerObject::SlopeSlideExit, 0, 0, 0},
    {87, "SLOPE_SLIDE_UNCONTROLLED", CPlayerObject::SlopeSlideSetup, CPlayerObject::SlopeSlideAdvance, CPlayerObject::SlopeSlideExit, 0, 0, 0},
    {89, "SKID_LEFT_FACING", CPlayerObject::SkidSetup, CPlayerObject::SkidAdvance, CPlayerObject::SkidExit, 0, 0, 0},
    {90, "SKID_RIGHT_FACING", CPlayerObject::SkidSetup, CPlayerObject::SkidAdvance, CPlayerObject::SkidExit, 0, 0, 0},
    {91, "FLARE_KICK", CPlayerObject::FlareKickSetup, CPlayerObject::FlareKickAdvance, CPlayerObject::FlareKickExit, 0, 0x200000, 0},
    {92, "SWAN_DIVE", CPlayerObject::SwanDiveSetup, CPlayerObject::SwanDiveAdvance, CPlayerObject::SwanDiveExit, 0, 0, 0},
    {100, "NUDGED_INTENTIONAL", CPlayerObject::NudgedIntentionalSetup, CPlayerObject::JumpAdvance, CPlayerObject::NudgedIntentionalExit, 0, 0x10000000, 0},
    {101, "NUDGED_UNINTENTIONAL", CPlayerObject::NudgedUnintentionalSetup, CPlayerObject::JumpAdvance, CPlayerObject::NudgedUnintentionalExit, 0, 0x10000000, 0},
    {107, "NUDGED_WATER", CPlayerObject::NudgedWaterSetup, CPlayerObject::NudgedWaterAdvance, CPlayerObject::NudgedWaterExit, 0, 0, 0},
    {102, "KNOCKED_BACK", 0, CPlayerObject::KnockedBackAdvance, 0, 0, 0, 0},
    {103, "KNOCKED_BACK_LAND", 0, CPlayerObject::KnockedBackLandAdvance, 0, 0, 0, 0},
    {104, "KNOCKED_BACK_GETUP", 0, CPlayerObject::KnockedBackGetupAdvance, 0, 0, 0, 0},
    {105, "FLINCH", CPlayerObject::FlinchSetup, CPlayerObject::FlinchAdvance, CPlayerObject::FlinchExit, 0, 0, 0},
    {106, "FLINCH_BACKWARDS", CPlayerObject::FlinchSetup, CPlayerObject::FlinchAdvance, CPlayerObject::FlinchExit, 0, 0, 0},
    {96, "WALL_KNOCKBACK", CPlayerObject::WallKnockbackSetup, CPlayerObject::WallKnockbackAdvance, CPlayerObject::WallKnockbackExit, 0, 0, 0},
    {98, "CANCEL_JUMP", CPlayerObject::CancelJumpSetup, CPlayerObject::CancelJumpAdvance, 0, 0, 0x10000000, 0},
    {99, "ACTIVATE_SHAMAN", CPlayerObject::InteractSetup, CPlayerObject::InteractAdvance, 0, 0, 0, 0},
    {108, "DEATH", CPlayerObject::DeathSetup, CPlayerObject::DeathAdvance, CPlayerObject::DeathExit, 0, 0, 0},
    {110, "FALL_PANICKED", 0, 0, 0, 0, 0, 0},
    {111, "ON_FIRE", CPlayerObject::OnFireSetup, CPlayerObject::OnFireAdvance, CPlayerObject::OnFireExit, 0, 0, 0},
    {109, "LAND_LIGHT", CPlayerObject::SoftLandingSetup, CPlayerObject::SoftLandingAdvance, CPlayerObject::SoftLandingExit, 0, 0, 0},
    {112, "LAND_HARD", CPlayerObject::HardLandingSetup, CPlayerObject::HardLandingAdvance, CPlayerObject::HardLandingExit, 0, 0, 0},
    {114, "LAND_SPLAT", CPlayerObject::HardLandingSetup, CPlayerObject::HardLandingAdvance, CPlayerObject::HardLandingExit, 0, 0, 0},
    {115, "LAND_DIVE", 0, CPlayerObject::WaitForAnimEndThenGoToIdleMode, 0, 0, 0, 0},
    {116, "CELEBRATE_HEART_Pickup", CPlayerObject::CelebrateHeartSetup, CPlayerObject::CelebrateHeartAdvance, 0, 0, 0, 0},
    {117, "PUT_HEART_IN_GATE", CPlayerObject::PutHeartInGateSetup, CPlayerObject::PutHeartInGateAdvance, 0, 0, 0, 0},
    {118, "EXIT_GATE", 0, 0, 0, 0, 0, 0},
    {119, "DEATH_UNDERWATER_DROWNING", CPlayerObject::DeathSetup, CPlayerObject::DeathAdvance, CPlayerObject::DeathExit, 0, 0, 0},
    {120, "DEATH_UNDERWATER_FROZEN", CPlayerObject::DeathSetup, CPlayerObject::DeathAdvance, CPlayerObject::DeathExit, 0, 0, 0},
    {121, "DEATH_SQUASHED_OR_CRUSHED", CPlayerObject::DeathSetup, CPlayerObject::DeathAdvance, CPlayerObject::DeathExit, 0, 0, 0},
    {122, "DEATH_QUICKSAND", CPlayerObject::DeathSetup, CPlayerObject::DeathAdvance, CPlayerObject::DeathExit, 0, 0, 0},
    {123, "DEATH_LAVA", CPlayerObject::DeathSetup, CPlayerObject::DeathAdvance, CPlayerObject::DeathExit, 0, 0, 0},
    {124, "DEATH_FALL", CPlayerObject::DeathSetup, CPlayerObject::DeathAdvance, CPlayerObject::DeathExit, 0, 0, 0},
    {125, "DEATH_FALL_REGION", CPlayerObject::FallToDeathSetup, CPlayerObject::FallToDeathAdvance, CPlayerObject::FallToDeathExit, 0, 0, 0},
    {189, "FALLING_DEAD", CPlayerObject::DeadFallingSetup, CPlayerObject::DeadFallingAdvance, CPlayerObject::DeadFallingExit, 0, 0, 0},
    {209, "FALLING_DEAD", CPlayerObject::DeathSetup, CPlayerObject::DeathAdvance, CPlayerObject::DeathExit, 0, 0, 0},
    {190, "LANDED_DEAD", CPlayerObject::DeathSetup, CPlayerObject::DeathAdvance, CPlayerObject::DeathExit, 0, 0, 0},
    {126, "GET_GLIDE_POWERUP", CPlayerObject::GetPowerupSetup, CPlayerObject::GetPowerupAdvance, CPlayerObject::GetGlidePowerupExit, 0, 0, 0},
    {127, "GET_STONE_POWERUP", CPlayerObject::GetPowerupSetup, CPlayerObject::GetPowerupAdvance, CPlayerObject::GetStonePowerupExit, 0, 0, 0},
    {128, "GET_SWIM_POWERUP", CPlayerObject::GetPowerupSetup, CPlayerObject::GetPowerupAdvance, CPlayerObject::GetSwimPowerupExit, 0, 0, 0},
    {129, "LOSE_POWERUP", CPlayerObject::LosePowerupSetup, CPlayerObject::LosePowerupAdvance, CPlayerObject::LosePowerupExit, 0, 0, 0},
    {130, "SHOCKED", CPlayerObject::ShockedSetup, CPlayerObject::ShockedAdvance, CPlayerObject::ShockedExit, 0, 0, 0},
    {151, "SUNDIAL_IDLE", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {152, "SUNDIAL_TURN_RIGHT", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {153, "SUNDIAL_TURN_LEFT", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {154, "SUMO_PICKED_UP", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {155, "SUMO_PUNCHED", CPlayerObject::LinkEventModeSetup, CPlayerObject::SumoGrabAdvance, 0, 0, 0, 0},
    {156, "WARPGATE_START", CPlayerObject::LinkEventModeSetup, CPlayerObject::WarpGateModeAdvance, 0, 0, 0, 0},
    {157, "WARPGATE_IDLE", CPlayerObject::LinkEventModeSetup, CPlayerObject::WarpGateModeAdvance, 0, 0, 0, 0},
    {158, "WARPGATE_TURN_LEFT", CPlayerObject::LinkEventModeSetup, CPlayerObject::WarpGateModeAdvance, 0, 0, 0, 0},
    {159, "WARPGATE_TURN_RIGHT", CPlayerObject::LinkEventModeSetup, CPlayerObject::WarpGateModeAdvance, 0, 0, 0, 0},
    {160, "WARPGATE_ACTIVATE", CPlayerObject::LinkEventModeSetup, CPlayerObject::WarpGateModeAdvance, 0, 0, 0, 0},
    {192, "BREAKOUT_LEAN_LEFT", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {193, "BREAKOUT_LEAN_RIGHT", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {194, "RAFT_IDLE", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {195, "RAFT_FORWARD", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {196, "RAFT_BRAKE", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {197, "RAFT_TURN_RIGHT", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {198, "RAFT_TURN_LEFT", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {199, "GOT_HEART", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {131, "MOUNT_RIDE", 0, 0, 0, 0, 0, 0},
    {132, "DRAGONFLY_BRAKE", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {133, "DRAGONFLY_FALL", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {134, "DRAGONFLY_FLY", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {135, "DRAGONFLY_GET_OFF", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {136, "DRAGONFLY_GET_ON", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {137, "DRAGONFLY_IDLE", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {138, "DRAGONFLY_JUMP", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {139, "DRAGONFLY_LEAN_LEFT", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {140, "DRAGONFLY_LEAN_RIGHT", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {141, "BEAST_BRAKE", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {142, "BEAST_BUMPBACK", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {143, "BEAST_FALL", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {144, "BEAST_GET_OFF", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {145, "BEAST_GET_ON", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {146, "BEAST_IDLE", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {147, "BEAST_IDLE_ANTSY", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {148, "BEAST_IDLE_SHAKE", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {149, "BEAST_JUMP", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {150, "BEAST_RUN", 0, CPlayerObject::MountAdvance, 0, 0, 0, 0},
    {161, "INHIBITOR_SHAKE", CPlayerObject::InhibitorShakeSetup, CPlayerObject::InhibitorShakeAdvance, CPlayerObject::InhibitorShakeExit, 0, 0x100000, 0},
    {162, "INHIBITOR_BREAK", 0, CPlayerObject::WaitForAnimEndThenGoToIdleMode, CPlayerObject::InhibitorBreakExit, 0, 0x100000, 0},
    {187, "FAKE_RUN", 0, 0, 0, 0, 0, 0},
    {188, "FAKE_ALARM_BEHIND", 0, 0, 0, 0, 0, 0},
    {200, "GATE_BLAST_START", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {201, "GATE_BLAST_BUILDUP", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {202, "GATE_BLAST_FIRE", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {203, "GATE_BLAST_FINISH", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {204, "POWERUP_FINALE", CPlayerObject::LinkEventModeSetup, 0, 0, 0, 0, 0},
    {205, "CINEMA_CROUCH", CPlayerObject::CinemaCrouchSetup, 0, CPlayerObject::CinemaCrouchExit, 0, 0, 0},
    {163, "DUMMY_CLIMB_LEAP_UP_ANTICIPATION", 0, 0, 0, 0, 0, 0},
    {164, "DUMMY_CLIMB_LEAP_UP_FALL", 0, 0, 0, 0, 0, 0},
    {165, "DUMMY_CLIMB_LEAP_UP_CATCH", 0, 0, 0, 0, 0, 0},
    {166, "DUMMY_CLIMB_LEAP_LEFT_ANTICIPATION", 0, 0, 0, 0, 0, 0},
    {167, "DUMMY_CLIMB_LEAP_LEFT_FALL", 0, 0, 0, 0, 0, 0},
    {168, "DUMMY_CLIMB_LEAP_LEFT_CATCH", 0, 0, 0, 0, 0, 0},
    {169, "DUMMY_CLIMB_LEAP_RIGHT_ANTICIPATION", 0, 0, 0, 0, 0, 0},
    {170, "DUMMY_CLIMB_LEAP_RIGHT_FALL", 0, 0, 0, 0, 0, 0},
    {171, "DUMMY_CLIMB_LEAP_RIGHT_CATCH", 0, 0, 0, 0, 0, 0},
    {172, "DUMMY_JUMP_SLOWING", 0, 0, 0, 0, 0, 0},
    {184, "DUMMY_WATER_LEAP_SLOWING", 0, 0, 0, 0, 0, 0},
    {174, "POLE_LAND_ON_TOP", 0, 0, 0, 0, 0, 0},
    {175, "FP_TURN_LEFT", 0, 0, 0, 0, 0, 0},
    {176, "FP_TURN_RIGHT", 0, 0, 0, 0, 0, 0},
    {177, "IDLE_TWITCH", 0, 0, 0, 0, 0, 0},
    {178, "IDLE_TWITCH_WORLD1", 0, 0, 0, 0, 0, 0},
    {179, "IDLE_TWITCH_WORLD2", 0, 0, 0, 0, 0, 0},
    {180, "IDLE_TWITCH_WORLD3", 0, 0, 0, 0, 0, 0},
    {181, "IDLE_TWITCH_WORLD4", 0, 0, 0, 0, 0, 0},
    {182, "IDLE_TWITCH_WORLD5", 0, 0, 0, 0, 0, 0},
    {183, "IDLE_TWITCH_WORLD6", 0, 0, 0, 0, 0, 0},
    {185, "DUMMY_SLOPE_LEAN_LEFT", 0, 0, 0, 0, 0, 0},
    {186, "DUMMY_SLOPE_LEAN_RIGHT", 0, 0, 0, 0, 0, 0},
    {206, "LOSE_GLIDE_POWERUP", CPlayerObject::LoseGlidePowerupSetup, CPlayerObject::LoseGlidePowerupAdvance, CPlayerObject::LoseGlidePowerupExit, 0, 0, 0},
    {207, "LOSE_SWIM_POWERUP", CPlayerObject::LoseSwimPowerupSetup, CPlayerObject::LoseSwimPowerupAdvance, CPlayerObject::LoseSwimPowerupExit, 0, 0, 0},
    {208, "LOSE_STONE_POWERUP", CPlayerObject::LoseStonePowerupSetup, CPlayerObject::LoseStonePowerupAdvance, CPlayerObject::LoseStonePowerupExit, 0, 0, 0},
    {225, "TURN_KNEE_UP", 0, 0, 0, 0, 0, 0},
    {227, "TURN_TO_RUN_RIGHT", 0, 0, 0, 0, 0, 0},
    {228, "TURN_TO_RUN_LEFT", 0, 0, 0, 0, 0, 0},
    {226, "TURN_LOWER_KNEE", 0, 0, 0, 0, 0, 0},
    {229, "OPEN_DOORS", 0, 0, 0, 0, 0, 0},
    {241, "CELEBRATION", 0, 0, 0, 0, 0, 0},
    {240, "IGNITE_GAUNTLETS", CPlayerObject::IgniteGauntletsSetup, CPlayerObject::IgniteGauntletsAdvance, CPlayerObject::IgniteGauntletsExit, 0, 0, 0},
    {242, "SMART_BOMB", CPlayerObject::SmartBombSetup, CPlayerObject::SmartBombAdvance, CPlayerObject::SmartBombExit, 0, 0, 0},
    {113, "LAND_HARD_IDLE", 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};
// The buttons of the player
extern const CPlayerActions::CAction s_actions[]  = {
    {0x1000, 0, 4, 0, 4, &CPlayerObject::HandleJumpButtonPress, &CPlayerObject::HandleJumpButtonHold, {0, 0, 0, 0, 0}, 0, 0},
    {0x2000, 0, 4, 0, 4, &CPlayerObject::HandleActionButtonPress, 0, {0, 0, 0, 0, 0}, 0, 1},
    {0x80, 0, 4, 0x80, 4, &CPlayerObject::HandleSwingAgainButtonPress, 0, {0, 0, 0, 0, 0}, 0, 11},
    {0x20, 0, 4, 0, 4, &CPlayerObject::HandleCrouchButtonPress, 0, {0, 0, 0, 0, 0}, 0, 7},
    {0x80, 0, 4, 0, 4, &CPlayerObject::HandleMightyGauntletsButtonPress, 0, {0, 0, 0, 0, 0}, 0, 7},
    {0x0, 0, 4, 0, 0, 0, 0, {0, 0, 0, 0, 0}, &CPlayerObject::m_stickX, 0},
    {0x0, 0, 4, 0, 1, &CPlayerObject::HandleJoystickMovementAxes, &CPlayerObject::HandleJoystickMovementAxes, {0, 0, 0, 0, 0}, &CPlayerObject::m_stickY, 0},
    {0x400, 0, 4, 0, 4, &CPlayerObject::HandleFirstPersonToggle, 0, {0, 0, 0, 0, 0}, 0, 0},
    {0xa0, 0, 4, 0, 4, &CPlayerObject::HandleFlyModeJustStarted, 0, {0, 0, 0, 0, 0}, 0, 4},
    {0x20, 0, 4, 0, 4, 0, 0, {0, 0, 0, 0, 0}, 0, 6},
    {0x80, 0, 4, 0, 4, 0, 0, {0, 0, 0, 0, 0}, 0, 5},
};


// 0x80167640 (512 bytes)
CPlayerObject::CPlayerObject(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) {
    Initialize();
    m_horizontalSpeed = 0.0f;
    m_yawStep = 0.0f;
    m_pitchStep = 0.0f;
    SetPosition(0.0f, 50.0f, 0.0f);
    m_stickX = 0.0f;
    m_stickY = 0.0f;
    m_desiredSpeed = 0.0f;
    unknown14416[1] = 0.0f;
    m_timeSinceLanding = 0.0f;
    unknown2124 = 0;
    unknown2132 = 0;
    m_interests.unknown104[0] = 2;
    unknown2676 = 0.0f;
    unknown14336 = 0.0f;
    m_interests.m_isActive = 0;
    m_movingHand = 2;
    m_interests.m_blend = 0.0f;
    m_kinds |= 8;
}
static inline bool HasTarget(const ActorRef& actor) {
    bool result = true;
    if (!actor.m_target) {
        result = false;
    }
    return result;
}

// 0x80167840 (336 bytes)
CPlayerObject::~CPlayerObject() {
    if (HasTarget(m_message)) {
        m_message->End();
        m_message.Link(0);
    }
    DeleteWallClimbers();
}
extern "C" void AddSphereParts__18CCollisionGeometryFif(void*, int, float);
extern "C" void SetPlayer__17CVexxFireBallModeFP13CPlayerObject(void*, void*);
extern "C" { extern vector3 vPLAYER_COLL_SPHERE_CROUCHEDMID_POS; }
extern "C" { extern float fPLAYER_COLL_SPHERE_KNOCKEDBACK_RADIUS; }
extern "C" { extern vector3 vPLAYER_COLL_SPHERE_KNOCKEDBACK_POS; }

// 0x80167990 (936 bytes)
void CPlayerObject::InitializeCollisionSpheres() {
    vector3 temp;
    CCollisionGeometry* r164 = m_collision.Get();
    AddSphereParts__18CCollisionGeometryFif(r164, 9, 0.0f);

    CCollisionPart** arr = m_collision.Get()->m_parts.m_first;
    CCollisionPart* o0 = arr[0];
    CCollisionPart* o1 = arr[1];
    CCollisionPart* o2 = arr[2];
    CCollisionPart* o3 = arr[3];
    CCollisionPart* o4 = arr[4];

    o0->SetRadius(fPLAYER_COLL_SPHERE_FEET_RADIUS);
    o0->m_info.m_position = vPLAYER_COLL_SPHERE_FEET_POS;
    o0->m_isSolid = 1;
    o0->m_isActive = 1;

    o1->SetRadius(fPLAYER_COLL_SPHERE_MIDDLE_RADIUS);
    o1->m_info.m_position = vPLAYER_COLL_SPHERE_MIDDLE_POS;
    o1->m_isSolid = 1;
    o1->m_isActive = 1;

    o2->SetRadius(fPLAYER_COLL_SPHERE_HEAD_RADIUS);
    o2->m_info.m_position = vPLAYER_COLL_SPHERE_HEAD_POS;
    o2->m_isSolid = 1;
    o2->m_isActive = 1;

    o3->SetRadius(fPLAYER_COLL_SPHERE_GRABTEST_RADIUS);
    o3->m_info.m_position = vPLAYER_COLL_SPHERE_GRABTEST_POS;
    o3->m_isActive = 1;
    o3->m_isSolid = 0;

    o4->SetRadius(fPLAYER_COLL_SPHERE_CROUCHEDMID_RADIUS);
    o4->m_info.m_position = vPLAYER_COLL_SPHERE_CROUCHEDMID_POS;
    o4->m_isSolid = 0;
    o4->m_isActive = 0;

    CCollisionPart** arr2 = m_collision.Get()->m_parts.m_first;
    CCollisionPart* o5 = arr2[5];
    CCollisionPart* o6 = arr2[6];
    CCollisionPart* o7 = arr2[7];

    o5->SetRadius(fPLAYER_COLL_SPHERE_FEET_RADIUS);
    o5->m_isSolid = 0;
    o5->m_isActive = 0;
    temp = vPLAYER_COLL_SPHERE_FEET_POS;
    {
        float y = temp.y;
        temp.y = temp.z;
        temp.z = -y;
    }
    o5->m_info.m_position = temp;

    o6->SetRadius(fPLAYER_COLL_SPHERE_MIDDLE_RADIUS);
    o6->m_isSolid = 0;
    o6->m_isActive = 0;
    temp = vPLAYER_COLL_SPHERE_MIDDLE_POS;
    {
        float y = temp.y;
        temp.y = temp.z;
        temp.z = -y;
    }
    o6->m_info.m_position = temp;

    o7->SetRadius(fPLAYER_COLL_SPHERE_HEAD_RADIUS);
    o7->m_isSolid = 0;
    o7->m_isActive = 0;
    temp = vPLAYER_COLL_SPHERE_HEAD_POS;
    {
        float z = temp.z;
        temp.z = -temp.y;
        temp.y = z;
    }
    o7->m_info.m_position = temp;

    CCollisionPart* o8 = m_collision.Get()->m_parts.m_first[8];
    o8->SetRadius(fPLAYER_COLL_SPHERE_KNOCKEDBACK_RADIUS);
    o8->m_info.m_position = vPLAYER_COLL_SPHERE_KNOCKEDBACK_POS;
    o8->m_isSolid = 0;
    o8->m_isActive = 0;
    unknown14460 = 0.0f;

    SetPlayer__17CVexxFireBallModeFP13CPlayerObject(&m_gauntlets, this);
}
extern "C" const char lbl_802770E8[];
  // ""
struct CRange {
    int m_low;
    int m_high;
};
class CActorTree;
// Goes through the actors with the same name
struct CNamesakeIterator {
    CActor* m_actor;

    operator CActor*() const { return m_actor; }
    CNamesakeIterator& operator++() {
        m_actor = m_actor->m_nextOfSameName;
        return *this;
    }
};
struct CGameParts {
    char unknown0[176];
    void* m_histories;    // 176
    char unknown180[96];
    int unknown276;
    char unknown280[188];
    void* m_worldActor;   // 468
};
extern "C" { extern CPlayerParameters g_PlayerParameters; }
extern "C" { extern CRange fPLAYER_INTEREST_FOV; }
extern "C" int FindIndex__10CHotPointsCFPCc(const void*, const char*);
extern "C" void SetActions__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_FPCQ268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_7CActioni(void*, const char*, int);
extern "C" CNamesakeIterator FirstActorByName__10CActorTreeCFPCc(const CActorTree*, const char*, ...);
extern "C" void Initialize__16CInterestManagerFP6CActori7vector2i(void*, CPlayerObject*, int, CRange, int);
extern "C" void InitializeWallClimbers__13CPlayerObjectFP6CLevel(CPlayerObject*, CLevel*);
extern "C" int WorldActor_Get__FPv(void*);
extern "C" void WorldActor_Set__FPvP6CActor(void*, void*);
extern "C" void* __nw__FUi(unsigned int);
extern "C" void* __ct__8CGameHUDFPC7CCamera(void*, int);
extern "C" CActor* __ct__19CTextMessageHandlerFv(void*);
extern "C" void Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(CActor*, const char*, color, CActor*, int, int, int, float, const color*, int);
extern "C" const int& max_i___5x_stdFRCiRCi(const int&, const int&);
extern "C" void SetHealth__6CActorFfii(CActor*, int, int, float);
extern "C" void UseGroundInfo__6CActorFi(CActor*, int);
extern "C" int SpawnActor__6CLevelFP6CActorP6CActor(CLevel*, CActor*, CActor*);
static inline bool HasReferee(const CPlayerObject* player) {
    bool result = true;
    if (!player->m_miniGameAI) {
        result = false;
    }
    return result;
}

// 0x80167D38 (1484 bytes)
void CPlayerObject::Setup() {
    CGameParts* game = reinterpret_cast<CGameParts*>(_g_JinxedGame);
    m_ground.Reset(0, 0);
    unknown14384 = this;
    float heading = RotationsOf(this).y;
    SetRotations(0.0f, heading, 0.0f);
    CLevel* level = m_level;
    SetCollides(1);
    AddPublicSetting(static_cast<PublicSettingType>(0x10000));
    m_privateSettings |= 0xA000;
    AddPublicSetting(static_cast<PublicSettingType>(0x80000));
    m_trackingY = m_position.y + 0.5f;
    m_livesItem = reinterpret_cast<int>(FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, GameHistory__13ResourceNames, 1));
    m_healthItem = reinterpret_cast<int>(FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, GameHistory__13ResourceNames, 2));
    unknown1464 = reinterpret_cast<int>(FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, GameHistory__13ResourceNames, 130));
    unknown2804 = reinterpret_cast<int>(FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, GameHistory__13ResourceNames, 66));
    if (!(Flags__6CLevelCFv(m_level) & 16)) {
        m_carryPoint = FindIndex__10CHotPointsCFPCc(m_typeInfo->m_hotPoints, "CarryingObject");
    }
    if (!HasReferee(this)) {
        SetActions__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_FPCQ268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_7CActioni(&unknown1328, reinterpret_cast<const char*>(s_actions), 11);
    }
    const char* entrance = m_level->m_entrance;
    m_entrance.Clear();
    if (entrance && *entrance) {
        CNamesakeIterator it = FirstActorByName__10CActorTreeCFPCc(m_level->m_actors, entrance);
        CActor* point = it;
        if (!point) {
            LogWarning__5CGameFPCce(game, "Could not find entrance point '%s'", entrance);
        } else {
            SetPosition(point->m_position);
            SetRotations(RotationsOf(point));
            ++it;
            if (it) {
                LogWarning__5CGameFPCce(game, "There was more than one entrance point '%s'", entrance);
            }
            GetJinxedCamera()->SetFocusActor(this, 1);
            m_entrance = entrance;
        }
    }
    CActor::Setup();
    AddPublicSetting(static_cast<PublicSettingType>(0x1000));
    AddPublicSetting(static_cast<PublicSettingType>(0x40000));
    CTargetFinder& finder = m_targetFinder;
    finder.m_owner = this;
    finder.m_maxAngle = m_parameters.m_target.fRange * 0.017453292f;
    finder.m_range = m_parameters.m_target.fMaxTargetRadius * m_parameters.m_target.fMaxTargetRadius;
    Initialize__16CInterestManagerFP6CActori7vector2i(&m_interests, this, 1, fPLAYER_INTEREST_FOV, 0);
    unknown14404 = 0;
    unknown14412 = 0;
    unknown14408 = 1;
    m_climb.StopClimbing();
    unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
    unknown14304[1] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
    g_PlayerParameters = m_parameters;
    UseGroundInfo__6CActorFi(this, 1);
    InitializeInventory();
    float mass = Flags__6CLevelCFv(m_level) & 16 ? 12.0f : 40.0f;
    m_physics->m_maximumSpeed = mass;
    m_physics->m_gravity = fPLAYER_GRAVITY_EFFECT;
    m_physics->m_friction = 1.0f;
    m_physics->m_elasticity = 0.0f;
    InitializeWallClimbers__13CPlayerObjectFP6CLevel(this, level);
    unknown3616 = 0;
    void* world = game->m_worldActor;
    if (!WorldActor_Get__FPv(world)) {
        WorldActor_Set__FPvP6CActor(world, __ct__8CGameHUDFPC7CCamera(__nw__FUi(680), 0));
    }
    if (m_level->m_properties.m_flags & 1) {
        CActor* message = __ct__19CTextMessageHandlerFv(__nw__FUi(696));
        m_message.Link(message);
        SpawnActor__6CLevelFP6CActorP6CActor(level, message, 0);
        Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(message, lbl_802770E8, color(0), 0, 0, 0, 0, -1.0f, 0, 0);
    }
    SetMode(1);
    InitializePoleActorList();
    if (Flags__6CLevelCFv(m_level) & 16) {
        GetJinxedCamera()->AddActorToKeepInView(this, 1, 0, 1);
    } else {
        int health = max_i___5x_stdFRCiRCi(HealthInHistory(), 1);
        SetHealth__6CActorFfii(this, 1, 1, static_cast<float>(health));
        SetHealthInHistory(health);
    }
    game->unknown276 = 0;
}
extern "C" void clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(void*);
extern "C" void push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(void*, void*);
extern "C" void __pp__Q210CActorTree14CConstIteratorFv(void*);
class CActorTree {
public:
    CActor* m_first;
    int unknown4;
    int m_count;  // 8

    class CIterator {
    public:
        CIterator() {}
        CIterator(const CActorTree* tree) : m_node(tree->m_count != 0 ? tree->m_first : 0) {}
        bool HasMore() const { return m_node != 0; }
        CActor* operator*() const { return m_node; }

        CActor* m_node;
    };
    class CConstDeepIterator {
    public:
        CConstDeepIterator(const CActorTree* tree) : m_node(tree->m_count != 0 ? tree->m_first : 0) {}
        bool HasMore() const { return m_node != 0; }
        CActor* operator*() const { return m_node; }

        CActor* m_node;
    };
};

// 0x80168304 (168 bytes)
void CPlayerObject::InitializePoleActorList() {
    clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(&unknown2688);

    CLevel* level = m_level;
    CActorSiblings* tree = reinterpret_cast<CActorSiblings*>(level->m_actors);

    CActor* r11 = 0;
    if (tree->m_count != 0) {
        r11 = *(CActor**)tree;
    }

    CActorTree::CIterator it;
    it.m_node = r11;
    CActor* actor;

    while (it.HasMore()) {
        CActor* cur = it.m_node;
        int flag = 1;
        actor = cur;
        int f = cur->m_kinds;
        if (!(f & 0x20000000)) flag = 0;
        if (flag) push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(&unknown2688, &actor);
        __pp__Q210CActorTree14CConstIteratorFv(&it);
    }
}
extern "C" const char lbl_80279EC0[] = "JINX_MODEL.ATF";
  // of LoadGeometry__13CPlayerObjectFPCci, at the end of the file
static inline CWallClimber* NewClimber(CLevel* level) {
    return new CWallClimber(level, fPLAYER_HAND_COLLRADIUS, x_cos__Ff(fPLAYER_CLIMB_MIN_WALL_SLOPE_DEG * 0.017453292f), 7, x_cos__Ff(fPLAYER_CLIMB_MAX_WALL_SLOPE_DEG * 0.017453292f), 1, x_cos__Ff(fPLAYER_CLIMB_MIN_INSIDE_CORNER_DEG * 0.017453292f), 4,
                            x_cos__Ff(fPLAYER_CLIMB_MAX_OUTSIDE_CORNER_DEG * 0.017453292f));
}

// 0x801683AC (376 bytes)
extern "C" void InitializeWallClimbers__13CPlayerObjectFP6CLevel(CPlayerObject* self, CLevel* level) {
    x_memset__FPvii(&self->m_leftClimber, 0, 12);
    self->m_leftClimber = NewClimber(level);
    self->m_rightClimber = NewClimber(level);
}

// 0x80168524 (120 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" void SetCollisionPartsForMode__13CPlayerObjectFUcUc(CPlayerObject* self, unsigned char collides, unsigned char blocks) {
    CCollisionGeometry* geometry = self->m_collision.Get();
    CCollisionPart* feet = geometry->m_parts.m_first[0];
    CCollisionPart* middle = geometry->m_parts.m_first[1];
    CCollisionPart* head = geometry->m_parts.m_first[2];
    feet->m_isSolid = 0;
    feet->m_isActive = 0;
    middle->m_isSolid = 0;
    middle->m_isActive = 0;
    head->m_isSolid = blocks;
    head->m_isActive = collides;
    head->SetRadius(fPLAYER_COLL_SPHERE_HEAD_RADIUS * 0.7f);
}
struct CFlashTexture {
    int unknown0;
    int m_id;
};
extern "C" { extern CFlashTexture s_FlashMaterialIndices[3]; }
extern "C" { extern ActorRef m_pSumo__Q26Bosses6CSumo1; }
extern "C" matrix4& __amu__7matrix4FRC7matrix4(matrix4* self, const matrix4& other);
extern "C" int PauseScreenActive__11CJinxedGameFv(void*);
extern "C" void SetObjectToWorld__6CActorFRC7matrix4(CActor*, const matrix4&);
extern "C" void DRAW_SetL2W__FPC7matrix4PC7matrix4(const matrix4*, const matrix4*);
struct CDrawScope {
    ~CDrawScope() { DRAW_SetL2W__FPC7matrix4PC7matrix4(0, 0); }
};
struct CMachineSeat {
    char unknown0[232];
    int m_hotPoint;
    int m_seat;
};
static inline void Translate(matrix4& m, const vector3& v) {
    float x = m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z;
    float y = m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z;
    float z = m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z;
    float w = m.M[0][3] * v.x + m.M[1][3] * v.y + m.M[2][3] * v.z;
    m.M[3][0] += x;
    m.M[3][1] += y;
    m.M[3][2] += z;
    m.M[3][3] += w;
}
struct CTurnZ : matrix4 {
    CTurnZ(float angle) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        M[3][2] = 0.0f;
        M[3][1] = 0.0f;
        M[3][0] = 0.0f;
        M[2][3] = 0.0f;
        M[2][1] = 0.0f;
        M[2][0] = 0.0f;
        M[1][3] = 0.0f;
        M[1][2] = 0.0f;
        M[0][3] = 0.0f;
        M[0][2] = 0.0f;
        M[3][3] = 1.0f;
        M[2][2] = 1.0f;
        M[1][0] = -s;
        M[0][1] = s;
        M[0][0] = c;
        M[1][1] = c;
    }
};
static inline float InvulnerableLeft(const CActor* actor) { return actor->m_health.Get() ? actor->m_health->m_hitStunLeft : 0.0f; }
static inline float InvulnerableTime(const CActor* actor) { return actor->m_health.Get() ? actor->m_health->m_hitStunTime : 0.0f; }
static inline const CFlashTexture& FlashTexture(int i) { return s_FlashMaterialIndices[i]; }

// 0x8016859C (1160 bytes)
void CPlayerObject::Render() {
    if (DrivingMachinePart()) {
        CActor* machine = DrivingMachinePart();
        const CMachineSeat* seat = reinterpret_cast<const CMachineSeat*>(machine->FindMachineConnection(this));
        if (seat && seat->m_seat >= 0 && seat->m_hotPoint >= 0) {
            matrix4 world;
            GetHotPoint__6CActorCFiR7matrix4(machine, seat->m_hotPoint, world);
            if (machine == m_pSumo__Q26Bosses6CSumo1.Get()) {
                const float side = -0.75f;
                const float drop = -0.6f;
                const float angle = -1.5707964f;
                Translate(world, vector3(side, -(m_height * CActor::GetScale()->y) + drop, 0.0f));
                __amu__7matrix4FRC7matrix4(&world, CTurnZ(angle));
            } else {
                vector3 offset(0.0f, -(m_height * CActor::GetScale()->y), 0.0f);
                Translate(world, offset);
            }
            SetObjectToWorld__6CActorFRC7matrix4(this, world);
        }
    }
    if (!PauseScreenActive__11CJinxedGameFv(_g_JinxedGame)) {
        if (!IsDead(this)) {
            if (InvulnerableLeft(this) > 0.0001f || m_flashOn > 0) {
                CMesh* mesh = m_geometry->m_mesh;
                if (m_flashOff > 0) {
                    if (m_flashOff >= m_flashInterval) {
                        m_flashOff = 0;
                    } else {
                        m_flashOff++;
                    }
                } else if (m_flashOn > 0) {
                    if (m_flashOn > 1) {
                        mesh->ForceMaterial(-1);
                        m_flashOn = 0;
                        m_flashOff = 1;
                        m_flashInterval = 15 - static_cast<int>(InvulnerableLeft(this) / InvulnerableTime(this) * 15.0f);
                    } else {
                        m_flashOn++;
                    }
                } else {
                    mesh->ForceMaterial(FlashTexture(m_flashTexture).m_id);
                    m_flashOn = 1;
                }
            }
        } else {
            m_geometry->m_mesh->ForceMaterial(-1);
            m_flashOn = 0;
        }
    }
    CDrawScope scope;
    CActor::Render();
}

// 0x80168A24 (248 bytes)
void CPlayerObject::HandleExitFromRegion(CRegion& region) {
    CActorMode* currentRegion = m_mode.Get();
    int currentRegionType = 0;
    if (currentRegion != 0)
        currentRegionType = currentRegion->m_current;
    if (currentRegionType == 27)
        return;

    // A region is an actor. Its density is above 0 when it is a fluid.
    CFloatingPhysics* fluid = reinterpret_cast<CActor&>(region).m_floatingPhysics.Get();
    float waterHeight = fluid != 0 ? fluid->m_density : 0.0f;

    if (waterHeight > 0.0f && (unknown105 & 0x20) == 0)
    {
        ExitWater();
        return;
    }

    CActorHealth* pPhysVel = m_health.Get();
    int resetPhysics = 0;
    if (pPhysVel == 0)
        resetPhysics = 1;
    else if (pPhysVel->m_health <= 0.0f)
        resetPhysics = 1;

    if (resetPhysics != 0)
    {
        if (m_physics == 0)
            AddPhysics();

        CBasicPhysics* phys = m_physics;
        vector3* velocity = &phys->m_velocity;
        velocity->z = 0.0f;
        velocity->y = 0.0f;
        velocity->x = 0.0f;
        return;
    }

    CActor::HandleExitFromRegion(region);
}
extern "C" CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const ActorRef*);
extern "C" void SetLookatYBlendOverride__13CJinxedCameraFf(CJinxedCamera*, float);
static inline void Approach(float& value, float target, float rate, int ticks) { FloatBlend__FffRffi(value, target, value, rate, ticks); }
static inline const vector3& LastPosition(const CActor* actor) { return actor->m_lastPosition; }
static inline bool HasState(const CActor* actor, unsigned int mask) { return (actor->m_privateSettings & mask) != 0; }
static inline CActor* Platform(const CActor* actor) { return actor->m_associates.Get() != 0 ? __opP6CActor__Ct8safe_ptr1Z6CActor(&actor->m_associates->m_carrier) : 0; }

// 0x80168B1C (668 bytes)
void CPlayerObject::ManageCamera(float elapsed) {
    if (HasState(this, 0x80000)) {
        CJinxedCamera* camera = GetBlendedCamera();
        if (camera) {
            camera->m_softLookAtTime = 0.07f;
        }
    }
    if (m_slowTrackingTime > 0.0f || HasAnyModeFlags(0x200000)) {
        m_trackingRate = 0.1f;
    } else {
        Approach(m_trackingRate, 1.0f, 0.2f, (int)(elapsed / lbl_8026D6B8));
    }
    m_slowTrackingTime -= elapsed;
    UpdateCameraTrackingPosition(elapsed);
    if (Platform(this) && !HasCategory(Platform(this), 2)) {
        vector3 movement = PositionOf(this);
        movement -= LastPosition(this);
        GetJinxedCamera()->AddFollowAdditionalMovement(movement);
        SetLookatYBlendOverride__13CJinxedCameraFf(GetJinxedCamera(), 0.5f);
    } else if (!IsOnWaterSurface() && (RunningUphill() > 0.1f || RunningDownhill() > 0.1f) && !GetJinxedCamera()->UserMovingCamera()) {
        vector3 movement = PositionOf(this);
        movement -= LastPosition(this);
        movement.x = 0.0f;
        movement.z = 0.0f;
        GetJinxedCamera()->AddFollowAdditionalMovement(movement);
        SetLookatYBlendOverride__13CJinxedCameraFf(GetJinxedCamera(), 0.5f);
    }
}
extern "C" void UpdateBattleCamDistance__13CPlayerObjectFv(CPlayerObject* self);

// 0x80168DB8 (228 bytes)
void CPlayerObject::ManageBattleCam() {
    int behavior = Flags__6CLevelCFv(
        m_level);
    if ((behavior & 0x10) != 0)
        return;

    int flags = m_battleCamIsOn;

    if (flags == 0)
    {
        CActorMode* region = m_mode.Get();
        int regionId = 0;
        if (region != 0)
            regionId = region->m_current;
        if (regionId != 27)
            goto afterCamera;
    }

    {
        CActorHealth* pVec = m_health.Get();
        bool skip = pVec == 0 || pVec->m_health <= 0.0f;
        if (!skip)
        {
            if (_g_JinxedGame->unknown340 != 0)
            {
                UpdateBattleCamDistance__13CPlayerObjectFv(this);
                return;
            }
        }
    }

afterCamera:
    if (GetJinxedCamera() != 0)
    {
        GetJinxedCamera()->RemoveAllActorsToKeepInView();
    }
}

// 0x80168E9C (524 bytes)
void CPlayerObject::UpdateBattleCamTargets() {
    int ok = 0;
    if (HasAnyModeFlags(0x40000)) {
        CCollision hit;
        vector3 pos = m_position;
        vector3 dir = ForwardInWorld();
        float radius = 0.5f;
        float length = x_sqrt__Ff(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        float scale = length > 0.0f ? radius / length : 0.0f;
        dir.x *= scale;
        dir.y *= scale;
        dir.z *= scale;
        vector3* p = &pos;
        vector3* d = &dir;
        float zero = 0.0f;
        if (!m_level->FindClosestBlockingCollisionFromSphere(hit, this, 3, *p, *d, zero)) {
            pos = m_position;
            pos.x += dir.x;
            pos.y += dir.y;
            pos.z += dir.z;
            d->y = -1.5f;
            dir.x = zero;
            d->z = zero;
            if (m_level->FindClosestBlockingCollisionFromSphere(hit, this, 3, *p, *d, zero)) {
                if (!SurfaceIsWall(hit.m_contact.m_normal)) goto done;
            }
            ok = 1;
        }
    }
done:
    if (ok) {
        unknown2380 = 1;
        if (!m_physics) AddPhysics();
        CBasicPhysics* physics = m_physics;
        vector3* vel = &physics->m_velocity;
        vel->z = 0.0f;
        vel->y = 0.0f;
        physics->m_velocity.x = 0.0f;
    }
}
extern "C" void Update__20CRecentPlayerAttacksFfR6CLevel(void*, float, CLevel*);
extern "C" void Update__17CVexxFireBallModeFf(void*, float);
extern "C" int IsPoleClimbing__13CPlayerObjectCFv(CPlayerObject*);
extern "C" void Update__16CInterestManagerFf(void*, float);
extern "C" void Update__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_FfP13CPlayerObject(void*, CPlayerObject*, float);
extern "C" void Clear__14CRecentVictims(void*);
extern "C" int empty__Q25x_std66list_17safe_ptr_Q25x_std30allocator_17safe_ptr__CFv(const void*);
extern "C" void ReleaseJoystick__6CActorFv(CActor*);
struct CControls {
    char field0[36];
    CJoystick joystick;  // 36
    char field44[8];

    void SetJoystick(CJoystick j) { joystick = j; }
};
static inline void SetController(CPlayerObject* self, int number) {
    self->SetJoystick(CJoystick(number));
    reinterpret_cast<CControls*>(&self->unknown1328)[0].SetJoystick(CJoystick(number));
    self->SetJoystickNumber(number + 1);
    CJoystick unused(number);
}
static inline bool IsControlled(CPlayerObject* self) {
    bool result = false;
    if (self->m_joystick && self->JoystickIsActive()) {
        result = true;
    }
    return result;
}
static inline bool IsFollowing(const CPlayerObject* self) {
    bool result = true;
    if (!self->m_miniGameAI) {
        result = false;
    }
    return result;
}
static inline bool HasTarget(const CTarget& target) {
    bool result = true;
    if (!target.m_actor) {
        result = false;
    }
    return result;
}
static inline bool HasDied(const CActor* actor) {
    bool result = false;
    if (!actor->m_health.Get() || actor->m_health->m_health <= 0.0f) {
        result = true;
    }
    return result;
}
static inline eMascotAIMode CurrentMode(const CActor* actor) { return static_cast<eMascotAIMode>(HasNoMode(actor) ? 0 : actor->m_mode->m_current); }
static inline void Divide(vector3& v, float value) { v *= 1.0f / value; }
static inline float Square(float x) { return x * x; }
static inline float HeadingOf(const vector3& v) { return -x_atan2__Fff(v.x, v.z); }
struct CFollowed {
    char unknown0[648];
    vector3 m_heading;
};

// 0x801690A8 (2760 bytes)
void CPlayerObject::Update(float time) {
    SetupPlayerShadowLightPosition();
    if (unknown2104 > 0.0f) {
        unknown2104 -= time;
        if (unknown2104 <= 0.0f) {
            bool wasControlled = IsControlled(this);
            int number = FindController__16CGameControllersFUi(_g_JinxedGame->controllers);
            if (number == 8) {
                SetController(this, 0);
            } else {
                SetController(this, number);
            }
            if (!wasControlled) {
                ReleaseJoystick__6CActorFv(this);
            }
        }
    }
    float fullTime = time;
    if (empty__Q25x_std66list_17safe_ptr_Q25x_std30allocator_17safe_ptr__CFv(&m_inhibitors) != 1) {
        time *= m_parameters.m_break.fInhibitedTimeScale;
    }
    unknown2100 -= time;
    if (unknown3484 > 0.0f) {
        unknown3484 -= time;
        CDebugI_PrintToScreen_802269B0(Bruce, "fall scale timer : %6.3f", 10.0f, 300.0f, unknown3484);
    }
    Update__20CRecentPlayerAttacksFfR6CLevel(&m_recentAttacks, time, m_level);
    Update__17CVexxFireBallModeFf(&m_gauntlets, time);
    UpdateBattleCamTargets();
    Update__16CInterestManagerFf(&m_interests, time);
    UpdateHeadTracking(time);
    m_climb.Update(time);
    UpdateFootTracking(time);
    UpdateLeaning(time);
    BlendRelativeHandMidpoint();
    ManageBattleCam();
    float scale = 1.0f;
    if (m_powerup == 1 && m_level->m_timeWarp != 0.0f && m_level->m_timeWarpRamp > 0.0f) {
        scale = m_level->m_timeWarpDuration / m_level->m_timeWarpRamp;
        time *= scale;
    }
    UpdateCrushResponse(time);
    if (unknown1988 > 0) {
        --unknown1988;
        if (unknown1988 == 0) {
            unknown1980 = 0;
        }
    }
    if (!unknown2124 && VelocityOf(this).y <= -1.0f && ModeOf(this) != 33 && ModeOf(this) != 34 && ModeOf(this) != 35 && m_airControl > 0.0f
        && !(unknown105 & 0x20)) {
        unknown644 += time;
    } else {
        unknown644 = 0.0f;
    }
    if (unknown14336 > 0.0f) {
        unknown14336 -= time;
        if (unknown14336 < 0.0f) {
            unknown14336 = 0.0f;
        }
    }
    if (Noise() > 0.0f) {
        SetNoise(Noise() - time * 5.0f);
    }
    AddNoise(reinterpret_cast<const float*>(GetModeData(CurrentMode(this)))[3]);
    static int bWasFast = 0;
    bWasFast = Square(VelocityOf(this).x) + Square(VelocityOf(this).z) > Square(5.9f) || bWasFast;
    m_horizontalSpeed = (VelocityOf(this) - m_groundForward * VelocityOf(this).Dot(m_groundForward)).Length();
    CheckForCarriedActorDisappearing();
    if (!IsFollowing(this)) {
        unknown2656 += time;
        if (IsControlled(this)) {
            Update__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_FfP13CPlayerObject(&unknown1328, this, time);
            UpdatePendingButtonPresses(time);
        } else {
            m_stickY = m_stickX = 0.0f;
        }
    } else {
        m_heading = reinterpret_cast<CFollowed*>(m_miniGameAI)->m_heading;
        m_stickAngle = HeadingOf(m_heading);
        m_stickY = m_stickX = 0.0f;
    }
    ManageInhibitedState(fullTime);
    if (HasTarget(m_targetFinder.m_best)) {
        if (unknown2880 > m_parameters.m_target.fMaxTimeUntilTargetsCleared) {
            m_targetFinder.m_best.Reset();
        } else {
            unknown2880 += time;
        }
    }
    PlayerPrintDebugInfo();
    UpdateTimeSinceLastLanding(time);
    unknown2680 += time;
    unknown2200 = RotationsOf(this).y;
    if (!IsPoleClimbing__13CPlayerObjectCFv(this) && unknown2708 <= 0.0f && !HasDied(this)) {
        CheckForPoleActorCollisions();
    }
    UpdateAirControlLockout(time);
    SetModeUpdated(0);
    UpdateMode(time);
    UpdateWalkAnimPair();
    if (GetJinxedCamera()) {
        ManageCamera(time);
    }
    unknown2128 = unknown2124;
    unknown14460 += time;
    unknown2124 = 0;
    m_groundCollision = 0;
    unknown2132 = 0;
    m_groundHits = 0;
    m_touchedSolid = 0;
    unknown2468 = 0;
    m_touches = 0;
    m_blockingTouches = 0;
    unknown2204 = m_position;
    CActor::Update(time);
    if (time != 0.0f) {
        unknown2136 = m_position - unknown2204;
        unknown2136 *= 1.0f / time;
    } else {
        SetToZero(unknown2136);
    }
    if (m_groundHits && !m_isNudged && !unknown112) {
        HandleFootSphereCollision(m_footCollision, time);
    }
    if (unknown2124) {
        unknown2824 = 0.0f;
        unknown2832 = 1;
        unknown2836 = 1;
    } else {
        unknown3360 = 0;
    }
    if (m_cliffGrabDelay > 0.0f) {
        m_cliffGrabDelay -= time;
    }
    UpdateDrowningTimersAndApplyAnyDamage(time);
    ++unknown1452;
    if (!m_touchedSolid) {
        ++unknown2464;
    } else {
        unknown2464 = 0;
    }
    unknown2460 = m_touchedSolid;
    unknown2380 = 0;
    if (m_grabDelay > 0.0f) {
        m_grabDelay -= time;
    }
    if (unknown2708 > 0.0f) {
        unknown2708 -= time;
    }
    m_swingTime += time;
    if (m_heading.LengthSquared() != 0.0f) {
        unknown1484 = m_heading;
    }
    Clear__14CRecentVictims(&m_recentVictims);
    ManageVelocityOverride(time);
    m_privateSettings &= ~0x80000;
    ManageSinkingIntoGroundState();
    m_groundNormals[m_level->m_frame % 5] = m_groundForward;
    for (int i = 0; i < 5; ++i) {
        m_averageGroundNormal += m_groundNormals[i];
    }
    Divide(m_averageGroundNormal, 5.0f);
}
extern "C" int IsUnderwater__13CPlayerObjectCFv(CPlayerObject* self);
extern "C" void* AddHealthInfoIntermediate__6CActorFv(void*);
static inline float ApplyClimbClamp(CPlayerObject* p, float current, float k) {
    float fr_a;
    float fr_b;
    fr_a = current * 0.5f;
    fr_b = k;
    float clamped = x_std::max(fr_a, fr_b);
    p->m_drowningTimer = clamped;
    p->unknown2096 = clamped;

    *reinterpret_cast<float*>(static_cast<char*>(AddHealthInfoIntermediate__6CActorFv(p)) + 0x18) =
        0.0f;
    return k;
}

// 0x80169B70 (304 bytes)
void CPlayerObject::UpdateDrowningTimersAndApplyAnyDamage(float progress) {
    const float minimum = 1.0f;

    int result = IsUnderwater__13CPlayerObjectCFv(this);

    if (result == 0 || m_powerup == 3 ||
        m_powerup == 2)
    {
        m_drowningTimer = 0.0f;
        unknown2096 = 0.0f;
    }
    else
    {
        float current = m_drowningTimer;
        if (current == 0.0f)
        {
            m_drowningRate = minimum;
            m_drowningTimer = 32.0f;
            unknown2096 = 32.0f;
        }
        else
        {
            float rate = m_drowningRate;
            float value =
                unknown2096 - progress * rate;
            unknown2096 = value;

            if (value <= 0.0f)
            {
                float k = minimum;
                CDamageInfo damage(ApplyClimbClamp(this, current, k), 4);
                HandleDamage(damage, 1);
            }
        }
    }
}
struct CCollision;
static inline const CCollision& Ground(const CPlayerObject* player) { return reinterpret_cast<const CCollision&>(player->m_ground); }
static inline void SetComponent(vector3& v, const vector3& direction, float length) { v += direction * (length - v.Dot(direction)); }
static inline vector3& EditVelocity(CActor* actor) {
    if (actor->m_physics == 0) {
        actor->AddPhysics();
    }
    return actor->m_physics->m_velocity;
}

// 0x80169CA0 (696 bytes)
void CPlayerObject::AccelerateToDesiredHorizontalVelocity(float elapsed, float speed) {
    const CPlayerObject* player = this;
    float traction = FrictionUnderfoot() * m_physics->m_friction;
    float forward = VelocityOf(player).Dot(m_moveDirection);
    float current = speed;
    if (current <= 0.0f) {
        current = forward;
    }
    int slides = SlidesOnSurface(Ground(this));
    float desired = slides ? 0.0f : m_desiredSpeed;
    float change = desired - current;
    float acceleration = m_powerup == 2 ? m_parameters.m_stoneAndGlide.fStoneAccelerateToFullRunTime : m_parameters.m_run.fAccelerateToFullRunTime;
    float deceleration = CurrentRateOfDeceleration();
    float rate = change > 0.0f ? deceleration / acceleration : deceleration / CurrentMaxHorizontalVelocity();
    float gain = rate * Min(traction, 1.0f);
    if (slides) {
        gain = rate * 0.3f;
    }
    float step = gain * elapsed;
    if (Abs(change) <= step) {
        SetComponent(EditVelocity(this), m_moveDirection, desired);
    } else if (change > 0.0f) {
        SetComponent(EditVelocity(this), m_moveDirection, current + step);
    } else {
        SetComponent(EditVelocity(this), m_moveDirection, current - step);
    }
}

// 0x80169F58 (268 bytes)
float CPlayerObject::CurrentMaxHorizontalVelocity() const {
    int behavior = Flags__6CLevelCFv(
        m_level);
    if ((behavior & 0x10) != 0)
    {
        CActorMode* region = m_mode.Get();
        int regionId = 0;
        if (region != 0)
            regionId = *reinterpret_cast<int*>(region);
        if (regionId == 224)
        {
            bool active = m_miniGameAI != 0;
            if (active)
                return 0.1f;
        }
    }

    float result = m_parameters.m_run.fDecelerateFromFullRunTime;
    if (m_timeSinceLanding < fPLAYER_TIME_AFTER_LANDING_INCREASED_DECELERATION)
    {
        bool bothZero =
            m_stickX == 0.0f
            && m_stickY == 0.0f;
        if (!bothZero)
            result = fPLAYER_DECELERATION_AFTER_LANDING;
    }

    CActorMode* region2 = m_mode.Get();
    int regionId2 = 0;
    if (region2 != 0)
        regionId2 = *reinterpret_cast<int*>(region2);
    if (regionId2 == 25)
    {
        float limit = m_horizontalSpeed;
        result = fPLAYER_CROUCHED_SKID_DECELERATE_TIME;
        float speed = m_parameters.m_run.fMaxHVelocityRun;
        if (limit > speed)
            result = result * 0.25f;
    }

    return result;
}
static inline float Decay(float speed, float step) {
    if (Abs(speed) <= 0.001f) {
        return 0.0f;
    }
    if (speed > 0.0f) {
        return Max(speed - step, 0.0f);
    }
    return Min(speed + step, 0.0f);
}
static inline void StopSideways(CPlayerObject* player) {
    vector3& velocity = EditVelocity(player);
    velocity += player->m_groundForward * (0.0f - velocity.Dot(player->m_groundForward));
}

// 0x8016A064 (644 bytes)
float CPlayerObject::ReduceVelocity(float elapsed) {
    const CPlayerObject* player = this;
    float speed = VelocityOf(player).Dot(m_moveDirection);
    float traction = FrictionUnderfoot() * m_physics->m_friction;
    float rate = CurrentRateOfDeceleration() / CurrentMaxHorizontalVelocity();
    float step = rate * Min(traction, 1.0f) * elapsed;
    if (traction >= 1.0f) {
        vector3& velocity = EditVelocity(this);
        velocity.x = velocity.y = velocity.z = 0.0f;
    } else {
        float after = Decay(m_horizontalSpeed, step);
        float scale = after != 0.0f ? after / m_horizontalSpeed : 0.0f;
        EditVelocity(this) *= scale;
        StopSideways(this);
    }
    return speed;
}

// 0x8016A2E8 (424 bytes)
void CPlayerObject::CalculateUnitForwardAlongGround(int useFacing, const vector3& n) {
    vector3* normal;
    if (useFacing) {
        const vector3* facing = &m_heading;
        if (facing->x * facing->x + facing->y * facing->y + facing->z * facing->z == 0.0f) goto fallback;
        vector3* dst = &m_moveDirection;
        *dst = *facing;
        normal = dst;
    } else {
    fallback:
        vector3* dst = &m_moveDirection;
        *dst = n.Cross(RightwardInWorld());
        normal = dst;
    }

    float inv = 0.0f;
    float x = m_moveDirection.x;
    float y = normal->y;
    float z = normal->z;
    float sq = x * x + y * y + z * z;
    float eps = 1e-7f;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        m_moveDirection.x *= inv;
        normal->y *= inv;
        normal->z *= inv;
    } else {
        float scale = 1000000.0f;
        float sx = x * scale;
        float sy = y * scale;
        float sz = z * scale;
        float sq2 = sx * sx + sy * sy + sz * sz;
        if (sq2 >= eps) {
            inv = x_1oversqrt__Ff(sq2);
            m_moveDirection.x = sx * inv;
            normal->y = sy * inv;
            normal->z = sz * inv;
        }
    }
}

// 0x8016A490 (424 bytes)
void CPlayerObject::TurnPlayerWhileMonkeybarClimbing(float dt) {
    float step = m_parameters.m_run.fTurnSpeed * 0.017453292f * dt;
    radian3 rot = m_rotation.Angles();
    float yaw = rot.y;
    float* remaining = &m_yawStep;
    if (unknown3616) {
        *remaining = 0.0f;
        return;
    }
    float zero = 0.0f;
    if (*remaining == zero) return;
    float diff = x_ModAngle2__Ff(*remaining);
    *remaining = diff;
    float magnitude = diff < zero ? -diff : diff;
    if (magnitude <= step) {
        SetRotations(zero, yaw + diff, zero);
        *remaining = zero;
        return;
    }

    float speed = CurrentRateOfDeceleration();
    float ratio = m_horizontalSpeed / speed;
    float factor = Min(ratio, 1.0f);
    float limit = (factor * 45.0f + 45.0f) * 0.017453292f;
    float next = *remaining;
    float magnitude2 = next < zero ? -next : next;
    if (magnitude2 > limit) {
        SetRotations(zero, yaw + next, zero);
        *remaining = zero;
    } else if (next < zero) {
        SetRotations(zero, yaw - step, zero);
        *remaining += step;
    } else {
        SetRotations(zero, yaw + step, zero);
        *remaining -= step;
    }
}
static inline void CopyNormalizedDirection(vector3* dst, CActor* parent) {
    vector3* d = dst;
    const vector3* src = (vector3*)(reinterpret_cast<char*>(parent) + 648);
    int xx = *(const int*)&src->x;
    int yy = *(int*)&src->y;
    int zz = *(int*)&src->z;
    *(int*)&dst->x = xx;
    *(int*)&d->y = yy;
    *(int*)&d->z = zz;
    float inv;
    float x = dst->x;
    float y = d->y;
    float z = d->z;
    d = 0;
    vector3* normal = dst;
    float sq = x*x + y*y + z*z;
    float eps = 1e-7f;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        dst->x *= inv;
        float ny = normal->y * inv;
        float nz = normal->z * inv;
        normal->y = ny;
        normal->z = nz;
    } else {
        float scale = 1000000.0f;
        float sx = x * scale;
        float sy = y * scale;
        float sz = z * scale;
        float sq2 = sx*sx + sy*sy + sz*sz;
        if (sq2 >= eps) {
            inv = x_1oversqrt__Ff(sq2);
            dst->x = sx * inv;
            normal->y = sy * inv;
            normal->z = sz * inv;
        }
    }
}
static inline float YawOf(const CActor* actor) {
    radian3 angles = RotationsOf(actor);
    return angles.y;
}

// 0x8016A638 (552 bytes)
void CPlayerObject::CalculateDesiredChangeInYawScreenRelative() {
    CActor* parent = m_miniGameAI;
    int active = 1;
    if (!parent) active = 0;
    float target, yaw;
    if (active) {
        vector3 dir;
        CopyNormalizedDirection(&dir, parent);
        vector3* normal = &dir;
        target = x_atan2__Fff(dir.x, normal->z) + 3.1415927f;
        yaw = YawOf(this);
    } else {
        int idle = 0;
        if (m_stickX == 0.0f) idle = m_stickY == 0.0f;
        if (idle) return;
        int ok = 0;
        if (m_joystick && JoystickIsActive()) ok = 1;
        if (!ok) return;
        target = m_stickAngle;
        yaw = YawOf(this);
    }
    m_yawStep = target - yaw;
    m_yawStep = x_ModAngle2__Ff(m_yawStep);
}
struct Frame {
    float velocity[3];
    char gap[4];
    float scale;
};

// 0x8016A860 (252 bytes)
float CPlayerObject::AirControlSideAttenuation() {
    Frame frame;
    frame.scale = m_airControl;
    int current = ModeOf(this);
    switch (current) {
    case 0x25:
        frame.scale = 0.0f;
        break;
    case 0x1F:
    case 0x20: {
        float* scale = &frame.scale;
        CBasicPhysics* physics = m_physics;
        const vector3* source = physics ? &physics->m_velocity : &CActor::m_ZeroVector;
        int x = *(const int*)&source->x, y = *(const int*)&source->y, z = *(const int*)&source->z;
        *(int*)&frame.velocity[2] = z;
        *(int*)&frame.velocity[0] = x;
        *(int*)&frame.velocity[1] = y;
        float speed = x_sqrt__Ff(frame.velocity[0] * frame.velocity[0] + frame.velocity[2] * frame.velocity[2]);
        float limit = 20.0f;
        float clamped = speed;
        if (speed > limit) clamped = limit;
        speed = 1.0f - clamped / limit;
        speed = speed * 0.3f + 0.2f;
        *scale *= speed;
        break;
    }
    }
    return frame.scale;
}

// 0x8016A95C (336 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" float AirControlAttenuation__13CPlayerObjectFv(CPlayerObject* player) {
    Frame frame;
    frame.scale = player->AirControlSideAttenuation();
    if (player->m_powerup == 2)
        frame.scale = player->m_parameters.m_stoneAndGlide.fStoneSideAirContAttenuate;

    int current = ModeOf(player);
    switch (current) {
    case 0x25:
        frame.scale = 0.7f;
        break;
    case 0x1E:
        if (PreviousModeOf(player) == 0x25)
            frame.scale = 0.25f;
        break;
    case 0x1F:
    case 0x20: {
        float* scale = &frame.scale;
        CBasicPhysics* physics = player->m_physics;
        const vector3* source = physics ? &physics->m_velocity : &CActor::m_ZeroVector;
        int x = *(const int*)&source->x, y = *(const int*)&source->y, z = *(const int*)&source->z;
        *(int*)&frame.velocity[2] = z;
        *(int*)&frame.velocity[0] = x;
        *(int*)&frame.velocity[1] = y;
        float speed = x_sqrt__Ff(frame.velocity[0] * frame.velocity[0] + frame.velocity[2] * frame.velocity[2]);
        float limit = 20.0f;
        float clamped = speed;
        if (speed > limit) clamped = limit;
        speed = 1.0f - clamped / limit;
        speed = speed * 0.3f + 0.2f;
        *scale *= speed;
        break;
    }
    }
    return frame.scale;
}
static inline radian3 RotationsOfPlayer(const CPlayerObject* player) {
    if (player->m_rotation.m_isQuaternion != 0) {
        return CSchizoRotation::BuildAngles(player->m_rotation.m_quaternion);
    }
    return player->m_rotation.m_angles;
}
static inline const vector3& VelocityOfPlayer(const CPlayerObject* player) { return player->m_physics ? player->m_physics->m_velocity : CActor::m_ZeroVector; }
static inline vector3& Stretch(vector3& v, float target) {
    float length = v.Length();
    float scale = length > 0.0f ? target / length : 0.0f;
    return v *= scale;
}

// 0x8016AAAC (780 bytes)
void CPlayerObject::CalculateGlidingVelocity(float elapsed) {
    float zero = 0.0f;
    if (m_stickY < zero) {
        m_glideSpeed += -m_stickY * m_parameters.m_stoneAndGlide.fGlidingForwardAcceleration * elapsed;
    } else if (m_stickY > zero) {
        m_glideSpeed -= Abs(m_stickY) * m_parameters.m_stoneAndGlide.fGlidingForwardAcceleration * elapsed;
    } else if (m_glideSpeed < 10.0f) {
        float speed = m_glideSpeed + elapsed;
        elapsed = speed;
        m_glideSpeed = elapsed;
        m_glideSpeed = Min(elapsed, 10.0f);
    }
    m_glideSpeed = Max(m_glideSpeed, zero);
    m_glideSpeed = Min(m_glideSpeed, m_parameters.m_stoneAndGlide.fGlidingMaximumForwardSpeed);
    CDebugI_PrintToScreen_802269B0(Bruce, "GFS:%6.3f", 10.0f, 300.0f, m_glideSpeed);

    vector3 forward = ForwardInWorld();
    Stretch(forward, m_glideSpeed);
    vector3 velocity = forward;

    CDebugI_PrintToScreen_802269B0(Bruce, "Pitch : %6.3f", 10.0f, 320.0f, RotationsOfPlayer(this).x);
    if (RotationsOfPlayer(this).x <= 0.0f) {
        velocity.y = Min(m_parameters.m_stoneAndGlide.fGlidingMinFallSpeed, forward.y);
    } else if (m_glideSpeed <= 0.0f) {
        velocity.y = Max(VelocityOfPlayer(this).y, m_parameters.m_stoneAndGlide.fGlidingMinFallSpeed);
    }
    if (m_physics == 0) {
        AddPhysics();
    }
    m_physics->m_velocity = velocity;
}

// 0x8016ADB8 (456 bytes)
void CPlayerObject::CalculateGlidingTurning(float elapsed) {
    float rate = m_parameters.m_stoneAndGlide.fGlidingMaxTurnRate;
    if (m_stickX != 0.0f) {
        m_yawStep = rate * 0.017453292f * -m_stickX * elapsed;
    } else {
        m_yawStep = 0.0f;
    }
    TurnByYawStep(this, 0.0f);
    float bank = 50.0f;
    radian3 angles = RotationsOf(this);
    float pitch = x_ModAngle2__Ff(angles.x) * 57.295776f;
    if (pitch > 0.0f) {
        bank *= 1.0f - pitch / m_parameters.m_stoneAndGlide.fGlidingMaxPitch;
    }
    Bank(bank, 0.05f, elapsed);
}
static inline void ChangeMode(CPlayerObject* self, int mode) { self->SetMode(mode); }

// 0x8016AF80 (420 bytes)
void CPlayerObject::LandFromGlide() {
    float pitch = x_ModAngle2__Ff(m_rotation.Angles().x) * 57.295776f;
    ZeroPitchAndRoll();
    m_powerup = 0;
    if (pitch >= 0.0f)
    {
        ChangeMode(this, 1);
    }
    else if (pitch < -(m_parameters.m_stoneAndGlide.fGlidingMaxPitch * 0.8f))
    {
        if(m_glideSpeed>m_parameters.m_stoneAndGlide.fGlidingMaximumForwardSpeed*0.85f)ChangeMode(this,0x73);else ChangeMode(this,0x59);
    }
    else
    {
        CBasicPhysics* physics = m_physics;
        vector3 velocity = physics != 0 ? physics->m_velocity : CActor::m_ZeroVector;
        velocity.y = 0.0f;
        float threshold = m_parameters.m_stoneAndGlide.fGlidingMaximumForwardSpeed * 0.5f;
        float speed = velocity.Length();
        if(speed>threshold) ChangeMode(this,0x59); else ChangeMode(this,1);
    }
}
extern "C" float AirControlAttenuation__13CPlayerObjectFv(CPlayerObject* player);
static inline void ScaleAlong(vector3& v, const vector3& axis, float scale) {
    float along = v.Dot(axis);
    v += axis * (along * scale - along);
}
static inline bool IsAutoRunning(const CPlayerObject* player) { return player->m_miniGameAI != 0; }
static inline float TopSpeed(const CPlayerObject* player) { return player->unknown2808 != -1.0f ? player->unknown2808 : player->CurrentRateOfDeceleration(); }
static inline bool Resize(vector3& v, float newLength) {
    float length = v.Length();
    v *= length > 0.0f ? newLength / length : 0.0f;
    return length > 0.0f;
}
static inline void RotateY(vector3& v, float angle) {
    float s, c;
    x_sincos__FfRfRf(angle, s, c);
    float x0 = v.x;
    float z0 = v.z;
    v.x = c * x0 + s * z0;
    v.z = c * z0 - s * x0;
}
static inline CBasicPhysics& PhysicsRef(CActor* actor) {
    if (actor->m_physics == 0) {
        actor->AddPhysics();
    }
    return *actor->m_physics;
}

// 0x8016B124 (1248 bytes)
void CPlayerObject::CalculateAirborneMovement(float dt, int useStick) {
    float speed = 0.0f;
    unknown2824 -= dt;
    if (m_airControlLockoutTime > speed) {
        return;
    }
    float topSpeed = TopSpeed(this);
    if (!IsStickCentered(this) || IsAutoRunning(this)) {
        speed = CalculateDesiredHorizontalVelocityScale() * topSpeed;
    }
    vector3 velocity = VelocityOf(this);
    float acceleration = topSpeed / m_parameters.m_airControl.fAirControlAccelerateToMaxTime;
    acceleration *= dt;
    velocity.y = 0.0f;
    vector3 direction = m_heading;
    if (useStick) {
        direction.x = m_stickX;
        direction.z = m_stickY;
        RotateY(direction, RotationsOf(this).y);
    }
    Resize(direction, speed);
    vector3 delta = direction - velocity;
    if (delta.Length() > velocity.Length() / 50.0f) {
        Resize(delta, acceleration);
        ScaleAlong(delta, ForwardInWorld(), AirControlSideAttenuation());
        ScaleAlong(delta, RightwardInWorld(), AirControlAttenuation__13CPlayerObjectFv(this));
        velocity += delta;
        if (velocity.Length() > topSpeed) {
            Resize(velocity, CurrentRateOfDeceleration());
        }
        velocity.y = VelocityOf(this).y;
        PhysicsRef(this).m_velocity = velocity;
    }
}
static inline int Exists(const CBaseVexxAI* ai) { return ai != 0; }

// 0x8016B604 (188 bytes)
float CPlayerObject::CalculateDesiredHorizontalVelocityScale() const {
  const CBaseVexxAI* target = static_cast<const CBaseVexxAI*>(m_miniGameAI);
  if (Exists(target))
  {
    return target->m_speed;
  }
  vector3 v;
  vector3 *pv = &v;
  float zero = 0.0f;
  v.x = m_stickX;
  v.y = m_stickY;
  v.z = zero;
  float len = x_sqrt__Ff(((v.x * v.x) + (pv->y * pv->y)) + (pv->z * pv->z));
  float min_val = 0.5f;
  float result;
  if (len < min_val) { result = zero; } else {
    if (len > 0.95f) len = 0.95f;
    result = (len - min_val) * 2.2222223f;
  }
  return result;
}
extern "C" char* GetModeAnimation__6CActorCFPC14CActorModeInfo(void* self, const CActorModeInfo* info);
class CAnimData {
public:
    CAnimData(int file, int animation, int flags, float blendTime) : m_file(file), m_animation(animation), unknown8(0), m_rate(1.0f), m_flags(flags), m_blendTime(blendTime), m_loop(2) {}

    int m_file;
    int m_animation;
    int unknown8;
    float m_rate;
    int m_flags;
    float m_blendTime;
    int m_loop;
};
static inline void PlayMode(CPlayerObject* self, int mode, float blendTime) {
    int flags = 4;
    const int* info = reinterpret_cast<const int*>(GetModeAnimation__6CActorCFPC14CActorModeInfo(self, self->ModeInfo(mode)));
    CAnimData animation(info[1], info[2], flags, blendTime);
    self->Mesh()->SetAnimation(animation);
}
static inline void Reset680(CPlayerObject* self) {
    self->PlayAnyModeAnimation();
}

// 0x8016B6C0 (1500 bytes)
void CPlayerObject::IdleAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2124 == 0) {
        self->Fall(1);
        return;
    }
    if ((self->unknown105 & 32) != 0) {
        if (self->EnterWater() != 0) {
            return;
        }
    }
    int r = self->BeginIdleTwitchAnim(dt);
    if (r != 0) {
        return;
    }

    if (self->m_yawStep == 0.0f) {
        self->CalculateDesiredChangeInYawScreenRelative();
    }

    float diff = self->m_yawStep;
    if (diff != 0.0f) {
        float a = diff;
        if (diff < 0.0f) a = -diff;
        if (a < 0.17453292f) {
            TurnByYawStep(self, self->m_parameters.m_run.fTurnSpeed * 0.017453292f * dt);
        } else {
            int target = 228;
            if (x_ModAngle2__Ff(diff) < 0.0f) target = 227;
            TurnByYawStep(self, self->m_parameters.m_run.fTurnSpeed * 0.017453292f * dt);

            const float shortest = 0.25f;
            const float longest = 0.5f;
            int cur = self->m_animationMode;
            if (cur != target && cur != 225) {
                float blend = (1.0f - Abs(self->m_yawStep) / 3.1415927f) * (longest - shortest) + shortest;
                self->m_animationMode = target;
                PlayMode(self, target, blend);
                self->unknown2624 = 1;
            }
        }
    } else {
        int anim = self->m_animationMode;
        if ((unsigned int)(anim - 227) <= 1 || anim == 225) {
            self->m_animationMode = 226;
            self->PlayAnyModeAnimationFrom(226);
            self->unknown2624 = r;
        }
    }

    int anim = self->m_animationMode;
    if ((unsigned int)(anim - 227) <= 1 && self->m_desiredSpeed == 0.0f && anim != 225) {
        float d = self->m_yawStep;
        if (d < 0.0f) d = -d;
        if (d < 1.9198622f) {
            self->m_animationMode = 225;
            PlayMode(self, 225, 0.5f);
            self->unknown2624 = 1;
        }
    }

    int busy = self->unknown2624;
    if (busy == 0 && self->m_animationHasEnded != 0) {
        Reset680(self);
        self->m_animationMode = busy;
        self->m_interests.m_isActive = 1;
    }

    if (self->m_animationMode == 113) {
        CActorMode* p324 = self->m_mode.Get();
        float t;
        if (p324 != 0) t = p324->m_time;
        else t = 0.0f;
        if (t >= 2.0f) {
            self->m_animationMode = 0;
            Reset680(self);
            self->m_interests.m_isActive = 1;
        }
    }

    if (self->unknown3360 != 0) {
        return;
    }

    float f30 = self->ReduceVelocity(dt);
    self->m_desiredSpeed = self->CalculateDesiredHorizontalVelocityScale();
    self->m_desiredSpeed *= self->CurrentRateOfDeceleration();

    if (self->m_desiredSpeed == 0.0f) {
        self->AccelerateToDesiredHorizontalVelocity(dt, f30);
        self->unknown2628 = 0.0f;
        return;
    }

    self->unknown2628 += dt;
    if (self->unknown2628 > 0.15f) {
        goto change;
    } else {
        float d = self->m_yawStep;
        if (d < 0.0f) d = -d;
        if (d < 0.17453292f) {
            goto change;
        }
    }
    return;
change:
    int next = self->DetermineCurrentWalkMode();
    if (next != ModeOf(self)) {
        self->SetMode(next);
    }
}
extern "C" void ApplyYawStep__13CPlayerObjectFf(CPlayerObject* self, float limit);

// 0x8016BC9C (396 bytes)
void CPlayerObject::SneakAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CActorMode* mode = self->m_mode.Get();
    float modeTime = (mode != 0) ? mode->m_time : 0.0f;
    self->m_interests.m_isActive = (modeTime < 1.0f) ? 0 : 1;
    if (self->unknown2124 == 0) {
        self->Fall(1);
        return;
    }

    self->CalculateDesiredChangeInYawScreenRelative();
    ApplyYawStep__13CPlayerObjectFf(self, (self->m_parameters.m_run.fTurnSpeed * 0.017453292f) * dt);
    self->CalculateUnitForwardAlongGround(0, self->m_groundForward);
    float f31 = self->ReduceVelocity(dt);
    self->m_desiredSpeed = self->CalculateDesiredHorizontalVelocityScale();
    self->m_desiredSpeed *= self->CurrentRateOfDeceleration();
    self->AccelerateToDesiredHorizontalVelocity(dt, f31);

    if (self->m_desiredSpeed == 0.0f && self->m_horizontalSpeed > 3.0f) {
        self->SetMode(224);
    } else {
        int nextMode = self->DetermineCurrentWalkMode();
        CActorMode* pMode = self->m_mode.Get();
        int curMode = pMode ? pMode->m_current : 0;
        if (nextMode != curMode) {
            self->SetMode(nextMode);
        }
    }
}

// 0x8016BE28 (396 bytes)
void CPlayerObject::WalkAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CActorMode* mode = self->m_mode.Get();
    float modeTime = (mode != 0) ? mode->m_time : 0.0f;
    self->m_interests.m_isActive = (modeTime < 1.0f) ? 0 : 1;

    if (self->unknown2124 == 0) {
        self->Fall(1);
        return;
    }

    self->CalculateDesiredChangeInYawScreenRelative();
    ApplyYawStep__13CPlayerObjectFf(self, (self->m_parameters.m_run.fTurnSpeed * 0.017453292f) * dt);
    self->CalculateUnitForwardAlongGround(0, self->m_groundForward);

    float f31 = self->ReduceVelocity(dt);
    self->m_desiredSpeed = self->CalculateDesiredHorizontalVelocityScale();
    self->m_desiredSpeed *= self->CurrentRateOfDeceleration();
    self->AccelerateToDesiredHorizontalVelocity(dt, f31);

    if (self->m_desiredSpeed == 0.0f && self->m_horizontalSpeed > 3.0f) {
        self->SetMode(224);
        return;
    }

    int nextState = self->DetermineCurrentWalkMode();
    CActorMode* pMode = self->m_mode.Get();
    int curState = (pMode != 0) ? pMode->m_current : 0;
    if (nextState != curState) {
        self->SetMode(nextState);
    }
}
static inline void SetActive(CInterestManager& interests, int isActive) { interests.m_isActive = isActive; }
static inline bool HasLasted(const CActor* actor, float time) { return ModeTime(actor) >= time; }

// 0x8016BFB4 (612 bytes)
void CPlayerObject::JogAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (ModeTime(self) < 1.0f) {
        self->m_interests.m_isActive = 0;
    } else {
        self->m_interests.m_isActive = 1;
    }
    if (!self->unknown2124) {
        self->Fall(1);
        return;
    }
    self->CalculateDesiredChangeInYawScreenRelative();
    if (self->m_yawStep > 2.3561945f) {
        self->SetMode(224);
        return;
    }
    TurnByYawStep(self, self->m_parameters.m_run.fTurnSpeed * 0.017453292f * dt);
    self->CalculateUnitForwardAlongGround(1, self->m_groundForward);
    float speed = self->ReduceVelocity(dt);
    self->m_desiredSpeed = self->CalculateDesiredHorizontalVelocityScale();
    self->m_desiredSpeed *= self->CurrentRateOfDeceleration();
    self->AccelerateToDesiredHorizontalVelocity(dt, speed);
    if (self->m_desiredSpeed == 0.0f && self->m_horizontalSpeed > 3.0f) {
        self->SetMode(224);
        return;
    }
    int mode = self->DetermineCurrentWalkMode();
    if (mode != ModeOf(self)) {
        self->SetMode(mode);
    }
}

// 0x8016C218 (756 bytes)
void CPlayerObject::RunAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (ModeTime(self) < 1.0f) {
        self->m_interests.m_isActive = 0;
    } else {
        self->m_interests.m_isActive = 1;
    }
    if (!self->unknown2124) {
        self->Fall(1);
        return;
    }
    if (!self->unknown2632) {
        self->CalculateDesiredChangeInYawScreenRelative();
    }
    if (self->m_yawStep > 2.3561945f) {
        if (self->m_horizontalSpeed > 3.0f) {
            self->SetMode(224);
        } else {
            self->SetMode(1);
        }
        return;
    }
    TurnByYawStep(self, self->m_parameters.m_run.fTurnSpeed * 0.017453292f * dt);
    if (!self->unknown2632) {
        self->CalculateUnitForwardAlongGround(0, self->m_groundForward);
    }
    if (Abs(self->m_yawStep) < 0.001f || ModeTime(self) > 1.0f) {
        self->unknown2632 = 0;
    }
    float speed = self->ReduceVelocity(dt);
    self->m_desiredSpeed = self->CalculateDesiredHorizontalVelocityScale();
    self->m_desiredSpeed *= self->CurrentRateOfDeceleration();
    self->AccelerateToDesiredHorizontalVelocity(dt, speed);
    if (self->m_desiredSpeed == 0.0f && self->m_horizontalSpeed > 3.0f) {
        self->SetMode(224);
        return;
    }
    int mode = self->DetermineCurrentWalkMode();
    if (mode != ModeOf(self)) {
        self->SetMode(mode);
    }
}

// 0x8016C50C (320 bytes)
void CPlayerObject::StoneRunAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (!self->unknown2124) {
        self->Fall(1);
        return;
    }
    self->CalculateDesiredChangeInYawScreenRelative();
    ApplyYawStep__13CPlayerObjectFf(self, self->m_parameters.m_run.fTurnSpeed * 0.017453292f * elapsed);
    self->CalculateUnitForwardAlongGround(0, self->m_groundForward);
    float speed = self->ReduceVelocity(elapsed);
    self->m_desiredSpeed = self->CalculateDesiredHorizontalVelocityScale();
    self->m_desiredSpeed *= self->CurrentRateOfDeceleration();
    self->AccelerateToDesiredHorizontalVelocity(elapsed, speed);
    if (self->m_desiredSpeed <= self->m_parameters.m_run.fMaxHVelocityRun) {
        self->SetMode(4);
        return;
    }
    float part = (self->m_desiredSpeed - self->m_parameters.m_run.fMaxHVelocityJog) / (self->m_parameters.m_run.fMaxHVelocityRun - self->m_parameters.m_run.fMaxHVelocityJog) + 0.1f;
    self->SetAnimationMultiplier(Min(part, 1.0f), 1);
}

// 0x8016C64C (512 bytes)
void CPlayerObject::PushAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    float motion = self->ReduceVelocity(elapsed);
    self->m_desiredSpeed = self->CalculateDesiredHorizontalVelocityScale();
    self->m_desiredSpeed *= self->CurrentRateOfDeceleration();
    self->AccelerateToDesiredHorizontalVelocity(elapsed, motion);
    float fall = VelocityOf(self->m_pushedActor).y;
    SetVelocity(self->m_pushedActor, VelocityOf(self));
    PhysicsOf(self->m_pushedActor)->m_velocity.y = fall;
    if (!self->unknown2124) {
        self->Fall(1);
        return;
    }
    if (self->m_desiredSpeed < 0.01f || self->ForwardInWorld().Dot(self->m_heading) < 0.0f) {
        self->SetPosition(PositionOf(self) + self->BackwardInWorld() * 0.01f);
        self->SetMode(1);
    }
}
extern "C" void ReduceVelocityWhileSkidding__13CPlayerObjectFf(CPlayerObject* self, float elapsed);

// 0x8016C84C (292 bytes)
void CPlayerObject::SkidAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);

    if (self->m_timeSinceLanding < fPLAYER_TIME_AFTER_LANDING_INCREASED_DECELERATION)
        self->m_physics->m_friction =
            1.0f;

    ReduceVelocityWhileSkidding__13CPlayerObjectFf(self, time);

    CBasicPhysics* p = self->m_physics;
    float limit = self->m_parameters.m_run.unknown688;
    const vector3* pos = p ? &p->m_velocity : &CActor::m_ZeroVector;
    float len = x_sqrt__Ff(pos->x * pos->x + pos->y * pos->y +
                           pos->z * pos->z);

    if (len <= limit) {
        int flag = 1;
        int st = 0;
        CActorMode* q = self->m_mode.Get();
        if (q)
            st = q->m_current;
        if (st == 25 && self->CanStandFromCrouch() == 0)
            flag = 0;
        if (flag) {
            self->SetMode(self->ModeAfterSkidComplete());
            return;
        }
    }

    if (self->unknown2124 == 0)
        self->Fall(1);
}
static inline vector3 LookPosition(const CJinxedCamera* camera) { return camera->m_lookAt; }

// 0x8016C970 (332 bytes)
void CPlayerObject::FirstPersonSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_physics == 0)
        self->AddPhysics();

    CBasicPhysics* phys = self->m_physics;
    float zero = 0.0f;
    vector3* v = &phys->m_velocity;
    float a = fPLAYER_MAX_STEP_HEIGHT;
    v->z = zero;
    v->y = zero;
    v->x = zero;
    self->SetStepping(1, a, a);

    self->m_yawStep = zero;

    float yaw = self->m_rotation.Angles().y;
    self->m_lookPitch = 0.0f;
    self->m_lookYaw = yaw;
    self->m_bodyIsTurning = 0;
    self->m_firstPersonIsOff = 0;
    self->m_firstPersonYaw = yaw;
    self->m_bones[0].m_min.x = x_ModAngle2__Ff(-1.2217305f);

    CJinxedCamera* camera = self->GetBlendedCamera();
    if (camera != 0) {
        self->m_lookTarget = camera->m_position;
        self->m_lookPosition = LookPosition(camera);
    }
}

// 0x8016CABC (612 bytes)
void CPlayerObject::TurnBodyInFirstPersonMode(float dt) {
    const float slowest = 0.2617994f;
    float change = x_ModAngle2__Ff(m_lookYaw - RotationsOf(this).y);
    bool isTurning = false;
    if (m_bodyIsTurning || Abs(change) >= 0.08726646f || m_firstPersonIsOff) {
        isTurning = true;
    }
    if (isTurning) {
        const float faster = 2.8797934f;
        float part;
        if (!m_firstPersonIsOff) {
            part = Abs(change) / (m_parameters.m_look.fYawOffsetMax * 0.017453292f);
        } else {
            part = 1.0f;
        }
        FloatBlend__FffRffi(unknown3452, part * (3.1415927f - slowest) + slowest, unknown3452, 0.1f, static_cast<int>(dt / lbl_8026D6B8));
        float turn = 0.0f;
        float step = unknown3452 * dt;
        if (Abs(change) < step) {
            m_bodyIsTurning = 0;
            turn = change;
        } else {
            turn = step;
            if (change < 0.0f) {
                turn = -turn;
            }
            m_bodyIsTurning = 1;
        }
        if (turn != 0.0f) {
            radian3 rotations = RotationsOf(this);
            rotations.y += turn;
            SetRotations(rotations);
            if (m_animationMode != 175) {
                PlayAnyModeAnimationFrom(175);
                m_animationMode = 175;
            }
        }
    }
    if (m_animationMode != 26 && !m_bodyIsTurning) {
        PlayAnyModeAnimationFrom(26);
        m_animationMode = 26;
    }
}
static inline int IsStickHeld(CPlayerObject* player) {
    int result = 0;
    if (player->m_joystick != 0 && player->JoystickIsActive()) {
        result = 1;
    }
    return result;
}
static inline void Look(CPlayerObject* player, float elapsed) {
    float yawRate = player->m_parameters.m_look.fYawRate;
    if (player->m_stickX == 0.0f) {
        player->m_yawStep = 0.0f;
    } else {
        player->m_yawStep = yawRate * 0.017453292f * -player->m_stickX * elapsed;
    }
    player->m_lookYaw = x_ModAngle2__Ff(player->m_lookYaw + player->m_yawStep);
    float pitchRate = player->m_parameters.m_look.fPitchRate;
    if (player->m_stickY == 0.0f) {
        player->m_pitchStep = 0.0f;
    } else {
        player->m_pitchStep = pitchRate * 0.017453292f * player->m_stickY * elapsed;
    }
    player->m_lookPitch += player->m_pitchStep;
}

// 0x8016CD20 (696 bytes)
void CPlayerObject::FirstPersonAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->ReduceVelocity(elapsed);
    if (!self->unknown2124) {
        self->Fall(1);
        return;
    }
    self->m_lookYaw -= self->m_firstPersonYaw - RotationsOf(self).y;
    if (!self->m_firstPersonIsOff) {
        Look(self, elapsed);
    }
    float most = 1.4835298f;
    float least = self->m_parameters.m_look.fPitchDownMax * 0.017453292f;
    if (self->m_lookPitch > most) {
        self->m_lookPitch = most;
    } else if (self->m_lookPitch < least) {
        self->m_lookPitch = least;
    }
    self->TurnBodyInFirstPersonMode(elapsed);
    self->UpdateFPCameraPosition();
    if (self->m_firstPersonIsOff && Abs(x_ModAngle2__Ff(self->m_lookYaw - RotationsOf(self).y)) < 0.017453292f) {
        self->SetMode(1);
        return;
    }
    self->m_firstPersonYaw = RotationsOf(self).y;
    self->GetBlendedCamera()->m_flags |= 64;
    if (!IsStickHeld(self)) {
        self->SetMode(1);
    }
}
static inline void Zero(vector3& v, float f) {
    v.z = f;
    v.y = f;
    v.x = f;
}

// 0x8016CFD8 (288 bytes)
void CPlayerObject::FirstPersonWaterSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_physics == 0)
        self->AddPhysics();

    float zero = 0.0f;
    Zero(*(&self->m_physics->m_velocity), zero);

    self->m_yawStep = zero;
    self->m_lookPitch = zero;

    self->m_lookYaw = self->m_rotation.Angles().y;
    self->m_bodyIsTurning = 0;
    self->m_firstPersonIsOff = 0;
    self->m_bones[0].m_min.x = x_ModAngle2__Ff(-1.2217305f);

    CJinxedCamera* camera = self->GetBlendedCamera();
    if (camera != 0) {
        self->m_lookTarget = camera->m_position;
        self->m_lookPosition = LookPosition(camera);
    }
}
static inline void SetEye(CPlayerObject* player, vector3 point) {
    player->m_interests.m_lookAt = point;
    player->m_interests.m_hasLookAt = 1;
}
static inline void RotateX(vector3& v, float angle) {
    float s, c;
    x_sincos__FfRfRf(angle, s, c);
    float y0 = v.y;
    float z0 = v.z;
    v.y = c * y0 - s * z0;
    v.z = c * z0 + s * y0;
}
static inline radian3 Rotations(const CActor* actor) {
    if (actor->m_rotation.m_isQuaternion) {
        return CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}

// 0x8016D0F8 (804 bytes)
void CPlayerObject::FirstPersonWaterAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (!self->m_firstPersonIsOff) {
        Look(self, elapsed);
    }
    const float forward = -1.0f;
    const float maxPitch = 1.4835298f;
    float minPitch = self->m_parameters.m_look.fPitchDownMax * 0.017453292f;
    if (self->m_lookPitch > maxPitch) {
        self->m_lookPitch = maxPitch;
    } else if (self->m_lookPitch < minPitch) {
        self->m_lookPitch = minPitch;
    }
    radian3 rotations = Rotations(self);
    rotations.y += self->m_yawStep;
    self->SetRotations(rotations);
    self->m_yawStep = 0.0f;
    vector3 eye(0.0f, 0.0f, forward);
    RotateX(eye, self->m_lookPitch);
    RotateY(eye, rotations.y);
    eye += vPLAYER_COLL_SPHERE_HEAD_POS;
    eye += PositionOf(self);
    SetEye(self, eye);
    if (_g_JinxedGame->unknown304) {
        ::color color(255, 0, 255, 255);
        CDebugI_PrintToScreen_802269B0(Bruce, "Rot. Ofs: %6.3f", 10.0f, 300.0f, self->m_lookYaw);
    }
    self->UpdateFPCameraPosition();
    self->GetBlendedCamera()->m_flags |= 8;
    self->GetBlendedCamera()->m_flags |= 16;
    if (self->m_firstPersonIsOff) {
        self->SetMode(63);
    }
}
extern "C" void Activate__17CVexxFireBallModeFi(void*, int);

// 0x8016D41C (320 bytes)
void CPlayerObject::FlySetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 none(0.0f, 0.0f, 0.0f);
    self->unknown3144 = 1;
    if (self->WasInWater()) {
        self->ExitWater();
    }
    SetToZero(self->m_physics->m_velocity);
    self->ZeroPitchAndRoll();
    self->m_physics->m_force = none;
    SetToZero(self->m_movement);
    SetCrouched(self, 0);
    self->SetCollides(0);
    self->m_settings &= ~0x20;
    if (self->GetBlendedCamera()) {
        self->GetBlendedCamera()->m_flags |= 2;
        if (self->GetJinxedCamera()) {
            self->GetJinxedCamera()->UseUnderwaterSwimCam(0);
        }
    }
    self->unknown2832 = 1;
    self->unknown2836 = 1;
    Activate__17CVexxFireBallModeFi(&self->m_gauntlets, 0);
}
struct Input {
    bool IsZero(CPlayerObject* self) {
        return self->m_stickX == 0.0f &&
               self->m_stickY == 0.0f;
    }
};
static inline vector3* EnsureVel(CPlayerObject* self) {
    if (self->m_physics == 0) {
        self->AddPhysics();
    }
    return &self->m_physics->m_velocity;
}
static inline void SubAssign(vector3& a, const vector3& b) {
    float bx = b.x;
    float by = b.y;
    a.x -= bx;
    a.y -= by;
    a.z -= b.z;
}
static inline void SetVec(vector3* v, float x, float y, float z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

// 0x8016D55C (1028 bytes)
void CPlayerObject::FlyAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    Input inp;
    if (!inp.IsZero(self)) {
        float yaw = self->m_stickAngle;
        radian3 angles = self->m_rotation.Angles();
        angles.y = yaw;
        self->SetRotations(angles);
    }

    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&self->unknown1328, 5) != 0) {
        vector3* vel = EnsureVel(self);
        float speed = self->m_parameters.m_fly.fFlyVerticalVelocity;
        float vy;
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&self->unknown1328, 1) != 0) {
            vy = speed * 4.0f;
        } else {
            vy = speed;
        }
        vel->y = vy;
    } else if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&self->unknown1328, 6) != 0) {
        vector3* vel = EnsureVel(self);
        float speed = -self->m_parameters.m_fly.fFlyVerticalVelocity;
        float vy;
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&self->unknown1328, 1) != 0) {
            vy = speed * 4.0f;
        } else {
            vy = speed;
        }
        vel->y = vy;
    } else {
        EnsureVel(self)->y = 0.0f;
    }

    float f1 = self->CalculateDesiredHorizontalVelocityScale();
    float f31 = f1 * self->m_parameters.m_fly.fMaxHVelocityFly;
    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&self->unknown1328, 1) != 0) {
        f31 *= 4.0f;
    }

    EnsureVel(self)->x = 0.0f;
    EnsureVel(self)->z = 0.0f;

    vector3 tmp;
    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&self->unknown1328, 0) != 0) {
        self->m_oldParts |= 2;
        self->m_rotation.EditAngles().y = 0.0f;

        float f0 = self->m_parameters.m_fly.fMaxHVelocityFly;
        float f13 = self->m_stickX * f0;
        float f12 = self->m_stickY * f0;
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&self->unknown1328, 1) != 0) {
            f13 *= 4.0f;
            f12 *= 4.0f;
        }

        CBasicPhysics* phys = self->m_physics;
        const vector3* pVel = phys ? &phys->m_velocity : &CActor::m_ZeroVector;
        SetVec(&tmp, f13, pVel->y, f12);
        *EnsureVel(self) = tmp;
    } else {
        EnsureVel(self);
        CBasicPhysics* pPhys = self->m_physics;
        vector3* vel = &pPhys->m_velocity;
        vector3 fwd = self->ForwardInWorld();
        float x = fwd.x * f31;
        float y = fwd.y * f31;
        float z = fwd.z * f31;
        vector3* pt = &tmp;
        tmp.x = x;
        tmp.y = y;
        tmp.z = z;
        pPhys->m_velocity.x += x;
        vel->y += pt->y;
        vel->z += pt->z;
    }

    tmp = self->m_position;
    SubAssign(tmp, self->m_lastPosition);
    tmp.z = 0.0f;
    tmp.x = 0.0f;

    self->GetJinxedCamera()->AddFollowAdditionalMovement(tmp);
    SetLookatYBlendOverride__13CJinxedCameraFf(self->GetJinxedCamera(), 1.0f);
}
static inline void CopyHeading(vector3* dst, CPlayerObject* parent) {
    vector3* d = dst;
    *dst = parent->m_heading;
    float inv = 0.0f;
    float x = dst->x;
    float y = d->y;
    float z = d->z;
    d = 0;
    vector3* normal = dst;
    float sq = x*x + y*y + z*z;
    float eps = 1e-7f;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        dst->x *= inv;
        float ny = normal->y * inv;
        float nz = normal->z * inv;
        normal->y = ny;
        normal->z = nz;
    } else {
        float scale = 1000000.0f;
        float sx = x * scale;
        float sy = y * scale;
        float sz = z * scale;
        float sq2 = sx*sx + sy*sy + sz*sz;
        if (sq2 >= eps) {
            inv = x_1oversqrt__Ff(sq2);
            dst->x = sx * inv;
            normal->y = sy * inv;
            normal->z = sz * inv;
        }
    }
}

// 0x8016D960 (1032 bytes)
void CPlayerObject::JumpAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);

    // Reuse these temporaries after guarded reads to preserve the branch layout.
    int tmp;
    float threshold;
    if ((self->unknown2668 & 1) != 0) {
        if (self->m_airControlLockoutTime <= 0.0f) {
            self->CalculateAirborneMovement(dt, 0);
        }
    }

    if ((self->unknown2668 & 32) != 0) {
        self->CalculateDesiredChangeInYawScreenRelative();

        float turnStep = self->m_parameters.m_jump.fTurnRateWhileJumping * 0.017453292f * dt;
        CActorMode* modeData = self->m_mode.Get();
        int initialMode = modeData ? modeData->m_current : 0;

        if (initialMode == 83) {
            int idle = 0;
            if (self->m_stickX == 0.0f) idle = self->m_stickY == 0.0f;
            if (!idle) {
                vector3 v;
                CopyHeading(&v, self);
                vector3* n = &v;
                vector3* reference = &self->unknown2596;
                float dot = self->unknown2596.x * v.x + reference->y * n->y + reference->z * n->z;
                if (dot < 0.0f) {
                    dot = -dot;
                    turnStep *= 1.0f - dot;
                }
            }
        }

        TurnPlayerToDesiredYawAndMaintainVelocityInDirectionOfTravel__13CPlayerObjectFf(self, turnStep);
    }

    {
        if ((self->unknown2668 & 2) != 0) {
            if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&self->unknown1328, 0) == 0) {
                if (self->m_physics == 0) {
                    self->AddPhysics();
                }
                CBasicPhysics* phys = self->m_physics;
                vector3* velocity = &phys->m_velocity;
                velocity->y *= self->m_parameters.m_jump.fYVelocityScaleJumpButtReleased;
            }
        }

        CActorMode* obj324 = self->m_mode.Get();
        int code = obj324 ? obj324->m_current : 0;
        if (code != 10) {
            CBasicPhysics* phys = self->m_physics;
            const vector3* vel = phys ? &phys->m_velocity : &CActor::m_ZeroVector;
            if (vel->y < self->m_parameters.m_jump.fUpwardSpeedToStartSlowingTransition) {
                if (self->m_animationMode != 172) {
                    CActorMode* mode = self->m_mode.Get();
                    int next;
                    if (mode) {
                        tmp = mode->m_current;
                        next = tmp;
                    } else {
                        next = 0;
                    }
                    if (next != 85) {
                        self->m_animationMode = 172;
                        self->PlayAnyModeAnimationFrom(172);
                    }
                }
            }
        }

        CBasicPhysics* phys2 = self->m_physics;
        const vector3* vel2 = phys2 ? &phys2->m_velocity : &CActor::m_ZeroVector;
        if (vel2->y <= 0.0f) {
            self->m_cliffGrabDelay = 0.0f;
            if (self->AttemptCliffGrab() == 0) {
                CActorMode* o324 = self->m_mode.Get();
                int c = o324 ? o324->m_current : 0;
                if (c == 31) goto switch32;
                if (c != 83) goto otherMode;
                ChangeMode(self, 84);
                return;
            switch32:
                ChangeMode(self, 32);
                return;
            otherMode:
                {
                    self->Fall(1);
                    CActorMode* o324_2 = self->m_mode.Get();
                    int c2 = o324_2 ? o324_2->m_current : 0;
                    if (c2 == 37) {
                        self->m_airControl = 0.0f;
                        self->m_airControlLockoutTime = 0.5f;
                        self->m_touchFrame = self->m_level->m_frame;
                    }
                    return;
                }
            }
        } else {
            tmp = self->unknown2668;
            if ((tmp & 4) == 0) {
                self->m_cliffGrabDelay = 1.0f;
            }
            CActorMode* o324 = self->m_mode.Get();
            float elapsed;
            if (o324) {
                threshold = o324->m_time;
                elapsed = threshold;
            } else {
                elapsed = 0.0f;
            }
            threshold = 0.5f;
            if (elapsed > threshold) {
                if ((self->unknown105 & 32) != 0) {
                    self->EnterWater();
                }
            }
        }
    }
}
extern "C" void StartGliding__13CPlayerObjectFv(CPlayerObject* self);

// 0x8016DD68 (296 bytes)
void CPlayerObject::FallAdvance(CActor& actor, float f1) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    float f13 = self->unknown644;
    float f0 = self->m_parameters.m_landing.fTimeBeforePanicBegin;

    if (f13 >= f0) {
        CBasicPhysics* v = self->m_physics;
        const vector3* vec = (v != 0) ? &v->m_velocity : &CActor::m_ZeroVector;
        if (vec->y < self->m_parameters.m_landing.fMinFallVelocityToTriggerDamage) {
            int state = self->m_animationMode;
            if (state == 0 || state == 86) {
                self->m_animationMode = 110;
                self->PlayAnyModeAnimationFrom(110);
            }
        }
    }

    if (self->m_animationMode == 110) {
        CBasicPhysics* v = self->m_physics;
        const vector3* vec = (v != 0) ? &v->m_velocity : &CActor::m_ZeroVector;
        if (vec->y > self->m_parameters.m_landing.fMinFallVelocityToTriggerDamage) {
            self->m_animationMode = 30;
            self->PlayAnyModeAnimationFrom(30);
        }
    }

    if (self->ShouldBeginGliding()) {
        StartGliding__13CPlayerObjectFv(self);
    }

    if (self->unknown2668 & 1) {
        self->CalculateAirborneMovement(f1, 0);
    }

    if (self->unknown105 & 32) {
        self->EnterWater();
    }
}

// 0x8016DE90 (232 bytes)
void CPlayerObject::GlideSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown2084 = 0.0f;
    vector3 velocity = VelocityOf(self);
    velocity.y = 0.0f;
    self->m_glideSpeed = velocity.Length();
    radian3 angles = RotationsOf(self);
    angles.x = 0.0f;
    self->SetRotations(angles);
}
extern "C" void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
extern "C" void RadianBlend__FffRffi(float& value, int ticks, float from, float to, float rate);

// 0x8016DF78 (540 bytes)
void CPlayerObject::GlideAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    float limit = self->m_parameters.m_stoneAndGlide.fGlidingMaxPitch;
    float input = self->m_stickY;
    float negLimit = -limit;
    float target = (negLimit + (limit - negLimit) * ((input + 1.0f) * 0.5f)) * 0.017453292f;
    radian3 angles = RotationsOf(self);
    RadianBlend__FffRffi(angles.x, (int)(elapsed / lbl_8026D6B8), angles.x, target, 0.05f);
    angles.x = x_ModAngle2__Ff(angles.x);
    self->SetRotations(angles);

    self->CalculateGlidingVelocity(elapsed);
    self->CalculateGlidingTurning(elapsed);

    if (self->m_rotation.m_isQuaternion != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, self->m_rotation.m_quaternion);
    } else {
        const int* src = reinterpret_cast<const int*>(&self->m_rotation.m_angles);
        *(int*)&angles.x = src[0];
        *(int*)&angles.y = src[1];
        *(int*)&angles.z = src[2];
    }
    float degrees = x_ModAngle2__Ff(angles.x) * 57.295776f;
    float halfLimit = self->m_parameters.m_stoneAndGlide.fGlidingMaxPitch * 0.5f;
    if (degrees < -halfLimit) {
        if (ModeOf(self) != 34) self->SetMode(34);
    } else if (degrees > halfLimit) {
        if (ModeOf(self) != 35) self->SetMode(35);
    } else {
        if (ModeOf(self) != 33) self->SetMode(33);
    }
    self->m_glidePitch = degrees;
}

// 0x8016E194 (308 bytes)
void CPlayerObject::LongJumpSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3& velocity = PhysicsOf(self)->m_velocity;
    vector3 forward = self->ForwardInWorld();
    velocity += forward * (self->m_parameters.m_jump.fLongJumpInitialZVelocity - velocity.Dot(forward));
    PhysicsOf(self)->m_velocity.y = self->m_parameters.m_jump.fLongJumpInitialYVelocity;
    self->unknown2668 = 13;
    if (!IsStickCentered(self)) {
        self->CalculateDesiredChangeInYawScreenRelative();
        TurnPlayerToDesiredYawAndMaintainVelocityInDirectionOfTravel__13CPlayerObjectFf(self, 0.0f);
    }
}
static inline vector3 Left(const CTwoActorGrip* part) { return Transform(WorldMatrix(part->m_left), part->m_leftOffset); }
static inline vector3 Right(const CTwoActorGrip* part) { return Transform(WorldMatrix(part->m_right), part->m_rightOffset); }
static inline const CTwoActorGrip& Grip(const CPlayerObject* player) { return player->m_grip; }

// 0x8016E2C8 (596 bytes)
void CPlayerObject::LedgePullupSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 position = (Left(&Grip(self)) + Right(&Grip(self))) * 0.5f;
    position.y -= 0.7f;
    self->SetPosition(position);
    self->m_privateSettings |= 2;
    self->m_settings &= ~0x20;
    self->RemovePublicSetting(static_cast<CActor::PublicSettingType>(0x40000));
}

// 0x8016E51C (412 bytes)
void CPlayerObject::LedgePullupAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetVelocity(self, vector3(0.0f, 0.0f, 0.0f));
    if (ModeTime(self) > 0.2f && self->m_blockingTouches != 0) {
        self->SetMode(30);
        vector3 velocity = self->ForwardInWorld();
        velocity.x = -velocity.x * self->m_parameters.m_slow.unknown1076.x;
        velocity.y = self->m_parameters.m_slow.unknown1076.y;
        velocity.z = -velocity.z * self->m_parameters.m_slow.unknown1076.z;
        PhysicsOf(self)->m_velocity = velocity;
    } else if (self->unknown2612) {
        if (IsPressed(self, 7)) {
            self->SetMode(24);
        } else {
            self->SetMode(1);
        }
    }
}

// 0x8016E6B8 (336 bytes)
void CPlayerObject::GroundBlastAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (ModeTime(self) < self->m_parameters.m_attack.unknown872) {
        float horizontal = self->m_parameters.m_attack.fGroundBlastHorzVelocityScale;
        float vertical = self->m_parameters.m_attack.fGroundBlastYVelocityScale;
        int ticks = static_cast<int>(elapsed / lbl_8026D6B8);
        for (int i = 0; i < ticks; i++) {
            horizontal *= horizontal;
            vertical *= vertical;
        }
        float fall = VelocityOf(self).y;
        fall *= vertical;
        PhysicsOf(self)->m_velocity.y = 0.0f;
        PhysicsOf(self)->m_velocity *= horizontal;
        PhysicsOf(self)->m_velocity.y = fall;
    }
    if (self->unknown2612) {
        self->Fall(1);
    }
}
struct CAutoTarget {
    CActor* m_actor;
    float m_angle;
    bool IsFound() const { return m_actor != 0; }
};

// 0x8016E808 (704 bytes)
void CPlayerObject::PunchAttackSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    switch (ModeOf(self)) {
    case 57:
    default:
        self->StartAttack(static_cast<CPlayerAttack::PlayerAttackType>(1));
        self->unknown1380 = 0;
        break;
    case 58:
        self->StartAttack(static_cast<CPlayerAttack::PlayerAttackType>(2));
        self->unknown1384[0] = 0;
        break;
    case 59:
        self->StartAttack(static_cast<CPlayerAttack::PlayerAttackType>(3));
        self->unknown1384[1] = 0;
        break;
    case 60:
    case 213:
        self->StartAttack(static_cast<CPlayerAttack::PlayerAttackType>(10));
        break;
    }
    const CAutoTarget* target = reinterpret_cast<const CAutoTarget*>(&self->m_targetFinder.m_best);
    if (target->IsFound()) {
        self->m_yawStep += target->m_angle;
        TurnByYawStep(self, 0.0f);
    } else {
        self->CalculateDesiredChangeInYawScreenRelative();
        TurnByYawStep(self, self->m_parameters.m_attack.fMaxTurnBetweenSlashes * 0.017453292f);
    }
    self->m_yawStep = 0.0f;
    self->SetStepping(1, fPLAYER_MAX_STEP_HEIGHT, fPLAYER_MAX_STEP_HEIGHT);
}

// 0x8016EAC8 (376 bytes)
void CPlayerObject::PunchAttackAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->ReduceVelocity(elapsed);
    if (!self->unknown2124) {
        self->Fall(1);
        return;
    }
    if (ModeOf(self) == 57 || ModeOf(self) == 58 || ModeOf(self) == 59) {
        float wait = 0.4f;
        switch (CurrentMode(self)) {
        case 57:
        default:
            wait = self->m_parameters.m_attack.fSlash1NoCancelTime + wait;
            break;
        case 58:
            wait = self->m_parameters.m_attack.fSlash2NoCancelTime + wait;
            break;
        case 59:
            wait = self->m_parameters.m_attack.fSlash3NoCancelTime;
            break;
        }
        if (ModeTime(self) > wait && !IsStickCentered(self)) {
            self->SetMode(5);
            return;
        }
    }
    if (self->unknown2612) {
        self->SetMode(1);
    }
}
// Texts that nothing reads in this build
extern "C" const char lbl_8027A1B0[] = "left";
extern "C" const char lbl_8027A1B8[] = "right";
extern "C" void Clear__20CRecentPlayerAttacks(void* attacks);

// 0x8016EC40 (456 bytes)
void CPlayerObject::FuryAttackAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->ReduceVelocity(dt);

    if (self->unknown2124 == 0) {
        self->m_target.Link(0);
        self->Fall(1);
        return;
    }

    if (self->unknown2656 > self->m_parameters.m_attack.fFuryButtonTimeout || self->m_furyPunches >= self->m_parameters.m_attack.fFuryMaxPunches) {
        self->m_furyEnds = 1;
    }

    if (self->m_animationHasEnded == 0) return;

    float zero = 0.0f;
    float timer = self->m_furyTimer;
    if (timer > zero) {
        self->m_furyTimer = timer - dt;
        return;
    }
    if (self->m_furyEnds != 0) {
        self->SetMode(223);
        return;
    }

    const float reach = 15.0f;
    self->EndAttack();
    self->StartAttack(static_cast<CPlayerAttack::PlayerAttackType>(1));
    Clear__20CRecentPlayerAttacks(&self->m_recentAttacks);

    vector3 fwd = self->ForwardInWorld();
    vector3* pFwd = &fwd; // set after the call: no cse with &fwd, sched1 hoists it
    float targetLen = reach;
    float len = x_sqrt__Ff(fwd.x * fwd.x + pFwd->y * pFwd->y + pFwd->z * pFwd->z);
    float t; // set twice: keeps the if/else (jump.c) alive
    float mult;
    if (len > zero) {
        t = targetLen / len;
        mult = t;
    } else {
        mult = zero;
    }
    t = pFwd->x * mult;
    float y = pFwd->y * mult;
    float z = pFwd->z * mult;
    pFwd->x = t;
    pFwd->y = y;
    pFwd->z = z;

    self->SetVelocityOverride(fwd, 0.1f, 1);

    int anim = 221;
    int state = self->m_furyHand;
    if (state == 1) {
        self->m_furyHand = 2;
        anim = 222;
    } else if (state == 2) {
        self->m_furyHand = 1;
    } else {
        self->m_furyHand = 2;
        anim = 222;
    }
    self->PlayAnyModeAnimationFrom(anim);
    self->m_furyTimer = self->m_parameters.m_attack.fFuryPunchEndHoldTime;
    self->m_furyPunches += 1;
}

// 0x8016EE08 (288 bytes)
void CPlayerObject::Punch3AltChargeHoldAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (!IsPressed(self, 1)) {
        if (ModeTime(self) < self->m_parameters.m_attack.fPunch3AltMinChargeTime) {
            self->SetMode(60);
        } else {
            self->SetMode(213);
        }
    } else if (ModeTime(self) > self->m_parameters.m_attack.fPunch3AltMaxChargeTime) {
        self->SetMode(213);
    } else if (self->unknown1384[3] == 0 && ModeTime(self) >= self->m_parameters.m_attack.fPunch3AltMinChargeTime) {
        static const char* LINK_NAME = "Punch3AltFullCharge";
        self->HandleCause(6, self, LINK_NAME);
        self->unknown1384[3] = 1;
    }
}

// 0x8016EF28 (740 bytes)
void CPlayerObject::DashUppercutAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 velocity = VelocityOf(self);
    velocity.y = 0.0f;
    if (ModeTime(self) > self->m_parameters.m_attack.fDashUCInitialAccTime) {
        if (self->unknown3460[1] == -1.0f) {
            self->unknown3460[1] = velocity.Length();
        }
        float rest = 1.0f - Clamp((ModeTime(self) - self->m_parameters.m_attack.fDashUCInitialAccTime) / self->m_parameters.m_attack.fDashUCDecelTime, 0.0f, 1.0f);
        float speed = self->unknown3460[1] * (rest * rest);
        vector3 forward = self->ForwardInWorld();
        float scale = forward.Length();
        if (scale > 0.0f) {
            scale = speed / scale;
        } else {
            scale = 0.0f;
        }
        forward.x *= scale;
        forward.y *= scale;
        forward.z *= scale;
        SetVelocity(self, forward);
    } else {
        float part = ModeTime(self) / self->m_parameters.m_attack.fDashUCInitialAccTime;
        float speed = self->unknown3460[0] + part * part * (self->m_parameters.m_attack.fDashUCInitialForward - self->unknown3460[0]);
        vector3 forward = self->ForwardInWorld();
        float scale = forward.Length();
        if (scale > 0.0f) {
            scale = speed / scale;
        } else {
            scale = 0.0f;
        }
        forward.x *= scale;
        forward.y *= scale;
        forward.z *= scale;
        SetVelocity(self, forward);
        self->unknown3460[1] = -1.0f;
    }
    if (self->unknown2612) {
        self->ActivateAutoTargetSystem();
        self->Fall(1);
    }
}
extern "C" int WasUnderwater__13CPlayerObjectCFv(CPlayerObject* self);
static inline radian3 GetAngles(const CSchizoRotation* part) {
    if (part->m_isQuaternion != 0)
        return CSchizoRotation::BuildAngles(part->m_quaternion);
    return part->m_angles;
}

// 0x8016F20C (308 bytes)
void CPlayerObject::WaterSurfaceIdleSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);

    if (self->m_physics == 0) {
        self->AddPhysics();
    }
    self->m_physics->m_velocity.y = 0.0f;

    radian3 angles = GetAngles(&self->m_rotation);
    angles.z = 0.0f;
    angles.x = 0.0f;
    self->SetRotations(angles);

    CJinxedCamera* obj = self->GetJinxedCamera();
    obj->SetFollowVerticalDifferenceRange(1.0f, 2.0f);

    self->GetJinxedCamera()->SetDistanceBelowToBeginVerticalBlendSpeedRampUp(0.0f);
    if (PreviousModeOf(self) != 0x40) {
        self->m_swimBobAngle = 0.0f;
        self->EnsureMinimumDistanceBelowWaterSurface();
    }

    if (WasUnderwater__13CPlayerObjectCFv(self) != 0) {
        CJinxedCamera* camera = self->GetJinxedCamera();
        if (camera != 0) {
            camera->UseUnderwaterSwimCam(0);
        }
    }
}
extern "C" bool HeadOutOfTheWater__13CPlayerObjectFv(CPlayerObject* self);
static inline void AddForce(CBasicPhysics* physics, const vector3& force) { physics->m_force += force; }

// 0x8016F340 (700 bytes)
void CPlayerObject::WaterSurfaceIdleAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->CalculateDesiredChangeInYawScreenRelative();
    TurnByYawStep(self, self->m_parameters.m_swim.fSurfaceTurnSpeed * 0.017453292f * elapsed);
    if (self->m_yawStep != 0.0f) {
        if (self->m_animationMode != 64) {
            self->m_animationMode = 64;
            self->PlayAnyModeAnimationFrom(64);
        }
    } else if (self->m_animationMode != 63) {
        self->m_animationMode = 63;
        self->PlayAnyModeAnimationFrom(63);
    }
    self->UpdateSwimStrokes(elapsed);
    if (self->m_swimForce != 0.0f) {
        CBasicPhysics* physics = self->m_physics;
        physics->m_force += self->ForwardInWorld() * self->m_swimForce;
    }
    if (self->GoFromSwimmingToStanding()) {
        return;
    }
    if (!HeadOutOfTheWater__13CPlayerObjectFv(self)) {
        int mode = 65;
        if (self->m_powerup == 3) {
            mode = 219;
        }
        self->SetMode(mode);
    }
    self->AdvanceSwimBob(elapsed);
    self->EnsureMinimumDistanceBelowWaterSurface();
    if (!self->PointIsInFluidRegion(self->m_position)) {
        self->SetMode(1);
    }
    PhysicsOf(self)->m_velocity.y = 0.0f;
}
static inline void ApplyTurn(CPlayerObject* self, float turnStep) {
    float maxTurn = turnStep;
    if (self->m_yawStep != 0.0f) {
        radian3 rot = self->m_rotation.Angles();
        float yaw = rot.y;
        float& step = self->m_yawStep;
        float diff = x_ModAngle2__Ff(step);
        step = diff;
        if (maxTurn != 0.0f) {
            float absDiff = (diff < 0.0f) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < 0.0f) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                self->m_yawStep = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                self->m_yawStep = 0.0f;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        self->SetRotations(rot);
    }
}

// 0x8016F5FC (620 bytes)
void CPlayerObject::WaterSurfaceSwimAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->CalculateDesiredChangeInYawScreenRelative();

    float turnStep = self->m_parameters.m_swim.fSurfaceTurnSpeed * 0.017453292f * dt;
    ApplyTurn(self, turnStep);
    self->UpdateSwimStrokes(dt);

    float zero = 0.0f;
    if (self->m_swimForce != zero) {
        CBasicPhysics* phys = self->m_physics;
        vector3 delta;
        vector3 fwd = self->ForwardInWorld();
        float speed = self->m_swimForce;
        vector3* accel = &phys->m_force;
        vector3* d = &delta;
        delta.x = fwd.x * speed;
        delta.y = fwd.y * speed;
        delta.z = fwd.z * speed;
        accel->x += delta.x;
        accel->y += d->y;
        accel->z += d->z;
    }

    if (self->m_swimForce == zero) {
        typedef void (*Virt)(void*, int);
        self->SetMode(63);
    }

    if (self->GoFromSwimmingToStanding() != 0) {
        return;
    }

    if (HeadOutOfTheWater__13CPlayerObjectFv(self) == 0) {
        int state = (self->m_powerup == 3) ? 219 : 65;
        typedef void (*Virt)(void*, int);
        self->SetMode(state);
    } else {
        self->EnsureMinimumDistanceBelowWaterSurface();
        if (self->PointIsInFluidRegion(self->m_position) == 0) {
            typedef void (*Virt)(void*, int);
            self->SetMode(1);
        }
        self->AdvanceSwimBob(dt);
    }
}
static inline float FromStick(float low, float high, float v) { return (high - low) * ((v + 1.0f) * 0.5f) + low; }
static inline void BlendPitch(CPlayerObject* self, float pitch, float dt) {
    radian3 rotations = RotationsOf(self);
    float current = rotations.x;
    float x = current;
    bool suited = self->m_powerup == 3;
    float low = self->m_parameters.m_swim.fUnderwaterPitchBlend;
    if (suited) {
        low = self->m_parameters.m_swim.fPowerupUnderwaterPitchBlend;
    }
    float high = self->m_parameters.m_swim.fUnderwaterMaxPitchBlend;
    if (suited) {
        high = self->m_parameters.m_swim.fPowerupUnderwaterMaxPitchBlend;
    }
    float range = high - low;
    range = low + range * self->SwimForceScale();
    RadianBlend__FffRffi(x, (int)(dt / lbl_8026D6B8), current, pitch, range);
    rotations.x = x;
    self->SetRotations(rotations);
}
static inline float ToRadians(float degrees) { return degrees * 0.017453292f; }
static inline float TimeInMode(const CActor* actor) { return !HasNoMode(actor) ? actor->m_mode->m_time : 0.0f; }

// 0x8016F868 (1116 bytes)
void CPlayerObject::UnderwaterIdleAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (PreviousModeOf(self) == 92 && TimeInMode(self) < 0.02f) {
        radian3 rotations = RotationsOf(self);
        rotations.x = -1.3962634f;
        self->SetRotations(rotations);
    }
    BlendPitch(self, ToRadians(FromStick(-80.0f, 80.0f, self->m_stickY)), dt);
    float rate = self->SwimmingTurnRate();
    if (self->m_stickX != 0.0f) {
        self->m_yawStep = ToRadians(rate) * -self->m_stickX * dt;
    } else {
        self->m_yawStep = 0.0f;
    }
    TurnByYawStep(self, 0.0f);
    self->Bank(self->m_parameters.m_swim.fUnderwaterTurnMaxBank, 0.03f, dt);
    if (HeadOutOfTheWater__13CPlayerObjectFv(self) && ModeTime(self) > 0.5f) {
        radian3 rotations = RotationsOf(self);
        rotations.x = 0.0f;
        self->SetRotations(rotations);
        self->SetMode(63);
        return;
    }
    self->UpdateSwimForce();
    if (self->m_swimForce != 0.0f) {
        int mode = self->m_powerup == 3 ? 216 : 66;
        self->SetMode(mode);
        return;
    }
    if (!self->GoFromSwimmingToStanding()) {
        float speed = VelocityOf(self).Length();
        self->SetAnimationMultiplier(Min(speed / self->m_parameters.m_swim.fMaxHVelocityUnderwaterSwim + 0.4f, 1.0f), 1);
    }
}

// 0x8016FCC4 (1240 bytes)
void CPlayerObject::UnderwaterSwimAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (PreviousModeOf(self) == 92 && TimeInMode(self) < 0.02f) {
        radian3 rotations = RotationsOf(self);
        rotations.x = -1.3962634f;
        self->SetRotations(rotations);
    }
    float pitch = ToRadians(FromStick(-80.0f, 80.0f, self->m_stickY));
    BlendPitch(self, pitch, dt);
    if (Abs(pitch) < 0.1f) {
        int mode = self->m_powerup == 3 ? 216 : 66;
        if (ModeOf(self) != mode) {
            self->SetMode(mode);
            return;
        }
    } else if (pitch < 0.0f) {
        int mode = self->m_powerup == 3 ? 218 : 67;
        if (ModeOf(self) != mode) {
            self->SetMode(mode);
            return;
        }
    } else {
        int mode = self->m_powerup == 3 ? 217 : 68;
        if (ModeOf(self) != mode) {
            self->SetMode(mode);
            return;
        }
    }
    float rate = self->SwimmingTurnRate();
    if (self->m_stickX != 0.0f) {
        self->m_yawStep = ToRadians(rate) * -self->m_stickX * dt;
    } else {
        self->m_yawStep = 0.0f;
    }
    TurnByYawStep(self, 0.0f);
    self->Bank(self->m_parameters.m_swim.fUnderwaterTurnMaxBank, 0.03f, dt);
    self->UpdateSwimForce();
    if (self->m_swimForce != 0.0f) {
        CBasicPhysics* physics = self->m_physics;
        AddForce(physics, self->ForwardInWorld() * self->m_swimForce);
    } else {
        int mode = self->m_powerup == 3 ? 219 : 65;
        self->SetMode(mode);
    }
    if (HeadOutOfTheWater__13CPlayerObjectFv(self)) {
        if (self->m_powerup == 3) {
            self->unknown3144 = 1;
            self->SetMode(70);
        } else {
            self->SetMode(63);
        }
    } else {
        self->GoFromSwimmingToStanding();
    }
}
static inline void LockAirControl(CPlayerObject* player, float time) {
    player->m_airControlLockoutTime = time;
    player->m_airControl = time == 0.0f ? 1.0f : 0.0f;
    player->m_touchFrame = player->m_level->m_frame;
}
extern "C" const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);

// 0x8017019C (444 bytes)
void CPlayerObject::WaterBurstLeapSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    radian3 rot;
    vector3 velCopy; // 24(r1)
    float args_a;
    float args_b;

    args_a = self->SwimForceScale();
    args_b = 0.5f;
    float mult = max__H1Zf_5x_stdRCX01T1_RCX01(args_a, args_b);

    if (self->m_physics == 0)
        self->AddPhysics();
    self->m_physics->m_velocity.y = self->m_parameters.m_swim.fWaterBurstLeapInitialYVelocity * mult;
    LockAirControl(self, 0.25f);

    CFloatingPhysics* fp = self->m_floatingPhysics.Get();
    self->unknown2240 = fp->m_area;
    if (fp == 0)
        self->AddFloatingPhysics();
    self->m_floatingPhysics.Get()->m_area = 0.0f;

    if (self->m_rotation.m_isQuaternion != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self->m_rotation.m_quaternion);
    } else {
        const int* src = reinterpret_cast<const int*>(&self->m_rotation.m_angles);
        *(int*)&rot.x = src[0];
        *(int*)&rot.y = src[1];
        *(int*)&rot.z = src[2];
    }

    int steep = (rot.x > self->m_parameters.m_swim.fBurstLeapNoHorzVelocityPitch * 0.017453292f);
    if (steep != 0) {
        CBasicPhysics* phys = self->m_physics;
        const vector3* vel = (phys != 0) ? &phys->m_velocity : &CActor::m_ZeroVector;
        velCopy = *vel;
        float z2 = 0.0f;
        velCopy.x = z2;
        velCopy.z = z2;
        if (self->m_physics == 0)
            self->AddPhysics();
        int x = ((int*)&velCopy)[0];
        int y = ((int*)&velCopy)[1];
        int z = ((int*)&velCopy)[2];
        int* dst = (int*)&self->m_physics->m_velocity;
        dst[0] = x;
        dst[1] = y;
        dst[2] = z;
    }

    self->ExitWater();
    CJinxedCamera* cam = self->GetJinxedCamera();
    if (cam != 0)
        cam->UseUnderwaterSwimCam(0);
}

// 0x80170358 (348 bytes)
void CPlayerObject::WaterNormalLeapAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (VelocityOf(self).y > 0.0f) {
        float ratio = VelocityOf(self).y / self->unknown3012[1];
        radian3 angles = RotationsOf(self);
        angles.x = self->unknown3012[0] * ratio;
        self->SetRotations(angles);
    } else {
        radian3 angles = RotationsOf(self);
        const vector3& velocity = VelocityOf(self);
        float speed = x_sqrt__Ff(velocity.x * velocity.x + velocity.z * velocity.z);
        angles.x = x_atan2__Fff(velocity.y, speed);
        self->SetRotations(angles);
    }
}

// 0x801704B4 (228 bytes)
void CPlayerObject::PoleClimbSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_physics == 0) {
        self->AddPhysics();
    }
    float c = 0.0f;
    CBasicPhysics* physics = self->m_physics;
    vector3* a = &physics->m_velocity;
    vector3* b = &self->m_movement;
    a->z = c;
    a->y = c;
    a->x = c;
    b->z = c;
    b->y = c;
    b->x = c;

    int mode = 0;
    CActorMode* obj = self->m_mode.Get();
    if (obj != 0) {
        mode = obj->m_previous;
    }
    if (mode == 77) {
        self->m_movingHand = 0;
        self->Mesh()->SetCurrentAnimationTime(0.7f);
    } else {
        self->m_movingHand = 1;
        self->Mesh()->SetCurrentAnimationTime(0.2f);
    }
}

// 0x80170598 (312 bytes)
void CPlayerObject::PoleClimbOnAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CActor* p = self->m_pole;
    if (((p->m_collidesWith | p->m_onlyTouches) & 0x400) == 0) {
        vector3* last = (vector3*)(reinterpret_cast<char*>(self) + 0x3880);
        vector3* pp = &p->m_position;
        float px = pp->x;
        float py = pp->y;
        float pz = pp->z;
        float ly = last->y;
        float lz = last->z;
        float lx = last->x;
        vector3 d; d.x = px - lx; d.y = py - ly; d.z = pz - lz;
        vector3 v = self->m_position;
        v += d;
        self->SetPosition(v);
        *last = self->m_pole->m_position;
    }
    CMesh* r = self->Mesh();
    if (r->GetAnimReachedEnd() != 0) {
        self->SetMode(80);
    }
}
extern "C" float OrientationOfPlayerTowardsPole__13CPlayerObjectCFP6CActor(CPlayerObject* self, CActor* other);

// 0x801706D0 (696 bytes)
void CPlayerObject::PoleIdleAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    int res = (self->KeepOnPoleWhileClimbingIt(dt) == 0);

    CActorMode* pState = self->m_mode.Get();
    float timer = pState ? pState->m_time : 0.0f;
    if (timer < 0.01f) {
        return;
    }

    if (self->m_pole->m_isActive == 0) {
        self->SetMode(1);
        return;
    }

    if (self->m_stickY > 0.3f) {
        switch (self->m_movingHand) {
        case 0:
            self->SetMode(74);
            break;
        case 1:
            self->SetMode(75);
            break;
        case 2:
        default:
            self->m_movingHand = 0;
            self->SetMode(74);
            break;
        }
        return;
    }

    float stickX = self->m_stickX;
    if (Abs(stickX) > 0.3f) {
        self->TurnPlayerByRadians(stickX * (fPLAYER_POLE_CLIMB_TURN_DEGS_PER_SECOND * 0.017453292f) * dt);

        vector3 newPos = self->PositionBetweenHandsOnPole();
        vector3 delta = newPos;
        const vector3& pos = self->m_position;
        delta.x -= pos.x;
        delta.y -= pos.y;
        delta.z -= pos.z;

        if (self->Move(delta, 0, 0) == 0) {
            radian3 rot;
            self->GetRotations(&rot);
            rot.y = OrientationOfPlayerTowardsPole__13CPlayerObjectCFP6CActor(self, self->m_pole);
            self->SetRotations(rot);

            vector3 pos2 = self->PositionBetweenHandsOnPole();
            self->SetPosition(pos2);
        }

        self->m_poleYaw = self->ComputeRelativeToPoleYaw(self->m_pole);
    }

    if (Abs(self->m_stickY) > 0.3f && res == 0) {
        vector3 start = self->m_position;
        vector3 dir(0.0f, 0.7f, 0.0f);
        CCollision hit;
        if (self->m_level->FindClosestBlockingCollisionFromSphere(hit, self, 3, start, dir, 0.1f) == 0) {
            self->SetMode(73);
        }
    }
}

// 0x80170988 (1016 bytes)
void CPlayerObject::PoleDownAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->KeepOnPoleWhileClimbingIt(elapsed);
    if (ModeTime(self) < 0.01f) {
        return;
    }
    if (!self->m_pole->m_isActive) {
        self->SetMode(1);
        return;
    }
    float startY = PositionOf(self).y;
    if (Abs(self->m_stickX) > 0.3f) {
        self->TurnPlayerByRadians(self->m_stickX * (fPLAYER_POLE_CLIMB_TURN_DEGS_PER_SECOND * 0.017453292f) * elapsed);
        vector3 grip = self->PositionBetweenHandsOnPole();
        vector3 move = grip;
        move -= PositionOf(self);
        if (!self->Move(move, 0, 0)) {
            if (self->m_pole == 0) {
                return;
            }
            radian3 rotations;
            self->GetRotations(&rotations);
            rotations.y = OrientationOfPlayerTowardsPole__13CPlayerObjectCFP6CActor(self, self->m_pole);
            self->SetRotations(rotations);
            self->SetPosition(self->PositionBetweenHandsOnPole());
        }
        self->m_poleYaw = self->ComputeRelativeToPoleYaw(self->m_pole);
    }
    if (self->m_stickY > 0.3f) {
        vector3 oldGrip = self->unknown2712[self->m_movingHand];
        vector3 oldPosition = PositionOf(self);
        self->MoveActiveHandPoleClimbing(elapsed);
        vector3 move = self->PositionBetweenHandsOnPole();
        move -= PositionOf(self);
        if (!self->Move(move, 0, 0)) {
            if (self->m_pole == 0) {
                return;
            }
            self->unknown2712[self->m_movingHand] = oldGrip;
            self->SetPosition(oldPosition);
        }
        if (self->m_groundHits) {
            self->TurnPlayerByRadians(3.1415927f);
            vector3 forward = self->ForwardInWorld();
            Resize(forward, 6.0f);
            self->SetVelocityOverride(forward, 0.2f, 1);
            self->SetMode(1);
            self->unknown2708 = 0.25f;
        } else if (startY == PositionOf(self).y) {
            self->SetMode(30);
        }
    } else if (self->m_movingHand == 0) {
        self->SetMode(77);
    } else {
        self->SetMode(78);
    }
}
static inline void DispatchVtbl(CPlayerObject* self, int code) {
    self->SetMode(code);
}

// 0x80170D80 (880 bytes)
void CPlayerObject::PoleClimbAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->KeepOnPoleWhileClimbingIt(dt) == 0) {
        if (self->m_movingHand == 0) {
            DispatchVtbl(self, 77);
        } else {
            DispatchVtbl(self, 78);
        }
        return;
    }

    CActorMode* r9 = self->m_mode.Get();
    float f13 = r9 ? *(float*)((char*)reinterpret_cast<char*>(r9) + 16) : 0.0f;
    if (f13 < 0.01f) {
        return;
    }

    if (reinterpret_cast<char&>(self->m_pole->m_isActive) == 0) {
        DispatchVtbl(self, 1);
        return;
    }

    float rate = self->m_stickX;
    float arate = rate;
    if (rate < 0.0f) {
        arate = -rate;
    }

    if (arate > 0.3f) {
        self->TurnPlayerByRadians(rate * (fPLAYER_POLE_CLIMB_TURN_DEGS_PER_SECOND * 0.017453292f) * dt);

        vector3 v8 = self->PositionBetweenHandsOnPole();
        vector3 v9 = v8;
        const vector3& p = self->m_position;
        float px = p.x, py = p.y, pz = p.z;
        v9.x -= px;
        v9.y -= py;
        v9.z -= pz;

        if (self->Move(v9, 0, 0) == 0) {
            if (self->m_pole == 0) {
                return;
            }
            radian3 rot;
            self->GetRotations(&rot);
            rot.y = OrientationOfPlayerTowardsPole__13CPlayerObjectCFP6CActor(self, self->m_pole);
            self->SetRotations(rot);
            vector3 pos = self->PositionBetweenHandsOnPole();
            self->SetPosition(pos);
        }

        self->m_poleYaw = self->ComputeRelativeToPoleYaw(self->m_pole);
    }

    if (self->m_stickY < -0.3f) {
        vector3 target = (&self->unknown2712[0])[self->m_movingHand];
        vector3 current = self->m_position;

        self->MoveActiveHandPoleClimbing(dt);

        vector3 v29 = self->PositionBetweenHandsOnPole();
        v29 -= self->m_position;

        if (self->Move(v29, 0, 0) == 0) {
            if (self->m_pole == 0) {
                return;
            }
            (&self->unknown2712[0])[self->m_movingHand] = target;
            self->SetPosition(current);
        }

        if (self->m_groundHits != 0) {
            self->TurnPlayerByRadians(3.1415927f);
            DispatchVtbl(self, 1);
        }
    } else {
        if (self->m_movingHand == 0) {
            DispatchVtbl(self, 77);
        } else {
            DispatchVtbl(self, 78);
        }
    }

    self->TestForGoingToPoleSit();
}

// 0x801710F0 (348 bytes)
void CPlayerObject::MoveActiveHandPoleClimbing(float dt) {
    float f31 = fPLAYER_POLE_CLIMB_HAND_SPEED_PER_SECOND * dt;
    float f1 = Mesh()->GetCurrentAnimationTime();

    CActorMode* pMode = m_mode.Get();
    int mode = 0;
    if (pMode != 0)
        mode = pMode->m_current;

    if (mode == 73) {
        if (f1 > 0.16666667f && f1 < 0.33333334f)
            return;
        if (f1 > 0.6666667f && f1 < 0.8333333f)
            return;
    }

    if (m_stickY > 0.0f) {
        f31 = -f31;
    }

    if (f31 < 0.0f) {
        int idx = m_movingHand;
        CActor* p2704 = m_pole;
                float limit = p2704->m_scale.y * 0.5f;
        float cur = unknown2712[idx].y;
        float neg_limit = -limit;
        if (cur + f31 < neg_limit) {
            f31 = neg_limit - cur;
        }
    } else {
        int idx = m_movingHand;
        CActor* p2704 = m_pole;
                float limit = p2704->m_scale.y * 0.5f;
        float cur = unknown2712[idx].y;
        if (cur + f31 > limit) {
            f31 = limit - cur;
        }
    }

    unknown2712[0].y += f31;
    unknown2712[1].y += f31;
}
// Constants of functions that the original linker removed, here and below: nothing reads them
extern "C" const float lbl_8027A2E4[] = {0.0f, 0.5f, 0.01f};
static inline vector3 PolePoint(CPlayerObject* player) {
    vector3 point = PositionOf(player->m_pole);
    point.y = player->PoleTopExtent(player->m_pole);
    point.y += player->DistanceFromRootToBottomOfFeet();
    return point;
}
static inline vector3 Cross(const vector3& v_, const vector3& v) { return vector3(v_.y * v.z - v_.z * v.y, v_.z * v.x - v_.x * v.z, v_.x * v.y - v_.y * v.x); }
static inline vector3 Rotate(const quaternion& q, const vector3& v) {
    vector3 axis(q.x, q.y, q.z);
    vector3 uv, uuv;
    uv = Cross(axis, v);
    uuv = Cross(axis, uv);
    uv *= 2.0f * q.w;
    uuv *= 2.0f;
    axis = v + uv;
    axis += uuv;
    return axis;
}
static inline float Yaw(const vector3& v) { return x_atan2__Fff(v.x, v.z); }
static inline float Yaw(const quaternion& q) { return Yaw(Rotate(q, vector3(0.0f, 0.0f, 1.0f))); }
static inline quaternion Orientation(const CActor* actor) {
    if (actor->m_rotation.m_isQuaternion) {
        return actor->m_rotation.m_quaternion;
    }
    return quaternion(actor->m_rotation.m_angles);
}
static inline radian3& Angles(CActor* actor) {
    actor->m_oldParts |= 2;
    if (actor->m_rotation.m_isQuaternion) {
        actor->m_rotation.m_isQuaternion = 0;
        actor->m_rotation.m_angles = CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}

// 0x8017124C (896 bytes)
int CPlayerObject::KeepOnPoleWhileSittingOnIt() {
    vector3 move = PolePoint(this);
    move -= PositionOf(this);
    if (move.Length() != 0.0f && !Move(move, 0, 0)) {
        return 0;
    }
    float yaw = Yaw(Orientation(m_pole));
    radian3 rotations = RotationsOf(this);
    if (yaw != rotations.y + m_poleYaw) {
        Angles(this).y = yaw - m_poleYaw;
    }
    return 1;
}
static inline vector3 TopOf(CPlayerObject* player, CActor* pole) {
    vector3 top = pole->m_position;
    top.y = player->PoleTopExtent(pole);
    top.y += player->DistanceFromRootToBottomOfFeet();
    return top;
}
static inline void Place(CPlayerObject* player, vector3 position) { player->SetPosition(position); }

// 0x801715CC (216 bytes)
void CPlayerObject::PoleSitSetup(CActor& actor) {
    CPlayerObject* p = static_cast<CPlayerObject*>(&actor);
    Place(p, TopOf(p, p->m_pole));

    if (p->m_physics == 0)
        p->AddPhysics();
    float zero = 0.0f;
    Zero(*(&p->m_physics->m_velocity), zero);
    Zero(*(&p->m_movement), zero);

    p->m_poleYaw = p->ComputeRelativeToPoleYaw(p->m_pole);
}
static inline void TurnUnless(CPlayerObject* self, float turnStep, float zero) {
    float maxTurn = turnStep;
    if (self->m_yawStep != zero) {
        radian3 rot = self->m_rotation.Angles();
        float yaw = rot.y;
        float& step = self->m_yawStep;
        float diff = x_ModAngle2__Ff(step);
        step = diff;
        if (maxTurn != 0.0f) {
            float absDiff = (diff < 0.0f) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < 0.0f) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                self->m_yawStep = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                self->m_yawStep = 0.0f;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        self->SetRotations(rot);
    }
}

// 0x801716A4 (436 bytes)
void CPlayerObject::PoleSitAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->KeepOnPoleWhileSittingOnIt() == 0) {
        self->SetMode(1);
        return;
    }

    float zero = 0.0f;
    bool bothZero = self->m_stickX == zero && self->m_stickY == zero;
    if (!bothZero) {
        self->CalculateDesiredChangeInYawScreenRelative();
    }

    TurnUnless(self, dt * 6.2831855f, zero);

    float res = self->ComputeRelativeToPoleYaw(self->m_pole);
    self->m_poleYaw = res;

    if (self->m_animationMode == 174 && self->m_animationHasEnded != 0) {
        self->m_animationMode = 80;
        self->PlayAnyModeAnimation();
    }
}

// 0x80171858 (392 bytes)
void CPlayerObject::PoleSitLeapSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 direction;
    self->CalculateDesiredChangeInYawScreenRelative();
    TurnByYawStep(self, 0.0f);
    direction.x = 0.0f;
    direction.y = self->m_parameters.m_poleLeap.fPoleSitLeapInitialYVelocity;
    direction.z = -self->m_parameters.m_poleLeap.fPoleSitLeapInitialZVelocity;
    direction.z *= self->CalculateDesiredHorizontalVelocityScale();
    vector3& velocity = PhysicsOf(self)->m_velocity;
    velocity = self->WorldDirection(direction);
    self->unknown2668 = 15;
    self->unknown2708 = 0.25f;
}

// 0x801719E0 (524 bytes)
void CPlayerObject::WallJumpFallAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->CalculateDesiredChangeInYawScreenRelative();
    TurnByYawStep(self, self->m_parameters.m_jump.fTurnRateWhileJumping * 0.017453292f * elapsed);
    if (self->unknown2824 == 0.0f) {
        vector3 velocity = VelocityOf(self);
    velocity.y = 0.0f;
    float speed = velocity.Length();
    velocity = self->WorldDirection(vector3(0.0f, 0.0f, -speed));
    PhysicsOf(self)->m_velocity.x = velocity.x;
    PhysicsOf(self)->m_velocity.z = velocity.z;
    }
}

// 0x80171BEC (196 bytes)
void CPlayerObject::FlareKickSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    const float zero = 0.0f;
    float speed;
    switch (ModeOf(self)) {
    case 91:
        speed = self->m_parameters.m_attack.fFlareKickInitialYVelocity;
        break;
    case 211:
        speed = 10.0f;
        break;
    default:
        speed = self->m_parameters.m_attack.fFlareKickInitialYVelocity;
        break;
    }
    PhysicsOf(self)->m_velocity = vector3(0.0f, speed, 0.0f);
    self->StartAttack(static_cast<CPlayerAttack::PlayerAttackType>(7));
    self->unknown2836 = 0;
}

// 0x80171CB0 (936 bytes)
void CPlayerObject::LiftActorAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->ReduceVelocity(dt);

    float speed = ModeTime(self);
    radian3 angles = RotationsOf(self->m_carried);

    if ((Flags__6CLevelCFv(self->m_level) & 16) == 0) {
        if (ModeTime(self) > 0.35f) {
            vector3 offset(0.0f, -0.05f, 0.21f);
            offset *= speed;
            vector3 target = self->GetLiftActorPositionForTime(ModeTime(self)) + offset;
            vector3 pos = LinearVector3Blend__FRC7vector3RC7vector3fi(self->m_carried->m_position, self->WorldPosition(target), 0.3f, 1);
            self->m_carried->SetPosition(pos);
            angles.x = self->GetLiftActorRotationForTime(ModeTime(self)) - speed * -0.20943951606750488f;
        }
    }

    if (ModeTime(self) > 0.35f) {
        float diff = x_ModAngle2__Ff(angles.y - RotationsOf(self).y);
        if (diff < 0.0f) {
            diff = -diff;
        }
        if (diff > 0.01f) {
            float m = x_ModAngle2__Ff(RotationsOf(self).y);
            float d = self->m_liftYaw - m;
            float absD = (d < 0.0f) ? -d : d;
            float step = absD * 1.5384615659713745f * dt;
            if (d > 0.0f) {
                step = -step;
            }
            angles.y += step;
        }
    }

    self->m_carried->SetRotations(angles);

    if (self->unknown2612 != 0) {
        matrix4 hot;
        GetHotPoint__6CActorCFiR7matrix4(self, self->m_carryPoint, hot);
        self->m_liftPosition = self->LocalPosition(vector3(hot.M[3][0], hot.M[3][1], hot.M[3][2]));
        SetToZero(self->unknown3396);

        self->SetMode(8);
    }
}

// 0x80172058 (312 bytes)
void CPlayerObject::IdleCarryingActorAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);

    if (self->m_carried == 0) {
        self->m_privateSettings &= ~0x01000000u;
        self->SetMode(1);
        return;
    }

    self->CalculateDesiredChangeInYawScreenRelative();
    ApplyYawStep__13CPlayerObjectFf(self, self->m_parameters.m_run.fTurnSpeed * 0.017453292f * dt);
    self->CalculateUnitForwardAlongGround(0, self->m_groundForward);
    float a = self->ReduceVelocity(dt);
    self->m_desiredSpeed = self->CalculateDesiredHorizontalVelocityScale();
    self->m_desiredSpeed *= self->CurrentRateOfDeceleration();
    self->AccelerateToDesiredHorizontalVelocity(dt, a);
    if (self->m_desiredSpeed > self->m_parameters.m_carry.unknown1112) {
        self->SetMode(9);
    }
    if (self->unknown2124 == 0) {
        self->Fall(0);
    } else {
        self->SetCarriedActorPositionRotation();
    }
}

// 0x80172190 (352 bytes)
void CPlayerObject::WalkCarryingActorAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_carried == 0) {
        self->m_privateSettings &= ~0x01000000U;
        self->SetMode(1);
        return;
    }

    self->CalculateDesiredChangeInYawScreenRelative();
    ApplyYawStep__13CPlayerObjectFf(self, (self->m_parameters.m_run.fTurnSpeed * 0.017453292f) * dt);
    self->CalculateUnitForwardAlongGround(0, self->m_groundForward);
    float f31 = self->ReduceVelocity(dt);
    self->m_desiredSpeed = self->CalculateDesiredHorizontalVelocityScale();
    self->m_desiredSpeed *= self->CurrentRateOfDeceleration();
    self->AccelerateToDesiredHorizontalVelocity(dt, f31);

    if (self->unknown2124 == 0) {
        self->Fall(0);
        return;
    }

    float speed = self->m_desiredSpeed;
    float minSpeed = self->m_parameters.m_carry.unknown1112;
    if (speed < minSpeed) {
        self->SetMode(8);
        return;
    }

    float ratio = (speed - minSpeed) / (self->m_parameters.m_carry.fMaxHVelocityWalkingCarryingActor - minSpeed);
    float mult = Min(ratio, 1.0f);
    ((CActor*)self)->SetAnimationMultiplier(mult, 1);
    self->SetCarriedActorPositionRotation();
}
static inline float GetSubFloat(const CPlayerObject* player) {
    return !HasNoMode(player) ? player->m_mode->m_time : 0.0f;
}

// 0x801722F0 (252 bytes)
void CPlayerObject::ThrowActorAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2124 != 0)
        self->ReduceVelocity(time);

    if (ModeOf(self) == 13)
    {
        int flag = (self->m_carried != 0);
        if (flag != 0)
            self->ThrowCarriedActor();
    }
    else
    {
        if (GetSubFloat(self) >= 0.3f)
        {
            int flag = (self->m_carried != 0);
            if (flag != 0)
                self->ThrowCarriedActor();
        }
    }

    if (self->m_animationHasEnded != 0)
    {
        self->SetMode(1);
    }
}
extern "C" void SetRendered__6CLeveli(CLevel*, int);
extern "C" void SetPendingReload__6CLeveli(CLevel*, int);
extern "C" void ActivateScreenFlash__6CLevelFffffffffRC7vector3PC7CCamera(void* cam, vector3* p, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8, int arg);
extern "C" void CleanLevels__5CGameFv(void* game);
extern "C" void NextFrameResetAllGameLevelsExceptHub__11CJinxedGameFv(void* game);
extern "C" int x_strlen__FPCc(const char*);
extern "C" void RemoveLevel__5CGameFP6CLevel(void* game, void* level);
extern "C" const char* DataFileName__5CGameCFPCc(void* game, const char* path);
extern "C" void* FindLevelByFileName__5CGameCFPCc(void* game, const char* name);
extern "C" { extern char *m_EmptyData__Q25x_std6string; }
extern "C" void Delete__Q25x_std6stringFv(void *object);
extern "C" void *__ct__Q25x_std6stringFPCc(void *object, const char *source);
static inline bool IsNull(const CPlayerObject* player) {
    return player->m_mode.Get() == 0;
}
static inline bool IsValid(const CPlayerObject* player) {
    return player->m_mode.Get() != 0;
}
static inline int ModeOrNone(const CPlayerObject* player) {
    return !IsNull(player) ? player->m_mode->m_current : 0;
}
static inline float TimeInModeOrNone(const CPlayerObject* player) { return !IsNull(player) ? player->m_mode->m_time : 0.0f; }

// 0x801723EC (1104 bytes)
void CPlayerObject::DeathAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    union {
        struct {
            float vec[3];
        } f;
        char str_buf[4];
        float move[3];
    } frame;
    if (ModeOrNone(self) != 124 && ModeOrNone(self) != 119 && ModeOrNone(self) != 209) {
        self->ReduceVelocity(dt);
    } else {
        if (self->m_isDead != 0) {
            if (self->m_physics == 0) {
                self->AddPhysics();
            }
            self->m_physics->m_velocity.y = -0.75f;
        }
    }

    CLevel* cam = self->m_level;
    if ((Flags__6CLevelCFv(cam) & 16) == 0) {
        const float reloadDelay = 2.0f;
        const float zero = 0.0f;
        const float fade = 0.1f;
        const float floatDelay = 3.0f;
        if (self->LivesLeft() == 1) {
            self->SetLivesLeft(self->LivesLeft() - 1);
        } else if (self->LivesLeft() > 0) {
            if (self->m_isDying != 0) {
                int cond = 0;
                int m1 = ModeOrNone(self);
                if (m1 == 124 || m1 == 209) {
                    if (TimeInModeOrNone(self) > 1.0f) {
                        cond = 1;
                    }
                } else {
                    cond = self->unknown2612;
                }
                if (cond != 0) {
                    self->m_isDying = 0;
                    float zero = 0.0f;
                    if (IsValid(self)) {
                        self->m_mode->m_time = zero;
                    }
                    CLevel* cam2 = self->m_level;
                    vector3* vp = reinterpret_cast<vector3*>(frame.f.vec);
                    frame.f.vec[0] = zero;
                    vp->y = zero;
                    vp->z = zero;
                    float f4 = 1.0f;
                    float f5 = fade;
                    float f6 = 2.0f;
                    ActivateScreenFlash__6CLevelFffffffffRC7vector3PC7CCamera(cam2, vp, zero, zero, zero, f4, f5, f6, zero, zero, 0);
                } else {
                    float val = (self->m_mode.Get() != 0) ? self->m_mode->m_time : 0.0f;
                    if (val >= floatDelay) {
                        int m = (self->m_mode.Get() != 0) ? self->m_mode->m_current : 0;
                        if (m == 119) {
                            if (self->m_floatingPhysics.Get() == 0) {
                                self->AddFloatingPhysics();
                            }
                            self->m_floatingPhysics->m_density = 0.95f;
                            if (self->m_floatingPhysics.Get() == 0) {
                                self->AddFloatingPhysics();
                            }
                            self->m_floatingPhysics->m_buoyancy = 0.0f;
                        }
                    }
                }
            } else {
                float val = (self->m_mode.Get() != 0) ? self->m_mode->m_time : 0.0f;
                if (val >= reloadDelay) {
                    if (self->LivesLeft() > 1) {
                        void* game = _g_JinxedGame;
                        self->SetLivesLeft(self->LivesLeft() - 1);
                        CLevel* level = self->m_level;
                        SetRendered__6CLeveli(level, 1);
                        CleanLevels__5CGameFv(game);
                        NextFrameResetAllGameLevelsExceptHub__11CJinxedGameFv(game);

                        const char* filename = self->m_level->m_name;
                        if (x_strstr__FPCcT0(filename, "escher_") != 0) {
                            int len = x_strlen__FPCc(filename);
                            const char* end = filename + len;
                            const char* s = end - 12;
                            if (len > 11) {
                                if (x_strnicmp__FPCcT0i(s, "escher_", 7) == 0) {
                                    if (x_stricmp__FPCcT0(end - 4, ".atr") == 0) {
                                        int one = '1';
                                        int b = 0;
                                        if (s[7] >= one) {
                                            b = (s[7] <= '6');
                                        }
                                        if (b != 0) {
                                            RemoveLevel__5CGameFP6CLevel(game, self->m_level);
                                            __ct__Q25x_std6stringFPCc(frame.str_buf, DataFileName__5CGameCFPCc(game, "$\\data\\levels\\world5\\final\\level3\\pyramid_below\\pyramid_below.atr"));
                                            CLevel* foundLevel = (CLevel*)FindLevelByFileName__5CGameCFPCc(game, *(char**)frame.str_buf);
                                            if (foundLevel != 0) {
                                                foundLevel->SetUpdated(1);
                                                SetPendingReload__6CLeveli(foundLevel, 1);
                                            }
                                            if (*(char**)frame.str_buf != m_EmptyData__Q25x_std6string) {
                                                Delete__Q25x_std6stringFv(frame.str_buf);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    int m2 = (self->m_mode.Get() != 0) ? self->m_mode->m_current : 0;
    if (m2 == 124) {
        frame.move[0] = 0.0f;
        vector3* mp = reinterpret_cast<vector3*>(frame.move);
        mp->y = dt;
        mp->z = 0.0f;
        self->GetJinxedCamera()->AddFollowAdditionalMovement(*mp);
    }
}

// 0x8017283C (264 bytes)
void CPlayerObject::SetupFireBounce() {

    vector3 pos;
    vector3* p_pos = &pos;
    float f30 = x_frand__Fff(m_parameters.m_throw.fMinInitVerticalSpeed, m_parameters.m_throw.fMaxInitVerticalSpeed);
    float f31 = x_frand__Fff(m_parameters.m_throw.fMinInitHorizontalSpeed, m_parameters.m_throw.fMaxInitHorizontalSpeed);
    float rand_angle = x_frand__Fff(0.0f, 6.2831855f);
    float zero_val = 0.0f;
    float angles_0, angles_1;
    pos.x = zero_val;
    p_pos->y = zero_val;
    p_pos->z = -f31;
    x_sincos__FfRfRf(rand_angle, angles_0, angles_1);
    float sin_val = angles_0;
    float cos_val = angles_1;
    float z = p_pos->z;
    float x = pos.x;
    float new_x = cos_val * x + sin_val * z;
    float new_z = cos_val * z - sin_val * x;
    CBasicPhysics* phys = m_physics;
    pos.x = new_x;
    p_pos->z = new_z;
    if (phys == 0) {
        AddPhysics();
    }
    m_physics->m_velocity = pos;
    if (m_physics == 0) {
        AddPhysics();
    }
    m_physics->m_velocity.y = f30;
}

// 0x80172944 (588 bytes)
void CPlayerObject::OnFireAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (ModeTime(self) > 0.25f) {
        if (!IsStickCentered(self)) {
            vector3 wanted = self->m_heading;
            Resize(wanted, self->CalculateDesiredHorizontalVelocityScale() * 5.0f);
            vector3 velocity = VelocityOf(self);
            velocity.y = 0.0f;
            vector3 next = LinearVector3Blend__FRC7vector3RC7vector3fi(velocity, wanted, 0.15f, 1);
            float fall = VelocityOf(self).y;
            PhysicsOf(self)->m_velocity = next;
            PhysicsOf(self)->m_velocity.y = fall;
        }
    }
    if (self->unknown2124 && !self->unknown2128) {
        if (--self->m_fireCount) {
            self->SetupFireBounce();
        } else {
            self->SetMode(1);
        }
    }
    self->m_timeSinceLanding = 0.0f;
}
static inline void UnlockMode(CActor* actor) {
    if (HasMode(actor)) {
        actor->m_mode->m_isLocked = 0;
    }
}

// 0x80172B90 (280 bytes)
void CPlayerObject::ShockedAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (ModeTime(self) > self->m_parameters.m_shock.fShockedTime) {
        int isDead = 0;
        if (self->m_health.Get() == 0 || self->m_health->m_health <= 0.0f) {
            isDead = 1;
        }
        if (isDead) {
            UnlockMode(self);
            int mode = 108;
            if (!self->unknown2124) {
                mode = 124;
            }
            self->SetMode(mode);
            UnlockMode(self);
        } else {
            self->SetMode(1);
        }
    }
}

// 0x80172CA8 (240 bytes)
void CPlayerObject::InhibitorShakeSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
    PhysicsOf(self)->m_velocity.x = 0.0f;
    PhysicsOf(self)->m_velocity.z = 0.0f;
    if (VelocityOf(self).y > 0.0f) {
        vector3& velocity = PhysicsOf(self)->m_velocity;
        velocity.y = -VelocityOf(self).y;
    }
}
extern "C" CActor* __rf__17safe_ptrCFv(const ActorRef*);

// 0x80172D98 (320 bytes)
void CPlayerObject::SumoGrabAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2800 == 0) {
        return;
    }

    self->UpdateInhibitorBreakValue(time, 0);

    float f13 = self->m_inhibitorBreakValue;
    float f12 = self->m_parameters.m_break.fBreakValue;
    float f0 = 1.0f - (f13 / f12);
    int val = (int)(f0 * 100.0f);

    const ActorRef& holder = self->unknown2788;
    int item = self->unknown2804;
    SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, item, val, 0, 0, 1, 0);

    if (self->m_inhibitorBreakValue > self->m_parameters.m_break.fBreakValue || holder.m_target == 0) {
        SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, self->unknown2804, -10, 0, 0, 1, 0);

        bool hasPtr = holder.m_target != 0;
        if (hasPtr) {
            self->unknown2788->HandleMessage(self, 8, 0, 0);
            self->unknown2788.Link(0);
        }

        typedef void (*VFunc)(void*, int);
        self->SetMode(0x55);
    }
}

// 0x80172ED8 (404 bytes)
void CPlayerObject::DangleAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2800 == 0)
        return;

    self->UpdateInhibitorBreakValue(time, 0);
    int pct = (int)((1.0f - (self->m_inhibitorBreakValue / self->m_parameters.m_break.fBreakValue)) * 100.0f);
    SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, self->unknown2804, pct, 0, 0, 1, 0);

    if (self->m_inhibitorBreakValue > self->m_parameters.m_break.fBreakValueToBeginShakeMode) {
        if (self->m_animationMode != 55) {
            self->PlayAnyModeAnimationFrom(55);
            self->m_animationMode = 55;
        }
    } else {
        if (self->m_animationMode != 54) {
            self->PlayAnyModeAnimationFrom(54);
            self->m_animationMode = 54;
        }
    }

    const ActorRef& holder = self->unknown2788;
    if (self->m_inhibitorBreakValue > self->m_parameters.m_break.fBreakValue || holder.m_target == 0) {
        SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, self->unknown2804, -10, 0, 0, 1, 0);
        if (HasTarget(self->unknown2788)) {
            self->unknown2788->HandleMessage(self, 8, 0, 0);
            self->unknown2788.Link(0);
        }
        self->SetMode(98);
    }
}

// 0x8017306C (292 bytes)
void CPlayerObject::LosePowerupAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    int mode = 1;
    if (self->m_powerup == 0) {
        self->SetMode(1);
        return;
    }
    int animation;
    switch (self->m_powerup) {
    case 1:
        animation = 206;
        break;
    case 2:
        animation = 208;
        break;
    case 3:
        animation = 207;
        break;
    default:
        animation = 129;
        break;
    }
    if (self->m_animationMode != animation) {
        self->m_animationMode = animation;
        self->PlayAnyModeAnimationFrom(animation);
    }
    if (self->unknown2612 || !self->unknown2124) {
        if (self->m_powerup == 1 && !self->unknown2124) {
            mode = PreviousModeOf(self) == 35 ? 30 : 110;
        }
        self->SetMode(mode);
    }
}

// 0x80173190 (584 bytes)
void CPlayerObject::SkidToStopAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    const float turnSpeed = 3.0f;
    ReduceVelocityWhileSkidding__13CPlayerObjectFf(self, elapsed);
    if (VelocityOf(self).LengthSquared() < 0.001f) {
        if (!IsStickCentered(self)) {
            self->SetMode(5);
        } else {
            self->unknown2616 = 226;
            self->SetMode(1);
        }
        return;
    }
    if (VelocityOf(self).Length() < turnSpeed && self->m_animationMode == 224) {
        if (!IsStickCentered(self)) {
            self->CalculateDesiredChangeInYawScreenRelative();
            if (Abs(x_ModAngle2__Ff(self->m_yawStep)) > 1.5707964f) {
                self->m_animationMode = 228;
                if (x_ModAngle2__Ff(self->m_yawStep) < 0.0f) {
                    self->m_animationMode = 227;
                }
            } else {
                self->m_animationMode = 225;
            }
        } else {
            self->m_animationMode = 225;
        }
        PlayMode(self, self->m_animationMode, 0.5f);
    }
    if (!self->unknown2124) {
        self->Fall(1);
    }
}
static inline void Negate(vector3& v) {
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
}

// 0x801733D8 (576 bytes)
extern "C" int WallSneakMode__13CPlayerObjectCFRC10CCollision(CPlayerObject* self, const CCollision& wall) {
    int state = 1;
    if (!IsStickCentered(self)) {
        vector3 into = wall.m_contact.m_normal;
        Negate(into);
        vector3 facing = self->m_heading;
        Normalize(facing);
        float angle = x_acos__Ff(facing.Dot(into));
        if (Abs(angle) < self->m_parameters.m_last.unknown1316[0] * 0.017453292f) {
            state = 230;
        } else if (Abs(angle) <= self->m_parameters.m_last.unknown1316[1] * 0.017453292f) {
            state = self->m_heading.Dot(self->RightwardInWorld()) < 0.0f ? 231 : 232;
        }
    }
    return state;
}
extern "C" int WallSneakMode__13CPlayerObjectCFRC10CCollision(CPlayerObject* self, const CCollision& wall);
extern "C" int IsBlockedByWall__13CPlayerObjectF7vector3RC7vector3R10CCollision(CPlayerObject* self, vector3 position, const vector3& movement, CCollision& collision);

// 0x80173618 (548 bytes)
void CPlayerObject::WallSneakIdleAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (!self->unknown2124) {
        self->Fall(1);
        return;
    }
    int mode = WallSneakMode__13CPlayerObjectCFRC10CCollision(self, self->m_wall);
    if (mode != 230) {
        int isBlocked = 0;
        vector3 movement(0.0f, 0.0f, 0.0f);
        switch (mode) {
        case 231:
            movement = self->LeftwardInWorld();
            break;
        case 232:
            movement = self->RightwardInWorld();
            break;
        }
        CCollision hit;
        if (IsBlockedByWall__13CPlayerObjectF7vector3RC7vector3R10CCollision(self, self->m_position, movement, hit)) {
            isBlocked = 1;
        }
        if (!isBlocked) {
            self->SetMode(mode);
            return;
        }
    }
    vector3 position = self->m_position;
    position.y += vPLAYER_COLL_SPHERE_HEAD_POS.y;
    vector3 movement = self->BackwardInWorld();
    SetLength(movement, 0.75f);
    CCollision hit;
    if (!IsBlockedByWall__13CPlayerObjectF7vector3RC7vector3R10CCollision(self, position, movement, hit)) {
        self->SetMode(1);
    }
}

// 0x8017383C (1880 bytes)
void CPlayerObject::WallSneakMoveAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (!self->unknown2124) {
        self->Fall(1);
        return;
    }
    vector3 direction(0.0f, 0.0f, 0.0f);
    vector3 up(0.0f, 1.0f, 0.0f);
    vector3 normal = self->m_wall.m_contact.m_normal;
    normal.y = 0.0f;
    if (ModeOf(self) == 231) {
        direction = Cross(up, normal);
    } else {
        direction = Cross(normal, up);
    }
    vector3 start = PositionOf(self);
    start.y += vPLAYER_COLL_SPHERE_HEAD_POS.y;
    vector3 backward = self->BackwardInWorld();
    Resize(backward, 2.0f);
    vector3 step = direction;
    Resize(step, 0.1f);
    start += step;
    if (!IsBlockedByWall__13CPlayerObjectF7vector3RC7vector3R10CCollision(self, start, backward, self->m_wall)) {
        self->SetMode(1);
        return;
    }
    vector3 ahead = PositionOf(self);
    ahead.y += vPLAYER_COLL_SPHERE_HEAD_POS.y;
    backward = direction;
    Resize(backward, 0.5f);
    CCollision hit;
    if (IsBlockedByWall__13CPlayerObjectF7vector3RC7vector3R10CCollision(self, ahead, backward, hit)) {
        const vector3& aheadNormal = hit.m_contact.m_normal;
        const float limit = 0.7853982f;
        if (x_acos__Ff(self->m_wall.m_contact.m_normal.Dot(aheadNormal)) > limit) {
            self->SetMode(230);
            return;
        }
    } else {
        vector3 offset = direction;
        Resize(offset, 0.5f);
        vector3 corner = ahead;
        corner += offset;
        vector3 toWall = self->BackwardInWorld();
        Resize(toWall, 1.0f);
        if (!IsBlockedByWall__13CPlayerObjectF7vector3RC7vector3R10CCollision(self, corner, toWall, hit)) {
            int mode = 233;
            if (ModeOf(self) == 232) {
                mode = 234;
            }
            self->SetMode(mode);
            return;
        }
    }
    float yaw = Yaw(self->m_wall.m_contact.m_normal) + 3.1415927f;
    self->m_yawStep = x_ModAngle2__Ff(yaw - RotationsOf(self).y);
    TurnByYawStep(self, self->m_parameters.m_run.fTurnSpeed * 0.017453292f * elapsed);
    int mode = WallSneakMode__13CPlayerObjectCFRC10CCollision(self, self->m_wall);
    if (mode != ModeOf(self)) {
        self->SetMode(mode);
    }
}

// 0x80173F94 (472 bytes)
void CPlayerObject::WallSneakPeekAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 position = self->m_position;
    position.y += vPLAYER_COLL_SPHERE_HEAD_POS.y;
    vector3 movement = self->BackwardInWorld();
    Resize(movement, 1.5f);
    if (!IsBlockedByWall__13CPlayerObjectF7vector3RC7vector3R10CCollision(self, position, movement, self->m_wall)) {
        self->SetMode(1);
        return;
    }
    switch (WallSneakMode__13CPlayerObjectCFRC10CCollision(self, self->m_wall)) {
    case 229:
    default:
        self->SetMode(230);
        break;
    case 230:
        self->SetMode(230);
        break;
    case 231:
        if (ModeOf(self) != 233) {
            self->SetMode(231);
        }
        break;
    case 232:
        if (ModeOf(self) != 234) {
            self->SetMode(232);
        }
        break;
    }
}

// 0x8017416C (864 bytes)
extern "C" vector3 GetPositionBetweenGrabbers__13CPlayerObjectFv(CPlayerObject* self) {
    vector3 middle = (Left(&self->m_grip) + Right(&self->m_grip)) * 0.5f;
    vector3 result = middle + Transform(WorldMatrix(self), self->unknown14304[1]) - PositionOf(self);
    return result;
}

// 0x801744CC (468 bytes)
vector3 CPlayerObject::GetPositionBetweenClimbers() {
    vector3 middle = (m_leftClimber->Position() + m_rightClimber->Position()) * 0.5f;
    vector3 result = middle + Transform(WorldMatrix(this), unknown14304[1]) - PositionOf(this);
    return result;
}
static inline void LocalToWorld(CActor* actor, vector3& out, const vector3& v) {
    vector3 point = v;
    if (actor->m_oldParts != 0) {
        actor->RecomputeMatrices(Parent(actor));
        actor->m_oldParts = 0;
    }
    out = Transform(actor->m_objectToWorld, point);
}

// 0x801746A0 (640 bytes)
int CPlayerObject::MovePlayerWhileShimmyingOrClimbing(vector3 target, float distance) {
    vector3 start = PositionOf(this);
    vector3 world;
    vector3 step = target;
    vector3 out;
    vector3 local(0.0f, 0.0f, distance);
    step -= PositionOf(this);
    LocalToWorld(this, world, local);
    out = world;
    out -= PositionOf(this);
    if (Move(out, 0, 0) &&
        Move(step, 0, 0)) {
        Negate(out);
        Move(out, 0, 0);
        return 1;
    }
    SetPosition(start);
    return 0;
}

// 0x80174920 (656 bytes)
extern "C" void OrientPlayerOnLedge__13CPlayerObjectFv(CPlayerObject* self) {
    radian3 rotations;
    vector3 edge = Right(&Grip(self)) - Left(&Grip(self));
    float angle;
    if (edge.LengthSquared() < fPLAYER_MIN_USEFUL_HAND_SEPARATION_ON_LEDGE * fPLAYER_MIN_USEFUL_HAND_SEPARATION_ON_LEDGE) {
        angle = Rotations(self).y;
    } else {
        angle = x_atan2__Fff(edge.x, edge.z);
    }
    angle -= 1.5707964f;
    rotations.Set(0.0f, angle, 0.0f);
    self->SetRotations(rotations);
}

// 0x80174BB0 (244 bytes)
void CPlayerObject::OrientPlayerOnCliff() {
    CWallClimber** climbers = &m_leftClimber;

    vector3 n0 = climbers[0]->FaceNormal();
    vector3* pn0 = &n0;
    vector3 n1 = climbers[1]->FaceNormal();

    n0 += n1;
    Divide(n0, 2.0f);

    m_oldParts |= 2;
    m_rotation.EditAngles().y = x_atan2__Fff(n0.x, pn0->z);
}
extern "C" void UNREF_color(const color&);
extern "C" vector3 TargetEdge__10CCollisionCFi(const CCollision*, int edge);
extern "C" int EstablishHandPositions__12CShimmyProbeFRC7vector3RC7vector3(void*, const vector3& from, const vector3& to);
extern "C" void OrientPlayerOnLedge__13CPlayerObjectFv(CPlayerObject* self);
extern "C" vector3 GetPositionBetweenGrabbers__13CPlayerObjectFv(CPlayerObject* self);
static inline bool IsDifferent(const vector3& a, const vector3& b) { return a.x != b.x || a.y != b.y || a.z != b.z; }
static inline void Unused(color c) { UNREF_color(c); }
static inline void DrawSphere(const vector3&, float, color c) { Unused(c); }
static inline const vector3& PositionOfOf(const CCollision* part) { return part->m_contact.m_touchPoint; }

// 0x80174CA4 (1616 bytes)
int CPlayerObject::GrabLedge(CActor* , const CCollision& hit) {
    if (VelocityOf(this).y > 0.0f || m_grabDelay > 0.0f || m_powerup == 2) {
        return 0;
    }
    vector3 start = m_position;
    start += vPLAYER_COLL_SPHERE_GRABTEST_POS;
    vector3 move = PositionOfOf(&hit);
    move -= start;
    CCollision blocking;
    if (m_level->FindClosestBlockingCollisionFromSphere(blocking, this, 3, start, move, 0.0f)) {
        if (hit.m_target != blocking.m_target || IsDifferent(blocking.FaceNormal(), hit.FaceNormal())) {
            return 0;
        }
    }
    vector3 top = m_position;
    top.y = PositionOfOf(&hit).y;
    CCollision below;
    const float radius = 0.1f;
    vector3 down(0.0f, -1.6f, 0.0f);
    DrawSphere(top, radius, color(0, 0, 255));
    DrawSphere(top + down, radius, color(0, 255, 0));
    if (m_level->FindClosestBlockingCollisionFromSphere(below, this, 3, top, down, radius) && below.m_material && !IsCollisionClimbable(below)) {
        SetCollides(1);
        return 0;
    }
    SetCollides(0);
    if (hit.m_face || hit.m_targetEdge >= 0) {
        vector3 raw = TargetEdge__10CCollisionCFi(&hit, hit.m_targetEdge);
        vector3 edge = raw;
        if (Normalize(edge)) {
            vector3 side = PositionOfOf(&hit) - m_position;
            Normalize(side);
            // turn a quarter in the ground plane
            float x = side.x;
            side.x = -side.z;
            side.z = x;
            if (side.Dot(edge) < 0.0f) {
                Negate(edge);
            }
            vector3 half = edge * 0.3f;
            if (!EstablishHandPositions__12CShimmyProbeFRC7vector3RC7vector3(&m_grip.m_left, PositionOfOf(&hit) - half, PositionOfOf(&hit) + half)) {
                SetCollides(1);
                return 0;
            }
        }
    }
    if (JinxCanStandHere(0.0f)) {
        SetCollides(1);
        return 0;
    }
    SetCollides(1);
    OrientPlayerOnLedge__13CPlayerObjectFv(this);
    SetPosition(GetPositionBetweenGrabbers__13CPlayerObjectFv(this));
    SetToZero(PhysicsRef(this).m_velocity);
    SetToZero(m_movement);
    SetMode(38);
    unknown2832 = 1;
    unknown2836 = 1;
    return 1;
}
extern "C" const float lbl_8027A47C[] = {0.5f, 0.0f, -0.0f, -0.2f};
static inline int OtherHand(int hand) {
    switch (hand) {
    case 0: return 1;
    case 1: return 0;
    default: return 2;
    }
}
static inline CWallClimber* Hand(CWallClimber** hands, int hand) { return hands[hand]; }
static inline CWallClimber** Climbers(CPlayerObject* p) { return &p->m_leftClimber; }
static inline CWallClimber* Climber(CPlayerObject* p, int hand) { return (&p->m_leftClimber)[hand]; }
static inline CWallClimber* Climber2(CPlayerObject* p, int hand) { CWallClimber** hands = &p->m_leftClimber; return hands[hand]; }
static inline float Dot(const vector3& a, const vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// 0x801752F4 (556 bytes)
void CPlayerObject::GetTrue2DDistanceBetweenHandsIntoClimbState() {
    vector3 normal = Climber2(this, m_movingHand)->Normal();
    normal += Climber2(this, OtherHand(m_movingHand))->Normal();
    normal *= 0.5f;
    vector3 across = m_Downward__6CActor.Cross(normal);
    Normalize(across);
    vector3 left = m_leftClimber->Position();
    vector3 right = m_rightClimber->Position();
    left -= right;
    unknown2580 = Dot(across, left);
}

// 0x80175520 (564 bytes)
void CPlayerObject::GetClimbState() {
    unknown2496 = m_leftClimber->Position();
    unknown2508 = m_rightClimber->Position();

    if (m_movingHand != 2) {
        CWallClimber** climbers = &m_leftClimber;
        unknown2520 = climbers[m_movingHand]->Position();

        int other;
        switch (m_movingHand) {
        case 0:
            other = 1;
            break;
        case 1:
            other = 0;
            break;
        default:
            other = 2;
            break;
        }
        unknown2532 = climbers[other]->Position();
    } else {
        SetToZero(unknown2520);
        SetToZero(unknown2532);
    }

    float y0 = unknown2496.y;
    float y1 = unknown2508.y;
    unknown2544 = 2;
    unknown2548 = 2;
    unknown2552 = 0;
    if (y0 > y1) {
        unknown2548 = 0;
        unknown2544 = 1;
    } else if (y0 < y1) {
        unknown2544 = 0;
        unknown2548 = 1;
    } else {
        unknown2552 = 1;
    }

    unknown2560 = unknown2520.y - unknown2532.y;

    vector3 diff = unknown2496;
    diff -= unknown2508;
    unknown2556 = diff.Length();

    diff.y = 0.0f;
    unknown2564 = diff.Length();
}
extern "C" const float lbl_8027A49C[] = {0.0f, 0.01f, 0.05f};
extern "C" { extern const vector3 m_YAxis__12CWallClimber; }
extern "C" int Start__12CWallClimberFRC10CCollision(void*, const void*);
extern "C" int Move__12CWallClimberFffRC7vector3(void*, float, float, const vector3&);
static inline int StateOf(const CPlayerObject* player) { return player->m_mode.Get() ? player->m_mode->m_current : 0; }

// 0x80175754 (544 bytes)
int CPlayerObject::GrabCliff(CActor* actor, const CCollision& collision, float height) {
    if (m_cliffGrabDelay > 0.0f) {
        return 0;
    }

    if (StateOf(this) == 42 || unknown2124 != 0) {
        return 0;
    }

    if (JinxCanStandHere(height) != 0) {
        return 0;
    }

    SetCollides(0);

    // Is this collision grabbable?
    CMaterial* material = collision.m_material;
    if (material != 0 &&
        ((material->m_flags & 4) != 0 ||
         (collision.m_face != 0 &&
          collision.m_face->m_flags & 8) != 0)) {
        if (m_climb.CanIGrabAWall() != 0) {
            SetMode(52);
        }
        SetCollides(1);
        return 1;
    }

    if (Start__12CWallClimberFRC10CCollision(m_leftClimber, &collision) == 0 ||
        Start__12CWallClimberFRC10CCollision(m_rightClimber, &collision) == 0) {
        SetCollides(1);
        return 0;
    }

    int grabbed = 1;
    float spread = fPLAYER_SHIMMY_INITIAL_HAND_SEPARATION * 0.5f;
    Move__12CWallClimberFffRC7vector3(m_leftClimber, -spread, 0.0f, m_YAxis__12CWallClimber);
    Move__12CWallClimberFffRC7vector3(m_rightClimber, spread, 0.0f, m_YAxis__12CWallClimber);

    m_movingHand = 2;
    OrientPlayerOnCliff();

    SetMode(49);

    vector3 climberPos = GetPositionBetweenClimbers();
    const vector3& grabPos = climberPos;
    const vector3& playerPos = m_position;
    vector3 delta = grabPos - playerPos;
    Move(delta, 0, 0);

    SetCollides(1);
    unknown2832 = grabbed;
    unknown2836 = grabbed;
    return 1;
}

// 0x80175974 (264 bytes)
int CPlayerObject::MoveActiveHandClimbing(const vector3& move) {
    CWallClimber** climbers = &m_leftClimber;
    CWallClimber* climber = climbers[m_movingHand];
    SetCollides(0);
    vector3 n = climber->Normal();
    vector3 c = m_Upward__6CActor.Cross(n);
    vector3 b = n.Cross(c);
    float len = b.LengthSquared();
    if (len < 0.01f) {
        return 0;
    }
    int result = Move__12CWallClimberFffRC7vector3(climber, move.x, move.y, b);
    SetCollides(1);
    return result;
}
extern "C" const float lbl_8027A4B4[] = {0.0f, 2.5f};

// 0x80175A7C (384 bytes)
float CPlayerObject::BounceBack(CActor& a1, const CCollision& a2) {
    float result = 0.0f;
    if (!unknown2128) {
        result = CActor::BounceBack(a1, a2);
    } else {
        int* m2;
        int* m = reinterpret_cast<int*>(m_mode.Get());
        // Keep the guarded reads distinct, as in player_swim_paddle.
        m2 = m;
        m = 0;
        m = m2;
        int v1 = 0;
        int isNull = (m == 0);
        if (!isNull)
            v1 = *m;
        int v2;
        if (v1 == 86 ||
            ((v2 = 0), (m = 0), (!isNull ? (v2 = *m2) : 0), (m = (int*)v1), v2 == 87)) {
            vector3 normal, proj;
            vector3* d = &normal;
            const vector3* src = &a2.m_contact.m_normal;
            normal = *src;
            vector3* n = d;
            d = 0;
            CBasicPhysics* phys = m_physics;
            const vector3* vel = phys ? &phys->m_velocity : &CActor::m_ZeroVector;
            float dot = vel->x * normal.x + vel->y * n->y + vel->z * n->z;
            if (dot < 0.0f) {
                if (!m_physics)
                    AddPhysics();
                proj.y = n->y * dot;
                proj.z = n->z * dot;
                proj.x = normal.x * dot;
                CBasicPhysics* body = m_physics;
                vector3* p = &body->m_velocity;
                body->m_velocity.x -= proj.x;
                p->y -= proj.y;
                p->z -= proj.z;
            }
            return CActor::BounceBack(a1, a2);
        }
    }
    return result;
}
extern "C" { extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__9CCreature; }
extern "C" void BounceThisAndPlayer__9CCreatureFR6CActor(void*, void*);
static inline CActor* AsCreature(CActor* actor) {
    CActor* target;
    if (actor != 0) {
        const CActor::dynamic_cast_info_type* info = actor->dynamic_cast_info();
        const CActor::dynamic_cast_info_type* type = &m_dynamic_cast_info__9CCreature;
        int ok = (type == info) ||
            (info != 0 && CActor::dynamic_cast_type_is_in_hierarchy(type, info->m_parent) != 0);
        if (ok == 0) target = 0; else target = actor;
    } else {
        target = 0;
    }
    return target;
}
static inline void SetAnimState(CPlayerObject* self, int st) {
    self->SetMode(st);
}
static inline int GetMoveState(CPlayerObject* self) {
    CActorMode* p = self->m_mode.Get();
    return (p != 0) ? p->m_current : 0;
}
static inline float GetHealth(CPlayerObject* self) {
    CActorHealth* h = self->m_health.Get();
    return (h != 0) ? h->m_health : 0.0f;
}

// 0x80175BFC (1576 bytes)
void CPlayerObject::HandleDamage(CDamageInfo& info, int arg2) {
    float amount = info.m_amount;
    if (amount > 0.0f) {
        if (amount != (float)(int)amount) {
            amount = (float)(int)(amount + 0.99999f);
        }
    }

    int anim;
    int knock;
    float tmp;

    switch (info.m_type) {
    case 0:
        anim = 0;
        if (IsOnWaterSurface() != 0) {
            anim = 119;
        }
        knock = 0;
        break;
    case 1:
        anim = 121;
        knock = 1;
        break;
    case 2:
        anim = 121;
        amount = 1000000.0f;
        knock = 1;
        break;
    case 3:
        anim = 120;
        knock = 0;
        break;
    case 4:
        anim = 119;
        knock = 0;
        break;
    case 5:
        anim = 122;
        knock = 1;
        break;
    case 6:
        anim = 123;
        knock = 0;
        break;
    case 8:
        anim = 124;
        knock = 1;
        break;
    case 9:
        anim = 124;
        knock = 1;
        break;
    case 10:
        anim = 130;
        knock = 0;
        if (x_strstr__FPCcT0(m_level->m_name, "podling_garden") != 0) {
            knock = 1;
        }
        break;
    case 7:
        anim = 0;
        knock = 0;
        break;
    default:
        anim = 0;
        knock = 0;
        break;
    }

    if (knock != 0) {
        RemovePublicSetting(static_cast<CActor::PublicSettingType>(8192));
        float zero = 0.0f;
        AddHealthInfoIntermediate()->m_hitStunLeft = zero;
        unknown2100 = zero;
    }

    int ignore = 0;
    if (knock == 0) {
        unsigned int flags = m_settings;
        if (((flags ^ 8192) & 8192) == 0 ||
            unknown2100 > 0.0f ||
            (flags & 0x40000) == 0 ||
            m_isActive == 0 ||
            m_bPlayerIsInvincible != 0 ||
            HistoryItemValue__5CGameFUi(_g_JinxedGame, unknown1464) != 0 ||
            m_powerup == 2 ||
            GetMoveState(this) == 27)
        {
            ignore = 1;
        } else {
            // Shared function-scope `tmp` (assigned again below) keeps the
            // retail if/else arm shape: `fmr` in the else arm, zero reloaded at the join.
            CActorHealth* h = m_health.Get();
            float sh;
            if (h != 0) {
                tmp = h->m_hitStunLeft;
                sh = tmp;
            } else {
                sh = 0.0f;
            }
            if (sh > 0.0f) {
                ignore = 1;
            }
        }
    }

    if ((*(int*)(reinterpret_cast<char*>(m_level) + 76) & 1) != 0) {
        ignore = 1;
    }

    if (IsDead(this)) {
        ignore = 1;
    }

    if (amount < 0.0f) {
        CActor::HandleDamage(info, arg2);
    } else if (ignore == 0) {
        int handled = 0;
        tmp = 0.0f;
        AddHealthInfoIntermediate()->m_hitStunLeft = tmp;
        if ((Flags__6CLevelCFv(m_level) & 16) != 0) {
            MiniGame::CMiniGameReferee* referee = *(MiniGame::CMiniGameReferee**)(reinterpret_cast<char*>(m_level) + 940);
            referee->NotifyOfPlayerDamage(this, amount, info.m_type, info.m_source);
            amount = 0.0f;
            handled = 1;
        }

        int b = (m_carried != 0);
        if (b || GetMoveState(this) == 7) {
            DropCarriedActor();
            SetAnimState(this, 1);
        }

        if (handled == 0) {
            m_flashInterval = handled;
            m_flashOn = handled;
            m_flashOff = handled;
            SetSuggestedDeathMode(static_cast<eMascotAIMode>(anim));
            info.m_amount = amount;
            CActor::HandleDamage(info, arg2);
            SetSuggestedDeathMode(static_cast<eMascotAIMode>(0));

            if (!IsDead(this)) {
                switch (info.m_type) {
                case 6:
                case 7:
                    if (info.m_source != this) {
                        SetAnimState(this, 0);
                        SetAnimState(this, 111);
                    }
                    break;
                case 10:
                    SetAnimState(this, 0);
                    SetAnimState(this, 130);
                    break;
                }
            }

            if (!IsDead(this) && info.m_type == 0) {
                CActor* src = info.m_source;
                if (src != 0) {
                    CActor* p = AsCreature(src);
                    if (p != 0) {
                        BounceThisAndPlayer__9CCreatureFR6CActor(p, this);
                    }
                }
            }
        }
    }

    if (!IsDead(this)) {
        SetHealthInHistory((int)GetHealth(this));
    }
}
static inline bool HasPtr(const CActorMode* p) {
    return p != 0;
}

// 0x80176224 (368 bytes)
void CPlayerObject::HandleKnockedBackSphereCollision(CActor& unused, CCollision& arg2, CCollisionResponse&) {
    (void)&unused;
    int canTransition = 0;
    int c = SurfaceIsWall(arg2.m_contact.m_normal);
    int* m2 = (int*)c;
    if (c == 0) {
        CActorMode* m = m_mode.Get();
        int isNull = (m == 0);
        int v1 = 0;
        m2 = reinterpret_cast<int*>(m);
        if (!isNull)
            v1 = *m2;
        if (v1 != 103) {
            int v2 = 0;
            if (!isNull)
                v2 = *m2;
            if (v2 != 100) {
                int v3 = 0;
                m2 = (int*)v3;
                if (!isNull)
                    v3 = m->m_current;
                m2 = (int*)v1;
                if (v3 != 101) {
                    canTransition = 1;
                }
            }
        }
    }

    if (canTransition != 0) {
        CActorHealth* p512 = m_health.Get();
        int dead = (p512 == 0 || p512->m_health <= 0.0f);
        if (dead != 0) {
            CActorMode* mode = m_mode.Get();
            if (HasPtr(mode)) {
                mode->m_isLocked = 0;
            }
            SetMode(190);
            CActorMode* mode2 = m_mode.Get();
            if (HasPtr(mode2)) {
                mode2->m_isLocked = 1;
            }
        } else {
            SetMode(103);
        }
    }
}
static inline bool IsKnockedBack(const CActor* actor) {
    bool result = false;
    if (ModeOf(actor) == 105 || ModeOf(actor) == 106) {
        result = true;
    }
    return result;
}

// 0x80176394 (812 bytes)
void CPlayerObject::HandleFlinch(const vector3& source) {
    if (IsKnockedBack(this) || IsOnWaterSurface()) {
        return;
    }
    vector3 direction = PositionOf(this);
    direction -= source;
    Normalize(direction);
    bool fromBehind = ForwardInWorld().Dot(direction) > 0.0f;
    SetToZero(EditVelocity(this));
    vector3 push = direction * m_parameters.m_flinch.fFlinchInitialZVelocity;
    int mode;
    if (fromBehind) {
        radian3 rotations = RotationsOf(this);
        rotations.y = Yaw(direction) + 3.1415927f;
        SetRotations(rotations);
        mode = 105;
    } else {
        radian3 rotations = RotationsOf(this);
        rotations.y = Yaw(direction);
        SetRotations(rotations);
        mode = 106;
    }
    SetVelocityOverride(push, m_parameters.m_flinch.fFlinchTimeToDecelerate, 1);
    m_pole = 0;
    unknown2708 = 0.5f;
    SetMode(mode);
}
static inline void Flatten(vector3& v, const vector3& normal) { v -= normal * v.Dot(normal); }
static inline CCollisionPart& PartOf(const CActor* actor, int part) { return *actor->m_collision->m_parts[part]; }
static inline bool IsFiltered(const CActor* actor) {
    bool result = true;
    if (!(actor->m_privateSettings & 2)) {
        result = false;
    }
    return result;
}
static inline bool CanCollide(const CActor* actor) {
    bool result = false;
    if (HasSetting(actor, CActor::kCollides) && actor->m_isActive && HasCollision(actor)) result = true;
    return result;
}
static inline void RestartTouches(CPlayerObject* player) {
    player->m_airControlLockoutTime = 0.0f;
    player->m_airControl = 1.0f;
    player->m_touchFrame = player->m_level->m_frame;
}
static inline bool Collides(CActor* actor, CActor* other) {
    bool result = false;
    if (CanCollide(actor) && CanCollide(other) && HasCategory(other, actor->m_collidesWith) &&
        !HasCategory(actor, other->m_onlyTouches | other->m_ignores) && !HasCategory(other, actor->m_onlyTouches | actor->m_ignores) &&
        (!IsFiltered(actor) || actor->ShouldCollideWith(*other)) && (!IsFiltered(other) || other->ShouldCollideWith(*actor))) {
        result = true;
    }
    return result;
}
static inline bool IsFlatter(const vector3& a, const vector3& b) { return a.y > b.y; }
static inline bool IsNotFeet(int part) {
    bool result = false;
    if (part != 0) {
        result = true;
    }
    return result;
}
static inline bool IsLimb(int part) {
    bool result = false;
    if (IsNotFeet(part)) {
        result = true;
    }
    return result;
}

// 0x801766C0 (2356 bytes)
void CPlayerObject::HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response) {
    m_touches++;
    bool respond = true;
    if (Collides(this, &other)) {
        m_blockingTouches++;
    }
    unknown14460 = 0.0f;
    bool slides = false;
    int part = collision.m_sourcePart;
    if (PartOf(this, part).m_isSolid && Collides(&other, this)) {
        slides = true;
    }
    if (Flags__6CLevelCFv(m_level) & 16) {
        static_cast<MiniGame::CMiniGameReferee*>(static_cast<CJinxedLevel*>(m_level)->m_referee)->NotifyOfPlayerCollision(this, &other);
    }
    if (m_touchFrame != m_level->m_frame) {
        RestartTouches(this);
    }
    unknown2824 = 0.05f;
    if (ModeOf(this) == 38 && &other != m_grip.m_left && !HasCategory(&other, 512)) {
        Fall(1);
        vector3 back = BackwardInWorld();
        SetLength(back, 1.0f);
        SetVelocity(this, back);
        return;
    }
    if (SurfaceIsWall(collision.FaceNormal())) {
        if (PartOf(this, collision.m_sourcePart).m_isSolid) {
            m_touchedSolid = 1;
        }
        if (HandleWallCollision(collision, other)) {
            return;
        }
    }
    CActor::HandleCollisionToActor(other, collision, response);
    if (slides) {
        vector3 velocity = collision.BouncedMovement();
        Flatten(velocity, collision.m_contact.m_normal);
        response.m_hasVelocity = 1;
        response.m_velocity = velocity;
        response.m_isBlocked = 1;
    }
    if (part == 8) {
        HandleKnockedBackSphereCollision(other, collision, response);
        return;
    }
    if (part >= 0 && slides) {
        if (part == 7) {
            unknown2468 = 1;
            if (CheckForLeapingFromWaterToShore(collision)) {
                respond = false;
            }
        }
        if (part == 0 && !IsLimb(part)) {
            if (m_groundHits == 0) {
                m_footCollision = collision;
            } else if (IsFlatter(collision.FaceNormal(), m_footCollision.FaceNormal())) {
                m_footCollision = collision;
            }
            m_groundHits++;
            respond = true;
        } else if (part == 3) {
            if (m_Upward__6CActor.Dot(collision.m_contact.m_normal) >= 0.8f) {
                if (collision.m_targetEdge >= 0 && ModeOf(this) != 38 && ModeOf(this) != 39 && ModeOf(this) != 40 && ModeOf(this) != 41 && GrabLedge(&other, collision)) {
                    respond = false;
                }
            }
        } else if (ModeOf(this) != 41 && NonFootSphereHittingGround(collision)) {
            SetMode(98);
        }
    } else if (part == 3) {
        if (collision.m_targetEdge >= 0 && ModeOf(this) != 38 && ModeOf(this) != 39 && ModeOf(this) != 40 && ModeOf(this) != 41 && GrabLedge(&other, collision)) {
            respond = false;
        }
    }
    response.m_isBlocked = response.m_isBlocked && respond;
}

// 0x80176FF4 (272 bytes)
int CPlayerObject::NonFootSphereHittingGround(const CCollision& collision) const {
    int result = 0;
    if ((collision.m_sourcePart == 1 || collision.m_sourcePart == 2) && collision.FaceNormal().y > 0.0f && (HasCategory(collision.m_target, 2) || HasCategory(collision.m_target, 256))) {
        vector3 difference = collision.m_contact.m_touchPoint;
        difference.x -= m_position.x;
        difference.z -= m_position.z;
        difference.y = 0.0f;
        if (difference.x * difference.x + difference.y * difference.y + difference.z * difference.z < 0.01f) {
            result = 1;
        }
    }
    return result;
}

// 0x80177104 (296 bytes)
int CPlayerObject::HandleCollisionFromActor(CActor& arg2, const CCollision& arg3) {
    if ((Flags__6CLevelCFv(m_level) & 0x10) != 0) {
        static_cast<MiniGame::CMiniGameReferee*>(static_cast<CJinxedLevel*>(m_level)->m_referee)->NotifyOfPlayerCollision(this, &arg2);
    } else {
        int cond = 0;
        int r28 = arg3.m_targetPart;
        int type = 0;
        CActorMode* p144 = m_mode.Get();
        if (p144 != 0) {
            type = p144->m_current;
        }
        if (type == 0x1E) {
            int flag = 1;
            if ((arg2.m_kinds & 0x100) == 0) {
                flag = 0;
            }
            if (flag != 0) {
                if (SurfaceIsWall(arg3.m_contact.m_normal) == 0) {
                    if (r28 == 0) {
                        cond = 1;
                    }
                }
            }
        }
        if (cond != 0) {
            unknown2124 = 1;
            SetMode(1);
        }
    }
    CActor::HandleCollisionFromActor(arg2, arg3);
}
extern "C" float InputRotationAdjust__18CThirdPersonCameraCFv(void* target);

// 0x8017722C (352 bytes)
void CPlayerObject::HandleJoystickMovementAxes(float, float) {
    const float minLen = 0.3f;
    float zero = 0.0f;
    vector3 v;
    float sc_s;
    float sc_c;
    float inZ0 = m_stickY;
    v.Set(m_stickX, zero, inZ0);
    float len = x_sqrt__Ff(v.x * v.x + zero + inZ0 * inZ0);
    if (len < minLen) {
        m_stickX = zero;
        m_stickY = zero;
        Zero(m_heading, zero);
        m_stickAngle = zero;
        return;
    }

    vector3* dir = &m_heading;
    float inX = m_stickX;
    float inZ = -m_stickY;
    m_heading.y = zero;
    m_heading.z = inZ;
    dir->x = inX;
    m_stickAngle = -x_atan2__Fff(inX, dir->z);

    if (GetJinxedCamera() != 0) {
        m_stickAngle += InputRotationAdjust__18CThirdPersonCameraCFv(GetJinxedCamera());
    }
    m_stickAngle = x_ModAngle2__Ff(m_stickAngle);

    dir->x = zero;
    dir->y = zero;
    dir->z = -len;

    if (unknown3616 != 0) {
        m_stickAngle = -m_stickAngle;
    }

    x_sincos__FfRfRf(m_stickAngle, sc_s, sc_c);

    float oldX = dir->x;
    float oldZ = dir->z;
    dir->x = sc_c * oldX + sc_s * oldZ;
    dir->z = sc_c * oldZ - sc_s * oldX;
}
static inline int CurrentModeOf(const CActor* actor) { return actor->m_mode.IsNull() ? 0 : actor->m_mode->m_current; }
static inline float TimeOfMode(const CActor* actor) { return !actor->m_mode.IsNull() ? actor->m_mode->m_time : 0.0f; }
extern "C" int CanGroundBlast__13CPlayerObjectCFv(CPlayerObject* self);
static inline bool CanDo(const CPlayerObject* self, int action) {
    bool result = true;
    if (!(self->m_allowedActions & action)) {
        result = false;
    }
    return result;
}

// 0x8017738C (772 bytes)
int CPlayerObject::AttemptToHandleCrouchButtonPress() {
    int before = CurrentModeOf(this);
    int changed = 0;
    if (CanDo(this, 128)) {
        switch (CurrentModeOf(this)) {
        case 230: case 231: case 232: case 233: case 234:
        case 1: case 2: case 3:
            SetMode(24);
            break;
        case 4: case 5: case 36:
            SetMode(25);
            break;
        case 37:
            if (TimeOfMode(this) >= 0.3f && CanGroundBlast__13CPlayerObjectCFv(this)) {
                SetMode(56);
            }
            break;
        case 28: case 29:
            if (m_powerup == 2) {
                break;
            }
            if (TimeOfMode(this) <= m_parameters.m_jump.fSuppressGroundPoundTime) {
                int mode = 85;
                vector3 velocity = VelocityOf(this);
                velocity.y = 0.0f;
                if (!IsStickCentered(this) && velocity.Length() > 1.0f) {
                    mode = 37;
                }
                SetMode(mode);
            } else if (CanGroundBlast__13CPlayerObjectCFv(this)) {
                SetMode(56);
            }
            break;
        case 48: case 30: case 33: case 34: case 35: case 56: case 70: case 92:
            if (CanGroundBlast__13CPlayerObjectCFv(this)) {
                ZeroPitchAndRoll();
                SetMode(56);
            }
            break;
        case 91:
            if (TimeOfMode(this) > m_parameters.m_attack.unknown884 && CanGroundBlast__13CPlayerObjectCFv(this)) {
                SetMode(56);
            }
            break;
        case 79: case 81: case 83: case 84:
            if (CanGroundBlast__13CPlayerObjectCFv(this)) {
                SetMode(56);
            }
            break;
        case 63: case 64:
            DiveFromWaterSurface();
            break;
        }
    }
    if (CurrentModeOf(this) != before) {
        changed = 1;
    }
    return changed;
}
extern "C" { extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__13CJinxedCamera; }
static inline int GetMode(const CPlayerObject* player) {
    return IsNull(player) ? 0 : player->m_mode->m_current;
}

// 0x80177690 (320 bytes)
int CPlayerObject::CanGoToFirstPersonMode() {
    int ret = 0;
    CActor* cam = m_level->Camera(0);
    CActor* target;
    if (cam != 0) {
        const CActor::dynamic_cast_info_type* info = cam->dynamic_cast_info();
        const CActor::dynamic_cast_info_type* targetType = &m_dynamic_cast_info__13CJinxedCamera;
        int isType = (targetType == info) ||
            (info != 0 && CActor::dynamic_cast_type_is_in_hierarchy(targetType, info->m_parent) != 0);
        if (isType == 0) {
            target = 0;
        } else {
            target = cam;
        }
    } else {
        target = 0;
    }
    cam = target;
    if (cam != 0) {
        ret = 0;
        if (GetMode(this) == 1 ||
            GetMode(this) == 0x3F ||
            GetMode(this) == 0x34 ||
            GetMode(this) == 0x35) {
            if ((Flags__6CLevelCFv(m_level) & 0x10) == 0) {
                if (static_cast<CJinxedCamera*>(cam)->CanGoToFirstPerson() != 0) {
                    if ((Flags__6CLevelCFv(m_level) & 0x2) == 0) {
                        ret = 1;
                    }
                }
            }
        }
    }
    return ret;
}
static inline CActor* Actor(const CActorAssociates* part) { return __opP6CActor__Ct8safe_ptr1Z6CActor(&part->m_carrier); }
static inline bool IsFixed(const CActor* actor) { return HasCategory(actor, 2); }
static inline CActor* GroundActor(const CActor* actor) { return actor->m_associates.Get() ? Actor(actor->m_associates.Get()) : 0; }

// 0x801777D0 (1328 bytes)
void CPlayerObject::UpdateFPCameraPosition() {
    const float side = 0.75f;
    bool blocked = false;
    float height = 0.8f;
    if (unknown3036) {
        height = 0.7f;
    }
    vector3 offset(0.0f, 0.0f, side);
    float angle = 1.5707964f;
    if (ModeOf(this) == 53) {
        angle = -1.5707964f;
    }
    RotateY(offset, m_lookYaw + angle);
    vector3 moved(0.0f, 0.0f, 0.0f);
    if (GroundActor(this) && !IsFixed(GroundActor(this))) {
        const vector3& last = m_lastPosition;
        moved = PositionOf(this);
        float dx = moved.x - last.x;
        float dy = moved.y - last.y;
        float dz = moved.z - last.z;
        moved.x = dx;
        moved.y = dy;
        moved.z = dz;
    }
    vector3 target(0.0f, height, 1.5f);
    RotateX(target, m_lookPitch);
    RotateY(target, m_lookYaw);
    target += PositionOf(this);
    target += offset;
    vector3 head = PositionOf(this);
    head.y += height;
    vector3 end = target;
    vector3 move = end;
    move -= head;
    CCollision collision;
    if (m_level->FindClosestBlockingCollisionFromSphere(collision, this, 3, head, move, 0.2f)
        || FluidRegionContaining__6CLevelCFRC7vector3(m_level, end)) {
        target = head;
        if (unknown3036) {
            target += offset;
        }
        blocked = true;
    }
    m_lookTarget = LinearVector3Blend__FRC7vector3RC7vector3fi(m_lookTarget, target, 0.2f, 1);
    m_lookTarget += moved;
    vector3 position(0.0f, 0.0f, -1.0f);
    RotateX(position, m_lookPitch);
    RotateY(position, m_lookYaw);
    position.y += height;
    position += PositionOf(this);
    if (!blocked || unknown3036) {
        position += offset;
    }
    m_lookPosition = LinearVector3Blend__FRC7vector3RC7vector3fi(m_lookPosition, position, 0.2f, 1);
}
static inline vector3 LookAt(const CBlendedCamera* c) { return c->m_lookAt; }

// 0x80177D00 (296 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" void BeginFirstPerson__13CPlayerObjectFv(CPlayerObject* self) {
    self->unknown3036 = 1;
    SetToZero(PhysicsOf(self)->m_velocity);
    self->m_yawStep = 0.0f;
    self->m_lookPitch = 0.0f;
    {
        radian3 angles = RotationsOf(self);
        self->m_lookYaw = angles.y;
    }
    self->m_bodyIsTurning = 0;
    self->m_firstPersonIsOff = 0;
    self->m_bones[0].m_min.x = x_ModAngle2__Ff(-1.2217305f);
    CBlendedCamera* camera = self->GetBlendedCamera();
    if (camera != 0) {
        self->m_lookTarget = camera->m_position;
        self->m_lookPosition = LookAt(camera);
    }
}
extern "C" void BeginFirstPerson__13CPlayerObjectFv(CPlayerObject* self);

// 0x80177E28 (180 bytes)
void CPlayerObject::FirstPersonOn() {
    CJinxedCamera* res = GetJinxedCamera();
    int arg = 0x1a;

    if (ModeOf(this) == 0x34 || ModeOf(this) == 0x35) {
        BeginFirstPerson__13CPlayerObjectFv(this);
    } else {
        if (ModeOf(this) == 0x3f) {
            arg = 0xd7;
        }
        SetMode(arg);
    }

    res->FirstPersonOn();
}
namespace Intersection {
class CBox {
public:
    vector3 m_Min;
    vector3 m_Max;
};
}
extern "C" void ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(const CLevel* level, void* actors, const Intersection::CBox& box, int kinds);
extern "C" void SetFollowUserRadius__13CJinxedCameraFf(CJinxedCamera* camera, float margin);
class CActorVector {
public:
    CActor** m_first;
    CActor** m_last;
    CActor** m_limit;
    CActor* m_buffer[50];
};
static inline void SetBox(Intersection::CBox& box, const vector3& centre, float radius) {
    box.m_Min.x = centre.x - radius;
    box.m_Max.x = centre.x + radius;
    box.m_Min.y = centre.y - radius;
    box.m_Max.y = centre.y + radius;
    box.m_Min.z = centre.z - radius;
    box.m_Max.z = centre.z + radius;
}

// 0x80177EDC (288 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" void UpdateBattleCamDistance__13CPlayerObjectFv(CPlayerObject* self) {
    CJinxedCamera* camera = self->GetJinxedCamera();
    if (!(Flags__6CLevelCFv(self->m_level) & 16)) {
        if (camera != 0) {
            float radius = self->GetJinxedCamera()->m_parameters.m_followDistance + 1.5f;
            Intersection::CBox box;
            Intersection::CBox* limits = &box;
            const vector3& place = self->m_position;
            box.m_Min.x = place.x - radius;
            limits->m_Max.x = place.x + radius;
            limits->m_Min.y = place.y - radius;
            limits->m_Max.y = place.y + radius;
            limits->m_Min.z = place.z - radius;
            limits->m_Max.z = place.z + radius;
            CActorVector actors;
            actors.m_first = actors.m_buffer;
            actors.m_last = actors.m_buffer;
            actors.m_limit = actors.m_buffer + 50;
            ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(self->m_level, &actors, *limits, 32);
            float margin = 0.0f;
            if (actors.m_first != actors.m_last) {
                margin = 1.5f;
            }
            SetFollowUserRadius__13CJinxedCameraFf(self->GetJinxedCamera(), margin);
        }
    } else if (camera != 0) {
        SetFollowUserRadius__13CJinxedCameraFf(camera, 0.0f);
    }
}
extern "C" int SuggestedDeathMode__13CPlayerObjectCFv(CPlayerObject* self);

// 0x80177FFC (348 bytes)
void CPlayerObject::HandleDeath() {
    SetMode(SuggestedDeathMode__13CPlayerObjectCFv(this));

    CActorMode* p = m_mode.Get();
    bool missing = p == 0;
    int first = missing ? 0 : p->m_current;
    if (first == 119) {
        m_oldParts |= 2;
        radian3& angles = m_rotation.EditAngles();
        m_isDead = 1;
        angles.x = 0.0f;
    } else {
        int second = missing ? 0 : p->m_current;
        if (second == 120) {
            if (m_floatingPhysics.Get() == 0) AddFloatingPhysics();
            m_floatingPhysics->m_density = 0.95f;
            if (m_floatingPhysics.Get() == 0) AddFloatingPhysics();
            m_floatingPhysics->m_buoyancy = 0.0f;
        }
    }
    p = m_mode.Get();
    bool valid = p != 0;
    if (valid) p->m_isLocked = 1;
    CActor::HandleDeath();
}

// 0x80178158 (192 bytes)
extern "C" int IsPoleClimbing__13CPlayerObjectCFv(CPlayerObject* self) {
    return ModeOf(self) == 73 || ModeOf(self) == 74 || ModeOf(self) == 75 || ModeOf(self) == 76 || ModeOf(self) == 77 || ModeOf(self) == 78 ||
           ModeOf(self) == 80 || ModeOf(self) == 81;
}

// 0x80178218 (192 bytes)
extern "C" int IsUnderwater__13CPlayerObjectCFv(CPlayerObject* self) {
    return ModeOf(self) == 65 || ModeOf(self) == 66 || ModeOf(self) == 68 || ModeOf(self) == 67 || ModeOf(self) == 216 || ModeOf(self) == 217 ||
           ModeOf(self) == 218 || ModeOf(self) == 219;
}

// 0x801782D8 (192 bytes)
extern "C" int WasUnderwater__13CPlayerObjectCFv(CPlayerObject* self) {
    return PreviousModeOf(self) == 65 || PreviousModeOf(self) == 66 || PreviousModeOf(self) == 68 || PreviousModeOf(self) == 67 ||
           PreviousModeOf(self) == 216 || PreviousModeOf(self) == 217 || PreviousModeOf(self) == 218 || PreviousModeOf(self) == 219;
}
struct CWaterForce {
    int m_state;    // 0 for none, then 1 (grows), 2 (stays) and 3 (fades)
    float m_time;
    float m_peak;
    float m_force;
};
static inline const float& Value(const float& v) { return v; }

// 0x80178398 (412 bytes)
extern "C" void UpdateSwimStroke__13CPlayerObjectFRQ213CPlayerObject10SwimStrokef(CPlayerObject* self, CWaterForce& force, float elapsed) {
    if (force.m_state == 0) {
        return;
    }
    static const float thresholdValue = 0.4f;
    static const float growTimeValue = 0.3f;
    static const float scaleValue = 1.6666666f;  // 1 / (1 - threshold)
    static const float nothing = 0.0f;
    force.m_time += elapsed;
    switch (force.m_state) {
    case 1: {
        float most = self->m_parameters.m_swim.fMaxWaterSurfaceSwimForce;
        const float& growTime = Value(growTimeValue);
        const float& threshold = Value(thresholdValue);
        float pressure = Measure__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&self->unknown1328, 11);
        if (pressure > threshold) {
            pressure -= threshold;
            pressure *= Value(scaleValue);
            pressure *= pressure;
        }
        float reached = most * pressure;
        force.m_peak = force.m_peak >= reached ? force.m_peak : reached;
        force.m_force = FloatCosBlend__Fffff(Value(nothing), force.m_peak, force.m_time, growTime);
        if (force.m_time > growTime) {
            force.m_state = 2;
            force.m_force = force.m_peak;
            force.m_time = Value(nothing);
        }
        break;
    }
    case 2:
        if (force.m_time > 0.25f) {
            force.m_state = 3;
            force.m_time = Value(nothing);
        }
        break;
    case 3: {
        float length = 2.5f;
        if (!IsPressed(self, 11)) {
            length = 1.5f;
        }
        force.m_force = FloatCosBlend__Fffff(force.m_peak, Value(nothing), force.m_time, length);
        if (force.m_time >= length) {
            force.m_state = 0;
            float none = Value(nothing);
            force.m_time = none;
            force.m_force = none;
            force.m_peak = none;
        }
        break;
    }
    }
}
struct CFollowCamera;
static inline bool HasMode(const ActorRef& ref) { return ref.m_target != 0; }
static inline CActorList& Inhibitors(CPlayerObject* player) { return *reinterpret_cast<CActorList*>(&player->m_inhibitors); }

// 0x80178534 (636 bytes)
int CPlayerObject::EnterWater() {
    if (m_powerup == 2) {
        return 0;
    }
    if (GetJinxedCamera()) {
        GetJinxedCamera()->SetFollowLookatYBlendOverride(1.0f);
    }
    if (m_powerup == 1) {
        SetMode(129);
        LoseCurrentPowerup();
    }
    int state = 63;
    ZeroPitchAndRoll();
    unknown2084 = 0.0f;
    unknown2808 = -1.0f;
    m_swimForce = 0.0f;
    unknown3232 = 0.0f;
    if (IsDead(this)) {
        if (HasMode(this)) {
            m_mode->m_isLocked = 0;
        }
        state = 119;
        m_isDead = 1;
    } else if (!InGroundWalkingMode() || !HeadOutOfTheWater__13CPlayerObjectFv(this)) {
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&unknown1328, 1)) {
            state = m_powerup == 3 ? 216 : 66;
        } else {
            state = m_powerup == 3 ? 219 : 65;
        }
    }
    SetMode(state);
    unknown2836 = 1;
    unknown2832 = 1;
    for (CActorIterator it = Inhibitors(this).begin(), end = Inhibitors(this).end(); it != end; ++it) {
        if (HasMode(*it)) {
            (*it)->HandleMessage(this, 6, 0, 0);
        }
        erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(&Inhibitors(this), it);
    }
    if (m_carried) {
        DropCarriedActor();
    }
    unknown3144 = 0;
    return 1;
}

// 0x801787B0 (336 bytes)
void CPlayerObject::ExitWater() {
    if (m_powerup == 2)
        return;
    if (unknown3144 != 0)
        return;

    radian3 angles = m_rotation.Angles();
    angles.x = 0.0f;
    angles.z = 0.0f;
    SetRotations(angles);

    if (GetJinxedCamera() != 0)
        GetJinxedCamera()->UseUnderwaterSwimCam(0);

    if (m_powerup == 3) {
        SetMode(70);
    } else {
        vector3 pos = m_position;
        pos.y = pos.y - 1.0f;
        if (FluidRegionContaining__6CLevelCFRC7vector3(m_level, pos) != 0)
            SetMode(63);
        else
            SetMode(1);
    }
}

// 0x80178900 (288 bytes)
void CPlayerObject::Bank(float magnitude, float smoothing, float elapsed) {
    float target = 0.0f;
    if (m_yawStep != 0.0f)
    {
        CBasicPhysics* physics = m_physics;
        const vector3* v = physics != 0 ? &physics->m_velocity : &CActor::m_ZeroVector;
        if (v->x * v->x + v->y * v->y + v->z * v->z != 0.0f)
            target = m_yawStep < 0.0f
                ? -magnitude : magnitude;
    }
    float* roll = &unknown2084;
    FloatBlend__FffRffi(*roll, target, *roll, smoothing, static_cast<int>(elapsed / lbl_8026D6B8));
    m_oldParts |= 2;
    m_rotation.EditAngles().z = *roll * 0.017453292f;
}

// 0x80178A20 (256 bytes)
float CPlayerObject::UpdateSwimForce() {
    float desired = 0.0f;
    const float deadZone = 0.05f;
    const float full = 1.0f;
    float maximum;

    float input = Measure__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&unknown1328, 11);

    if (input > deadZone)
    {
        input -= deadZone;
        input *= full / (full - deadZone);
        int mode = m_powerup;
        maximum = m_parameters.m_swim.fMaxUnderwaterSwimForce;
        if (mode == 3)
            maximum = m_parameters.m_swim.fPowerupMaxUnderwaterSwimForce;

        desired = Min(full, input * input * 2.0f) * maximum;
    }

    float force = m_swimForce;
    if (desired > force)
    {
        maximum = unknown3232;
        m_swimForce = maximum + (desired - maximum) * 0.5f;

        if (Abs(m_swimForce) < 0.001f)
            m_swimForce = 0.0f;
    }
    else
    {
        m_swimForce = desired;
    }
    unknown3232 = force;
    return m_swimForce;
}
extern "C" vector3 SourcePosition__10CCollisionCFv(const CCollision*);

// 0x80178B20 (272 bytes)
int CPlayerObject::GoFromSwimmingToStanding() {
    int result = 0;
    vector3 dir;
    const vector3* g = &vPLAYER_COLL_SPHERE_FEET_POS;
    vector3* d = &dir;
    float ny = g->y + 0.05f;
    dir.x = 0.0f;
    d->y = ny;
    d->z = 0.0f;
    CCollision collision;
    const float* pk = &fPLAYER_COLL_SPHERE_FEET_RADIUS;
    int hit = m_level->FindClosestBlockingCollisionFromSphere(collision, this, 3, m_position, *d, *pk);
    if (hit != 0) {
        vector3 pos = SourcePosition__10CCollisionCFv(&collision);
        float dy = g->y;
        if (dy < 0.0f)
            dy = -dy;
        pos.y += dy;
        if (FluidRegionContaining__6CLevelCFRC7vector3(m_level, pos) == 0) {
            SetPosition(pos);
            result = 1;
            SetMode(1);
            ZeroPitchAndRoll();
        }
    }
    unknown3144 = result;
    return result;
}
extern "C" void FaceNormal__10CCollisionCFv(vector3*, const CCollision*);

// 0x80178C30 (464 bytes)
int CPlayerObject::CheckForLeapingFromWaterToShore(const CCollision& collision) {
    const CCollision::CFace* object = collision.m_face;
    int allowed = 1;
    if (object) {
        int flags = object->m_flags;
        int mask = flags & 32;
        allowed = !mask;
    }

    int stop = 0;
    // Keep the two mode reads separate, as in player_portal_check.
    int* m2;
    CActorMode* m = m_mode.Get();
    int either = 0;
    m2 = reinterpret_cast<int*>(m);
    int v1 = 0;
    int isNull = (m == 0);
    if (!isNull)
        v1 = *m2;
    int v2;
    if (v1 == 63 || ((v2 = 0), (m2 = 0), (!isNull ? (v2 = m->m_current) : 0), (m2 = (int*)v1), v2 == 64))
        either = 1;
    {
        vector3 a, b;
        if (!either || !allowed ||
            (FaceNormal__10CCollisionCFv(&a, &collision), a.y < -0.7f) ||
            (FaceNormal__10CCollisionCFv(&b, &collision), b.y > 0.5f))
            stop = 1;
    }
    if (stop) return 0;
    vector3 back = BackwardInWorld();
    const vector3* n = &collision.m_contact.m_normal;
    vector3* v = &back;
    float dot = back.x * collision.m_contact.m_normal.x + v->y * n->y + v->z * n->z;
    float angle = x_acos__Ff(dot);
    if (!(1.5707964f - angle < m_parameters.m_swim.unknown976[0] * 0.017453292f)) {
        vector3 dir;
        vector3* d = &dir;
        dir.x = 0.0f;
        d->y = 2.0f;
        d->z = 0.0f;
        CCollision hit;
        if (!m_level->FindClosestBlockingCollisionFromSphere(hit, this, 3, m_position, *d, 0.3f)) {
            unknown3144 = 1;
            SetMode(72);
            return 1;
        }
    }
    return 0;
}
struct Actors {
    CActor* at(unsigned int offset) { return *reinterpret_cast<CActor**>(reinterpret_cast<unsigned int>(begin) + offset); }
    unsigned int size() { return end - begin; }
    int capacity;
    CActor** begin;
    CActor** end;
};
static inline int ReadMode(const CActorMode* m, int isNull) {
    int v = 0;
    if (!isNull)
        v = m->m_current;
    return v;
}

// 0x80178E00 (496 bytes)
void CPlayerObject::CheckForPoleActorCollisions() {
    CActorMode* mode = m_mode.Get();
    int missing = mode == 0;
    if (ReadMode(mode, missing) == 27 || ReadMode(mode, missing) == 73)
        return;

    float radius;
    if (!unknown2124) radius = fPLAYER_TO_POLE_COLLISION_RADIUS;
    else radius = 0.25f;
    Actors* actors = (Actors*)(&unknown2688);
    unsigned int i = 0;
    if (i < (unsigned int)(actors->end - actors->begin)) {
        unsigned int offset = 0;
        vector3 delta;
        const vector3* pos = &m_position;
        float zero = 0.0f;
        float height = 0.5f;
        do {
            CActor* actor = ((Actors*)(&unknown2688))->at(offset);
            vector3* d = &delta;
            int x = *reinterpret_cast<const int*>(&m_position.x);
            int y = *(int*)&pos->y;
            int z = *(int*)&pos->z;
            *(int*)&delta.x = x;
            *(int*)&d->y = y;
            *(int*)&d->z = z;
            const vector3* other = &actor->m_position;
            delta.x -= other->x;
            d->y -= other->y;
            d->z -= other->z;
            delta.y = zero;
            float len = x_sqrt__Ff(delta.x * delta.x + d->y * d->y + d->z * d->z);
            if (len < radius && pos->y <= PoleTopExtent(actor) + height &&
                pos->y >= PoleBottomExtent(actor) && actor->m_isActive &&
                !m_carried) {
                CActorMode* state = m_mode.Get();
                if (ReadMode(state, state == 0) != 54)
                    GrabPole(actor);
            }
            offset = ++i * 4;
        } while (i < ((Actors*)(&unknown2688))->size());
    }
}

// 0x80178FF0 (584 bytes)
float CPlayerObject::ComputeRelativeToPoleYaw(const CActor* pole) const {
    float yaw = Yaw(Orientation(pole));
    return yaw - RotationsOf(this).y;
}

// 0x80179238 (720 bytes)
void CPlayerObject::GrabPole(CActor* pole) {
    m_pole = pole;
    unknown2832 = 1;
    unknown2836 = 1;
    if (m_powerup == 1) {
        SetMode(129);
        LoseCurrentPowerup();
    }
    if (PositionOf(this).y >= PoleTopExtent(pole) - 0.25f) {
        SetMode(80);
        PlayAnyModeAnimationFrom(174);
        m_animationMode = 174;
        return;
    }
    vector3 position = PositionOf(this);
    position.y += 0.3f;
    SetPosition(position);
    unknown2712[0] = PositionOf(pole);
    unknown2712[0].y = PositionOf(this).y;
    unknown2712[0].y += Abs(vPLAYER_OFFSET_FROM_HAND_MIDPT_WHEN_ON_POLE.y);
    unknown2712[1] = PositionOf(pole);
    unknown2712[1].y = PositionOf(this).y;
    unknown2712[1].y += Abs(vPLAYER_OFFSET_FROM_HAND_MIDPT_WHEN_ON_POLE.y);
    unknown2712[0] -= PositionOf(m_pole);
    unknown2712[1] -= PositionOf(m_pole);
    vector3 toPole = PositionOf(pole);
    toPole -= PositionOf(this);
    radian3 rotations;
    GetRotations(&rotations);
    rotations.y = x_atan2__Fff(toPole.x, toPole.z) + 3.1415927f;
    SetRotations(rotations);
    m_poleYaw = ComputeRelativeToPoleYaw(m_pole);
    SetPosition(PositionBetweenHandsOnPole());
    SetMode(77);
}

// 0x80179508 (380 bytes)
vector3 CPlayerObject::PositionBetweenHandsOnPole() const {
    vector3 point;
    vector3 offset = unknown2712[1];
    offset -= unknown2712[0];
    offset *= 0.5f; // 0.5f
    point = unknown2712[0];
    point += offset;
    vector3 worldDir = WorldDirection(vPLAYER_OFFSET_FROM_HAND_MIDPT_WHEN_ON_POLE);
    point += m_pole->m_position;
    point += worldDir;
    return point;
}
class CSpaceProbe {
public:
    CSpaceProbe(const CLevel* level, float radius, int mask, const vector3& x, const vector3& y, const vector3& z) __asm__("__ct__11CSpaceProbeFPC6CLevelfiRC7vector3RC7vector3RC7vector3");
    int MoveAsFarAsPossibleBy(float x, float y, float z) __asm__("MoveAsFarAsPossibleBy__11CSpaceProbeFfff");
    void PutAt(const vector3& place) { m_position = place; }
    const CCollision& Collision() const { return m_collision; }
    int MoveBy(const vector3& v) { return MoveAsFarAsPossibleBy(v.x, v.y, v.z); }

    const CLevel* m_level;
    float m_radius;             // 4
    vector3 m_axes[3];          // 8
    CCollision m_collision;     // 44
    vector3 m_position;         // 148
    vector3 m_movement;         // 160
    int m_mask;                 // 172
};
static inline int GrabHit(CPlayerObject* self, const CCollision& hit) { return self->GrabCliff(hit.m_target, hit, 0.0f); }
static inline int GrabHit(CPlayerObject* self, const CCollision* hit) { return self->GrabCliff(hit->m_target, *hit, 0.0f); }
static inline int GrabHit(CPlayerObject* self, const CSpaceProbe& probe) { return GrabHit(self, probe.m_collision); }

// 0x80179684 (396 bytes)
int CPlayerObject::AttemptCliffGrab() {
    if (!JinxCanStandHere(0.0f)) {
        vector3 start = m_position + vPLAYER_COLL_SPHERE_HEAD_POS;
        vector3 movement = WorldDirection(vector3(0.0f, 0.0f, -(fPLAYER_COLL_SPHERE_HEAD_RADIUS * 2.0f)));
        CSpaceProbe probe(m_level, 0.1f, 3, vector3(1.0f, 0.0f, 0.0f), vector3(0.0f, 1.0f, 0.0f), vector3(0.0f, 0.0f, 1.0f));
        probe.PutAt(start);
        if (probe.MoveBy(movement)) {
            movement.y = fPLAYER_COLL_SPHERE_HEAD_RADIUS * 2.0f;
            if (!probe.MoveBy(movement)) {
                return GrabHit(this, probe.Collision());
            }
        } else {
            return GrabHit(this, probe.Collision());
        }
    }
    return 0;
}
static inline void Normalize(vector3& v, const float* q, const vector3* p) {
float vx = q[-1];
float vy = p->y;
float vz = v.z;
float inv;
float sq = vx * vx + vy * vy + vz * vz;
if (sq >= 1e-7f) {
    inv = x_1oversqrt__Ff(sq);
    v.x *= inv;
    v.y *= inv;
    v.z *= inv;
} else {
    float sx = vx * 1000000.0f;
    float sy = vy * 1000000.0f;
    float sz = vz * 1000000.0f;
    float sq2 = sx * sx + sy * sy + sz * sz;
    if (sq2 >= 1e-7f) {
        inv = x_1oversqrt__Ff(sq2);
        v.x = sx * inv;
        v.y = sy * inv;
        v.z = sz * inv;
    }
}
}

// 0x80179810 (352 bytes)
int CPlayerObject::PlayerFacingWall(const vector3& targetDir, const float& anglePtr) const {
    vector3 fwd = ForwardInWorld();
    vector3 dir;
    const vector3* pd = &dir;
    const float* qd = &dir.y;
    dir.x = targetDir.x;
    dir.y = 0.0f;
    dir.z = targetDir.z;
    Normalize(dir, qd, pd);
    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;
    if (Dot(fwd, dir) < x_cos__Ff(anglePtr))
        return 0;
    return 1;
}

// 0x80179970 (232 bytes)
void CPlayerObject::BeginPushing(const CCollision& arg1, CActor* arg2) {
    m_pushedActor = arg2;
    float yaw = x_atan2__Fff(arg1.m_contact.m_normal.x, arg1.m_contact.m_normal.z);
    SetRotations(0.0f, yaw, 0.0f);
    CalculateUnitForwardAlongGround(0, m_groundForward);

    CActor* other = m_pushedActor;
    if (other->m_physics == 0) {
        other->AddPhysics();
    }
    float zero = 0.0f;
    CBasicPhysics* p276 = other->m_physics;
    vector3* v1 = &p276->m_velocity;
    v1->z = zero;
    v1->y = zero;
    (&p276->m_velocity)->x = zero;

    CActor* other2 = m_pushedActor;
    vector3* v2 = &other2->m_movement;
    v2->z = zero;
    v2->y = zero;
    (&other2->m_movement)->x = zero;

    if (m_physics == 0) {
        AddPhysics();
    }
    CBasicPhysics* sp276 = m_physics;
    vector3* v3 = &sp276->m_velocity;
    v3->z = zero;
    v3->y = zero;
    (&sp276->m_velocity)->x = zero;

    SetMode(6);
}
extern "C" vector3 NormalizeOrXAxis__FRC7vector3(const vector3& v);
  // a vector of length 1
static inline vector3 Unit(const vector3& v) { return NormalizeOrXAxis__FRC7vector3(v); }

// 0x80179A58 (592 bytes)
float CPlayerObject::WallJumpFacing(const vector3 wall) const {
    vector3 way = unknown2584;
    way.y = 0.0f;
    {
        vector3 normal = Unit(wall);
        const vector3* n = &normal;
        vector3 along = *n * way.Dot(normal);
        way -= along + along;
    }
    Normalize(way);
    const float half = 0.5f;
    vector3 middle = way;
    middle -= wall;
    middle *= half;
    vector3 facing = wall;
    facing += middle;
    return x_atan2__Fff(facing.x, facing.z) + 3.1415927f;
}
static inline float YawFrom(const vector3& from, const vector3& to) {
    vector3 d = to;
    d -= from;
    return Yaw(d);
}

// 0x80179CA8 (1120 bytes)
int CPlayerObject::KeepOnPoleWhileClimbingIt(float) {
    vector3 move = PositionBetweenHandsOnPole();
    move -= PositionOf(this);
    if (move.Length() != 0.0f && !Move(move, 0, 0)) {
        return 0;
    }
    float yaw = Yaw(Orientation(m_pole));
    radian3 rotations = RotationsOf(this);
    if (yaw != rotations.y + m_poleYaw) {
        Angles(this).y = yaw - m_poleYaw;
        vector3 target = PositionBetweenHandsOnPole();
        vector3 step = target;
        step -= PositionOf(this);
        if (!Move(step, 0, 0)) {
            radian3 angles;
            GetRotations(&angles);
            angles.y = x_ModAngle__Ff(YawFrom(PositionOf(this), PositionOf(m_pole)) + 3.1415927f);
            SetRotations(angles);
            SetPosition(PositionBetweenHandsOnPole());
            m_poleYaw = ComputeRelativeToPoleYaw(m_pole);
        }
    }
    return 1;
}

// 0x8017A108 (484 bytes)
extern "C" void TurnPlayerToDesiredYawAndMaintainVelocityInDirectionOfTravel__13CPlayerObjectFf(CPlayerObject* self, float limit) {
    self->CalculateDesiredChangeInYawScreenRelative();
    TurnByYawStep(self, limit);
    vector3 velocity = VelocityOf(self);
    velocity.y = 0.0f;
    float speed = velocity.Length();
    velocity = self->WorldDirection(vector3(0.0f, 0.0f, -speed));
    PhysicsOf(self)->m_velocity.x = velocity.x;
    PhysicsOf(self)->m_velocity.z = velocity.z;
}
extern "C" void ModeName__6CActorCFi(void*, int);

// 0x8017A2EC (248 bytes)
int CPlayerObject::SetMode(int attackId) {
    EndAttack();
    m_animationMode = 0;
    if (attackId == 0x81) {
        switch (m_powerup) {
        case 3:
            attackId = 0xCF;
            break;
        case 2:
            attackId = 0xD0;
            break;
        case 1:
            attackId = 0xCE;
            break;
        default:
            return 0;
        }
    }

    if (CActor::SetMode(attackId)) {
        unknown2612 = 0;
        Clear__20CRecentPlayerAttacks(&m_recentAttacks);
        SetModeData(GetModeData(static_cast<eMascotAIMode>(attackId)));
        SetCollisionForMode();

        if (_g_JinxedGame->unknown272 != 0) {
            CActorMode* actor = m_mode.Get();
            int actorKind = 0;
            if (actor != 0) {
                actorKind = actor->m_current;
            }
            ModeName__6CActorCFi(this, actorKind);
        }
        return 1;
    }
    return 0;
}

// 0x8017A3E4 (320 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" int AttemptGroundJump__13CPlayerObjectFv(CPlayerObject* self) {
    if (self->unknown2132) {
        return 0;
    }
    if (self->unknown2672 & 2) {
        int mode = 28;
        if (self->m_powerup != 2) {
            mode = 85;
            if (!IsStickCentered(self) && self->unknown2828 == 0) {
                mode = 37;
            }
        }
        self->SetMode(mode);
        return 1;
    }
    if (self->unknown2672 & 1) {
        if (IsCarrying(self)) {
            self->SetMode(10);
        } else if (self->unknown14404) {
            self->SetMode(31);
        } else if (self->m_timeSinceLanding < self->m_parameters.m_jump.fDoubleJumpTimeThresholdTime && self->m_powerup != 2) {
            self->SetMode(29);
        } else {
            self->SetMode(28);
        }
        return 1;
    }
    return 0;
}
static inline int CanJumpAttack(const CPlayerObject* self) { return self->m_powerup != 2 && IsPressed(self, 7); }

// 0x8017A524 (608 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" int AttemptAirJump__13CPlayerObjectFv(CPlayerObject* self) {
    if (ModeTime(self) < 0.1f && PreviousModeOf(self) != 28 && PreviousModeOf(self) != 29 && PreviousModeOf(self) != 37 && PreviousModeOf(self) != 85 && PreviousModeOf(self) != 98 &&
        PreviousModeOf(self) != 10 && PreviousModeOf(self) != 82 && PreviousModeOf(self) != 83 && PreviousModeOf(self) != 61 && PreviousModeOf(self) != 191 && PreviousModeOf(self) != 91 &&
        PreviousModeOf(self) != 56 && PreviousModeOf(self) != 79 && PreviousModeOf(self) != 81) {
        int isPressed = 0;
        if (self->m_powerup != 2) {
            isPressed = IsPressed(self, 7);
        }
        if (isPressed) {
            self->SetMode(37);
            return 1;
        }
        if (IsCarrying(self)) {
            self->SetMode(10);
        } else if (self->unknown14404) {
            self->SetMode(31);
        } else if (self->m_timeSinceLanding < self->m_parameters.m_jump.fDoubleJumpTimeThresholdTime && self->m_powerup != 2) {
            self->SetMode(29);
        } else {
            self->SetMode(28);
        }
        return 1;
    }
    return 0;
}

// 0x8017A784 (156 bytes)
int CPlayerObject::GroundClearanceToGlide() {
    CCollision col;
    vector3 a;
    const float zero = 0.0f;
    a.x = zero;
    a.y = -m_parameters.m_stoneAndGlide.fGlidingMinGroundClearance;
    vector3* pa = &a;
        float f12 = vPLAYER_COLL_SPHERE_FEET_POS.y;
    const float* pDir = &m_position.x;
    CCollision* pCol = &col;
    pa->z = zero;

    if (f12 < zero) {
        f12 = -f12;
    }

    vector3 dir;
    dir.x = m_position.x;
    dir.y = pDir[1] - (f12 + fPLAYER_COLL_SPHERE_FEET_RADIUS);
    dir.z = pDir[2];

    return !m_level->FindClosestBlockingCollisionFromSphere(*pCol, this, 3, dir, *pa, zero);
}

// 0x8017A820 (248 bytes)
void CPlayerObject::Fall(int arg1) {
    CActorMode* p144 = m_mode.Get();
    int mode = 0;
    if (p144 != 0) {
        mode = p144->m_current;
    }

    if (mode == 0x1e) {
        return;
    }

    int b = 0;
    if (m_powerup == 1 && GroundClearanceToGlide() != 0) {
        b = 1;
    }

    if (arg1 == 0) {
        LockAirControl(this, 3.0f);
    }

    if (b != 0) {
        StartGliding__13CPlayerObjectFv(this);
        return;
    }

    int nextMode = 0x1e;
    bool d30 = m_carried != 0;
    if (d30) {
        nextMode = 0xb;
    } else if (mode == 0x1f) {
        nextMode = 0x20;
    }

    SetMode(nextMode);
}
struct FlagHelper {
    int val;
    bool IsNonZero() const { return val != 0; }
};
static inline void set114(int& st, double a, float b) { if (a >= b) st = 114; else st = 112; }

// 0x8017A918 (840 bytes)
void CPlayerObject::LandFromFallMode() {
    vector3 stack_add;
    m_timeSinceLanding = 0.0f;
    unknown2808 = -1.0f;
    int state = 1;

    m_averageGroundNormal = m_groundForward;

    int cond = 0;
    if (m_stickX == 0.0f) {
        cond = (m_stickY == 0.0f);
    }
    if (!cond) {
        float f1_1 = CalculateDesiredHorizontalVelocityScale();
        m_desiredSpeed = f1_1;
        float f1_2 = CurrentRateOfDeceleration();
        m_desiredSpeed *= f1_2;

        if (m_physics == 0) {
            AddPhysics();
        }
        CBasicPhysics* sub = m_physics;
        const vector3* pDir = &m_moveDirection;
        vector3* pTarget = (vector3*)(reinterpret_cast<char*>(sub) + 28);
        float dot = pTarget->Dot(*pDir);
        float diff = m_desiredSpeed - dot;
        stack_add.x = pDir->x * diff;
        stack_add.y = pDir->y * diff;
        stack_add.z = pDir->z * diff;
        pTarget->x += stack_add.x;
        pTarget->y += stack_add.y;
        pTarget->z += stack_add.z;
    }

    CLevel* cam = m_level;
    if ((Flags__6CLevelCFv(cam) & 16) == 0) {
        float v644 = unknown644;
        double v644_d = v644;
        float v800 = m_parameters.m_landing.fTimeToProduceHardLanding;
        if (v644 >= v800) {
            CActorMode* obj324 = m_mode.Get();
            int code324 = obj324 ? obj324->m_current : 0;
            if (code324 != 92) {
                set114(state, v644_d, m_parameters.m_landing.fTimeToProduceSplatLanding);
            } else {
                state = 115;
            }
        } else {
            int cond2 = 0;
            if (m_stickX == 0.0f) {
                cond2 = (m_stickY == 0.0f);
            }
            if (cond2) {
                unknown2616 = 109;
            }
        }
    }

    if (state == 1) {
        if (((FlagHelper*)(&m_carried))->IsNonZero()) {
            state = 8;
        } else if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&unknown1328, 7) != 0) {
            CActorMode* obj = m_mode.Get();
            int val = obj ? *(int*)(reinterpret_cast<char*>(obj) + 4) : 0;
            if (val == 37) {
                unknown2828 = 1;
            }
            state = 25;
        } else {
            float spd = CalculateDesiredHorizontalVelocityScale() * CurrentRateOfDeceleration();
            if (!(spd < m_parameters.m_run.unknown656)) {
                if (spd < m_parameters.m_run.fMaxHVelocitySneak) {
                    state = 2;
                } else if (spd < m_parameters.m_run.fMaxHVelocityWalk) {
                    state = 3;
                } else if (spd < m_parameters.m_run.fMaxHVelocityJog) {
                    state = 4;
                } else if (m_powerup == 2) {
                    if (spd > m_parameters.m_run.fMaxHVelocityRun) {
                        state = 36;
                    }
                } else {
                    state = 5;
                }
            }
        }
    }

    cam = m_level;
    if ((Flags__6CLevelCFv(cam) & 16) == 0) {
        CActorMode* obj = m_mode.Get();
        int code = obj ? obj->m_current : 0;
        if (code != 92) {
            if (code == 110) {
                state = 114;
            }
        } else {
            state = 115;
        }
    }

    SetMode(state);

    if (GetJinxedCamera() != 0) {
        GetJinxedCamera()->PlayerLanded();
    }
}
static inline const vector3& PositionOf(const CCollision* part) { return part->m_contact.m_touchPoint; }

// 0x8017AC60 (224 bytes)
int CPlayerObject::CheckForFeetHangingOverEdge(const CCollision& collision) const {
    float height = PositionOf(this).y - PositionOf(&collision).y;
    if (collision.m_targetEdge >= 0) {
        if (height > Abs(vPLAYER_COLL_SPHERE_FEET_POS.y)) {
            vector3 difference = collision.m_contact.m_touchPoint;
            difference -= m_position;
            difference.y = 0.0f;
            if (difference.Length() > 0.025f) {
                return 1;
            }
        }
    }
    return 0;
}
static inline void Subtract(vector3& a, const vector3& b) {
    float y = b.y;
    float z = b.z;
    a.x -= b.x;
    a.y -= y;
    a.z -= z;
}
static inline void Add(vector3& a, const vector3& b) {
    float y = b.y;
    float z = b.z;
    a.x += b.x;
    a.y += y;
    a.z += z;
}

// 0x8017AD40 (392 bytes)
void CPlayerObject::HandleFeetHangingOverEdge(const CCollision& col) {
    int mode = 0;
    CActorMode* pMode = m_mode.Get();
    if (pMode != 0)
        mode = pMode->m_current;

    switch (mode) {
    case 1:
    case 109:
    case 112: {
        vector3 v = col.m_contact.m_touchPoint;
        vector3* pv = &v;
        float zero = 0.0f;
        float targetLen = 0.02f;
        Subtract(*pv, m_position);
        v.y = zero;
        v.x = -v.x;
        pv->y = -pv->y;
        pv->z = -pv->z;

        float len = x_sqrt__Ff(pv->x * pv->x + pv->y * pv->y + pv->z * pv->z);
        if (len > zero) {
            len = targetLen / len;
        } else {
            len = zero;
        }
        pv->x *= len;
        pv->y *= len;
        pv->z *= len;
        Add(m_movement, v);
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
}
static inline bool IsSteep(const vector3& normal) {
    float slope = Abs(normal.y);
    bool steep = false;
    if (slope < fPLAYER_MIN_WALL_SLOPE_NORMAL_Y) {
        steep = true;
    }
    return steep;
}

// 0x8017AEC8 (1420 bytes)
int CPlayerObject::CheckForGroundJustBelowFeet(CCollision& collision) {
    int found = 0;
    CCollision ground;
    const float gap = 0.03f;
    float distance = fPLAYER_MAX_STEP_HEIGHT + fPLAYER_COLL_SPHERE_FEET_RADIUS + gap;
    vector3 normal = collision.m_contact.m_normal;
    vector3 up(0.0f, 1.0f, 0.0f);
    vector3 across = Cross(up, normal);
    vector3 downhill = Cross(across, normal);
    if (HasAnyModeFlags(0x80000)) {
        vector3 start = normal;
        Resize(start, fPLAYER_COLL_SPHERE_FEET_RADIUS);
        const vector3& foot = collision.m_contact.m_touchPoint;
        start += foot;
        vector3 lift = normal;
        Resize(lift, 0.02f);
        vector3 move = downhill;
        move += lift;
        if (m_level->FindClosestBlockingCollisionFromSphere(ground, this, 3, start, move, fPLAYER_COLL_SPHERE_FEET_RADIUS)) {
            bool steep = IsSteep(ground.FaceNormal());
            if (!steep) {
                vector3 position = SourcePosition__10CCollisionCFv(&ground);
                position.y += Abs(vPLAYER_COLL_SPHERE_FEET_POS.y);
                SetPosition(position);
                collision = ground;
                found = 1;
            }
        }
    } else {
        vector3 lift = normal;
        Resize(lift, gap);
        vector3 start = collision.m_contact.m_touchPoint;
        start += lift;
        vector3 move = downhill;
        Resize(move, distance);
        move += lift;
        if (m_level->FindClosestBlockingCollisionFromSphere(ground, this, 3, start, move, 0.0f)) {
            bool steep = IsSteep(ground.FaceNormal());
            if (!steep) {
                collision = ground;
                found = 1;
            }
        }
    }
    return found;
}

// 0x8017B454 (352 bytes)
int CPlayerObject::WallInFrontOfPlayer(const CCollision& col) const {
    CCollision hit;
    const vector3& pos = m_position;
    vector3 start = pos;
    float val = Abs(vPLAYER_COLL_SPHERE_FEET_POS.y);
    float radius = fPLAYER_COLL_SPHERE_FEET_RADIUS;
    start.y = (start.y - (val + radius)) + (fPLAYER_MAX_STEP_HEIGHT + 0.05f);

    vector3 dir = col.m_contact.m_touchPoint;
    vector3 unused; // unused 16-byte local: reproduces the retail frame (playbook "unused local")
    float reach = radius + 0.25f;
    dir.x -= pos.x;
    dir.z -= pos.z;
    dir.y = 0.0f;

    float dist = x_sqrt__Ff(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    float scale;
    if (dist > 0.0f)
        scale = reach / dist;
    else
        scale = 0.0f;
    dir.x *= scale;
    dir.y *= scale;
    dir.z *= scale;

    return m_level->FindClosestBlockingCollisionFromSphere(hit, this, 3, start, dir, 0.0f);
}
// The same method. Only a call with a result gives the order of the arguments here.
extern "C" int CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(CPlayerObject*, int, const vector3&);
extern "C" void SetGravityEffect__13CPlayerObjectFf(CPlayerObject* self, float gravity);
static inline bool Blocks(vector3 normal, int slides) {
    bool result = false;
    if (IsSteep(normal) && !slides) {
        result = true;
    }
    return result;
}
static inline const PlayerModeDataStruct* FindModeData(int mode) {
    for (int i = 0; i < 194; i++) {
        if (lbl_8031D470[i].m_mode == mode) {
            return &lbl_8031D470[i];
        }
    }
    return 0;
}
static inline float Overheat(float heat) {
    if (heat >= 4.0f) {
        return 4.0f;
    }
    if (heat >= 3.0f) {
        return 3.0f;
    }
    if (heat >= 2.0f) {
        return 2.0f;
    }
    return 1.0f;
}
static inline float FrictionOf(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_friction : 0.0f; }
static inline bool IsVulnerable(const CActor* actor) { return !(actor->m_settings & 8192); }
static inline void TakeHeat(CActor* actor, float amount) {
    CDamageInfo damage(amount, 1);
    actor->HandleDamage(damage, 1);
}
static inline void SetGround(CPlayerObject* self) {
    self->m_groundCollision = &self->m_ground;
    const vector3& normal = self->m_ground.m_contact.m_normal;
    self->m_groundForward = normal;
    Normalize(self->m_groundForward);
    self->m_groundFriction = 1.0f;
    const CCollision& found = *self->m_groundCollision;
    if (found.m_material && found.m_material->m_friction >= 0.0f) {
        self->m_groundFriction = found.m_material->m_friction;
    } else {
        self->m_groundFriction = found.m_target ? FrictionOf(found.m_target) : 1.0f;
    }
}

// 0x8017B5B4 (2948 bytes)
int CPlayerObject::HandleFootSphereCollision(const CCollision& collision, float time) {
    int stops = 1;
    bool update = true;
    CCollision ground = collision;
    unknown2132 = SlidesOnSurface(ground);
    if (ModeOf(this) == 86 || ModeOf(this) == 87) {
        return 1;
    }
    if (Blocks(ground.m_contact.m_normal, unknown2132)) {
        if (InGroundWalkingMode()) {
            if (unknown3360) {
                ground = m_ground;
            } else if (collision.Normal().Dot(ForwardInWorld()) > 0.0f) {
                if (!CheckForGroundJustBelowFeet(ground)) {
                    return 0;
                }
            } else if (WallInFrontOfPlayer(ground)) {
                if (!HandleFootSphereWALLCollision(ground, time)) {
                    return 0;
                }
            } else {
                if (!CheckForGroundJustBelowFeet(ground)) {
                    return 0;
                }
                ground = m_ground;
            }
        } else if (InFallingMode() && ModeTime(this) >= 0.5f && unknown2136.y >= -0.001f) {
            ground = m_ground;
            update = 1;
            SetMode(1);
            SetToZero(PhysicsOf(this)->m_velocity);
            unknown3360 = 1;
        } else {
            if (collision.m_targetEdge < 0 || !CheckForGroundJustBelowFeet(ground)) {
                return 0;
            }
        }
    } else {
        unknown3360 = 0;
    }
    m_ground = ground;
    if (ModeOf(this) == 33 || ModeOf(this) == 34 || ModeOf(this) == 35) {
        ZeroPitchAndRoll();
        vector3 position = collision.m_contact.m_touchPoint;
        position.y += Abs(vPLAYER_COLL_SPHERE_FEET_POS.y) + fPLAYER_COLL_SPHERE_FEET_RADIUS;
        SetPosition(position);
        SetMode(129);
        m_powerup = 0;
        SetGravityEffect__13CPlayerObjectFf(this, FindModeData(33)->m_gravity);
        unknown2668 = 0;
    }
    if (!unknown2128) {
        if (unknown2132) {
            m_ground = ground;
            SetGround(this);
            CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(this, 0, m_groundForward);
            SlideDownSlope();
        } else {
            switch (ModeOf(this)) {
            case 32:
                SetMode(86);
                break;
            case 33:
            case 34:
            case 35:
                LandFromGlide();
                break;
            case 11:
            case 28:
            case 29:
            case 30:
            case 37:
            case 61:
            case 84:
            case 92:
            case 98:
            case 110:
                LandFromFallMode();
                break;
            case 71:
            case 73:
                SetMode(1);
                break;
            case 56:
            case 85:
                SetMode(1);
                break;
            case 86:
            case 87:
            case 129:
                break;
            }
        }
        stops = 0;
    } else if (unknown2132) {
        SlideDownSlope();
    } else {
        switch (ModeOf(this)) {
        case 11:
        case 30:
        case 33:
        case 34:
        case 35:
        case 37:
        case 84:
            ZeroPitchAndRoll();
            LandFromFallMode();
            break;
        default:
            if (CheckForFeetHangingOverEdge(collision)) {
                HandleFeetHangingOverEdge(collision);
            }
            break;
        }
    }
    if (update) {
        m_ground = ground;
        SetGround(this);
        unknown2124 = 1;
    }
#ifdef MATCHING_BUILD
    // STAND-IN, NOT RECOVERED CODE. A port does not need it: leave MATCHING_BUILD undefined.
    //
    // Why it is here: the original had a block at this point that left no instructions in the game, only traces of it:
    //  - `collision` stays in use after the call to HandleFeetHangingOverEdge__13CPlayerObjectFRC10CCollision. That puts it in r29 instead of r30, moves two other
    //    variables with it, and swaps the two register copies before that call.
    //  - two vectors shared the stack here. CDamageInfo below reuses their space, so the stack frame is 8 bytes smaller.
    // Without this block the function has the same 737 instructions, but with other registers and stack offsets.
    //
    // What it does: nothing. An unsigned byte is never negative, so the block never runs. The compiler finds that out
    // only after it has counted the variables, and then removes the test, the load and the block.
    // The condition, the byte at 96 and the contents are guesses. The PS2 version of this function has no such block.
    int unknown = reinterpret_cast<const unsigned char*>(&collision)[96];
    if (unknown < 0) {
        vector3 first;
        vector3 second;
        stops = 0;
    }
#endif
    if (unknown2124 && unknown644 > 0.0f && IsVulnerable(this) && unknown14444.y < m_parameters.m_landing.fMinFallVelocityToTriggerDamage && unknown644 >= 1.0f) {
        TakeHeat(this, Overheat(unknown644));
    }
    return stops;
}

// 0x8017C138 (1172 bytes)
vector3 CPlayerObject::CalculateRedirectedStepParallelToWall(const CCollision& collision, float dt) const {
    vector3 normal = collision.FaceNormal();
    normal.y = 0.0f;
    if (normal.x == 0.0f && normal.z == 0.0f) {
        normal = collision.m_contact.m_normal;
        normal.y = 0.0f;
        if (normal.x == 0.0f && normal.z == 0.0f) {
            return ForwardInWorld();
        }
    }
    vector3 step = Cross(normal, UpwardInWorld());
    if (step.Dot(ForwardInWorld()) < 0.0f) {
        Negate(step);
    }
    Normalize(step);
    vector3 direction = VelocityOf(this);
    if (!Normalize(direction)) {
        direction = ForwardInWorld();
    }
    float along = direction.Dot(step);
    float distance = VelocityOf(this).Length() * along * dt;
    Resize(normal, 0.05f);
    step += normal;
    Resize(step, distance);
    return step;
}
struct CCollisionSubspace { char header[24]; char* cur; char* begin; char* end; char buf[4000]; };
struct Collision104 { int words[26]; };

// 0x8017C5CC (416 bytes)
int CPlayerObject::HandleFootSphereWALLCollision(CCollision& col, float dt) {
    int ret = 0;
    if (InGroundWalkingMode() != 0) {
        SetPosition(unknown2204);
        vector3 step = CalculateRedirectedStepParallelToWall(col, dt);
        vector3* s = &step;
        vector3* vel = &m_movement;
        vel->x += step.x;
        vel->y += s->y;
        vel->z += s->z;
        CCollisionSubspace sub;
        sub.cur = sub.buf;
        sub.begin = sub.buf;
        sub.end = sub.buf + 4000;
        m_groundHits = 0;
        Move(sub);
        if (m_groundHits != 0) {
            const Collision104* src = (const Collision104*)(&m_footCollision);
            vector3 norm = m_footCollision.m_contact.m_normal;
            float ny = norm.y;
            if (ny < 0.0f) ny = -ny;
            int steep = 0;
            if (ny < fPLAYER_MIN_WALL_SLOPE_NORMAL_Y) steep = 1;
            if (steep != 0) {
                return CheckForGroundJustBelowFeet(col);
            } else {
                *(Collision104*)&col = *src;
                ret = 1;
            }
        }
    }
    return ret;
}
extern "C" const float lbl_8027A6C8[] = {0.5f, 0.0f, 3.0f};

// 0x8017C76C (512 bytes)
void CPlayerObject::GrabWall(const CCollision& col) {
    radian3 rot = m_rotation.Angles();

    if (m_physics == 0)
        AddPhysics();
    float zero = 0.0f;
    Zero(*(&m_physics->m_velocity), zero);

    unknown2584 = ForwardInWorld();
    unknown2584.y = zero;

    vector3* normal = &unknown2596;
    const vector3* colNorm = &col.m_contact.m_normal;
    *normal = *colNorm;

    rot.y = x_atan2__Fff(colNorm->x, colNorm->z);
    float len = x_sqrt__Ff(normal->x * normal->x + normal->z * normal->z);
    rot.x = -x_atan2__Fff(normal->y, len);
    SetRotations(rot);

    unknown2596.y = zero;

    float inv = 0.0f;
    float x = normal->x;
    float y = normal->y;
    float z = normal->z;
    float t = x * x;
    t += y * y;
    float sq = t + z * z;
    float eps = 1e-7f;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        normal->x *= inv;
        normal->y *= inv;
        normal->z *= inv;
    } else {
        float scale = 1000000.0f;
        float sx = x * scale;
        float sy = y * scale;
        float sz = z * scale;
        float sq2 = sx * sx + sy * sy + sz * sz;
        if (sq2 >= eps) {
            inv = x_1oversqrt__Ff(sq2);
            normal->x = sx * inv;
            normal->y = sy * inv;
            normal->z = sz * inv;
        }
    }

    SetMode(82);
}

// 0x8017C96C (748 bytes)
int CPlayerObject::FeelAboutForWallGrabSuitability(const CCollision& collision) const {
    CCollision hit;
    vector3 start;
    vector3 direction = collision.m_contact.m_normal;
    Negate(direction);
    Resize(direction, 0.75f);
    float radius = 0.0f;
    start = vPLAYER_COLL_SPHERE_HEAD_POS;
    start += PositionOf(this);
    if (!m_level->FindClosestBlockingCollisionFromSphere(hit, this, 3, start, direction, radius)) {
        return 0;
    }
    start = RightwardInWorld();
    start *= fPLAYER_COLL_SPHERE_MIDDLE_RADIUS;
    start += PositionOf(this);
    if (!m_level->FindClosestBlockingCollisionFromSphere(hit, this, 3, start, direction, radius)) {
        return 0;
    }
    start = LeftwardInWorld();
    start *= fPLAYER_COLL_SPHERE_MIDDLE_RADIUS;
    start += PositionOf(this);
    if (!m_level->FindClosestBlockingCollisionFromSphere(hit, this, 3, start, direction, radius)) {
        return 0;
    }
    start = vPLAYER_COLL_SPHERE_FEET_POS;
    start += PositionOf(this);
    if (!m_level->FindClosestBlockingCollisionFromSphere(hit, this, 3, start, direction, radius)) {
        return 0;
    }
    return 1;
}
static inline bool HasIgnoreMask(const CActor* actor, unsigned int m) { return (m & (actor->m_onlyTouches | actor->m_ignores)) != 0; }
static inline bool CanInteract(CActor* self, CActor* other) {
    return IsCollidable(other)
        && IsCollidable(self)
        && HasCategory(self, other->m_collidesWith)
        && !HasIgnoreMask(self, other->m_kinds)
        && !HasIgnoreMask(other, self->m_kinds)
        && (!HasPrivateSetting(other, 2) || other->ShouldCollideWith(*self))
        && (!HasPrivateSetting(self, 2) || self->ShouldCollideWith(*other));
}
static inline int HasCategory(const CCollision::CFace* part, int m) { return part->m_flags & m; }

// 0x8017CC58 (1192 bytes)
int CPlayerObject::ShouldGrabWall(const CCollision& col, const CActor& other) const {
    if (!(HasCategory(col.m_target, 2) || HasCategory(col.m_target, 0x100))) {
        return 0;
    }
    vector3 velocity = unknown2136;
    velocity.y = 0.0f;

    int polyOk = 1;
    if (col.m_face != 0) {
        polyOk = !HasCategory(col.m_face, 0x20);
    }

    if (HasCategory(&other, 0x20)
        || unknown2124 != 0
        || (InFallingMode() && ModeTime(this) > m_parameters.m_jump.unknown748)
        || IsStickCentered(this)
        || velocity.Length() < m_parameters.m_jump.fWallJumpMinVelocityToExecute
        || IsCarrying(this)
        || Abs(VelocityOf(this).y) > m_parameters.m_jump.fWallJumpMaxYVelocity
        || Abs(col.FaceNormal().y) < fPLAYER_MIN_GRAB_WALL_SLOPE_NORMAL_Y
        || !CanInteract(const_cast<CPlayerObject*>(this), const_cast<CActor*>(&other))
        || unknown2464 <= 9
        || !polyOk) {
        return 0;
    }
    if (!FeelAboutForWallGrabSuitability(col)) {
        return 0;
    }
    if (IsCollisionClimbable(col)) {
        return 0;
    }
    vector3 normal = col.m_contact.m_normal;
    normal.y = 0.0f;
    if (normal.Dot(m_heading) > 0.0f) {
        return 0;
    }
    if (velocity.Dot(normal) >= 0.0f) {
        return 0;
    }
    float angle = m_parameters.m_jump.fWallJumpMaxAllowedAngleFromWallNormal * 0.017453292f;
    if (!PlayerFacingWall(normal, angle)) {
        return 0;
    }
    return 1;
}
static inline const vector3& Normal(const CCollision* part) { return part->m_contact.m_normal; }
static inline bool FindWall(const CPlayerObject* self, CCollision& collision, vector3 start, const vector3& forward, float radius) {
    bool found = false;
    if (self->m_level->FindClosestBlockingCollisionFromSphere(collision, self, 3, start, forward, radius)) {
        vector3 normal = Normal(&collision);
        if (IsSteep(normal)) {
            found = true;
        }
    }
    return found;
}
static inline bool IsIgnoredBy(const CActor* actor, const CActor* other) { return HasCategory(actor, other->m_onlyTouches | other->m_ignores); }
static inline bool CanCollide(const CActor* a, const CActor* b) {
    return IsCollidable(a) && IsCollidable(b) && CollidesWith(b, a) && !IsIgnoredBy(a, b) && !IsIgnoredBy(b, a) &&
           (!HasPrivateSetting(a, 2) || a->ShouldCollideWith(*b)) && (!HasPrivateSetting(b, 2) || b->ShouldCollideWith(*a));
}
static inline bool IsClear(const CCollision::CFace* part, unsigned int mask) { return (part->m_flags & mask) == 0; }
static inline bool IsClimbable(const CCollision* part) { bool climbable = true;
    if (part->m_face) {
        climbable = IsClear(part->m_face, 32);
    }
    return climbable; }
static inline bool HasOtherKind(const CActor* actor, unsigned int mask) { return (actor->unknown56 & mask) != 0; }

// 0x8017D100 (1096 bytes)
int CPlayerObject::ShouldGoToWallSneak(CCollision& collision, const CActor& other) const {
    bool result = false;
    if (IsClimbable(&collision) && m_powerup != 2 && CanCollide(&other, this) && !HasCategory(&other, 32) && !IsCarrying(this) &&
        (HasCategory(&other, 2) || HasCategory(&other, 256)) && !HasOtherKind(&other, 4) && unknown1980 == 0) {
        if (PlayerFacingWall(Normal(&collision), 0.17453292f)) {
            vector3 start = PositionOf(this);
            start.y += vPLAYER_COLL_SPHERE_HEAD_POS.y;
            vector3 forward = ForwardInWorld();
            Resize(forward, 0.75f);
            if (FindWall(this, collision, start, forward, 0.0f)) {
                if (PlayerFacingWall(Normal(&collision), m_parameters.m_last.unknown1316[1] * 0.017453292f)) {
                    result = true;
                }
            }
        }
    }
    return result;
}
struct block104 {
    int words[26];
};

// 0x8017D548 (308 bytes)
void CPlayerObject::GoToWallSneak(const CCollision& arg) {
    radian3 v = m_rotation.Angles();
    v.y = x_atan2__Fff(arg.m_contact.m_normal.x, arg.m_contact.m_normal.z) + 3.1415927f;
    SetRotations(v);
    if (m_physics == 0) {
        AddPhysics();
    }
    Zero(*(&m_physics->m_velocity), 0.0f);
    *(block104*)(&m_wall) = *(block104*)&arg;

    SetMode(230);
}
static inline bool HasFlag44(const CActor* actor, unsigned int m) { return (actor->m_privateSettings & m) != 0; }
static inline int HasFlag(const CCollision::CFace* part, int m) { return part->m_flags & m; }

// 0x8017D67C (788 bytes)
int CPlayerObject::ShouldDoWallKnockback(const CCollision& col, const CActor& other) const {
    int ret = 0;
    int polyOk = 1;
    if (col.m_face != 0) {
        polyOk = !HasFlag(col.m_face, 0x20);
    }

    int success = 0;
    if (polyOk) {
        float angleLimit = m_parameters.m_wall.fWallFacingAngle * 0.017453292f;
        if (PlayerFacingWall(col.m_contact.m_normal, angleLimit)) {
            const vector3& vel = VelocityOf(this);
            float speed = x_sqrt__Ff(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
            if (speed >= m_parameters.m_wall.fMinVelocity && unknown2464 > 10) {
                int canInteract = 0;
                if (IsCollidable(&other)
                    && IsCollidable(this)
                    && HasCategory(this, other.m_collidesWith)
                    && !HasIgnoreMask(this, other.m_kinds)
                    && !HasIgnoreMask(&other, m_kinds)
                    && (!HasFlag44(&other, 2) || other.ShouldCollideWith(*this))
                    && (!HasFlag44(this, 2) || ShouldCollideWith(other))) {
                    canInteract = 1;
                }
                if (canInteract) {
                    if (!IsCarrying(this)) {
                        if (HasCategory(&other, 2) || HasCategory(&other, 0x100)) {
                            if (!HasOtherKind(&other, 4)) {
                                if (WallInFrontOfPlayer(col)) {
                                    success = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (success) {
        ret = 1;
    }
    return ret;
}

// 0x8017D990 (228 bytes)
int CPlayerObject::ShouldBeginPushing(const CCollision& arg1, const CActor& arg2) const {
  int new_var;
  float f = (*(&m_parameters.m_wall.fWallFacingAngle)) * 0.017453292f;
  float f_buf = f;
  int r28 = 0;
  int r29 = 0;
  int c = PlayerFacingWall(arg1.m_contact.m_normal, f_buf);
  char *pCopy = (char *) c;
  if (c != 0)
  {
    char *r9 = *((char **) (&m_mode));
    int isNull = r9 == 0;
    pCopy = r9;
    int r10 = 0;
    if (!isNull)
    {
      r10 = *((int *) pCopy);
    }
    if (r10 != 6)
    {
      pCopy = (char *) r10;
      int r0 = 0;
      if (!isNull)
      {
        r0 = *((int *) r9);
      }
      pCopy = (char *) r0;
      new_var = 4;
      if (r0 != 25)
      {
        int r0_flags = *((int*)&arg2.unknown56);
        int r9_flag = (r0_flags & new_var) != 0;
        if (r9_flag != 0)
        {
          int r9_zero = (*((int*)&m_miniGameAI)) != 0;
          if (r9_zero == 0)
          {
            r29 = 1;
          }
        }
      }
    }
  }
  if (r29 != 0)
  {
    r28 = 1;
  }
  return r28;
}
static inline bool IsCharacter(const CActor* actor) { bool character = true;
    if (!HasCategory(actor, 2) && !HasCategory(actor, 256)) {
        character = false;
    }
    return character; }

// 0x8017DA74 (1252 bytes)
int CPlayerObject::HandleWallCollision(const CCollision& collision, CActor& other) {
    bool handled = false;
    if (collision.m_material) {
        unknown2608 = collision.m_materialTypes;
    } else {
        unknown2608 = 0;
    }
    if (HasAnyModeFlags(0x4000000) && IsCharacter(collision.m_target) && GrabCliff(&other, collision, 1.0f)) {
        return true;
    }
    if (HasAnyModeFlags(0x2000000) && ShouldGrabWall(collision, other)) {
        GrabWall(collision);
        return true;
    }
    switch (ModeOf(this)) {
    case 33:
    case 34:
    case 35: {
        bool climbable = IsClimbable(&collision);
        bool headOn = false;
        vector3 forward = ForwardInWorld();
        if (forward.Dot(Normal(&collision)) <= 0.0f && (HasCategory(&other, 2) || HasCategory(&other, 256))) {
            headOn = true;
        }
        if (headOn) {
            radian3 rotations = RotationsOf(this);
            rotations.y += 3.1415927f;
            SetRotations(rotations);
            if (climbable) {
                ZeroPitchAndRoll();
                Negate(PhysicsRef(this).m_velocity);
                Resize(PhysicsRef(this).m_velocity, 5.0f);
                SetMode(129);
                SetMode(98);
                PhysicsRef(this).m_velocity.y = 0.0f;
                m_powerup = 0;
                SetGravityEffect__13CPlayerObjectFf(this, FindModeData(33)->m_gravity);
            }
            unknown2668 = 0;
            handled = true;
        }
        break;
    }
    default:
        if (InGroundWalkingMode()) {
            if (ShouldDoWallKnockback(collision, other)) {
                SetMode(96);
                handled = true;
            } else if (ShouldBeginPushing(collision, other)) {
                BeginPushing(collision, &other);
                SetPosition(unknown2204);
                handled = true;
            } else {
                CCollision wall = collision;
                if (ShouldGoToWallSneak(wall, other)) {
                    GoToWallSneak(wall);
                    handled = true;
                }
            }
        }
    }
    return handled;
}
struct Stepper {
    int unknown0;
    int m_isActive;
};
static inline Stepper* StepperOf(const CActorSpecialties* specialties) { return reinterpret_cast<Stepper*>(specialties->m_stepper); }

// 0x8017DF58 (104 bytes)
int CPlayerObject::InGroundWalkingMode() const {
    bool no_spec = (m_specialties.Get() == 0);
    Stepper* g = 0;
    if (!no_spec) {
        g = StepperOf(m_specialties.Get());
    }
    if (g != 0) {
        Stepper* g2 = 0;
        if (!no_spec) {
            g2 = StepperOf(m_specialties.Get());
        }
        if (g2->m_isActive != 0) {
            return 1;
        }
    }
    int mode = (m_mode.Get() != 0) ? m_mode->m_current : 0;
    return mode == 0x18;
}
extern "C" const float lbl_8027A720 = 0.0f;
struct Flags { unsigned int v; bool Has(unsigned m) const { return (v & m) != 0; } };

// 0x8017DFC0 (320 bytes)
int CPlayerObject::PickUpNearbyCarryableActor() {
    int result = 0;
    CActor* chosen = 0;
    float best = 0.0f;
    if (((Flags*)(&m_allowedActions))->Has(0x1000)) {
        CLevel* level = m_level;
        const CActorTree* tree = reinterpret_cast<const CActorTree*>(level->m_actors);

        for (CActorTree::CIterator it(tree); it.HasMore(); __pp__Q210CActorTree14CConstIteratorFv(&it)) {
            CActor* actor = static_cast<CActor*>(*it);
            if (actor != this && CanCarryActor(*actor)) {
                if (chosen == 0) {
                    chosen = actor;
                    best = YawTo(*chosen);
                } else {
                    float d = YawTo(*actor);
                    float ad = d < 0.0f ? -d : d;
                    float ab = best < 0.0f ? -best : best;
                    if (ad < ab) {
                        chosen = actor;
                        best = d;
                    }
                }
            }
        }
    }
    if (chosen != 0) {
        LiftActor(chosen);
        result = 1;
    }
    return result;
}

// 0x8017E100 (272 bytes)
int CPlayerObject::CanCarryActor(const CActor& r4) {
    vector3 v = r4.m_position;
    vector3* pv = &v;
    vector3* r3_pos = &m_position;
    v.x -= r3_pos->x;
    pv->y -= r3_pos->y;
    pv->z -= r3_pos->z;
    int b1 = 1;
    if ((r4.unknown56 & 1) == 0) b1 = 0;
    if (b1 != 0) {
        int b2 = 0;
        int b3 = 1;
        if ((m_settings & 128) == 0) b3 = 0;
        if (b3 != 0) {
            if (m_isActive != 0) {
                int b4 = 1;
                if (m_collision.Get() == 0) b4 = 0;
                if (b4 != 0) {
                    b2 = 1;
                }
            }
        }
        if (b2 != 0) {
            int b5 = 1;
            if ((r4.m_settings & 0x00100000) == 0) b5 = 0;
            if (b5 != 0) {
                if (ActorProximityAllowsActivation(r4) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// 0x8017E210 (372 bytes)
void CPlayerObject::LiftActor(CActor* actor) {
    m_carried = actor;
    m_privateSettings |= 0x01000000;
    SetToZero(PhysicsOf(actor)->m_velocity);
    m_carried->RemovePublicSetting(static_cast<PublicSettingType>(0x8000));
    m_liftYaw = x_ModAngle2__Ff(RotationsOf(m_carried).y);
    m_carried->SetCollides(0);
    m_carried->m_privateSettings |= 0x2000;
    m_carried->SetGravityEffect(0.0f);
    HandleCause(34, 0, m_carried);
    m_carried->HandleCause(33, 0, this);
    m_isCarrying = 1;
    SetToZero(unknown3396);
    SetMode(7);
}
static inline void Scale(matrix4& m, const vector3& scale) {
    m.M[0][0] *= scale.x;
    m.M[0][1] *= scale.x;
    m.M[0][2] *= scale.x;
    m.M[0][3] *= scale.x;
    m.M[1][0] *= scale.y;
    m.M[1][1] *= scale.y;
    m.M[1][2] *= scale.y;
    m.M[1][3] *= scale.y;
    m.M[2][0] *= scale.z;
    m.M[2][1] *= scale.z;
    m.M[2][2] *= scale.z;
    m.M[2][3] *= scale.z;
}
static inline void SetRotationX(matrix4& m, float angle) {
    float zero = 0.0f;
    float s, c;
    x_sincos__FfRfRf(angle, s, c);
    m.M[0][0] = m.M[3][3] = 1.0f;
    m.M[2][1] = -s;
    m.M[1][2] = s;
    m.M[1][1] = c;
    m.M[2][2] = c;
    m.M[0][1] = m.M[0][2] = m.M[0][3] = m.M[1][0] = m.M[1][3] = m.M[2][0] = m.M[2][3] = m.M[3][0] = m.M[3][1] = m.M[3][2] = zero;
}
static inline void RotateX(matrix4& m, float angle) {
    matrix4 rotation;
    SetRotationX(rotation, angle);
    __amu__7matrix4FRC7matrix4(&m, rotation);
}

// 0x8017E384 (392 bytes)
void CPlayerObject::SetCarriedActorPositionRotation() {
    matrix4 matrix;
    vector3 scale = m_carried->m_scale;
    GetHotPoint__6CActorCFiR7matrix4(this, m_carryPoint, matrix);
    RotateX(matrix, 0.7853982f);
    ::Scale(matrix, scale);
    SetObjectToWorld__6CActorFRC7matrix4(m_carried, matrix);
}

// 0x8017E50C (468 bytes)
void CPlayerObject::ThrowCarriedActor() {
    radian3 angles;
    radian3* a = &angles;
    angles.x = 0.0f;
    a->y = 0.0f;
    a->z = 0.0f;

    angles.y = m_rotation.Angles().y;
    m_carried->SetRotations(angles);
    const vector3& position = m_position;
    m_carried->SetPosition(position + WorldDirection(vPLAYER_CARRIED_ACTOR_RELATIVE_POSITION));

    CActor* target = m_carried;
    if (target->m_physics == 0) {
        target->AddPhysics();
    }
    vector3& velocity = target->m_physics->m_velocity;
    velocity = WorldDirection(vPLAYER_CARRIED_ACTOR_INITIAL_THROW_VELOCITY);

    m_carried->SetCollides(1);
    m_carried->m_privateSettings &= ~0x2000;
    m_carried->AddPublicSetting(static_cast<CActor::PublicSettingType>(0x8000));
    m_carried->SetGravityEffect(1.0f);

    HandleCause(23, 0, m_carried);
    m_carried->HandleCause(24, 0, this);
    m_carried = 0;
    m_isCarrying = 0;
    m_privateSettings &= ~0x01000000U;
}

// 0x8017E6E0 (372 bytes)
void CPlayerObject::DropCarriedActor() {
    radian3 rot;
    float zero = 0.0f;
    rot.x = zero;
    radian3* r = &rot;
    r->y = zero;
    r->z = zero;

    rot.y = YawOf(this);

    vector3 position;
    const vector3* myPos = &m_position;
    m_carried->SetRotations(rot);

    CActor* carried = m_carried;
    vector3 dir = WorldDirection(vPLAYER_CARRIED_ACTOR_RELATIVE_POSITION);

    position.x = m_position.x + dir.x;
    position.y = myPos->y + dir.y;
    position.z = myPos->z + dir.z;
    carried->SetPosition(position);

    m_carried->SetCollides(1);
    m_carried->SetGravityEffect(1.0f);
    m_carried->AddPublicSetting(static_cast<CActor::PublicSettingType>(0x8000));

    {
        HandleCause(23, 0, m_carried);
    }
    {
        CActor* c = m_carried;
        c->HandleCause(24, 0, this);
    }

    m_carried = 0;
    m_isCarrying = 0;
    m_privateSettings &= ~0x01000000U;
}
extern "C" void __pp__Q210CActorTree18CConstDeepIteratorFv(void* self);

// 0x8017E854 (224 bytes)
int CPlayerObject::ActivateNearbyInteractiveActor() {
    CLevel* level = m_level;
    const CActorTree* tree = reinterpret_cast<const CActorTree*>(level->m_actors);
    for (CActorTree::CConstDeepIterator it(tree); it.HasMore();) {
        CActor* actor = *it;
        if (actor->m_isOn != 0) {
            int canCarry = 1;
            if ((actor->unknown56 & 2) == 0) {
                canCarry = 0;
            }
            if (canCarry) {
                if (ActorProximityAllowsActivation(*actor)) {
                    actor->HandleCause(0x24, this, 0);
                    return 1;
                }
            }
        }
        __pp__Q210CActorTree18CConstDeepIteratorFv(&it);
    }
    return 0;
}
struct CActorNumber {
    bool IsNot(const CActor* actor) const { return m_actor != actor; }
    CActorNumber() : m_actor(0) {}
    CActorNumber(const CLevel* level) {
        CActorTree* actors = level->m_actors;
        m_actor = actors->m_count != 0 ? actors->m_first : 0;
    }
    CActor* operator*() const { return m_actor; }
    void operator++() { __pp__Q210CActorTree14CConstIteratorFv(this); }

    CActor* m_actor;
};
inline void CTargetFinder::Consider(CActor* actor) {
        vector3 offset = PositionOf(actor);
        offset -= PositionOf(m_owner);
        float distance = offset.LengthSquared();
        if (distance < m_range) {
            float heading = x_atan2__Fff(offset.x, offset.z) + 3.1415927f;
            float angle = x_MinAngleDiff__Fff(heading, RotationsOf(m_owner).y);
            if (Abs(angle) < m_maxAngle) {
                CTarget target(actor, angle, distance, offset);
                if (target.IsBetter(m_best)) {
                    m_best = target;
                }
            }
        }
    }
static inline void FindAmongTargets(CTargetFinder& finder, CActorIterator first, CActorNode* last) {
    finder.m_best.Reset();
    for (CActorIterator it = first; it.IsNot(last); ++it) {
        CActor* actor = (*it).Get();
        if (actor && !IsDead(actor)) {
            finder.Consider(actor);
        }
    }
}
static inline bool IsOtherCreature(const CActor* self, const CActor* actor) { return HasCategory(actor, 8) && self != actor; }
static inline void FindAmongActors(CTargetFinder& finder, CActorNumber first, CActorNumber end, CPlayerObject* self) {
    CActor* last = end.m_actor;
    finder.m_best.Reset();
    for (CActorNumber it = first; it.IsNot(last); ++it) {
        CActor* actor = *it;
        if (actor && IsOtherCreature(self, actor)) {
            finder.Consider(actor);
        }
    }
}
static inline CActorList* TargetsOf(const CLevel* level) { return reinterpret_cast<CActorList*>(reinterpret_cast<int*>(const_cast<CLevel*>(level)) + 225); }

// 0x8017E934 (1108 bytes)
  // 900 of CJinxedLevel
void CPlayerObject::ActivateAutoTargetSystem() {
    bool isFree = (Flags__6CLevelCFv(m_level) & 16) != 0;
    if (!isFree) {
        CActorList* targets = TargetsOf(m_level);
        CActorIterator first = targets->begin();
        CActorIterator last = targets->end();
        FindAmongTargets(m_targetFinder, first, last.m_node);
    } else {
        CActorNumber first(m_level);
        FindAmongActors(m_targetFinder, first, CActorNumber(), this);
    }
    unknown2880 = 0.0f;
}
extern "C" const float lbl_8027A754[] = {0.5235988f, 0.08726646f};
static inline void SetMeter(CPlayerObject* self, int value) { SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, self->unknown2804, value, 0, 0, 1, 0); }
static inline void DecayBreak(CPlayerObject* player) {
    player->m_inhibitorBreakValue -= player->m_parameters.m_break.fBreakDecrease;
    player->m_inhibitorBreakValue = Max(player->m_inhibitorBreakValue, 0.0f);
}
static inline void ResetDecay(CPlayerObject* player) { player->m_inhibitorDecayTime = 0.0f; }

// 0x8017ED88 (1016 bytes)
void CPlayerObject::ManageInhibitedState(float elapsed) {
    bool inhibited = !Inhibitors(this).empty();
    if (inhibited) {
        for (CActorIterator it = Inhibitors(this).begin(), end = Inhibitors(this).end(); it != end; ++it) {
            if ((*it).m_target == 0) {
                erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(&Inhibitors(this), it);
            }
        }
        if (!m_carried && TestForJoystickDirectionSnap()) {
            m_inhibitorBreakValue += m_parameters.m_break.fBreakIncrease;
            ResetDecay(this);
        } else {
            m_inhibitorDecayTime += elapsed;
            if (m_inhibitorDecayTime > m_parameters.m_break.fBreakDecreaseTimeout) {
                DecayBreak(this);
                ResetDecay(this);
            }
        }
        SetMeter(this, (int)((1.0f - m_inhibitorBreakValue / m_parameters.m_break.fBreakValue) * 100.0f));
        if (m_inhibitorBreakValue > m_parameters.m_break.fBreakValueToBeginShakeMode) {
            SetMode(161);
        }
        if (m_inhibitorBreakValue > m_parameters.m_break.fBreakValue || Inhibitors(this).empty() || IsDead(this)) {
            SetMeter(this, -10);
            for (CActorIterator it = Inhibitors(this).begin(), end = Inhibitors(this).end(); it != end; ++it) {
                __rf__17safe_ptrCFv(&*it)->HandleMessage(this, 6, 0, 0);
                erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(&Inhibitors(this), it);
            }
            if (!IsDead(this)) {
                if (unknown2124) {
                    SetMode(162);
                } else {
                    Fall(1);
                }
            }
        }
        m_wasInhibited = 1;
        CDebugI_PrintToScreen_802269B0(Bruce, "Inhib. Break : %6.3f", 10.0f, 320.0f, m_inhibitorBreakValue);
        CGame* game = _g_JinxedGame;
        CDebugI_PrintToScreen_802269B0(Bruce, "Inhib. Scale : %d", 10.0f, 350.0f,
                                       HistoryItemValue__5CGameFUi(game, (int)FindHistoryItem__10CHistoriesCFPCcUs(game->histories, GameHistory__13ResourceNames, 66)));
    } else {
        if (m_wasInhibited) {
            SetMeter(this, -10);
            m_wasInhibited = inhibited;
        }
    }
}
static inline vector3 Blend(const vector3& from, const vector3& to, float part) { return from + (to - from) * part; }
extern "C" double x_modf__FdPd(double* whole, double value);

// 0x8017F180 (460 bytes)
vector3 CPlayerObject::GetLiftActorPositionForTime(float time) {
    double whole = 0.0;
    float frame = time * 29.0f;
    double part = x_modf__FdPd(&whole, frame);
    vector3 result;
    if (time < 0.0f || whole >= 29.0) {
        result = m_climbOffsets[29];
    } else {
        float fraction = part;
        vector3 from = m_climbOffsets[static_cast<int>(whole)];
        vector3 to = m_climbOffsets[static_cast<int>(whole + 1.0)];
        vector3 step = to;
        step -= from;
        step *= fraction;
        from += step;
        result = from;
    }
    return result;
}
static inline vector3 Rotate(const matrix4& m, const vector3& v) {
    return vector3(m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z, m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z,
                   m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z);
}

// 0x8017F34C (1088 bytes)
extern "C" bool CanPullupFromLedge__13CPlayerObjectFv(CPlayerObject* self) {
    static const vector3 unused(0.0f, 0.0f, 0.0f);
    static const vector3 up(0.0f, 1.6f, 0.0f);
    static const vector3 startOffset(0.0f, 0.8f, -0.3f);
    static const vector3 rise(0.0f, 0.8f, 0.0f);
    static const vector3 raised(0.0f, 0.9f, 0.0f);
    static const vector3 back(0.0f, 0.0f, -0.4f);
    CCollision collision;
    vector3 start = PositionOf(self);
    bool clear = true;
    if (self->m_level->FindClosestBlockingCollisionFromSphere(collision, self, 3, start, up, 0.15f)) {
        clear = false;
    } else {
        {
            vector3 move = Rotate(WorldMatrix(self), startOffset);
            start += move;
            if (self->m_level->FindClosestBlockingCollisionFromSphere(collision, self, 3, start, rise, 0.15f)) {
                clear = false;
                goto done;
            }
        }
        start = PositionOf(self) + raised;
        vector3 move = Rotate(WorldMatrix(self), back);
        if (self->m_level->FindClosestBlockingCollisionFromSphere(collision, self, 3, start, move, 0.15f)) {
            clear = false;
        }
    }
done:
    return clear;
}

// 0x8017F78C (332 bytes)
extern "C" void LedgeHangLetGoAndFall__13CPlayerObjectFv(CPlayerObject* self) {
    vector3 step = self->BackwardInWorld() * 0.3f;
    self->SetPosition(PositionOf(self) + step);
    vector3& velocity = PhysicsOf(self)->m_velocity;
    velocity += self->BackwardInWorld() * 0.1f;
    self->m_grabDelay = 0.5f;
    self->SetMode(30);
}

// 0x8017F8D8 (404 bytes)
float CPlayerObject::CurrentRateOfDeceleration() const {
    CActorMode* pMode = m_mode.Get();
    int curId = pMode ? pMode->m_current : 0;
    float speed = *FindModeData(curId)->m_speed;

    pMode = m_mode.Get();
    int isNull = (pMode == 0);
    int m = 0;
    if (!isNull)
        m = pMode->m_current;

    switch (m) {
    case 47:
    case 48:
    case 49:
        speed = m_parameters.m_climbLeap.fClimbLeapLeftRightInitialXVelocity;
        break;
    case 33:
    case 34:
    case 35:
        speed = m_parameters.m_stoneAndGlide.fGlidingMaximumForwardSpeed;
        break;
    case 30:
        if (m_powerup == 2) {
            speed = m_parameters.m_stoneAndGlide.fStoneMaxHVelocity;
        } else {
            int prevId = 0;
            if (!isNull)
                prevId = pMode->m_previous;
            speed = *FindModeData(prevId)->m_speed;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 36:
        if (m_powerup == 2) {
            speed = m_parameters.m_stoneAndGlide.fStoneMaxHVelocity;
        }
        if (VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame) != 0) {
            speed *= m_parameters.m_stoneAndGlide.unknown1224;
        }
        break;
    }
    return speed;
}
extern "C" void SetAllActive__18CCollisionGeometryFi(CCollisionGeometry*, int);
extern "C" void SetCollisionPartsForMode__13CPlayerObjectFUcUc(CPlayerObject* self, unsigned char collides, unsigned char blocks);
static inline void Set(CCollisionPart* part, char on) {
    part->m_isActive = part->m_isSolid = on;
}
static inline CCollisionPart* Channel(const CCollisionGeometry* part, int index) { return part->m_parts.m_first[index]; }
static inline CCollisionPart* Channel(const CPlayerObject* player, int index) { return Channel(player->m_collision.Get(), index); }

// 0x8017FA6C (768 bytes)
void CPlayerObject::SetCollisionForMode() {
    SetAllActive__18CCollisionGeometryFi(m_collision.Get(), 0);
    switch (ModeOf(this)) {
    case 63:
    case 64:
        {
            CCollisionPart* c5 = Channel(this, 5);
            CCollisionPart* c6 = Channel(this, 6);
            CCollisionPart* c7 = Channel(this, 7);
            Set(c5, 1);
            Set(c6, 1);
            Set(c7, 1);
        }
        Channel(this, 7)->SetRadius(fPLAYER_COLL_SPHERE_HEAD_RADIUS);
        break;
    case 65:
    case 66:
    case 67:
    case 68:
    case 216:
    case 217:
    case 218:
    case 219:
        {
            CCollisionPart* c5 = Channel(this, 5);
            CCollisionPart* c6 = Channel(this, 6);
            CCollisionPart* c7 = Channel(this, 7);
            Set(c5, 1);
            Set(c6, 1);
            Set(c7, 1);
        }
        Channel(this, 7)->SetRadius(fPLAYER_COLL_SPHERE_HEAD_RADIUS * 1.75f);
        break;
    case 38:
    case 39:
    case 40:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 49:
        SetCollisionPartsForMode__13CPlayerObjectFUcUc(this, 1, 1);
        break;
    case 189:
        Set(Channel(this, 8), 1);
        break;
    case 102:
    case 103:
        Set(Channel(this, 1), 1);
        Set(Channel(this, 2), 1);
        Set(Channel(this, 8), 1);
        break;
    case 51:
        {
            CCollisionPart* c0 = Channel(this, 0);
            CCollisionPart* c1 = Channel(this, 1);
            CCollisionPart* c2 = Channel(this, 2);
            Set(c0, 1);
            Set(c1, 1);
            Set(c2, 0);
        }
        break;
    case 61:
        Set(Channel(this, 1), 1);
        Set(Channel(this, 2), 1);
        break;
    case 24:
    case 25:
    case 112:
        {
            CCollisionPart* c0 = Channel(this, 0);
            CCollisionPart* c1 = Channel(this, 1);
            Set(c0, 1);
            Set(c1, 1);
        }
        break;
    default:
        {
            CCollisionPart* c0 = Channel(this, 0);
            CCollisionPart* c1 = Channel(this, 1);
            CCollisionPart* c2 = Channel(this, 2);
            Set(c0, 1);
            Set(c1, 1);
            Set(c2, 1);
        }
        break;
    }
    CCollisionPart* channel = Channel(this, 3);
    channel->m_isSolid = 0;
    channel->m_isActive = HasAnyModeFlags(0x10000000);
}
static inline bool IsAtWaterSurface(CPlayerObject* self) { return ModeOf(self) == 63 || ModeOf(self) == 64; }
static inline bool IsInWater(CPlayerObject* self) { return IsUnderwater__13CPlayerObjectCFv(self) || IsAtWaterSurface(self); }

// 0x8017FD6C (176 bytes)
extern "C" int SuggestedDeathMode__13CPlayerObjectCFv(CPlayerObject* self) {
    int mode = self->unknown2108;
    if (mode == 108 && !self->unknown2124) {
        if (!IsInWater(self)) {
            mode = 189;
        }
    }
    return mode;
}
float fPLAYER_BUTTON_PRESS_DECAY_TIME = 0.3f;
static inline VectorOf<PendingButtonPress>& PendingPresses(CPlayerObject* player) { return *reinterpret_cast<VectorOf<PendingButtonPress>*>(&player->m_pendingButtonPresses); }

// 0x8017FE1C (240 bytes)
void CPlayerObject::UpdatePendingButtonPresses(float time) {
    unsigned int i = 0;
    while (i < (unsigned int)PendingPresses(this).Size()) {
        PendingPresses(this)[i].m_age += time;
        if (PendingPresses(this)[i].m_age >= fPLAYER_BUTTON_PRESS_DECAY_TIME) {
            erase__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FPQ213CPlayerObject18PendingButtonPress(&PendingPresses(this), &PendingPresses(this)[i]);
        } else {
            i++;
        }
    }
    if (PendingPresses(this).Size() != 0) {
        if (AttemptToHandleButtonPress(PendingPresses(this)[0].m_action) != 0) {
            erase__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FPQ213CPlayerObject18PendingButtonPress(&PendingPresses(this), PendingPresses(this).First());
        }
    }
}
extern "C" void AttemptToHandleSwingAgain__13CPlayerObjectFv(CPlayerObject* self);

// 0x8017FF0C (276 bytes)
int CPlayerObject::AttemptToHandleButtonPress(int action) {
    int ret = 0;
    bool enabled = (m_allowedActions & (1 << action)) != 0;
    if (enabled) {
        switch (action) {
        case 0:
            ret = AttemptToHandleJumpButtonPress();
            break;
        case 1:
            ret = AttemptToHandleActionButtonPress();
            break;
        case 2:
            ret = AttemptToHandleUppercut();
            break;
        case 3:
            ret = AttemptToHandlePulseJump();
            break;
        case 7:
            ret = AttemptToHandleCrouchButtonPress();
            break;
        case 9:
            ret = AttemptToHandleFlareKick();
            break;
        case 10:
            ret = AttemptToHandleSwanDive();
            break;
        case 13:
            ret = AttemptToHandleMightyGauntlets();
            break;
        case 11:
            AttemptToHandleSwingAgain__13CPlayerObjectFv(this);
            ret = 1;
            break;
        }
    }
    return ret;
}
extern "C" const CProperty MemberProperties__13CPlayerObject[] = {
    {"fMaxHVelocitySneak", 13, 660, 0},
    {"fMaxHVelocityWalk", 13, 664, 0},
    {"fMaxHVelocityJog", 13, 668, 0},
    {"fMaxHVelocityRun", 13, 672, 0},
    {"fTurnSpeed", 13, 676, 0},
    {"fAccelerateToFullRunTime", 13, 680, 0},
    {"fDecelerateFromFullRunTime", 13, 684, 0},
    {"fMaxHVelocityPushing", 13, 1068, 0},
    {"fMaxHVelocityWallShimmying", 13, 1072, 0},
    {"fMaxHVelocityCrouchedCrawling", 13, 1064, 0},
    {"fFlyVerticalVelocity", 13, 1052, 0},
    {"fMaxHVelocityFly", 13, 1056, 0},
    {"fJumpInitialYVelocity", 13, 692, 0},
    {"fLongJumpInitialZVelocity", 13, 700, 0},
    {"fLongJumpInitialYVelocity", 13, 696, 0},
    {"fWallJumpInitialZVelocity", 13, 716, 0},
    {"fWallJumpInitialYVelocity", 13, 712, 0},
    {"fPulseJumpInitialYVelocity", 13, 720, 0},
    {"fCancelJumpInitialYVelocity", 13, 704, 0},
    {"fDoubleJumpInitialYVelocity", 13, 708, 0},
    {"fDoubleJumpTimeThresholdTime", 13, 724, 0},
    {"fSuppressGroundPoundTime", 13, 728, 0},
    {"fYVelocityScaleJumpButtReleased", 13, 732, 0},
    {"fTurnRateWhileJumping", 13, 736, 0},
    {"fWallJumpMaxAllowedAngleFromWallNormal", 13, 752, 0},
    {"fWallJumpMinVelocityToExecute", 13, 756, 0},
    {"fWallJumpMaxYVelocity", 13, 760, 0},
    {"fWallJumpUserTweakMaxDiffFromWallNormal", 13, 744, 0},
    {"fUpwardSpeedToStartSlowingTransition", 13, 764, 0},
    {"fWallGrabTime", 13, 740, 0},
    {"fAirControlAccelerateToMaxTime", 13, 772, 0},
    {"fAirControlLockoutTime", 13, 776, 0},
    {"fAirControlFadeInTime", 13, 780, 0},
    {"fTimeBeforeLandingJumpRegisterWindow", 13, 784, 0},
    {"fTimeBeforePanicBegin", 13, 788, 0},
    {"fMinTimeBeforeSwanDiveAllowed", 13, 792, 0},
    {"fTimeToProduceLandingReaction", 13, 796, 0},
    {"fTimeToProduceHardLanding", 13, 800, 0},
    {"fTimeToProduceSplatLanding", 13, 804, 0},
    {"fMinFallVelocityToTriggerDamage", 13, 812, 0},
    {"fFlareKickInitialYVelocity", 13, 824, 0},
    {"fDashUCInitialForward", 13, 828, 0},
    {"fDashUCInitialAccTime", 13, 832, 0},
    {"fDashUCDecelTime", 13, 836, 0},
    {"fSlash1NoCancelTime", 13, 840, 0},
    {"fSlash2NoCancelTime", 13, 844, 0},
    {"fSlash3NoCancelTime", 13, 848, 0},
    {"fSlash2ToRegularSlash3Window", 13, 852, 0},
    {"fSlash3AltNoCancelTime", 13, 856, 0},
    {"fMaxTurnBetweenSlashes", 13, 860, 0},
    {"fMaxYVelToCancelUppercut", 13, 868, 0},
    {"fGroundBlastHorzVelocityScale", 13, 876, 0},
    {"fGroundBlastYVelocityScale", 13, 880, 0},
    {"fPunch3AltMinChargeTime", 13, 888, 0},
    {"fPunch3AltMaxChargeTime", 13, 892, 0},
    {"fFuryButtonTimeout", 13, 896, 0},
    {"fFuryPunchEndHoldTime", 13, 900, 0},
    {"fFuryMaxPunches", 13, 904, 0},
    {"fMaxHVelocityUnderwaterSwim", 13, 920, 0},
    {"fShoreLeapFinalVelocityPush", 13, 924, 0},
    {"fShoreLeapFinalVelocityDecelerateTime", 13, 928, 0},
    {"fWaterBurstLeapInitialYVelocity", 13, 932, 0},
    {"fMaxUnderwaterSwimForce", 13, 940, 0},
    {"fMaxWaterSurfaceSwimForce", 13, 944, 0},
    {"fUnderwaterTurnMaxBank", 13, 956, 0},
    {"fSurfaceTurnSpeed", 13, 972, 0},
    {"fUnderwaterTurnRate", 13, 948, 0},
    {"fUnderwaterMaxTurnRate", 13, 952, 0},
    {"fUnderwaterPitchBlend", 13, 960, 0},
    {"fUnderwaterMaxPitchBlend", 13, 964, 0},
    {"fBurstLeapYVelocityStartSlowingAnim", 13, 1004, 0},
    {"fBurstLeapNoHorzVelocityPitch", 13, 936, 0},
    {"fPowerupMaxUnderwaterSwimForce", 13, 984, 0},
    {"fPowerupUnderwaterTurnRate", 13, 988, 0},
    {"fPowerupUnderwaterMaxTurnRate", 13, 992, 0},
    {"fPowerupUnderwaterPitchBlend", 13, 996, 0},
    {"fPowerupUnderwaterMaxPitchBlend", 13, 1000, 0},
    {"fMaxHVelocityWalkingCarryingActor", 13, 1116, 0},
    {"fJumpCarryingActorInitialYVelocity", 13, 1120, 0},
    {"fPoleSitLeapInitialYVelocity", 13, 1036, 0},
    {"fPoleSitLeapInitialZVelocity", 13, 1040, 0},
    {"fPoleClimbLeapInitialYVelocity", 13, 1044, 0},
    {"fPoleClimbLeapInitialZVelocity", 13, 1048, 0},
    {"fClimbLeapDiagonaInitialYVelocity", 13, 1012, 0},
    {"fClimbLeapDiagonalInitialXVelocity", 13, 1008, 0},
    {"fClimbLeapUpInitialYVelocity", 13, 1016, 0},
    {"fClimbLeapLeftRightInitialXVelocity", 13, 1020, 0},
    {"fClimbLeapLeftRightInitialYVelocity", 13, 1024, 0},
    {"fClimbLeapUpLeftInitialXVelocity", 13, 1028, 0},
    {"fClimbLeapUpLeftInitialYVelocity", 13, 1032, 0},
    {"fStoneDensity", 13, 1172, 0},
    {"fStoneDrag", 13, 1176, 0},
    {"fStoneGravityScale", 13, 1188, 0},
    {"fStoneSideAirContAttenuate", 13, 1192, 0},
    {"fMaxGlideFallSpeed", 13, 1196, 0},
    {"fGlidingMaxPitch", 13, 1200, 0},
    {"fGlidingForwardAcceleration", 13, 1208, 0},
    {"fGlidingMaximumForwardSpeed", 13, 1204, 0},
    {"fGlidingMinFallSpeed", 13, 1212, 0},
    {"fGlidingMaxTurnRate", 13, 1216, 0},
    {"fStoneMaxHVelocity", 13, 1180, 0},
    {"fStoneAccelerateToFullRunTime", 13, 1184, 0},
    {"fGlidingMinGroundClearance", 13, 1220, 0},
    {"fWallKnockbackTimeToDecelerate", 13, 1100, 0},
    {"fWallKnockbackInitialZVelocity", 13, 1096, 0},
    {"fWallFacingAngle", 13, 1088, 0},
    {"fMinVelocity", 13, 1092, 0},
    {"fFlinchInitialZVelocity", 13, 1104, 0},
    {"fFlinchTimeToDecelerate", 13, 1108, 0},
    {"fPitchUpMax", 13, 1228, 0},
    {"fPitchDownMax", 13, 1232, 0},
    {"fYawOffsetMax", 13, 1240, 0},
    {"fPitchRate", 13, 1236, 0},
    {"fYawRate", 13, 1244, 0},
    {"fMinSpeed", 13, 1128, 0},
    {"fMaxSpeed", 13, 1132, 0},
    {"fSlidingForceScale", 13, 1136, 0},
    {"fSlidingSlopeForceScale", 13, 1140, 0},
    {"fSlidingAutoTurnRate", 13, 1144, 0},
    {"fSlidingTurnSpeed", 13, 1148, 0},
    {"fCarvingScaleA", 13, 1152, 0},
    {"fCarvingScaleB", 13, 1156, 0},
    {"fBrakingScale", 13, 1160, 0},
    {"fMaxTimeUntilTargetsCleared", 13, 1248, 0},
    {"fMaxTargetRadius", 13, 1252, 0},
    {"fRange", 13, 1256, 0},
    {"fMinInitVerticalSpeed", 13, 1260, 0},
    {"fMaxInitVerticalSpeed", 13, 1264, 0},
    {"fMinInitHorizontalSpeed", 13, 1268, 0},
    {"fMaxInitHorizontalSpeed", 13, 1272, 0},
    {"fMinTimeBetweenIdleTwitches", 13, 1276, 0},
    {"fMaxTimeBetweenIdleTwitches", 13, 1280, 0},
    {"fWorldSpecificTwitchPercentChance", 13, 1284, 0},
    {"fShockedTime", 13, 1288, 0},
    {"fInhibitedTimeScale", 13, 1292, 0},
    {"fBreakValue", 13, 1296, 0},
    {"fBreakDecreaseTimeout", 13, 1300, 0},
    {"fBreakIncrease", 13, 1304, 0},
    {"fBreakDecrease", 13, 1308, 0},
    {"fBreakValueToBeginShakeMode", 13, 1312, 0},
    {0, 0, 0, 0},
};
extern "C" const float lbl_8027BEB0[] = {10.0f, 0.0f};
static inline float ReadModeTime(const CActorMode* m, int isNull) {
    if (!isNull)
        return m->m_time;
    return 0.0f;
}

// 0x80180020 (540 bytes)
int CPlayerObject::AttemptToHandleUppercut() {
    CActorMode* pMode = m_mode.Get();
    int isNull = (pMode == 0);
    int startMode = ReadMode(pMode, isNull);
    int changed = 0;

    if (m_powerup != 2) {
        switch (ReadMode(pMode, isNull)) {
        case 4:
        case 5:
        case 25:
        case 224: {
            float zero = 0.0f;
            int atRest = 0;
            if (m_stickX == zero) {
                atRest = (m_stickY == zero);
            }
            if (atRest == 0) {
                SetMode(191);
            } else {
                SetMode(61);
            }
            break;
        }
        case 57:
            if (ReadModeTime(pMode, isNull) > m_parameters.m_attack.fSlash1NoCancelTime) {
                SetMode(61);
            }
            break;
        case 58:
            if (ReadModeTime(pMode, isNull) > m_parameters.m_attack.fSlash2NoCancelTime) {
                SetMode(61);
            }
            break;
        case 1:
        case 24: {
            SetMode(61);
            break;
        }
        case 220:
        case 223: {
            float zero = 0.0f;
            int nextMode = 61;
            int atRest = 0;
            if (m_stickX == zero) {
                atRest = (m_stickY == zero);
            }
            if (atRest == 0) {
                vector3 fwd = ForwardInWorld();
                const vector3* dir = &m_heading;
                const vector3* pf = &fwd;
                float dot = dir->x * fwd.x + dir->y * pf->y + dir->z * pf->z;
                if (dot > 0.5f) {
                    nextMode = 191;
                }
            }
            SetMode(nextMode);
            break;
        }
        }
    }

    CActorMode* curPtr = m_mode.Get();
    int curMode = curPtr ? curPtr->m_current : 0;
    if (curMode != startMode)
        changed = 1;
    return changed;
}

// 0x8018023C (564 bytes)
int CPlayerObject::AttemptToHandlePulseJump() {
    CActorMode* pMode = m_mode.Get();
    int isNull = (pMode == 0);
    int startMode = ReadMode(pMode, isNull);
    int changed = 0;

    if (m_powerup != 2) {
        switch (ReadMode(pMode, isNull)) {
        case 24:
        case 57:
        case 58:
        case 59:
        case 60:
        case 62:
        case 80:
        case 213:
        case 220:
        case 223:
        case 224:
        case 230:
        case 231:
        case 232:
        case 233:
        case 234: {
            const CBasicPhysics* phys = m_physics;
            const vector3* vel = (phys != 0) ? &phys->m_velocity : &CActor::m_ZeroVector;
            vector3 v = *vel;
            float zero = fPLAYER_SKID_TO_LONGJUMP_VELOCITY_THRESHOLD;
            v.y = zero;
            int atRest = 0;
            if (m_stickX == zero) {
                atRest = (m_stickY == zero);
            }
            vector3* pv = &v;
            if (atRest == 0 && (pv->x * pv->x + pv->y * pv->y + pv->z * pv->z) != zero) {
                SetMode(37);
            } else {
                SetMode(85);
            }
            break;
        }
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 25: {
            if (unknown2828 == 0) {
                float zero = fPLAYER_SKID_TO_LONGJUMP_VELOCITY_THRESHOLD;
                int atRest = 0;
                if (m_stickX == zero) {
                    atRest = (m_stickY == zero);
                }
                if (atRest == 0) {
                    SetMode(37);
                    break;
                }
            }
            SetMode(85);
            break;
        }
        case 38: {
            SetMode(41);
            break;
        }
        }
    }

    CActorMode* curPtr = m_mode.Get();
    int curMode = curPtr ? curPtr->m_current : 0;
    if (curMode != startMode)
        changed = 1;
    return changed;
}
extern "C" const float fPLAYER_SKID_TO_LONGJUMP_VELOCITY_THRESHOLD = 0.0f;

// 0x80180470 (264 bytes)
extern "C" int CanIgniteGauntlets__13CPlayerObjectCFv(CPlayerObject* self) {
    int result = 0;
    if (VexxPowerLevel__11CJinxedGameCFv(_g_JinxedGame) >= VexxPowerLimit__11CJinxedGameCFv(_g_JinxedGame) && !IsDead(self) && !IsInWater(self) &&
        self->m_powerup != 2 && self->m_powerup != 1) {
        result = 1;
    }
    return result;
}
extern "C" int IsActive__17CVexxFireBallMode(void*);
extern "C" int CanIgniteGauntlets__13CPlayerObjectCFv(CPlayerObject* self);

// 0x80180578 (232 bytes)
int CPlayerObject::AttemptToHandleMightyGauntlets() {
    if (ModeOf(this) != 27) {
        void* gauntlets = &m_gauntlets;
        if (IsActive__17CVexxFireBallMode(gauntlets)) {
            Activate__17CVexxFireBallModeFi(gauntlets, 0);
        } else if (CanIgniteGauntlets__13CPlayerObjectCFv(this)) {
            if (ModeOf(this) == 24 && _g_JinxedGame->unknown276 != 0) {
                SetMode(242);
            } else {
                SetMode(240);
            }
        }
    }
    return 1;
}
extern "C" void LaunchFireBall__17CVexxFireBallModeFv(void*);
extern "C" void LedgeHangLetGoAndFall__13CPlayerObjectFv(CPlayerObject* self);
extern "C" CActor* __cl__Ct8safe_ptr1Z6CActor(const ActorRef*);
static inline void ClawAttack(CPlayerObject* self) {
    int state = VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame) ? 211 : 91;
    self->SetMode(state);
}
static inline CSwing* FreeSwing(CPlayerObject* self) {
    CSwing* free = 0;
    for (int i = 0; i < 5; i++) {
        if (!self->m_swings[i].m_isUsed) {
            free = &self->m_swings[i];
            break;
        }
    }
    return free;
}
static inline void Start(CSwing* part) {
    part->unknown4[0] = part->unknown4[1] = part->unknown4[2] = 0.0f;
    part->m_isUsed = 1;
}
static inline void AddSwing(CPlayerObject* self) {
    CSwing* swing = FreeSwing(self);
    if (swing) {
        Start(swing);
        self->m_swingTime = 0.0f;
    }
}
static inline bool IsSet(const ActorRef* part) { return part->m_target != 0; }
static inline bool HasLivingTarget(const CPlayerObject* self) {
    bool result = false;
    if (self->unknown1380 && IsSet(&self->m_target) && !IsDead(__rf__17safe_ptrCFv(&self->m_target)) &&
        !(Flags__6CLevelCFv(self->m_level) & 16))
        result = true;
    return result;
}
static inline float AnimationPhase(const CPlayerObject* self) {
    bool none = self->m_mode.Get() == 0;
    return !none ? self->m_mode->m_time : 0.0f;
}
static inline float DistanceSquared(const vector3& v_, const vector3& v) { return (v - v_).LengthSquared(); }

// 0x80180660 (2096 bytes)
int CPlayerObject::AttemptToHandleActionButtonPress() {
    int before = m_mode.Get() ? m_mode->m_current : 0;
    int changed = 0;
    if ((Flags__6CLevelCFv(m_level) & 16) && static_cast<MiniGame::CMiniGameReferee*>(static_cast<CJinxedLevel*>(m_level)->m_referee)->NotifyOfActionButtonPress(this)) {

        int now = m_mode.Get() ? m_mode->m_current : 0;
        return before == now;
    }
    switch (ModeOf(this)) {
        case 1: case 2: case 3: case 4: case 5:
        case 36: case 224: case 230: case 231: case 232: case 233: case 234:
            if (!PickUpNearbyCarryableActor() && !ActivateNearbyInteractiveActor() && m_powerup != 2) {
                if (VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame)) {
                    LaunchFireBall__17CVexxFireBallModeFv(&m_gauntlets);
                    SetMode(210);
                } else {
                    SetMode(57);
                }
            }
            break;
        case 57:
            if (AnimationPhase(this) > m_parameters.m_attack.fSlash1NoCancelTime) {
                SetMode(58);
            } else if (HasLivingTarget(this) && IsSet(&m_target)) {
                static const float rangeSquared = Square(1.75f);
                if (DistanceSquared(PositionOf(__cl__Ct8safe_ptr1Z6CActor(&m_target)), PositionOf(this)) < rangeSquared) {
                    float angle = Abs(YawTo(*__cl__Ct8safe_ptr1Z6CActor(&m_target)));
                    if (angle < 1.3089969f) SetMode(220);
                }
            }
            break;
        case 58:
            if (AnimationPhase(this) > m_parameters.m_attack.fSlash2NoCancelTime) {
                if (AnimationPhase(this) < m_parameters.m_attack.fSlash2ToRegularSlash3Window) SetMode(59);
                else SetMode(212);
            }
            break;
        case 59:
            if (AnimationPhase(this) > m_parameters.m_attack.fSlash3NoCancelTime) SetMode(57);
            break;
        case 213:
            if (AnimationPhase(this) > m_parameters.m_attack.fSlash3AltNoCancelTime) SetMode(61);
            break;
        case 60:
            if (AnimationPhase(this) > m_parameters.m_attack.fSlash3AltNoCancelTime) SetMode(62);
            break;
        case 8: case 9:
            SetMode(12);
            break;
        case 10: case 11:
            SetMode(13);
            break;
        case 28: case 29: case 30: case 33: case 34: case 35:
        case 48: case 70: case 83: case 84: case 100: {
            int state = 0;
            if (unknown14336 > 0.0f) break;
            if (unknown644 >= m_parameters.m_landing.fMinTimeBeforeSwanDiveAllowed) {
                state = 92;
            } else if (unknown2836 && m_powerup != 2) {
                if (VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame)) {
                    LaunchFireBall__17CVexxFireBallModeFv(&m_gauntlets);
                    state = 211;
                } else {
                    state = 91;
                }
            }
            if (state) SetMode(state);
            break;
        }
        case 72:
            if (AnimationPhase(this) > 0.6f) SetMode(91);
            break;
        case 85:
            if (unknown2836 && AnimationPhase(this) > 0.15f) {
                // INFERRED, approved exception (see AGENTS.md): nothing reads this value, and a port can drop it. Retail shows a second
                // read of the animation here that left no instructions, but not what it was for.
                float phase = AnimationPhase(this);
                ClawAttack(this);
            }
            break;
        case 92:
            if (unknown2836) ClawAttack(this);
            break;
        case 25:
            if (m_powerup != 2) SetMode(191);
            break;
        case 38: case 39: case 40:
            if (AnimationPhase(this) > 0.75f) LedgeHangLetGoAndFall__13CPlayerObjectFv(this);
            break;
        case 64:
            if (m_swingTime > 0.6f) AddSwing(this);
            break;
        case 63:
            if (m_swingTime > 0.6f) {
                CSwing* swing = FreeSwing(this);
                if (swing) {
                    Start(swing);
                    m_swingTime = 0.0f;
                    changed = 1;
                    SetMode(64);
                }
            }
            break;
        case 80:
            SetPosition(PositionOf(this) + WorldDirection(vector3(0.0f, -1.75f, 0.25f)));
            GrabPole(m_pole);
            break;
    }
    int now = m_mode.Get() ? m_mode->m_current : 0;
    if (now != before) changed = 1;
    return changed;
}
static inline void SwingAgain(CPlayerObject* self) {
    CSwing* swing = FreeSwing(self);
    if (swing) {
        Start(swing);
        self->m_swingTime = 0.0f;
        self->SetMode(64);
    }
}

// 0x80180E90 (248 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" void AttemptToHandleSwingAgain__13CPlayerObjectFv(CPlayerObject* self) {
    if ((ModeOf(self) == 64 || ModeOf(self) == 63) && self->m_swingTime > 0.6f) {
        SwingAgain(self);
    }
}
extern "C" int AttemptGroundJump__13CPlayerObjectFv(CPlayerObject* self);
extern "C" int AttemptAirJump__13CPlayerObjectFv(CPlayerObject* self);
extern "C" bool CanPullupFromLedge__13CPlayerObjectFv(CPlayerObject* self);
static inline void Face(CPlayerObject* self, const vector3& direction) { Angles(self).y = self->WallJumpFacing(direction); }
static inline void Jump(CPlayerObject* self) {
    if (IsCarrying(self)) self->SetMode(10);
    else if (self->unknown14404) self->SetMode(31);
    else if (self->m_timeSinceLanding < self->m_parameters.m_jump.fDoubleJumpTimeThresholdTime && self->m_powerup != 2) self->SetMode(29);
    else self->SetMode(28);
}

// 0x80180F88 (1616 bytes)
int CPlayerObject::AttemptToHandleJumpButtonPress() {
    int before = ModeOf(this);
    int changed = 0;
    switch (ModeOf(this)) {
        case 1: case 2: case 3: case 4: case 5: case 6:
        case 36: case 224: case 230: case 231: case 232: case 233: case 234:
            Jump(this);
            break;
        case 25: case 89: case 90:
            AttemptGroundJump__13CPlayerObjectFv(this);
            break;
        case 102: case 112: case 114:
            if (!(Flags__6CLevelCFv(m_level) & 16) || ModeTime(this) > 0.45f) SetMode(98);
            break;
        case 103:
            if (!(Flags__6CLevelCFv(m_level) & 16)) SetMode(98);
            break;
        case 104:
            if (!(Flags__6CLevelCFv(m_level) & 16) || ModeTime(this) < 0.45f) SetMode(98);
            break;
        case 236: case 237:
            SetMode(85);
            break;
        case 220: case 223:
            SetMode(28);
            break;
        case 61: case 191:
            if (unknown2136.y < m_parameters.m_attack.fMaxYVelToCancelUppercut && ModeTime(this) > 0.5f) SetMode(98);
            break;
        case 70:
            SetMode(98);
            break;
        case 92:
            SetMode(98);
            break;
        case 30:
            AttemptAirJump__13CPlayerObjectFv(this);
            break;
        case 38: case 39: case 40:
            if (m_stickY > 0.3f) LedgeHangLetGoAndFall__13CPlayerObjectFv(this);
            else if (CanPullupFromLedge__13CPlayerObjectFv(this)) SetMode(41);
            break;
        case 63: case 64: {
            float height;
            unknown3144 = 1;
            if (ApproximateNearbyWaterSurface(height, 2.0f)) {
                vector3 position = m_position;
                position.y = height;
                SetPosition(position);
            }
            Jump(this);
            break;
        }
        case 73: case 77: case 78:
            SetMode(79);
            break;
        case 76: case 80:
            SetMode(81);
            break;
        case 86: {
            Jump(this);
            vector3 velocity = VelocityOf(this);
            velocity.y = 0.0f;
            unknown2808 = velocity.Length();
            break;
        }
        case 8: case 9:
            SetMode(10);
            break;
        case 82:
            Face(this, unknown2596);
            SetMode(83);
            break;
    }
    int now = m_mode.Get() ? m_mode->m_current : 0;
    if (now != before) changed = 1;
    return changed;
}
extern "C" const float lbl_8027BF04[] = {1e-07f, 1000000.0f, 0.0f, 0.017453292f};
extern "C" void ActivateTimeWarp__6CLevelFfff(void* level, float a, float b, float c);

// 0x801815D8 (176 bytes)
void CPlayerObject::LoseCurrentPowerup() {
    switch (m_powerup) {
    case 1:
        ActivateTimeWarp__6CLevelFfff(m_level, 0.0f, 0.0f, 0.0f);
        break;
    case 2:
        FloatingPhysicsOf(this)->m_density = unknown2224[0];
        FloatingPhysicsOf(this)->m_area = unknown2224[1];
        break;
    case 3:
        break;
    }

    m_powerup = 0;
    m_privateSettings &= ~0x01000000U;
}

// 0x80181688 (180 bytes)
void CPlayerObject::GivePowerup(CPlayerObject::PlayerPowerupType arg) {
    m_powerup = arg;
    if (arg == 2) {
        CFloatingPhysics* phys = m_floatingPhysics.Get();
        float v1;
        if (phys != 0) {
            v1 = phys->m_density;
        } else {
            v1 = 0.0f;
        }
        unknown2224[0] = v1;

        phys = m_floatingPhysics.Get();
        float v2;
        if (phys != 0) {
            v2 = phys->m_area;
        } else {
            v2 = 0.0f;
        }
        unknown2224[1] = v2;

        if (m_floatingPhysics.Get() == 0) {
            AddFloatingPhysics();
        }
        m_floatingPhysics->m_density = m_parameters.m_stoneAndGlide.fStoneDensity;

        if (m_floatingPhysics.Get() == 0) {
            AddFloatingPhysics();
        }
        m_floatingPhysics->m_area = m_parameters.m_stoneAndGlide.fStoneDrag;
    }
}
// Texts that nothing reads in this build
extern "C" const char lbl_8027BF1C[] = "Walk mode : SNEAK";
extern "C" const char lbl_8027BF30[] = "Walk mode : SNEAK_WALK";
extern "C" const char lbl_8027BF48[] = "Walk mode : WALK_JOG";
extern "C" const char lbl_8027BF60[] = "Walk mode : JOG_RUN";
extern "C" const char lbl_8027BF74[] = "Walk mode : RUN";
extern "C" const char lbl_8027BF84[] = "%s %6.3f";
struct CModeAnimation {
    int unknown0;
    int m_file;
    int m_animation;
};
static inline float Fraction(float low, float high, float value) { return (value - low) / (high - low); }
static inline const CModeAnimation& AnimationOf(CActor* self, int mode) { return *reinterpret_cast<const CModeAnimation*>(GetModeAnimation__6CActorCFPC14CActorModeInfo(self, self->ModeInfo(mode))); }
static inline void PlayOne(CPlayerObject* self, int mode, bool blend, float time) {
    int flags = 0;
    if (blend) flags = 4;
    else time = 0.0f;
    const CModeAnimation& animation = AnimationOf(self, mode);
    CAnimData data(animation.m_file, animation.m_animation, flags, time);
    self->Mesh()->SetAnimation(data);
}
static inline void PlayTwo(CPlayerObject* self, int first, int second, bool blend) {
    float time = 0.0f;
    int flags = 0;
    if (blend) {
        flags = 4;
        time = 0.25f;
    }
    const CModeAnimation& one = AnimationOf(self, first);
    CAnimData a(one.m_file, one.m_animation, flags, time);
    const CModeAnimation& two = AnimationOf(self, second);
    CAnimData b(two.m_file, two.m_animation, flags, time);
    self->Mesh()->SetAnimationPair(a, b);
}
static inline float WalkRate(const CPlayerObject* self) { return Min(Fraction(0.0f, self->m_parameters.m_run.fMaxHVelocitySneak, self->m_desiredSpeed) + 0.1f, 1.0f); }

// 0x8018173C (1632 bytes)
void CPlayerObject::UpdateWalkAnimPair() {
    if ((CurrentMode(this) == 2 || CurrentMode(this) == 3 || CurrentMode(this) == 4 || CurrentMode(this) == 5) && !::HasPrivateSetting(this, 0x40000)) {
        unsigned slot = m_level->m_frame % 25;
        m_speedHistory[slot] = m_desiredSpeed;
        float blend = 1.0f;
        float average = 0.0f;
        for (int i = 0; i < 25; i++) average += m_speedHistory[i];
        average /= 25.0f;
        CMesh* mesh = Mesh();
        int pair = DesiredWalkAnimPair(average, blend);
        if (m_walkPair != pair) {
            float time = PreviousModeOf(this) == 30 ? 0.2f : 0.5f;
            bool start = m_walkPair == 0;
            switch (pair) {
            case 0:
                break;
            case 1:
                PlayOne(this, 2, start, 0.5f);
                SetAnimationMultiplier(WalkRate(this), 1);
                break;
            case 2:
                PlayTwo(this, 2, 3, start);
                mesh->SetAnimationPairDelta(blend);
                SetAnimationMultiplier(1.0f, 1);
                break;
            case 3:
                PlayTwo(this, 3, 4, start);
                mesh->SetAnimationPairDelta(blend);
                SetAnimationMultiplier(1.0f, 1);
                break;
            case 4:
                PlayTwo(this, 4, 5, start);
                mesh->SetAnimationPairDelta(blend);
                SetAnimationMultiplier(1.0f, 1);
                break;
            case 5:
                if (ModeTime(this) < 0.1f) start = true;
                PlayOne(this, 5, start, time);
                SetAnimationMultiplier(1.15f, 1);
                break;
            }
            m_walkPair = pair;
        } else {
            switch (m_walkPair) {
            case 0:
                break;
            case 1:
                SetAnimationMultiplier(WalkRate(this), 1);
                break;
            case 5:
                SetAnimationMultiplier(1.15f, 1);
                break;
            case 2:
            case 3:
            case 4:
                mesh->SetAnimationPairDelta(blend);
                break;
            }
        }
    } else {
        m_walkPair = 0;
    }
}

// 0x80181D9C (304 bytes)
int CPlayerObject::CanStandFromCrouch() {
    CCollision hit;
    vector3 delta = vPLAYER_COLL_SPHERE_HEAD_POS - vPLAYER_COLL_SPHERE_MIDDLE_POS;
    int blocked = m_level->FindClosestBlockingCollisionFromSphere(hit, this, 2, m_position, delta, fPLAYER_COLL_SPHERE_HEAD_RADIUS);
    if (blocked) {
        vector3 back = BackwardInWorld();
        float speed = 2.0f;
        float len = x_sqrt__Ff(back.x * back.x + back.y * back.y + back.z * back.z);
        back *= len > 0.0f ? speed / len : 0.0f;
        SetVelocityOverride(back, 0.2f, 1);
    }
    return !blocked;
}

// 0x80181ECC (168 bytes)
int CPlayerObject::PlayAnyModeAnimation() {
    if (ModeOf(this) == 2 ||
        ModeOf(this) == 3 ||
        ModeOf(this) == 4 ||
        ModeOf(this) == 5) {
        int bit_set = 1;
        if ((m_privateSettings & 0x00040000) == 0)
            bit_set = 0;
        if (bit_set == 0) {
            goto ret_one;
        }
    }
    return CActor::PlayAnyModeAnimation();
ret_one:
    return 1;
}

// 0x80181F74 (228 bytes)
float CPlayerObject::DesiredLookAtYCoordinateOffset(float value) const {
    static const float zero = 0.0f;
    static const float whenHanging = -1.5f;
    static const float longest = 20.0f;
    static const float rise = 10.0f;
    static const float one = 1.0f;
    static const float fall_ = -13.0f;
    static const float deep = -5.0f;
    float delta;
    float fraction = Value(zero);
    float result = Value(zero);
    float scale = Value(zero);
    CActorMode* state = m_mode.Get();
    int mode = state ? state->m_current : 0;
    if (mode == 56) {
        result = Value(whenHanging);
    } else {
        const float& base = longest;
        if (value > Value(zero)) {
            if (value > Value(rise)) {
                scale = Value(one);
                delta = value - Value(rise);
                fraction = delta / Value(rise);
                result = scale <= fraction ? scale : fraction;
                fraction = result;
            }
        } else if (value < Value(fall_)) {
            scale = Value(deep);
            delta = value - Value(fall_);
            float fall = -Value(fall_);
            float span = base - fall;
            if (delta < Value(zero)) {
                delta = -delta;
            }
            fraction = delta / span;
            result = Value(one) <= fraction ? Value(one) : fraction;
            fraction = result;
        }
        result = scale * fraction;
    }
    return result;
}

// 0x80182058 (564 bytes)
void CPlayerObject::UpdateCameraTrackingYCoordinate(float desired, float elapsed) {
    float target = DesiredLookAtYCoordinateOffset(desired);
    float rate = 0.035f;
    if (ModeOf(this) == 56) {
        rate = 0.25f;
    }
    int ticks = (int)(elapsed / lbl_8026D6B8);
    Approach(m_lookAtOffset, target, rate, ticks);
    float carry = 0.75f;
    if (!unknown2124) {
        carry = 0.0f;
    }
    Approach(m_carryOffset, carry, 0.1f, ticks);
    if (m_trackingRate < 1.0f) {
        Approach(m_trackingY, PositionOf(this).y + m_lookAtOffset + m_carryOffset, m_trackingRate, 1);
    } else {
        m_trackingY = PositionOf(this).y + m_lookAtOffset + m_carryOffset;
    }
    if (ModeOf(this) == 27) {
        m_trackingY = PositionOf(this).y;
        GetBlendedCamera()->m_flags |= 16;
    }
    if (GetJinxedCamera() && !GetJinxedCamera()->UserMovingCamera() && RunningDownhill() != 0.0f) {
        const float limit = 5.0f;
        if (GetJinxedCamera()->m_position.y - PositionOf(this).y < limit) {
            float speed = Min(m_horizontalSpeed / CurrentRateOfDeceleration(), 1.0f);
            float height = speed * 0.2f * RunningDownhill();
            GetJinxedCamera()->AddFollowAdditionalMovement(vector3(0.0f, height, 0.0f));
        }
    }
}

// 0x8018228C (1224 bytes)
void CPlayerObject::UpdateCameraTrackingPosition(float dt) {
    if (GetJinxedCamera() && __opP6CActor__Ct8safe_ptr1Z6CActor(&GetJinxedCamera()->m_focusActor) != this) {
        SetToZero(m_trackingOffset);
    } else {
        float speed = VelocityOf(this).Length();
        float amount = 0.0f;
        if (unknown2460 == 0) {
            amount = speed > m_parameters.m_run.fMaxHVelocityRun ? 1.0f : speed / m_parameters.m_run.fMaxHVelocityRun;
        }
        if (RunningUphill() > 0.1f) {
            amount *= 1.0f - RunningUphill();
        } else if (RunningDownhill() > 0.1f) {
            amount *= 1.0f - RunningDownhill();
        }
        amount = Max(amount, 0.0f);
        amount = Min(amount, 1.0f);
        vector3 offset = PositionOf(this) - LastPosition(this);
        if (speed > 0.001f) {
            vector3 camera = PositionOf(GetBlendedCamera());
            vector3 view = camera - PositionOf(this);
            vector3 heading = VelocityOf(this);
            Normalize(view);
            Normalize(heading);
            amount *= 1.0f - Max(0.0f, heading.Dot(view));
        }
        Resize(offset, amount * 2.0f);
        m_trackingOffset = LinearVector3Blend__FRC7vector3RC7vector3fi(m_trackingOffset, offset, 0.025f, (int)(dt / lbl_8026D6B8));
    }
    UpdateCameraTrackingYCoordinate(VelocityOf(this).y, dt);
}
extern "C" { extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__14CBlendedCamera; }
static inline CJinxedCamera* FindCamera(CPlayerObject* player) {
    ActorRef* camera = &player->m_camera;
    if (camera->m_target == 0) {
        CActor* actor = player->m_level->Camera(0);
        CActor* target;
        if (actor != 0) {
            const CActor::dynamic_cast_info_type* info = actor->dynamic_cast_info();
            const CActor::dynamic_cast_info_type* type = &m_dynamic_cast_info__13CJinxedCamera;
            int isType = (type == info) ||
                (info != 0 && CActor::dynamic_cast_type_is_in_hierarchy(type, info->m_parent) != 0);
            if (isType == 0) {
                target = 0;
            } else {
                target = actor;
            }
        } else {
            target = 0;
        }
        camera->Link(target);
    }
    return static_cast<CJinxedCamera*>(player->m_camera.Get());
}

// 0x80182754 (284 bytes)
CJinxedCamera* CPlayerObject::GetBlendedCamera() {
    CJinxedCamera* camera = FindCamera(this);
    if (camera != 0) {
        const CActor::dynamic_cast_info_type* info = camera->dynamic_cast_info();
        const CActor::dynamic_cast_info_type* type = &m_dynamic_cast_info__14CBlendedCamera;
        int isType = (type == info) ||
            (info != 0 && CActor::dynamic_cast_type_is_in_hierarchy(type, info->m_parent) != 0);
        if (isType != 0) {
            return camera;
        }
    }
    return 0;
}

// 0x80182870 (280 bytes)
void CPlayerObject::HandleKnocked() {
    CBasicPhysics* physics = m_physics;
    vector3 forward = physics ? physics->m_velocity : CActor::m_ZeroVector;
    forward.y = 0.0f;
    if (forward.Length() == 0.0f) forward.z = -1.0f;

    radian3 angles = m_rotation.Angles();
    vector3* f = &forward;
    angles.y = x_atan2__Fff(forward.x, f->z);
    SetRotations(angles);
    SetMode(102);
}
extern "C" void SetRadius__18CCollisionGeometryFv(void*);
extern "C" void reserve__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FUi(void*, unsigned);
extern "C" void UseStep__6CActorFi(CActor*, int);
struct CGameControllers;
static inline void SetToZero(CSwing* part) { SetToZero(part->Vector()); part->m_isUsed = 0; part->Vector().x = 0.0f; }

// 0x80182988 (2564 bytes)
void CPlayerObject::Initialize() {
    m_flashInterval = 0;
    m_flashOn = 0;
    m_flashOff = 0;
    m_flashTexture = -1;
    AddFloatingPhysics();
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
    for (int i = 0; i < 5; i++) SetToZero(&m_swings[i]);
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
    SetToZero(m_velocityOverride);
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
    SetToZero(unknown2136);
    unknown2612 = 0;
    m_touchedSolid = 0;
    unknown2460 = 0;
    unknown3368 = 0.0f;
    unknown3364 = 0.0f;
    unknown2216 = 0.0f;
    m_isCarrying = 0;
    m_carried = 0;
    m_pushedActor = 0;
    unknown2788.Link(0);
    m_swimForce = 0.0f;
    unknown3232 = 0.0f;
    SetToZero(m_heading);
    unknown2808 = -1.0f;
    m_airControl = 1.0f;
    m_stickAngle = 0.0f;
    m_airControlLockoutTime = 0.0f;
    unknown2824 = 0.0f;
    reserve__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FUi(&m_pendingButtonPresses, 10);
    m_powerup = 0;
    SetToZero(m_trackingOffset);
    m_trackingY = PositionOf(this).y;
    m_carryOffset = 0.75f;
    m_lookAtOffset = 0.0f;
    m_touchFrame = 0;
    SetToZero(unknown2584);
    SetToZero(unknown2596);
    unknown2832 = 1;
    unknown2836 = 1;
    unknown2828 = 0;
    UseStep__6CActorFi(this, 0);
    m_battleCamIsOn = 1;
    unknown620 = 1;
    unknown3452 = 0.0f;
    m_camera.Link(0);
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
    m_message.Link(0);
    int number = FindController__16CGameControllersFUi(_g_JinxedGame->controllers);
    if (number == 8) SetController(this, 0);
    else SetController(this, number);
}
static inline int IsSpecialMode(CPlayerObject* self) {
    int ret = 0;
    int c = IsUnderwater__13CPlayerObjectCFv(self);
    int* m2 = (int*)c;
    if (c != 0) {
        ret = 1;
    } else {
        CActorMode* m = self->m_mode.Get();
        int either = 0;
        m2 = reinterpret_cast<int*>(m);
        int v1 = 0;
        int isNull = (m == 0);
        if (!isNull)
            v1 = *m2;
        int v2;
        if (v1 == 63 || ((v2 = 0), (m2 = (int*)v2), (!isNull ? (v2 = m->m_current) : 0), (m2 = (int*)v1), v2 == 64))
            either = 1;
        if (either != 0)
            ret = 1;
    }
    return ret;
}

// 0x8018338C (256 bytes)
void CPlayerObject::SetDrowningTimer(float arg) {
    if (IsSpecialMode(this) != 0) {
        if (arg <= 0.0f) {
            unknown2096 = 32.0f;
        } else {
            unknown2096 = arg;
        }
        float tmp[1];
        tmp[0] = 1.0f;
        float v = max__H1Zf_5x_stdRCX01T1_RCX01(m_drowningTimer, tmp[0]);
        m_drowningTimer = v;
        float limit = unknown2096;
        if (v < limit) {
            do {
                v += v;
            } while (v < limit);
            m_drowningTimer = v;
        }
    }
}
class CPortalPart : public CActor {
public:
    char unknown616[248];
    float m_turn;  // 864: the angle between both sides
};
struct CCinemaAI {
    char unknown0[744];
    float m_duration;
};
extern "C" void AddActorToMonitor__7CPortalFP6CActorf(CPortal*, CActor*, float);
extern "C" CActor* ExistingDialogBackground__17CDialogBackgroundFR6CLevel(CLevel*);
extern "C" void RemoveActor__6CLevelFP6CActor(CLevel*, CActor*);
extern "C" CActor* get__17safe_ptrCFv(const ActorRef*);
extern "C" CMicrophone* Microphone__6CLevelCFi(const CLevel*, int);
extern "C" void RemoveMicrophone__6CLevelFP11CMicrophone(CLevel*, CMicrophone*);
extern "C" void SetupMicrophone__12CJinxedLevelFv(CLevel*);
extern "C" CCinemaAI* MakeAI__13CVexxCinemaAIFP13CPlayerObjectRC7vector3(CPlayerObject*, const vector3&);
template <const CActor::dynamic_cast_info_type* Type>
static inline bool IsKindOf(CActor* actor) {
    bool result = false;
    const CActor::dynamic_cast_info_type* info = actor->dynamic_cast_info();
    const CActor::dynamic_cast_info_type* type = Type;
    if (type == info || (info != 0 && CActor::dynamic_cast_type_is_in_hierarchy(type, info->m_parent))) {
        result = true;
    }
    return result;
}
template <const CActor::dynamic_cast_info_type* Type>
static inline CActor* ActorCast(CActor* actor) {
    if (actor != 0 && IsKindOf<Type>(actor)) {
        return actor;
    }
    return 0;
}
static inline const CActorSiblings& ChildrenOf(const CActor* actor) { return actor->m_children; }
static inline CLevel* LevelOf(const CActor* actor) { return actor->m_level; }
static inline bool IsNull(const ActorRef& actor) { return actor.m_target == 0; }
static inline void SetLevel(CWallClimber* climber, CLevel* level) { climber->m_level = level; }

// 0x8018348C (1436 bytes)
void CPlayerObject::HandlePortalCrossed(CPortal* portal, CActor* target) {
    CLevel* oldLevel = m_level;
    CLevel* newLevel = target ? target->m_level : 0;
    CLevel* portalLevel = portal ? reinterpret_cast<CActor*>(portal)->m_level : 0;
    CActor::HandlePortalCrossed(portal, target);
    m_entrance.Clear();
    unknown2104 = 0.1f;
    RotateY(m_heading, reinterpret_cast<CPortalPart*>(portal)->m_turn);
    RotateY(m_moveDirection, reinterpret_cast<CPortalPart*>(portal)->m_turn);
    RotateY(m_trackingOffset, reinterpret_cast<CPortalPart*>(portal)->m_turn);
    m_lastPosition = *GetPosition();
    if (IsNull(m_camera)) {
        m_camera.Link(ActorCast<&m_dynamic_cast_info__13CJinxedCamera>(reinterpret_cast<CActor*>(m_level->Camera(0))));
    }
    AddActorToMonitor__7CPortalFP6CActorf(portal, m_camera.Get(), 0.5f);
    CActor* owner = ExistingDialogBackground__17CDialogBackgroundFR6CLevel(portalLevel);
    if (owner) {
        owner->End();
    }
    if (newLevel != portalLevel && m_message.Get()) {
        CActor* message = get__17safe_ptrCFv(&m_message);
        Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(message, lbl_802770E8, color(0), 0, 0, 0, 0, -1.0f, 0, 0);
        if (message->m_level) {
            RemoveActor__6CLevelFP6CActor(message->m_level, message);
        }
    }
    InitializePoleActorList();
    SetLevel(m_leftClimber, LevelOf(this));
    SetLevel(m_rightClimber, LevelOf(this));
    UpdateCameraTrackingYCoordinate(0.0f, 1.0f / 60.0f);
    if (m_carried) {
        RemoveActor__6CLevelFP6CActor(portalLevel, m_carried);
        oldLevel->SpawnActor(m_carried, 0);
        m_carried->SetPosition(GetLiftActorPositionForTime(3.0f));
    }
    CActor* message = get__17safe_ptrCFv(&m_message);
    if (!message) {
        message = __ct__19CTextMessageHandlerFv(__nw__FUi(696));
        m_message.Link(message);
    } else {
        message->Reset();
        for (int i = 0; i < ChildrenOf(message).m_count; i++) {
            message->GetChild(i)->End();
        }
    }
    Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(message, lbl_802770E8, color(0), 0, 0, 0, 0, -1.0f, 0, 0);
    oldLevel->SpawnActor(m_message.Get(), 0);
    m_message->SetGridPlacements();
    if (newLevel != portalLevel) {
        CMicrophone* microphone = Microphone__6CLevelCFi(portalLevel, 0);
        if (microphone) {
            RemoveMicrophone__6CLevelFP11CMicrophone(portalLevel, microphone);
        }
        if (!Microphone__6CLevelCFi(newLevel, 0)) {
            SetupMicrophone__12CJinxedLevelFv(newLevel);
        }
    }
    Initialize__16CInterestManagerFP6CActori7vector2i(&m_interests, this, 1, fPLAYER_INTEREST_FOV, 0);
    PhysicsOf(this)->m_velocity.x *= 0.4f;
    vector3& velocity = PhysicsOf(this)->m_velocity;
    velocity.z *= 0.4f;
    float distance = 3.5f;
    if (x_strstr__FPCcT0(oldLevel->m_name, "ac2_exterior_dry") || x_strstr__FPCcT0(oldLevel->m_name, "minaret_portal")) {
        distance += 1.7f;
    }
    MakeAI__13CVexxCinemaAIFP13CPlayerObjectRC7vector3(this, target->UnscaledWorldPosition(vector3(0.0f, 0.0f, distance)))->m_duration = 4.0f;
}

// 0x80183A28 (188 bytes)
float CPlayerObject::RunningDownhill() const {
    float result = 0.0f;
    CBasicPhysics* phys = m_physics;
    const vector3* src = phys != 0 ? &phys->m_velocity : &CActor::m_ZeroVector;
    vector3 v;
    vector3* vec = &v;
    *vec = *src;
    float zero = 0.0f;

    v.y=zero;
    if (unknown2124 == 0) {
        return result;
    }

    float d = vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
    if (d > 0.01f) {
        float a = m_moveDirection.y;
        if (a < -0.001f) {
            result = a;
            if (result < zero) {
                result = -result;
            }
            result = result / fPLAYER_MIN_WALL_SLOPE_NORMAL_Y;
        }
    }
    return result;
}

// 0x80183AE4 (244 bytes)
int CPlayerObject::GetRandomIdleTwitchAnimMode() {
    int result = 0xB1;
    int selected = 0;

    if (x_frand__Fff(0.0f, 100.0f) < m_parameters.m_twitch.fWorldSpecificTwitchPercentChance)
        selected = 1;

    if (selected != 0) {
        CJinxedGame* game = _g_JinxedGame;
        int item = (int)FindHistoryItem__10CHistoriesCFPCcUs(game->histories, GameHistory__13ResourceNames, 52);
        switch (HistoryItemValue__5CGameFUi(game, item)) {
        case 1: result = 0xB2; break;
        case 2: result = 0xB3; break;
        case 3: result = 0xB4; break;
        case 4: result = 0xB5; break;
        case 5: result = 0xB6; break;
        case 6: result = 0xB7; break;
        default: result = 0xB1; break;
        }
    }

    return result;
}
static inline float BottomOffset() { return Abs(vPLAYER_COLL_SPHERE_FEET_POS.y) + fPLAYER_COLL_SPHERE_FEET_RADIUS; }
static inline bool MayTouch(const CActor* a, const CActor* b) {
    return IsCollidable(a) && IsCollidable(b) && (HasCategory(a, b->m_onlyTouches) || HasCategory(b, a->m_onlyTouches)) && !HasCategory(a, b->m_ignores) && !HasCategory(b, a->m_ignores);
}

// 0x80183BD8 (516 bytes)
extern "C" bool ClearanceForGroundBlast__13CPlayerObjectCFv(const CPlayerObject* self) {
    bool isClear = false;
    vector3 start = PositionOf(self);
    start.y -= BottomOffset();
    vector3 movement(0.0f, -0.4f, 0.0f);
    CCollision hit;
    if (!self->m_level->FindClosestBlockingCollisionFromSphere(hit, self, 3, start, movement, 0.0f) || MayTouch(self, hit.m_target)) {
        isClear = true;
    }
    return isClear;
}
enum EActionType {
    ACTION_NONE = 0,
    ACTION_LAST = 200
};
static inline int TrackingId(const CActorSpecialties* actor) {
    int id = 0;
    if (actor) {
        id = actor->unknown20;
    }
    return id;
}
static inline vector3 PositionOf(const CGroundInfo* part) { return part->m_touchPoint; }
static inline CCollision GrabTarget(const CPlayerObject* player) { return player->unknown13768; }

// 0x80183DDC (704 bytes)
int CPlayerObject::GetInformationAboutSoundToBePlayed(unsigned int& id, vector3& offset, const CSoundInfo&) const {
    bool found = false;
    switch (CurrentMode(this)) {
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 49:
    case 51:
    case 52:
    case 53: {
        const CCollision& grab = GrabTarget(this);
        offset = PositionOf(&grab) - PositionOf(this);
        if (grab.m_material) {
            id = grab.m_materialTypes;
            found = true;
        }
        break;
    }
    case 41:
        id = m_grip.unknown8;
        found = true;
        break;
    case 73:
    case 74:
    case 75:
    case 76:
    case 80: {
        CActorSpecialties* tracked = m_pole->m_specialties.Get();
        id = TrackingId(tracked);
        SetToZero(offset);
        found = true;
        break;
    }
    case 82:
    case 83:
        offset = PositionOf(this);
        id = unknown2608;
        found = true;
        break;
    case 102:
        if (PreviousModeOf(this) == 37) {
            offset = PositionOf(this);
            id = unknown2608;
            found = true;
        }
        break;
    default: {
        CGroundInfo* tracked = m_specialties.Get() ? m_specialties->m_groundInfo : 0;
        if (tracked && tracked->m_isValid) {
            offset = PositionOf(tracked) - PositionOf(this);
            id = tracked->m_soundKind;
            found = true;
        }
        break;
    }
    }
    return found;
}
extern "C" CActorIterator safe_begin(const CActorList* list);
extern "C" CActorIterator safe_end(const CActorList* list);
extern "C" CActor* safe_actor(const CActorIterator& position);
extern "C" int safe_contains(const CActor* region, const vector3& point);

// 0x8018409C (248 bytes)
int CPlayerObject::PointIsWithinSameFluidRegionAsPlayer(const vector3& arg) const {
    int found = 0;
    CActorAssociates* associates = m_associates.Get();
    CActorList* regions = 0;
    if (associates != 0) regions = reinterpret_cast<CActorList*>(&associates->m_regions);
    if (regions != 0) {
        CActorIterator it = safe_begin(regions);
        while (!found) {
            CActorIterator end = safe_end(regions);
            bool more = it != end;
            if (!more) break;
            CActor* actor = safe_actor(it);
            if (actor != 0) {
                CFloatingPhysics* physics = actor->m_floatingPhysics.Get();
                float density = physics != 0 ? physics->m_density : 0.0f;
                if (density > 0.0f && safe_contains(actor, arg) != 0) found = 1;
            }
            ++it;
        }
    }
    return found;
}
struct WaterProbe {
    vector3 p1;  // 8(r1)
    int pad0;
    vector3 p2;  // 24(r1)
    int pad1;
    vector3 mid; // 40(r1)
};
static inline int InWater(const CPlayerObject* self, const vector3* pt) {
    int res = 0;
    if (self->PointIsWithinSameFluidRegionAsPlayer(*pt) != 0) res = 1;
    else if (FluidRegionContaining__6CLevelCFRC7vector3(self->m_level, *pt) != 0) res = 1;
    return res;
}

// 0x80184194 (652 bytes)
int CPlayerObject::ApproximateNearbyWaterSurface(float& outHeight, const float& range) const {
    const float accuracy = 0.01f;
    const float zero = 0.0f;
    WaterProbe loc;

    loc.p1 = m_position;
    loc.p2 = loc.p1;

    int found = 0;
    int dir;
    int endIn;
    if (InWater(this, &loc.p1) != 0) {
        loc.p2.y += range;
        dir = 1;
        endIn = InWater(this, &loc.p2);
    } else {
        loc.p2.y -= range;
        dir = 0;
        endIn = InWater(this, &loc.p2);
    }
    int bracketed = 0;
    if ((dir != 0 && endIn == 0) || (dir == 0 && endIn != 0))
        bracketed = 1;

    loc.mid = m_position;
    if (bracketed != 0) {
        float half = 0.5f;
        int done = 0;
        do {
            float diff = loc.p1.y - loc.p2.y;
            float absDiff = (diff < 0.0f) ? -diff : diff;
            if (absDiff < accuracy) {
                done = 1;
            } else {
                loc.mid.y = diff * half + loc.p2.y;
                if (dir != 0) {
                    if (InWater(this, &loc.mid) != 0) {
                        loc.p1 = loc.mid;
                    } else {
                        loc.p2 = loc.mid;
                    }
                } else {
                    if (InWater(this, &loc.mid) != 0) {
                        loc.p2 = loc.mid;
                    } else {
                        loc.p1 = loc.mid;
                    }
                }
            }
        } while (done == 0);

        outHeight = loc.p1.y;
        found = 1;
    }

    return found;
}
struct PosFrame {
    vector3 pos;
};

// 0x80184420 (316 bytes)
void CPlayerObject::SnapToNearbyGround() {
    float radius = 0.0f;

    CCollision collision;
    CCollision* col = &collision;
    vector3 direction;
    vector3* pDir = &direction;
    direction.x = radius;
    pDir->y = -1.5f;
    pDir->z = radius;

    PosFrame posFrame;

    CLevel* level = m_level;
    if (level->FindClosestBlockingCollisionFromSphere(*col, this, 3, m_position, *pDir, radius) != 0) {
        posFrame.pos = col->m_contact.m_touchPoint;
        const float* pA = &vPLAYER_COLL_SPHERE_FEET_POS.y;
        float a = *pA;
        if (a < radius) {
            a = -a;
        }
        posFrame.pos.y += a + fPLAYER_COLL_SPHERE_FEET_RADIUS;

        SetPosition(posFrame.pos);

        m_ground = *col;
        m_groundCollision = &m_ground;
        unknown2124 = 1;
    }
}

// 0x8018455C (200 bytes)
void CPlayerObject::ManageSinkingIntoGroundState() {
    CCollisionPart* part = m_collision.Get()->m_parts.m_first[0];
    float height = part->m_info.m_position.y;

    bool damaged = false;
    if (unknown2124 != 0) {
        const CCollision::CFace* carrier = m_ground.m_face;
        if (carrier != 0 && (carrier->m_flags & 0x80) != 0) {
            damaged = true;
        }
    }

    if (damaged) {
        if (height < -0.05f) {
            float blended;
            FloatBlend__FffRffi(height, -0.05f, blended, 0.08f, 1);
            part->m_info.m_position.y = blended;
        }
    } else if (height > vPLAYER_COLL_SPHERE_FEET_POS.y) {
        part->m_info.m_position = vPLAYER_COLL_SPHERE_FEET_POS;
    }
}

// 0x80184624 (424 bytes)
void CPlayerObject::DiveFromWaterSurface() {
    SetMode(66);

    radian3 rot = m_rotation.Angles();
    rot.x = -1.3962634f;
    SetRotations(rot);

    CBasicPhysics* physics = m_physics;
    physics->m_force += ForwardInWorld() * m_parameters.m_swim.fMaxUnderwaterSwimForce;

    vector3 vec = ForwardInWorld();
    float targetLen = 5.0f;
    float len = x_sqrt__Ff(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
    float zero = 0.0f;
    if (len > zero)
        len = targetLen / len;
    else
        len = zero;
    vec.x *= len;
    vec.y *= len;
    vec.z *= len;
    if (m_physics == 0)
        AddPhysics();
    int* dst = reinterpret_cast<int*>(&m_physics->m_velocity);
    int vx = *(int*)&vec.x;
    int vy = *(int*)&vec.y;
    int vz = *(int*)&vec.z;
    dst[0] = vx;
    dst[1] = vy;
    dst[2] = vz;
}
typedef void (*ActionHandler)(CPlayerObject*);
extern "C" void InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(CPlayerObject*, int action, ActionHandler handler, CPlayerObject* owner, int);
static inline void Zero(vector3& v) { v.Set(0.0f, 0.0f, 0.0f); }
static inline void SetHandPositionSlot(CPlayerClimb* climb, int slot) {
    climb->m_handPositionSlot = slot;
    climb->InitializeClimbAnimationHandPositionsSlotsForIK();
}

// 0x801847CC (956 bytes)
void CPlayerObject::InitializeBoneOverrides() {
    m_climb.Setup(this);
    m_interests.m_isActive = 1;
    AddPublicSetting(static_cast<CActor::PublicSettingType>(0x2000000));
    m_hasAutoTarget = 0;
    m_autoTarget = vector3(0.0f, 0.0f, 0.0f);

    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 4, reinterpret_cast<ActionHandler>(&CPlayerObject::HeadTrackCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 3, reinterpret_cast<ActionHandler>(&CPlayerObject::HeadTrackCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 2, reinterpret_cast<ActionHandler>(&CPlayerObject::HeadTrackCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 9, reinterpret_cast<ActionHandler>(&CPlayerObject::IdentityBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 10, reinterpret_cast<ActionHandler>(&CPlayerObject::IdentityBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 29, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingLeftHandBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 30, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingLeftHandBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 31, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingLeftHandBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 32, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingLeftHandBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 16, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingRightHandBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 17, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingRightHandBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 18, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingRightHandBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 19, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingRightHandBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 49, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingLegsBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 45, reinterpret_cast<ActionHandler>(&CPlayerObject::ClimbingLegsBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 51, reinterpret_cast<ActionHandler>(&CPlayerObject::FootTrackingBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 47, reinterpret_cast<ActionHandler>(&CPlayerObject::FootTrackingBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 0, reinterpret_cast<ActionHandler>(&CPlayerObject::LeaningRootBoneCallBack), this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 1, reinterpret_cast<ActionHandler>(&CPlayerObject::LeaningSpineBoneCallBack), this, 0);

    for (int i = 0; i < 4; i++) {
        Zero(m_bones[i].m_angles);
    }
    m_bones[0].m_max.x = x_ModAngle2__Ff(1.3962634f);
    m_bones[0].m_max.y = x_ModAngle2__Ff(1.0471976f);
    m_bones[0].m_min.x = x_ModAngle2__Ff(-0.5235988f);
    m_bones[0].m_min.y = x_ModAngle2__Ff(-1.0471976f);
    m_bones[1].m_max.Set(1.2217305f, 0.5235988f, 0.0f);
    m_bones[1].m_min.Set(-0.87266463f, -0.5235988f, 0.0f);
    m_bones[2].m_max.Set(1.0471976f, 0.5235988f, 0.0f);
    m_bones[2].m_min.Set(-0.6981317f, -0.5235988f, 0.0f);
    m_bones[3].m_max.Set(0.34906584f, 0.5235988f, 0.0f);
    m_bones[3].m_min.Set(-0.34906584f, -0.5235988f, 0.0f);

    SetHandPositionSlot(&m_climb, 5);
    unknown14424.Set(0.0f, 1.0f, 0.0f);
    unknown14436 = 0.0f;
    unknown14440 = 0.0f;
    Zero(unknown14444);
    unknown14456 = 0.0f;
}
extern "C" void ActivateOverrideBone__6CActorCFi(void* player, int action);
extern "C" void DeactivateOverrideBone__6CActorCFi(void* player, int action);

// 0x80184B88 (288 bytes)
void CPlayerObject::UpdateHeadTracking(float) {
    ActivateOverrideBone__6CActorCFi(this, 4);
    ActivateOverrideBone__6CActorCFi(this, 3);

    int type = 0;
    CActorMode* p144 = m_mode.Get();
    if (p144 != 0) {
        type = p144->m_current;
    }
    if (type == 0x1A) {
        ActivateOverrideBone__6CActorCFi(this, 2);
    } else {
        DeactivateOverrideBone__6CActorCFi(this, 2);
    }

    if (DetailsOf(this) && HasFlags(DetailsOf(this), 8) && m_interests.m_isActive != 0 && ::HasSetting(this, 0x2000000)) {
        ActivateOverrideBone__6CActorCFi(this, 9);
        ActivateOverrideBone__6CActorCFi(this, 0xA);
        return;
    }
    DeactivateOverrideBone__6CActorCFi(this, 9);
    DeactivateOverrideBone__6CActorCFi(this, 0xA);
}
extern "C" void SetMatrix__10quaternionFRC7matrix4(quaternion*, const matrix4&);
static inline void BuildMatrix(const quaternion& Q, matrix4& M) {
    float tx  = 2.0f * Q.x;
    float ty  = 2.0f * Q.y;
    float tz  = 2.0f * Q.z;
    float twx = tx * Q.w;
    float twy = ty * Q.w;
    float twz = tz * Q.w;
    float txx = tx * Q.x;
    float txy = ty * Q.x;
    float txz = tz * Q.x;
    float tyy = ty * Q.y;
    float tyz = tz * Q.y;
    float tzz = tz * Q.z;
    M.M[0][0] = 1.0f - (tyy + tzz);
    M.M[1][0] = txy - twz;
    M.M[2][0] = txz + twy;
    M.M[0][1] = txy + twz;
    M.M[1][1] = 1.0f - (txx + tzz);
    M.M[2][1] = tyz - twx;
    M.M[0][2] = txz - twy;
    M.M[1][2] = tyz + twx;
    M.M[2][2] = 1.0f - (txx + tyy);
    M.M[3][0] = M.M[3][1] = M.M[3][2] =
    M.M[0][3] = M.M[1][3] = M.M[2][3] = 0.0f;
    M.M[3][3] = 1.0f;
}
static inline quaternion BlendSpherical(const quaternion& Qa, const quaternion& Qb, float T) {
    quaternion Q;
    quaternion QT0;
    quaternion QT1;
    float Cs, Sn;
    float Angle, InvSn, TAngle;
    float C0, C1;
    QT0 = Qa;
    QT1 = Qb;
    Cs = (QT0.x * QT1.x) + (QT0.y * QT1.y) + (QT0.z * QT1.z) + (QT0.w * QT1.w);
    if (Cs <= 0.0f) {
        QT1.x = -QT1.x;
        QT1.y = -QT1.y;
        QT1.z = -QT1.z;
        QT1.w = -QT1.w;
        Cs = (QT0.x * QT1.x) + (QT0.y * QT1.y) + (QT0.z * QT1.z) + (QT0.w * QT1.w);
    }
    Sn = 1.0f - Cs * Cs;
    if (Sn < 0.0f) Sn = -Sn;
    Sn = x_sqrt__Ff(Sn);
    if ((Sn < 1e-3) && (Sn > -1e-3)) {
        return QT0;
    }
    Angle  = x_atan2__Fff(Sn, Cs);
    InvSn  = 1.0f / Sn;
    TAngle = T * Angle;
    C0 = x_sin__Ff(Angle - TAngle) * InvSn;
    C1 = x_sin__Ff(TAngle) * InvSn;
    Q.x = C0 * QT0.x + C1 * QT1.x;
    Q.y = C0 * QT0.y + C1 * QT1.y;
    Q.z = C0 * QT0.z + C1 * QT1.z;
    Q.w = C0 * QT0.w + C1 * QT1.w;
    return Q;
}
static inline void ClearTranslation(matrix4& m) {
    m.M[3][0] = 0.0f;
    m.M[3][1] = 0.0f;
    m.M[3][2] = 0.0f;
}
static inline CInterestManager& InterestsOf(CPlayerObject* player) { return player->m_interests; }
struct CRotationOf : quaternion {
    CRotationOf(const matrix4& m) { SetMatrix__10quaternionFRC7matrix4(this, m); }
};

// 0x80184CA8 (4444 bytes)
const matrix4* CPlayerObject::HeadTrackCallBack(const matrix4* parent, const matrix4* local, const vector3&, int bone, void* object) {
    const float blendSpeed = 0.045f;
    const float turnRate = 0.04f;
    const float eyeHeight = 0.3f;
    CPlayerObject* self = static_cast<CPlayerObject*>(object);
    bool isTracking = DetailsOf(self) && HasFlags(DetailsOf(self), 8) && self->m_interests.m_isActive && ::HasSetting(self, 0x2000000)
                      && InterestsOf(self).m_hasLookAt;
    if (!isTracking) {
        if (self->m_interests.m_blend > 0.0f) {
            self->m_interests.m_blend -= blendSpeed;
        }
    } else {
        if (self->m_interests.m_blend < 1.0f) {
            self->m_interests.m_blend += blendSpeed;
        }
    }
    vector3 target;
    vector3 eye = self->m_position;
    eye.y += eyeHeight;
    if (InterestsOf(self).m_hasLookAt) {
        target = InterestsOf(self).m_lookAt;
    } else {
        target = eye + WorldMatrix(self).TransformNoTranslate(vector3(0.0f, 0.0f, -1.0f));
    }
    CBoneOverride* turned = 0;
    switch (bone) {
    case 2:
        turned = &self->m_bones[2];
        break;
    case 3:
        turned = &self->m_bones[1];
        break;
    case 4:
        turned = &self->m_bones[0];
        break;
    }
    vector3 offset = target - self->m_position;
    radian3 aim;
    float distance = x_sqrt__Ff(offset.x * offset.x + offset.z * offset.z);
    aim.x = -x_atan2__Fff(offset.y, distance);
    aim.y = x_atan2__Fff(offset.x, offset.z);
    vector3 low = turned->m_min;
    vector3 high = turned->m_max;
    {
        radian3 rotations = RotationsOf(self);
        aim.y = aim.y - rotations.y + 3.1415927f;
        aim.x -= rotations.x;
        aim.z -= rotations.z;
    }
    aim.y = x_ModAngle2__Ff(aim.y);
    turned->m_angles.x += x_MinAngleDiff__Fff(aim.x, turned->m_angles.x) * turnRate;
    turned->m_angles.y += x_MinAngleDiff__Fff(aim.y, turned->m_angles.y) * turnRate;
    turned->m_angles.x = x_ModAngle2__Ff(turned->m_angles.x);
    turned->m_angles.y = x_ModAngle2__Ff(turned->m_angles.y);
    aim.x = Clamp(turned->m_angles.x, low.x, high.x);
    aim.y = Clamp(turned->m_angles.y, low.y, high.y);
    radian3 angles(3.1415927f - aim.x, aim.y, 1.5707964f);
    quaternion goal(angles);
    matrix4 world = *parent;
    ClearTranslation(world);
    matrix4 inverse = world;
    inverse.Invert();
    matrix4 current;
    current = MultiplyAffine(world, *local);
    CRotationOf now(current);
    float blend = 1.0f - x_cos__Ff(self->m_interests.m_blend * 1.5707964f);
    quaternion next;
    next = BlendSpherical(now, goal, blend);
    BuildMatrix(next, current);
    current = MultiplyAffine(inverse, current);
    self->m_boneMatrix = current;
    return &self->m_boneMatrix;
}

// 0x80185E04 (1092 bytes)
const matrix4* CPlayerObject::IdentityBoneCallBack(const matrix4*, const matrix4*, const vector3&, int bone, void* data) {
    CPlayerObject* player = static_cast<CPlayerObject*>(data);
    matrix4 m1;
    matrix4 m2;
    player->m_geometry->GetBindMatrix(bone, m1);
    player->m_geometry->GetBindMatrix(4, m2);
    m1.ClearTranslation();
    m2.ClearTranslation();
    m2.InvertSRT();
    m1 = MultiplyAffine(m2, m1);
    return &(player->m_boneMatrix = m1);
}

// 0x80186248 (692 bytes)
const matrix4* CPlayerObject::ClimbingRightHandBoneCallBack(const matrix4* a, const matrix4* b, const vector3& c, int e, void* data) {
    CPlayerObject* player = static_cast<CPlayerObject*>(data);
    if (player->m_hasAutoTarget != 0) {
        return player->ActualArmTrackEnemyCallBack(a, b, c, e, static_cast<ePlayerCurrentlyMovingHand>(1));
    } else {
        matrix4 m = MultiplyAffine(player->m_objectToWorld, *a);
        m.AddTranslate(player->m_objectToWorld.RotateVector(vector3(0.0f, player->m_height, 0.0f)));
        CActorMode* mode = player->m_mode.Get();
        int type = mode ? mode->m_current : 0;
        if (type == 52) {
            return &(player->m_boneMatrix = *b);
        } else {
            return player->m_climb.ClimbingArmIKResolve(&m, e, static_cast<ePlayerCurrentlyMovingHand>(1));
        }
    }
}

// 0x801864FC (692 bytes)
const matrix4* CPlayerObject::ClimbingLeftHandBoneCallBack(const matrix4* a, const matrix4* b, const vector3& c, int e, void* data) {
    CPlayerObject* player = static_cast<CPlayerObject*>(data);
    if (player->m_hasAutoTarget != 0) {
        return player->ActualArmTrackEnemyCallBack(a, b, c, e, static_cast<ePlayerCurrentlyMovingHand>(0));
    } else {
        matrix4 m = MultiplyAffine(player->m_objectToWorld, *a);
        m.AddTranslate(player->m_objectToWorld.RotateVector(vector3(0.0f, player->m_height, 0.0f)));
        CActorMode* mode = player->m_mode.Get();
        int type = mode ? mode->m_current : 0;
        if (type == 53) {
            return &(player->m_boneMatrix = *b);
        } else {
            return player->m_climb.ClimbingArmIKResolve(&m, e, static_cast<ePlayerCurrentlyMovingHand>(0));
        }
    }
}
extern "C" matrix4 __ml__FRC7matrix4RC7matrix4(const matrix4&, const matrix4&);
static inline void SetRotation(matrix4& m, const radian3& R) {
        float sx, cx;
        float sy, cy;
        float sz, cz;
        float sxsz;
        float sxcz;

        x_sincos__FfRfRf(R.x, sx, cx);
        x_sincos__FfRfRf(R.y, sy, cy);
        x_sincos__FfRfRf(R.z, sz, cz);
        sxsz = sx * sz;
        sxcz = sx * cz;

        m.M[0][0] = cy * cz + sy * sxsz;
        m.M[0][1] = cx * sz;
        m.M[0][2] = cy * sxsz - sy * cz;

        m.M[1][0] = sy * sxcz - sz * cy;
        m.M[1][1] = cx * cz;
        m.M[1][2] = sy * sz + sxcz * cy;

        m.M[2][0] = cx * sy;
        m.M[2][1] = -sx;
        m.M[2][2] = cx * cy;

        m.M[3][0] = m.M[3][1] = m.M[3][2] = 0.0f;
        m.M[0][3] = m.M[1][3] = m.M[2][3] = 0.0f;
        m.M[3][3] = 1.0f;
    }
static inline void PreTransform(matrix4& m, const matrix4& by) { m = __ml__FRC7matrix4RC7matrix4(by, m); }
static inline void Rotate(matrix4& m, const radian3& angles) {
    matrix4 rotation;
    SetRotation(rotation, angles);
    m = __ml__FRC7matrix4RC7matrix4(rotation, m);
}

// 0x801867B0 (2768 bytes)
const matrix4* CPlayerObject::ActualArmTrackEnemyCallBack(const matrix4* local, const matrix4* parent, const vector3& offset, int, ePlayerCurrentlyMovingHand hand) {
    bool isLeft = (hand == 1);
    if (isLeft) {
        m_boneMatrix = *parent;
        return &m_boneMatrix;
    }

    matrix4 arm = MultiplyAffine(m_objectToWorld, *local);
    arm.AddTranslate(m_objectToWorld.TransformNoTranslate(vector3(0.0f, m_height, 0.0f)));

    matrix4 world = *parent;
    world.AddTranslate(offset);
    PreTransform(world, arm);

    vector3 pos = world.GetTranslation();
    vector3 delta = m_autoTarget - pos;
    radian3 aim;
    float dist = x_sqrt__Ff(delta.x * delta.x + delta.z * delta.z);
    aim.x = -x_atan2__Fff(delta.y, dist);
    aim.y = x_atan2__Fff(delta.x, delta.z);

    world.ClearTranslation();
    bool inverted = world.InvertSRT();

    aim.z = aim.x;
    aim.x = 3.1415927f;
    aim.y -= 1.5707964f;
    matrix4 rot;
    rot.Identity();
    Rotate(rot, aim);

    m_boneMatrix = *parent;
    m_boneMatrix = MultiplyAffine(m_boneMatrix, world);
    m_boneMatrix = MultiplyAffine(m_boneMatrix, rot);
    return &m_boneMatrix;
}
static inline void RotateY(matrix4& m, float angle) {
    matrix4 T;
    float S, C;
    if (angle == 0.0f) return;
    x_sincos__FfRfRf(angle, S, C);
    T.Identity();
    T.M[0][0] = C;
    T.M[2][0] = S;
    T.M[0][2] = -S;
    T.M[2][2] = C;
    m = __ml__FRC7matrix4RC7matrix4(T, m);
}

// 0x80187280 (1440 bytes)
const matrix4* CPlayerObject::ClimbingLegsBoneCallBack(const matrix4*, const matrix4* b, const vector3&, int, void* data) {
    CPlayerObject* player = static_cast<CPlayerObject*>(data);
    const float radius = 0.2f;
    const float reach = 0.7f;
    CCollision col;
    player->m_boneMatrix.Identity();
    vector3 v1(0.0f, -0.3f, reach);
    vector3 v2(0.0f, 0.0f, -0.7f);
    v1 = WorldMatrix(player).TransformNoTranslate(v1);
    v2 = WorldMatrix(player).TransformNoTranslate(v2);
    const vector3& pos = player->m_position;
    vector3 p = pos + v1;
    if (player->m_level->FindClosestBlockingCollisionFromSphere(col, player, 3, p, v2, radius)) {
        vector3 src = SourcePosition__10CCollisionCFv(&col);
        vector3 delta = src - p;
        float dist = x_sqrt__Ff(delta.LengthSquared());
        RotateY(player->m_boneMatrix, (reach - dist) * 100.0f * 0.017453292f);
    }
    player->m_boneMatrix = MultiplyAffine(*b, player->m_boneMatrix);
    return &player->m_boneMatrix;
}
static inline void MoveTo(CPlayerObject* self, vector3 position) { self->MovePlayerWhileShimmyingOrClimbing(position, fPLAYER_CLIMB_MOVE_TEST_WALL_CLEARANCE); }

// 0x80187820 (364 bytes)
void CPlayerObject::ClimbIdleAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->CheckForDropFromWall()) return;

    vector3 input;
    vector3* p = &input;
    float zero = 0.0f;
    input.x = zero;
    p->y = zero;
    p->z = zero;
    CPlayerClimb* part = &self->m_climb;
    if (part->DoClimbingLeap() == 1) return;
    CActorMode* mode = self->m_mode.Get();
    float time, tmp;
    if (mode) {
        tmp = mode->m_time;
        time = tmp;
    } else {
        time = zero;
    }
    tmp = 0.25f;
    if (time < tmp) return;

    vector3 dir;
    if (self->m_movingHand == 2) {
        dir = input;
        float z = 0.0f;
        int state;
        if (dir.x == z) {
            if (self->unknown2552) {
                state = 0;
                self->m_movingHand = state;
                goto done;
            } else if (dir.y > z) {
                goto positive;
            } else {
                state = self->unknown2548;
                self->m_movingHand = state;
                goto done;
            }
        } else if (dir.y == z) {
            state = 0;
            if (!(dir.x < z)) state = 1;
            self->m_movingHand = state;
            goto done;
        } else if (dir.y < z) {
            state = self->unknown2548;
            self->m_movingHand = state;
            goto done;
        } else {
        positive:
            state = self->unknown2544;
        }
        self->m_movingHand = state;
    done:
        ;
    }

    part->SetClimbingMode();
    MoveTo(self, self->GetPositionBetweenClimbers());
    self->OrientPlayerOnCliff();
}
static inline float HeightOf(CWallClimber* climber) { return climber->Position().y; }

// 0x8018798C (236 bytes)
void CPlayerObject::ClimbSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_UP;
    CPlayerClimb& climb = self->m_climb;
    CWallClimber** climbers = &self->m_leftClimber;
    self->CommonClimbSetup();
    climb.m_handPositionSlot = climb.GetClimbHandPosSlotFromMode(static_cast<eMascotAIMode>(42));
    if (HeightOf(climbers[0]) > HeightOf(climbers[1])) {
        self->Mesh()->SetCurrentAnimationTime(0.6f);
    } else {
        self->Mesh()->SetCurrentAnimationTime(0.1f);
    }
}
static inline void RotateYaw(CActor* actor, float angle) {
    actor->m_oldParts |= 2;
    actor->m_rotation.EditAngles().y += angle;
}
static inline void TurnAround(CPlayerObject* self) {
    self->m_oldParts |= 2;
    self->m_rotation.EditAngles().y += 3.14159265f;
}
static inline void ChooseHand(CPlayerObject* self, vector3 move) {
    if (move.x == 0.0f) {
        if (self->unknown2552)
            self->m_movingHand = 0;
        else if (move.y > 0.0f)
            self->m_movingHand = self->unknown2544;
        else
            self->m_movingHand = self->unknown2548;
    } else if (move.y == 0.0f) {
        if (move.x < 0.0f)
            self->m_movingHand = 0;
        else
            self->m_movingHand = 1;
    } else if (move.y < 0.0f) {
        self->m_movingHand = self->unknown2548;
    } else {
        self->m_movingHand = self->unknown2544;
    }
}
static inline CWallClimber*& ClimberOf(CPlayerObject* self) {
    CWallClimber** hands = &self->m_leftClimber;
    return hands[self->m_movingHand];
}
static inline void Hang(CPlayerObject* self) { self->SetPosition(GetPositionBetweenGrabbers__13CPlayerObjectFv(self)); }
static inline int MovesToGrip(CPlayerObject* self) {
    vector3 place = self->GetPositionBetweenClimbers();
    return self->MovePlayerWhileShimmyingOrClimbing(place, fPLAYER_CLIMB_MOVE_TEST_WALL_CLEARANCE);
}

// 0x80187A78 (1980 bytes)
void CPlayerObject::CommonClimbAdvance(vector3& move) {
    if (m_climb.CheckHandsAreNotTooFarApartReleaseIfTheyAre() || m_climb.DoClimbingLeap() == 1)
        return;
    if (ModeTime(this) < 0.25f)
        return;
    if (CheckForDropFromWall())
        return;
    if (m_movingHand == 2)
        ChooseHand(this, move);
    CPlayerClimb* climb = &m_climb;
    if (climb->CanIGrabAWall()) {
        TurnAround(this);
        SetMode(52);
        unknown3616 = 1;
        return;
    }
    GetClimbState();
    CWallClimber saved = *ClimberOf(this);
    if (move.x != 0.0f || move.y != 0.0f) {
        climb->LimitArmMovement(move);
        vector3 shoulder = reinterpret_cast<vector3*>(&m_climb)[m_movingHand];
        int isHolding;
        int tries = 0;
        do {
            isHolding = MoveActiveHandClimbing(move);
            vector3 hand = ClimberOf(this)->Position();
            vector3 reach = hand - shoulder;
            float distance = reach.Length();
            if (isHolding == 1 && distance < 0.7f)
                break;
            *ClimberOf(this) = saved;
            tries++;
            move *= 0.5f;
        } while (tries <= 2);
        if (move.Length() < 0.01f)
            isHolding = 0;
        int isHanging = 0;
        unknown2568 = ClimberOf(this)->Position();
        GetTrue2DDistanceBetweenHandsIntoClimbState();
        if (!isHolding) {
            bool collides = IsCollidable(this);
            SetCollides(0);
            if (m_grabDelay > 0.0f || !GrabTest__12CShimmyProbeFv(&m_grip)) {
                isHanging = 0;
            } else {
                CCollision unusedCollision;
                SetCollides(1);
                OrientPlayerOnLedge__13CPlayerObjectFv(this);
                Hang(this);
                SetCollides(1);
                SetToZero(PhysicsOf(this)->m_velocity);
                SetToZero(m_movement);
                SetMode(38);
                unknown2832 = 1;
                unknown2836 = 1;
                isHanging = 1;
            }
            SetCollides(collides);
        }
        if (!isHanging) {
            OrientPlayerOnCliff();
            if (JinxCanStandHere(0.0f)) {
                RotateYaw(this, 3.14159265f);
                SetMode(1);
                return;
            }
            if (!MovesToGrip(this))
                *ClimberOf(this) = saved;
        }
    }
}

// 0x80188234 (208 bytes)
int CPlayerObject::JinxCanStandHere(float f) {

    const float radius = 0.05f;
    float a = f;
    CCollision collision;
    CCollision* col = &collision;
    vector3 origin = m_position;
    vector3 direction;
    const float reach = -0.9f;

    if (a < 0.0f)
        a = -a;

    vector3* pd = &direction;
    direction.x = 0.0f;
    direction.y = reach - a;
    pd->z = 0.0f;

    CLevel* level = m_level;
    if (level->FindClosestBlockingCollisionFromSphere(*col, this, 3, origin, *pd, radius)
        && col->m_material)
        return IsCollisionClimbable(*col) == 0;

    return false;
}

// 0x80188304 (356 bytes)
void CPlayerObject::LedgeShimmyRightAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 step;
    vector3* move = &step;
    const float reach = 1.1f;
    float zero = 0.0f;
    step.x = zero;
    move->y = zero;
    int hand0 = self->m_movingHand;
    move->z = zero;
    CPlayerClimb& climb = self->m_climb;
    if (climb.GetRelativeHandPositionForAnim(*move, static_cast<ePlayerCurrentlyMovingHand>(hand0)) && climb.IsClimbingHandStarted(static_cast<ePlayerCurrentlyMovingHand>(self->m_movingHand))) {
        float scale = reach;
        step.x *= scale;
        move->y *= scale;
        move->z *= scale;
        vector3 hand = climb.GetClimbingHandPosition(static_cast<ePlayerCurrentlyMovingHand>(self->m_movingHand));
        vector3 position = self->m_position;
        hand.y = zero;
        position.y = zero;
        vector3 way;
        way.x = hand.x - position.x;
        way.y = zero;
        way.z = hand.z - position.z;
        float distance = x_sqrt__Ff(way.x * way.x + zero + way.z * way.z);
        float across;
        if (self->m_movingHand == 0) {
            across = -step.x - distance;
            if (across > zero) across = zero;
            across = -across;
        } else {
            across = step.x - distance;
            if (across < zero) across = zero;
        }
        step.x = across;
        move->y = zero;
        move->z = zero;
    }
    self->LedgeShimmyCommonAdvance(step);
}

// 0x80188468 (356 bytes)
void CPlayerObject::LedgeShimmyLeftAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 step;
    vector3* move = &step;
    const float reach = 1.1f;
    float zero = 0.0f;
    step.x = zero;
    move->y = zero;
    int hand0 = self->m_movingHand;
    move->z = zero;
    CPlayerClimb& climb = self->m_climb;
    if (climb.GetRelativeHandPositionForAnim(*move, static_cast<ePlayerCurrentlyMovingHand>(hand0)) && climb.IsClimbingHandStarted(static_cast<ePlayerCurrentlyMovingHand>(self->m_movingHand))) {
        float scale = reach;
        step.x *= scale;
        move->y *= scale;
        move->z *= scale;
        vector3 hand = climb.GetClimbingHandPosition(static_cast<ePlayerCurrentlyMovingHand>(self->m_movingHand));
        vector3 position = self->m_position;
        hand.y = zero;
        position.y = zero;
        vector3 way;
        way.x = hand.x - position.x;
        way.y = zero;
        way.z = hand.z - position.z;
        float distance = x_sqrt__Ff(way.x * way.x + zero + way.z * way.z);
        float across;
        if (self->m_movingHand == 0) {
            across = -step.x - distance;
            if (across < zero) across = zero;
            across = -across;
        } else {
            across = step.x - distance;
            if (across > zero) across = zero;
        }
        step.x = across;
        move->y = zero;
        move->z = zero;
    }
    self->LedgeShimmyCommonAdvance(step);
}
extern "C" void Move__12CShimmyProbeFif(void* sub, int idx, float val);
extern "C" void PositionPlayerOnLedge__13CPlayerObjectFv(CPlayerObject* self);

// 0x801885CC (424 bytes)
void CPlayerObject::LedgeShimmyCommonAdvance(vector3& arg) {
    if (m_climb.CheckHandsAreNotTooFarApartReleaseIfTheyAre() != 0)
        return;

    float zero = 0.0f;
    float stickX = m_stickX;
    if (stickX < zero)
        stickX = -stickX;

    if (stickX < 0.5f) {
        SetMode(38);
        return;
    }

    float val = arg.x;
    float absVal = (val < zero) ? -val : val;
    if (absVal < 0.01f)
        return;

    CTwoActorGrip* sub = &m_grip;
    Move__12CShimmyProbeFif(sub, m_movingHand, val);

    if (JinxCanStandHere(zero) == 0) {
        int ok = 1;
        if (Validate__12CShimmyProbeFv(sub) == 0) ok = 0;
        if (ok) {
            PositionPlayerOnLedge__13CPlayerObjectFv(this);
            OrientPlayerOnLedge__13CPlayerObjectFv(this);
        }
        int ok2 = ok;
        if (ok2)
            return;
    }

    SetMode(30);

    vector3 v = ForwardInWorld();
    vector3* pv = &v;
    v.x = -v.x * m_parameters.m_slow.unknown1076.x;
    v.y = m_parameters.m_slow.unknown1076.y;
    v.z = -v.z * m_parameters.m_slow.unknown1076.z;

    if (m_physics == 0)
        AddPhysics();
    m_physics->m_velocity = *pv;
}
extern "C" void SetPublicSettings__6CActorFUi(void*, unsigned int);

// 0x80188774 (156 bytes)
void CPlayerObject::LedgeShimmyExit(CActor& actor) {
    CPlayerObject* object = static_cast<CPlayerObject*>(&actor);

    object->unknown2664 = 0;
    object->m_movingHand = 2;
    SetPublicSettings__6CActorFUi(object, object->m_settings | 0x1C);

    CPlayerClimb* gauge = &object->m_climb;
    gauge->m_isClimbing = 0;
    float level = fPLAYER_COLL_SPHERE_HEAD_RADIUS;

    CCollisionGeometry* limb = object->m_collision.Get();
    CCollisionPart** table = limb->m_parts.m_first;
    CCollisionPart* sub = table[2];
    sub->SetRadius(level);

    object->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
}
static inline bool HasGrip(CPlayerObject* self) {
    bool holding = true;
    if (!Validate__12CShimmyProbeFv(&self->m_grip)) {
        holding = false;
    }
    return holding;
}
static inline bool UpdateGrip(CPlayerObject* self) {
    bool holding = HasGrip(self);
    if (holding) {
        PositionPlayerOnLedge__13CPlayerObjectFv(self);
        OrientPlayerOnLedge__13CPlayerObjectFv(self);
    }
    return holding;
}

// 0x80188810 (740 bytes)
void CPlayerObject::LedgeHangAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_climb.CheckHandsAreNotTooFarApartReleaseIfTheyAre() || ModeTime(self) < 0.25f) {
        return;
    }
    if (self->Mesh()->GetAnimReachedEnd()) {
        self->PlayAnyModeAnimationFrom(38);
    }
    if (self->JinxCanStandHere(0.0f) || !UpdateGrip(self)) {
        self->SetMode(30);
        vector3 velocity = self->ForwardInWorld();
        velocity.x = -velocity.x * self->m_parameters.m_slow.unknown1076.x;
        velocity.y = self->m_parameters.m_slow.unknown1076.y;
        velocity.z = -velocity.z * self->m_parameters.m_slow.unknown1076.z;
        SetVelocity(self, velocity);
        return;
    }
    if (Abs(self->m_stickX) >= 0.5f) {
        if (self->m_stickX < 0.0f) {
            self->unknown2664 = 1;
            self->SetMode(39);
        } else {
            self->unknown2664 = 2;
            self->SetMode(40);
        }
    }
    if (self->m_stickY > 0.5f) {
        vector3 start = PositionOf(self);
        vector3 direction = self->WorldDirection(vector3(0.0f, 0.0f, -0.5f));
        CCollision hit;
        if (self->m_level->FindClosestBlockingCollisionFromSphere(hit, self, 3, start, direction, 0.0f) &&
            self->GrabCliff(hit.m_target, hit, 0.0f)) {
            return;
        }
    }
    vector3& velocity = PhysicsOf(self)->m_velocity;
    velocity.x = velocity.y = velocity.z = 0.0f;
}

// 0x80188AF4 (424 bytes)
void CPlayerObject::ClimbDownAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 vel;
    float zero = 0.0f;
    vector3* v = &vel;
    vel.x = zero;
    v->y = fPLAYER_CLIMB_DOWN_VELOCITY;
    v->z = zero;

    if (self->m_physics == 0)
        self->AddPhysics();
    self->m_physics->m_velocity = *v;
    self->m_cliffGrabDelay = 1.0f;

    if (self->CheckForDropFromWall() == 0) {
        if (self->m_stickY < 0.5f) {
            self->m_cliffGrabDelay = zero;
            if (self->AttemptCliffGrab() == 0) {
                self->unknown644 = zero;
                self->Fall(1);
            }
        }

        if (self->LeapFindAndHugWall() == 0) {
            self->unknown644 = 0.0f;
            self->SetMode(30);
        }

        if (self->JinxCanStandHere(0.0f) != 0) {
            self->unknown644 = 0.0f;
            self->m_oldParts |= 2;
            float pi = 3.1415927f;
            self->m_rotation.EditAngles().y += pi;
            self->SetMode(1);
        }
    }
}

// 0x80188C9C (268 bytes)
void CPlayerObject::ClimbLeapAnticipateSetup(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    switch (player->m_climb.m_leapDirection) {
    case 0x40000:
    case 0x50000:
    case 0x60000:
        player->PlayAnyModeAnimationFrom(0xA3);
        break;
    case 0x10000:
    case 0x90000:
        player->PlayAnyModeAnimationFrom(0xA6);
        break;
    case 0x20000:
    case 0xA0000:
        player->PlayAnyModeAnimationFrom(0xA9);
        break;
    case 0x80000:
        player->PlayAnyModeAnimationFrom(0xA3);
        break;
    }
    player->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_UP;
}

// 0x80188DA8 (316 bytes)
void CPlayerObject::ClimbLeapFallSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);

    const vector3* src = &self->m_climb.m_leapVelocity;
    if (self->m_physics == 0) {
        self->AddPhysics();
    }

    CBasicPhysics* physics = self->m_physics;
    vector3* dst = &physics->m_velocity;
    *dst = *src;

    self->unknown14328[0] = 0;
    self->m_climb.m_leapTimer = 0.7f;
    self->unknown14336 = 0.1f;

    switch (self->m_climb.m_leapDirection) {
    case 0x40000:
    case 0x50000:
    case 0x60000:
        self->PlayAnyModeAnimationFrom(164);
        break;
    case 0x10000:
    case 0x90000:
        self->PlayAnyModeAnimationFrom(167);
        break;
    case 0x20000:
    case 0xA0000:
        self->PlayAnyModeAnimationFrom(170);
        break;
    case 0x80000:
        self->PlayAnyModeAnimationFrom(164);
        break;
    }
}
static inline void ZeroXZY(vector3& v, float f) {
    v.x = f;
    v.y = f;
    v.z = f;
}

// 0x80188EE4 (356 bytes)
void CPlayerObject::ClimbLeapCatchSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->m_climb.m_isClimbing = 1;
    if (self->m_physics == 0)
        self->AddPhysics();
    ZeroXZY(*(&self->m_physics->m_velocity), 0.0f);
    self->unknown14328[1] = 0;

    int prevMode = 0;
    CActorMode* pMode = self->m_mode.Get();
    if (pMode != 0)
        prevMode = pMode->m_previous;

    if (prevMode == 48) {
        switch (self->m_climb.m_leapDirection) {
        case 0x10000:
        case 0x90000:
            self->PlayAnyModeAnimationFrom(168);
            break;
        case 0x20000:
        case 0xA0000:
            self->PlayAnyModeAnimationFrom(171);
            break;
        case 0x40000:
        case 0x50000:
        case 0x60000:
        case 0x80000:
            self->PlayAnyModeAnimationFrom(165);
            break;
        }
    } else {
        self->PlayAnyModeAnimationFrom(165);
    }

    self->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_LR;
}
static inline void CallUpdate(CPlayerObject* self, int mode) {
    self->SetMode(mode);
}

// 0x80189048 (328 bytes)
void CPlayerObject::ClimbLeapFallAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->CalculateAirborneMovement(dt, 1);

    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&self->unknown1328, 0) == 0) {
        float zero = 0.0f;
        self->m_cliffGrabDelay = zero;
        if (self->AttemptCliffGrab() == 0) {
            float val = self->m_climb.m_leapTimer;
            if (val <= zero) {
                self->Fall(1);
            } else {
                self->m_climb.m_leapTimer = val - dt;
            }
        }
    }

    if (self->LeapFindAndHugWall() != 0) {
        self->m_climb.m_leapTimer = fPLAYER_CLIMBING_LEAP_FALL_DELAY;
    }

    if (self->JinxCanStandHere(0.0f) != 0) {
        self->m_oldParts |= 2;
        float turn = 3.1415927f;
        self->m_rotation.EditAngles().y += turn;
        CallUpdate(self, 1);
    }
}

// 0x80189190 (348 bytes)
void CPlayerObject::ClimbLeapCatchAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->Mesh()->GetAnimReachedEnd() != 0) {
        self->SetMode(0x2E);
        return;
    }

    if (self->CheckForDropFromWall() != 0)
        return;

    MoveTo(self, self->GetPositionBetweenClimbers());
    self->OrientPlayerOnCliff();

    CActorMode* physics = self->m_mode.Get();
    float physicsValue;
    if (physics != 0)
        physicsValue = physics->m_time;
    else
        physicsValue = 0.0f;

    if (physicsValue > 0.5f) {
        float lateral = self->m_stickY;
        if (lateral < -0.5f) {
            self->SetMode(0x2A);
            return;
        }
        if (lateral > 0.5f) {
            self->SetMode(0x2B);
            return;
        }

        float vertical = self->m_stickX;
        if (vertical < -0.5f) {
            self->SetMode(0x2C);
            return;
        }
        if (vertical > 0.5f) {
            self->SetMode(0x2D);
            return;
        }
    }

    if (self->unknown14328[1] != 0)
        self->m_climb.DoClimbingLeap();
}

// 0x801892EC (732 bytes)
int CPlayerObject::LeapFindAndHugWall() {
    CCollision hit;
    const float radius = 0.2f;
    vector3 v(0.0f, 0.0f, -1.6f);
    v = Rotate(WorldMatrix(this), v);
    vector3 position = PositionOf(this);
    if (m_level->FindClosestBlockingCollisionFromSphere(hit, this, 3, position, v, radius) && IsCollisionClimbable(hit)) {
        vector3 source = SourcePosition__10CCollisionCFv(&hit);
        v = source - position;
        SetVelocity(this, VelocityOf(this) + v * 2.0f);
        radian3& angles = Angles(this);
        vector3 normal = hit.FaceNormal();
        angles.y = x_atan2__Fff(normal.x, normal.z);
        return 1;
    }
    return 0;
}

// 0x801895C8 (160 bytes)
void CPlayerObject::BlendRelativeHandMidpoint() {
    unknown14304[1] = unknown14304[1] + (unknown14304[0] - unknown14304[1]) * fPLAYER_RELATIVE_MIDPOINT_BLEND_RATE;
}

// 0x80189668 (296 bytes)
void CPlayerObject::MonkeyBarForwardSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_MONKEYBAR;
    CPlayerClimb& climb = self->m_climb;
    climb.m_isClimbing = 1;
    SetToZero(PhysicsOf(self)->m_velocity);
    SetToZero(self->m_movement);
    self->m_movingHand = 2;
    climb.m_handPositionSlot = climb.GetClimbHandPosSlotFromMode(static_cast<eMascotAIMode>(51));
    if (self->m_climb.unknown72 == 0) {
        self->m_movingHand = 1;
        self->Mesh()->SetCurrentAnimationTime(0.46666667f);
    } else {
        self->m_movingHand = 0;
        self->Mesh()->SetCurrentAnimationTime(1.1666666f);
    }
    self->m_climb.unknown9804 = fPLAYER_MONKEYBAR_PROBE_LENGTH;
    self->unknown14016 = fPLAYER_MONKEYBAR_PROBE_LENGTH;
}
static inline void Copy(vector3* to, vector3 from) { *to = from; }

// 0x80189790 (252 bytes)
void CPlayerObject::MonkeyBarForwardExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CPlayerClimb& climb = self->m_climb;
    climb.m_isClimbing = 0;
    self->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
    self->m_collision->m_parts.m_first[2]->SetRadius(fPLAYER_COLL_SPHERE_HEAD_RADIUS);
    climb.m_leapDirection = 0x80000;
    Copy(&climb.m_leapVelocity, vector3(0.0f, 0.0f, 0.0f));
    self->m_climb.unknown9804 = fPLAYER_MONKEYBAR_PROBE_LENGTH;
    self->unknown14016 = fPLAYER_MONKEYBAR_PROBE_LENGTH;
    self->unknown3616 = 0;
    self->m_collision->m_parts.m_first[2]->SetRadius(fPLAYER_COLL_SPHERE_HEAD_RADIUS);
}
static inline CActor* Camera(CPlayerObject* player) {
    ActorRef* camera = &player->m_camera;
    if (camera->m_target == 0) {
        camera->Link(ActorCast<&m_dynamic_cast_info__13CJinxedCamera>(player->m_level->Camera(0)));
    }
    return __opP6CActor__Ct8safe_ptr1Z6CActor(&player->m_camera);
}

// 0x8018988C (856 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" void MonkeyBarLook__13CPlayerObjectFf(CPlayerObject* self, float elapsed) {
    if (!self->m_firstPersonIsOff) {
        Look(self, elapsed);
    }
    const float forward = -1.0f;
    if (self->m_lookPitch > 1.4835298f) {
        self->m_lookPitch = 1.4835298f;
    } else if (self->m_lookPitch < -1.3962634f) {
        self->m_lookPitch = -1.3962634f;
    }
    radian3 rotations = Rotations(self);
    rotations.y += self->m_yawStep;
    self->SetRotations(rotations);
    self->m_yawStep = 0.0f;
    vector3 eye(0.0f, 0.0f, forward);
    RotateX(eye, self->m_lookPitch);
    RotateY(eye, rotations.y);
    eye += vPLAYER_COLL_SPHERE_HEAD_POS;
    eye += PositionOf(self);
    if (_g_JinxedGame->unknown304) {
        color color(255, 0, 255, 255);
        CDebugI_PrintToScreen_802269B0(Bruce, "Rot. Ofs: %6.3f", 10.0f, 300.0f, self->m_lookYaw);
    }
    self->UpdateFPCameraPosition();
    self->GetBlendedCamera()->m_flags |= 8;
    self->GetBlendedCamera()->m_flags |= 16;
    if (self->m_firstPersonIsOff) {
        self->unknown3036 = 0;
        static_cast<CJinxedCamera*>(Camera(self))->FirstPersonOff();
    }
}

// 0x80189BE4 (340 bytes)
void CPlayerObject::MonkeyBarIdleExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
    self->m_climb.m_isClimbing = 0;
    self->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
    self->m_collision->m_parts.m_first[2]->SetRadius(fPLAYER_COLL_SPHERE_HEAD_RADIUS);
    self->m_cliffGrabDelay = 0.5f;
    if (self->unknown3036) {
        self->unknown3036 = 0;
        static_cast<CJinxedCamera*>(Camera(self))->FirstPersonOff();
        self->unknown3036 = 0;
    }
}
struct vector2 {
    float x, y;

    vector2(float x_, float y_) : x(x_), y(y_) {}
    float Length() const { return x_sqrt__Ff(x * x + y * y); }
    vector2& operator*=(float s) {
        x *= s;
        y *= s;
        return *this;
    }
    void Normalize() { *this *= 1.0f / Length(); }
};
static inline const CCollision* GroundRecord(const CPlayerObject* player) { return (const CCollision*)&player->m_ground.m_face; }

// 0x80189D38 (1360 bytes)
void CPlayerObject::SlideDownSlope() {
    if (CurrentMode(this) == 86 || CurrentMode(this) == 87) {
        return;
    }
    vector3 normal = GroundRecord(this)->FaceNormal();
    if (normal.x == 0.0f && normal.y == 0.0f) {
        return;
    }
    if (IsCarrying(this)) {
        DropCarriedActor();
    }
    float slope = x_acos__Ff(normal.y) * 57.295776f;
    float speed = (slope - 10.0f) / 60.0f * 5.0f + 1.0f;
    if (slope > 60.0f) {
        slope = 60.0f;
    }
    float downhill = x_atan2__Fff(normal.x, normal.z);
    float turn = x_ModAngle2__Ff(RotationsOf(this).y + 3.1415927f - downhill);
    if (Abs(turn) > 1.5707964f && slope > 5.0f) {
        int mode = ModeOf(this);
        int first = 2; // keeps the two limits as separate signed compares
        if (mode >= first && mode <= 5 && VelocityOf(this).Length() > 2.0f) {
            return;
        }
    }
    vector3 velocity;
    if (slope > 5.0f) {
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = speed;
        RotateY(velocity, downhill);
        if (VelocityOf(this).Length() < velocity.Length()) {
            SetVelocity(this, velocity);
        }
    } else {
        velocity = VelocityOf(this);
        vector2 flat(velocity.x, velocity.z);
        float length = flat.Length();
        if (length < m_parameters.m_slide.fMinSpeed) {
            if (length > 0.01f) {
                flat.Normalize();
                flat *= m_parameters.m_slide.fMinSpeed;
                velocity.x = flat.x;
                velocity.z = flat.y;
            } else {
                velocity.Set(0.0f, 0.0f, -m_parameters.m_slide.fMinSpeed);
                velocity = Rotate(WorldMatrix(this), velocity);
            }
            SetVelocity(this, velocity);
        }
    }
    if (Abs(turn) > 1.5707964f && slope > 5.0f) {
        SetMode(87);
    } else {
        SetMode(86);
    }
}
static inline float GetSpeed(const CPlayerObject* self) {
    const CBasicPhysics* phys = self->m_physics;
    const vector3* v = (phys != 0) ? &phys->m_velocity : &CActor::m_ZeroVector;
    return x_sqrt__Ff(v->x * v->x + v->y * v->y + v->z * v->z);
}

// 0x8018A288 (388 bytes)
void CPlayerObject::SlopeSlideAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    float zero = 0.0f;
    self->unknown644 = zero;

    if (self->unknown2132 == 0) {
        if (self->unknown14416[1] == zero) {
            float limit = (GetSpeed(self) * 0.7f) / 50.0f;
            self->unknown14416[0] = limit;
            if (limit < self->m_parameters.m_slide.unknown1164[1]) {
                self->unknown14416[0] = self->m_parameters.m_slide.unknown1164[1];
            }
        }
        self->unknown14416[1] += dt;
    } else {
        self->unknown14416[1] = zero;
    }

    if (self->unknown14416[1] >= self->unknown14416[0]) {
        if (self->m_blockingTouches == 0) {
            if (self->unknown14460 > self->m_parameters.m_slide.unknown1164[0]) {
                self->SetMode(32);
            }
        } else {
            if (GetSpeed(self) > 2.0f) {
                self->SetMode(89);
            } else {
                self->SetMode(1);
            }
        }
    } else {
        self->SlopeSlideAdvanceNormal(dt);
    }
}
extern "C" const char lbl_8027C38C[] = "Face Angle = %f";
// Nothing reads the others in this build
extern "C" const char lbl_8027C39C[] = "RIGHT LEAN";
extern "C" const char lbl_8027C3A8[] = "LEFT LEAN";
extern "C" const char lbl_8027C3B4[] = "NO LEAN";
extern "C" const char lbl_8027C38C[];
extern "C" char Neil[];
static inline float LengthOf(const vector3* v) { return x_sqrt__Ff(v->x * v->x + v->y * v->y + v->z * v->z); }
static inline void Blend(vector3& v, float scale, const vector3& other, float otherScale) {
    v.x = v.x * scale + other.x * otherScale;
    v.y = v.y * scale + other.y * otherScale;
    v.z = v.z * scale + other.z * otherScale;
}
static inline void PlayAnimationOf(CPlayerObject* player, int mode) {
    if (player->m_animationMode != mode) {
        player->m_animationMode = mode;
        player->PlayAnyModeAnimationFrom(mode);
    }
}

// 0x8018A40C (2984 bytes)
void CPlayerObject::SlopeSlideAdvanceNormal(float time) {
    static float g_NoControlDelay = 0.0f;
    int isBraking = 0;
    g_NoControlDelay -= time;
    if (ModeOf(this) == 87) {
        isBraking = 1;
        g_NoControlDelay = 0.4f;
    }
    vector3 ground(0.0f, 1.0f, 0.0f);
    CCollision collision;
    const float radius = 0.07f;
    vector3 down(0.0f, -1.5f, 0.0f);
    const vector3& position = m_position;
    if (m_level->FindClosestBlockingCollisionFromSphere(collision, this, 3, position, down, radius)) {
        ground = collision.FaceNormal();
        vector3 step(0.0f, collision.m_contact.m_touchPoint.y - position.y, 0.0f);
        Move(step, 0, 0);
    }
    float slope = x_acos__Ff(ground.y);
    CDebugI_PrintToScreen_802269B0(Neil, lbl_8027C38C, 128.0f, 128.0f, slope * 57.295776f);
    CalculateDesiredChangeInYawScreenRelative();
    int isBackwards = Abs(m_yawStep) > 2.3561945f;
    int steps = static_cast<int>(time / 0.017f) + 1;
    for (int i = 0; i < steps; i++) {
        float turn = m_yawStep * m_parameters.m_slide.fSlidingTurnSpeed;
        vector3 velocity = VelocityOf(this);
        float speed = velocity.Length();
        radian3 rotations;
        GetRotations(&rotations);
        vector3 downhill(-ground.z, 0.0f, ground.x);
        float offset = 0.0f;
        if (downhill.Length() > 0.0001f) {
            Normalize(downhill);
            downhill = Cross(downhill, ground);
            Normalize(downhill);
            offset = x_MinAngleDiff__Fff(x_atan2__Fff(downhill.x, downhill.z), rotations.y + turn);
            downhill.x = -downhill.x;
            downhill.y = -downhill.y;
            downhill.z = -downhill.z;
        }
        if (isBraking && Abs(offset) < 0.7853982f) {
            SetMode(86);
        } else if (Abs(offset) > 2.3561945f && VelocityOf(this).Length() < 3.0f) {
            SetMode(87);
            isBraking = 1;
        }
        if (!isBackwards) {
            rotations.y += turn;
        }
        float heading = x_atan2__Fff(velocity.x, velocity.z);
        float difference = x_MinAngleDiff__Fff(heading + 3.1415927f, rotations.y);
        if (g_NoControlDelay <= 0.0f && slope * 57.295776f > 2.0f) {
            rotations.y += difference * m_parameters.m_slide.fSlidingAutoTurnRate;
        }
        float sideways = Abs(difference);
        if (sideways > 1.5707964f) {
            sideways = 1.5707964f - (sideways - 1.5707964f);
        }
        float kept = 1.0f - sideways / (m_parameters.m_slide.fCarvingScaleA * 1.5707964f);
        float carved = sideways / (m_parameters.m_slide.fCarvingScaleB * 1.5707964f);
        if (sideways > 1.5707964f) {
            kept *= kept;
        }
        speed *= carved;
        sideways = 1.0f - sideways / 1.5707964f;
        vector3 carve(0.0f, 0.0f, -speed);
        if (g_NoControlDelay <= 0.0f) {
            carve = Rotate(WorldMatrix(this), carve);
            Blend(velocity, kept, carve, sideways);
            carve *= sideways;
        }
        vector3 push(0.0f, 0.0f, -LengthOf(&m_heading));
        push = Rotate(WorldMatrix(this), push);
        push *= sideways;
        float scale = Abs(offset);
        if (scale > 2.0943952f) {
            scale -= 2.0943952f;
            scale = 1.0f - scale / 1.2217305f;
        } else {
            scale = 1.0f;
        }
        push *= scale;
        velocity += push * m_parameters.m_slide.fSlidingForceScale;
        if (isBackwards) {
            velocity *= m_parameters.m_slide.fBrakingScale;
        }
        velocity += downhill * m_parameters.m_slide.fSlidingSlopeForceScale;
        SetVelocity(this, velocity);
        SetRotations(rotations);
    }
    float bend = m_yawStep * 57.295776f;
    float lean = 0.0f;
    if (bend < lean) {
        bend = -bend;
    }
    lean = bend / 180.0f;
    lean *= 120.0f;
    float speedSquared = VelocityOf(this).LengthSquared();
    if (speedSquared > 100.0f) {
        speedSquared = 100.0f;
    }
    lean *= speedSquared / 100.0f;
    if (lean > 35.0f) {
        lean = 35.0f;
    }
    if (m_yawStep < 0.0f) {
        lean = -(lean * 0.017453292f);
    } else {
        lean = lean * 0.017453292f;
    }
    unknown14456 += x_MinAngleDiff__Fff(lean, unknown14456) * 0.02f;
    m_yawStep = 0.0f;
    if (!isBraking) {
        if (m_stickX > 0.01f) {
            PlayAnimationOf(this, 186);
        } else if (m_stickX < -0.01f) {
            PlayAnimationOf(this, 185);
        } else {
            PlayAnimationOf(this, 86);
        }
    }
}

// 0x8018AFB4 (500 bytes)
void CPlayerObject::LeaningRootBoneCallBack(const matrix4* a, const matrix4* b, const vector3&, int e, void* data) {
    CPlayerObject* player = static_cast<CPlayerObject*>(data);
    matrix4 m = MultiplyAffine(player->m_objectToWorld, *a);
    m.AddTranslate(player->m_objectToWorld.RotateVector(vector3(0.0f, player->m_height, 0.0f)));
    player->ActualLeaningRootBoneCallBack(&m, b, e);
}
static inline vector3 AverageGroundNormal(const CPlayerObject* player) { return player->m_averageGroundNormal; }
inline matrix4 operator*(const matrix4& a, const matrix4& b) { return MultiplyAffine(a, b); }

// 0x8018B1A8 (5760 bytes)
const matrix4* CPlayerObject::ActualLeaningRootBoneCallBack(const matrix4* orient, const matrix4* base, int) {
    vector3 normal(0.0f, 1.0f, 0.0f);
    float blend = 0.26f;

    if (!HasAnyModeFlags(0x400000)) {
        if (unknown14404) {
            CCollision col;
            blend = 0.13f;
            const float radius = 0.07f;
            vector3 down(0.0f, -1.5f, 0.0f);
            if (m_level->FindClosestBlockingCollisionFromSphere(col, this, 3, m_position, down, radius))
                normal = col.FaceNormal();
        } else {
            normal = AverageGroundNormal(this);
        }
    }

    vector3 smoothed = unknown14424;
    smoothed.x += x_MinAngleDiff__Fff(normal.x, smoothed.x) * blend;
    smoothed.y += x_MinAngleDiff__Fff(normal.y, smoothed.y) * blend;
    smoothed.z += x_MinAngleDiff__Fff(normal.z, smoothed.z) * blend;
    Normalize(smoothed);
    unknown14424 = smoothed;

    matrix4 inverse = *orient;
    inverse.ClearTranslation();
    unknown14436 = 0.0f;

    vector3 axis(-smoothed.z, 0.0f, smoothed.x);
    if (!Normalize(axis)) {
        m_boneMatrix = *base;
        return &m_boneMatrix;
    }

    vector3 tangent = axis.Cross(smoothed);
    Normalize(tangent);

    m_boneMatrix = inverse;
    m_boneMatrix.InvertSRT();

    float horiz = x_sqrt__Ff(tangent.x * tangent.x + tangent.z * tangent.z);
    float tilt = -x_atan2__Fff(tangent.y, horiz);
    unknown14436 = tilt;

    matrix4 rotation;
    rotation.Identity();
    vector3 v = axis;
    rotation.SetupAxisRotate(tilt, v);
    if (unknown14456 != 0.0f) {
        matrix4 roll;
        roll.Identity();
        v.x = WorldMatrix(this).M[2][0];
        v.y = WorldMatrix(this).M[2][1];
        v.z = WorldMatrix(this).M[2][2];
        Normalize(v);
        roll.SetupAxisRotate(unknown14456, v);
        rotation = rotation * roll;
    }

    vector3 pivot(0.0f, 0.35f, 0.0f);
    pivot = rotation * pivot;
    pivot.y -= 0.35f;
    pivot = m_boneMatrix.TransformNoTranslate(pivot);

    rotation.Identity();
    v = axis;
    v = m_boneMatrix * v;
    Normalize(v);
    rotation.SetupAxisRotate(unknown14436, v);
    if (unknown14456 != 0.0f) {
        matrix4 roll;
        roll.Identity();
        v.x = WorldMatrix(this).M[2][0];
        v.y = WorldMatrix(this).M[2][1];
        v.z = WorldMatrix(this).M[2][2];
        v = m_boneMatrix * v;
        Normalize(v);
        roll.SetupAxisRotate(unknown14456, v);
        rotation = rotation * roll;
    }

    rotation.SetTranslation(pivot);
    m_boneMatrix = *base;
    m_boneMatrix = rotation * m_boneMatrix;
    return &m_boneMatrix;
}

// 0x8018C828 (500 bytes)
void CPlayerObject::LeaningSpineBoneCallBack(const matrix4* a, const matrix4* b, const vector3&, int e, void* data) {
    CPlayerObject* player = static_cast<CPlayerObject*>(data);
    matrix4 m = MultiplyAffine(player->m_objectToWorld, *a);
    m.AddTranslate(player->m_objectToWorld.RotateVector(vector3(0.0f, player->m_height, 0.0f)));
    player->ActualLeaningSpineBoneCallBack(&m, b, e);
}

// 0x8018CA1C (3024 bytes)
const matrix4* CPlayerObject::ActualLeaningSpineBoneCallBack(const matrix4* orient, const matrix4* base, int) {
    matrix4 rotation = *orient;
    rotation.ClearTranslation();
    m_boneMatrix = rotation;
    bool inverted = m_boneMatrix.InvertSRT();

    matrix4 roll;
    roll.Identity();
    vector3 v(0.0f, 0.0f, 1.0f);
    v = WorldMatrix(this).TransformNoTranslate(v);
    v = m_boneMatrix * v;
    Normalize(v);
    roll.SetupAxisRotate(unknown14440, v);

    vector3 n = unknown14424;
    matrix4 tilt;
    tilt.Identity();
    v.Set(-n.z, 0.0f, n.x);
    v = m_boneMatrix * v;
    Normalize(v);
    tilt.SetupAxisRotate(-unknown14436, v);
    tilt = tilt * roll;

    m_boneMatrix = *base;
    m_boneMatrix = m_boneMatrix * tilt;
    return &m_boneMatrix;
}
static inline bool InvertSRT(matrix4& m) {
    matrix4 Src(m);
    float Determinant;
    float c1 = m.M[1][1] * m.M[2][2] - m.M[1][2] * m.M[2][1];
    float c0 = m.M[1][0] * m.M[2][2] - m.M[1][2] * m.M[2][0];
    float c2 = m.M[1][0] * m.M[2][1] - m.M[1][1] * m.M[2][0];

    Determinant = m.M[0][0] * c1 - m.M[0][1] * c0 + m.M[0][2] * c2;

    if (x_abs(Determinant) < 0.0001f)
        return false;

    Determinant = 1.0f / Determinant;

    m.M[0][0] =  Determinant * c1;
    m.M[0][1] = -Determinant * (Src.M[0][1] * Src.M[2][2] - Src.M[0][2] * Src.M[2][1]);
    m.M[0][2] =  Determinant * (Src.M[0][1] * Src.M[1][2] - Src.M[0][2] * Src.M[1][1]);
    m.M[0][3] = 0.0f;

    m.M[1][0] = -Determinant * c0;
    m.M[1][1] =  Determinant * (Src.M[0][0] * Src.M[2][2] - Src.M[0][2] * Src.M[2][0]);
    m.M[1][2] = -Determinant * (Src.M[0][0] * Src.M[1][2] - Src.M[0][2] * Src.M[1][0]);
    m.M[1][3] = 0.0f;

    m.M[2][0] =  Determinant * c2;
    m.M[2][1] = -Determinant * (Src.M[0][0] * Src.M[2][1] - Src.M[0][1] * Src.M[2][0]);
    m.M[2][2] =  Determinant * (Src.M[0][0] * Src.M[1][1] - Src.M[0][1] * Src.M[1][0]);
    m.M[2][3] = 0.0f;

    float tx = Src.M[3][0], ty = Src.M[3][1], tz = Src.M[3][2];
    m.M[3][0] = -(tx * m.M[0][0] + ty * m.M[1][0] + tz * m.M[2][0]);
    m.M[3][1] = -(tx * m.M[0][1] + ty * m.M[1][1] + tz * m.M[2][1]);
    m.M[3][2] = -(tx * m.M[0][2] + ty * m.M[1][2] + tz * m.M[2][2]);
    m.M[3][3] = 1.0f;

    return true;
}

// 0x8018D5EC (6324 bytes)
const matrix4* CPlayerObject::FootTrackingBoneCallBack(const matrix4* input, const matrix4*, const vector3&, int mode, void* data) {
    CPlayerObject* player = static_cast<CPlayerObject*>(data);
    matrix4 product = player->m_objectToWorld * (*input);
    product.AddTranslate(player->m_objectToWorld.RotateVector(vector3(0.0f, player->m_height, 0.0f)));
    matrix4 productCopy = product;
    vector3 position = productCopy.GetTranslation();
    product.ClearTranslation();

    matrix4 basis;
    basis.Identity();
    matrix4 invBasis;
    invBasis.Identity();
    vector3 rad;
    vector3 axis;
    if (mode == 51) {
        axis.Set(62.0f, -40.0f, 56.0f);
        rad.Set(axis.x * 0.017453292f, axis.y * 0.017453292f, axis.z * 0.017453292f);
    } else {
        axis.Set(-118.0f, 8.0f, 36.0f);
        rad.Set(axis.x * 0.017453292f, axis.y * 0.017453292f, axis.z * 0.017453292f);
    }
    basis.SetupEulerRotate(rad);
    axis.Set(0.0f, 1.0f, 0.0f);
    matrix4 temp;
    temp = basis;
    temp.Invert();

    axis = temp * axis;
    invBasis.SetupAxisRotate(player->m_rotation.Angles().y, axis);
    invBasis = basis * invBasis;

    const float kRadius = 0.05f;
    CCollision collision;
    vector3 upOff(0.0f, 0.3f, 0.0f);
    vector3 down(0.0f, -1.0f, 0.0f);
    vector3 origin(position.x + upOff.x, position.y + upOff.y, position.z + upOff.z);
    if (player->m_level->FindClosestBlockingCollisionFromSphere(collision, player, 3, origin, down, kRadius)) {
        vector3 normal = collision.FaceNormal();
        vector3 tangent(-normal.z, 0.0f, normal.x);
        float length = x_sqrt__Ff(tangent.x * tangent.x + tangent.y * tangent.y + tangent.z * tangent.z);
        if (length > 0.0001f) {
            Normalize(tangent);
            tangent = tangent.Cross(normal);
            Normalize(tangent);
            axis.Set(-normal.z, 0.0f, normal.x);
            temp = invBasis;
            InvertSRT(temp);
            axis = temp * axis;
            float xz = x_sqrt__Ff(tangent.x * tangent.x + tangent.z * tangent.z);
            float tilt = -x_atan2__Fff(tangent.y, xz);
            basis.SetupAxisRotate(tilt, axis);
            invBasis = invBasis * basis;
        }
    }

    player->m_boneMatrix = product;
    InvertSRT(player->m_boneMatrix);
    player->m_boneMatrix = player->m_boneMatrix * invBasis;
    return &player->m_boneMatrix;
}
static inline const vector3* GetVelocity(const CPlayerObject* self) {
    const CBasicPhysics* phys = self->m_physics;
    return (phys != 0) ? &phys->m_velocity : &CActor::m_ZeroVector;
}

// 0x8018EEA0 (452 bytes)
void CPlayerObject::UpdateLeaning(float) {
    if (unknown14408 != 0) {
        if (unknown14404 != 0) {
            DeactivateOverrideBone__6CActorCFi(this, 1);
        } else {
            ActivateOverrideBone__6CActorCFi(this, 1);
        }
        ActivateOverrideBone__6CActorCFi(this, 0);
    } else {
        DeactivateOverrideBone__6CActorCFi(this, 1);
        DeactivateOverrideBone__6CActorCFi(this, 0);
    }

    const float limit = 20.0f;
    const float half = 0.5f;
    float tilt;
    if (unknown2124 != 0) {
        const vector3* vel = GetVelocity(this);
        float a1 = x_atan2__Fff(vel->x, vel->z);
        vector3* prev = &unknown14444;
        float a2 = x_atan2__Fff(prev->x, prev->z);
        float diff = x_MinAngleDiff__Fff(a1, a2);
        tilt = (diff * 57.295776f) * 0.5f;

        const vector3* vel2 = GetVelocity(this);
        float speed = x_sqrt__Ff(vel2->x * vel2->x + vel2->y * vel2->y + vel2->z * vel2->z);
        tilt *= speed;
    } else {
        tilt = 0.0f;
    }

    if (tilt > 20.0f)
        tilt = 20.0f;
    if (tilt < -20.0f)
        tilt = -20.0f;

    float d = x_MinAngleDiff__Fff(tilt * 0.017453292f, unknown14440);
    unknown14440 += d * 0.13f;

    unknown14444 = *GetVelocity(this);
}

// 0x8018F064 (232 bytes)
int CPlayerObject::CheckForDropFromWall() {
    if (JustStarted__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&unknown1328, 1)) {
        float f = m_parameters.m_landing.unknown808;
        unknown14336 = f;
        unknown644 = 0.0f;

        SetVelocity(this, BackwardInWorld() * 3.0f);

        SetMode(30);
        return 1;
    }
    return 0;
}

// 0x8018F14C (388 bytes)
void CPlayerObject::ManageVelocityOverride(float dt) {
    vector3 scaled;
    float zero = 0.0f;
    float timer = m_velocityOverrideTime;
    if (!(timer > zero))
        return;

    timer -= dt;
    m_velocityOverrideTime = timer;
    if (m_velocityOverrideKind != 0) {
        if (timer <= zero) {
            Zero(*(&m_velocityOverride), zero);
            m_velocityOverrideKind = 0;
        } else {
            vector3* v = &m_velocityOverride;
            float newLen = v->Length() - m_velocityOverrideDeceleration * dt;
            float curLen = v->Length();
            if (curLen > zero) {
                curLen = newLen / curLen;
            } else {
                curLen = zero;
            }
            float x = v->x * curLen;
            float y = v->y * curLen;
            float z = v->z * curLen;
            v->x = x;
            v->y = y;
            v->z = z;
        }
    }

    if (m_velocityOverrideTime > 0.0f) {
        vector3* vel = &m_velocityOverride;
        vector3* pos = &m_movement;
        scaled.x = vel->x * dt;
        scaled.y = vel->y * dt;
        scaled.z = vel->z * dt;
        pos->x += scaled.x;
        vector3* p = &scaled;
        float y = pos->y + p->y;
        float z = pos->z + p->z;
        pos->y = y;
        pos->z = z;
    }
}
static inline float Bob(float angle) { const float size = 0.08f; return x_sin__Ff(angle) * size; }

// 0x8018F2D0 (660 bytes)
const matrix4& CPlayerObject::RenderMatrix(matrix4& out) const {
    matrix4 mat;
    out = CActor::RenderMatrix(mat);
    if (unknown3484 > 0.0f) {
        float wave = (x_cos__Ff(unknown3484 / m_parameters.m_landing.unknown816[1] * 6.2831855f) + 1.0f) * 0.5f;
        float height = wave * (1.0f - m_parameters.m_landing.unknown816[0]) + m_parameters.m_landing.unknown816[0];
        ::Scale(out, vector3(1.0f, height, 1.0f));
    } else if (CurrentMode(this) == 64 || CurrentMode(this) == 63) {
        Translate(out, vector3(0.0f, Bob(m_swimBobAngle), 0.0f));
    }
    return out;
}
extern "C" int safe_list_empty(const void* list);
extern "C" void ChangePitch__7CSoundsFifif(void*, int, float, float, int);

// 0x8018F564 (244 bytes)
void CPlayerObject::HandlePlayedSound(const CSoundInfo& unused, int mode, int, int) {
    if (safe_list_empty(&m_inhibitors) == 1)
        return;

    switch (mode)
    {
    case 1:
        ChangePitch__7CSoundsFifif(m_sounds.Get(), 1, -1800.0f, 0.0f, 1);
        break;
    case 2:
        ChangePitch__7CSoundsFifif(m_sounds.Get(), 2, -600.0f, 0.0f, 1);
        break;
    case 3:
        ChangePitch__7CSoundsFifif(m_sounds.Get(), 3, -1800.0f, 0.0f, 1);
        break;
    case 4:
        ChangePitch__7CSoundsFifif(m_sounds.Get(), 4, -1800.0f, 0.0f, 1);
        break;
    case 5:
        ChangePitch__7CSoundsFifif(m_sounds.Get(), 5, -1800.0f, 0.0f, 1);
        break;
    }
}
extern "C" { extern void* _g_pMaterialManager; }
extern "C" void SetShadowLightSourcePosition__14CShadowManagerF7vector3(void* matMgr, vector3 pos);
struct Mat4 {
    float m[4][4];
};
static inline int ReadMode(CActorMode* m) {
    int isNull = m == 0;
    int v = 0;
    if (!isNull)
        v = m->m_current;
    return v;
}

// 0x8018F658 (548 bytes)
void CPlayerObject::SetupPlayerShadowLightPosition() {
    CActorMode* mode = m_mode.Get();
    vector3 offset;
    vector3* d = &offset;
    void* tmp = this;

    offset.x = 0.0f;
    d->y = 100.0f;
    d->z = 0.0f;

    int second;
    int missing = mode == 0;
    vector3* p = d;
    d = 0;
    // Keep the copied mode pointer for 43 through 48. The last read uses the original.
    // Reuse the temporary for the virtual table after the mode checks.
    if (ReadMode(mode) == 42 ||
        (second = 0, tmp = mode, !missing ? (second = *(int*)tmp) : 0, second == 43) ||
        ReadMode(mode) == 44 ||
        ReadMode(mode) == 45 ||
        ReadMode(mode) == 46 ||
        ReadMode(mode) == 47 ||
        ReadMode(mode) == 48 ||
        (tmp = 0, ReadMode(mode) == 49)) {
        offset.x = 0.0f;
        p->y = 20.0f;
        p->z = 500.0f;

        if (m_oldParts != 0) {
            typedef void (*VFn1)(void*, const matrix4*);
            tmp = *(char**)(reinterpret_cast<char*>(this) + 0x260);
            char* vt = (char*)tmp + 0x308;
            char* adjusted = reinterpret_cast<char*>(this) + *(short*)vt;
            CActor* sub = m_parent;
            const matrix4* ref = (sub != 0) ? sub->Refresh() : 0;
            (*(VFn1*)(vt + 4))(adjusted, ref);
            m_oldParts = 0;
        }

        const Mat4* mat = (const Mat4*)(&m_objectToWorld);
        float x = offset.x;
        float y = p->y;
        float z = p->z;
        vector3 world;
        vector3* w = &world;
        world.x = mat->m[0][0] * x + mat->m[1][0] * y + mat->m[2][0] * z + mat->m[3][0];
        world.y = mat->m[0][1] * x + mat->m[1][1] * y + mat->m[2][1] * z + mat->m[3][1];
        world.z = mat->m[0][2] * x + mat->m[1][2] * y + mat->m[2][2] * z + mat->m[3][2];
        SetShadowLightSourcePosition__14CShadowManagerF7vector3(*(void**)(static_cast<char*>(_g_pMaterialManager) + 4), *w);
    }
}
extern "C" const char lbl_8027C500[] = "Blocking on an async load for CRC=%x.\n";
extern "C" const float lbl_8027C528 = 0.0f;
struct Counter {
    int value;
    Counter() : value(0) {}
};
struct LineSet {                    // 808 bytes
    int words[202];
    LineSet();
    ~LineSet();
};
// INFERRED: the type. Nothing reads this object, but its place shows that it has a constructor, which does nothing.
struct Unread {
    int value;
    Unread() {}
};
Unread lbl_8031D140;
Counter lbl_8031D144;
LineSet lbl_8031D148;
// The mode, the gravity, the friction, an unknown value, and the setting with the highest speed
#define Gravity fPLAYER_GRAVITY_EFFECT
#define SPEED(setting) &g_PlayerParameters.setting
PlayerModeDataStruct lbl_8031D470[194] = {
    { 1, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 2, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 3, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 4, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 5, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 36, Gravity, 1.0f, 1.0f, SPEED(m_stoneAndGlide.fStoneMaxHVelocity) },
    { 6, Gravity, 1.0f, 0.0f, SPEED(m_slow.fMaxHVelocityPushing) },
    { 7, Gravity, 1.0f, 0.0f, SPEED(m_carry.fMaxHVelocityWalkingCarryingActor) },
    { 8, Gravity, 1.0f, 0.0f, SPEED(m_carry.fMaxHVelocityWalkingCarryingActor) },
    { 9, Gravity, 1.0f, 0.0f, SPEED(m_carry.fMaxHVelocityWalkingCarryingActor) },
    { 10, Gravity, 1.0f, 0.0f, SPEED(m_carry.fMaxHVelocityWalkingCarryingActor) },
    { 11, Gravity, 1.0f, 0.0f, SPEED(m_carry.fMaxHVelocityWalkingCarryingActor) },
    { 12, Gravity, 1.0f, 0.0f, SPEED(m_carry.fMaxHVelocityWalkingCarryingActor) },
    { 13, Gravity, 1.0f, 0.0f, SPEED(m_carry.fMaxHVelocityWalkingCarryingActor) },
    { 24, Gravity, 1.0f, 0.0f, SPEED(m_slow.fMaxHVelocityCrouchedCrawling) },
    { 25, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 224, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 26, Gravity, 1.0f, 0.0f, SPEED(m_slow.fMaxHVelocityCrouchedCrawling) },
    { 215, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 27, 0.0f, 0.0f, 0.0f, SPEED(m_fly.fMaxHVelocityFly) },
    { 28, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 29, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 37, Gravity, 1.0f, 0.0f, SPEED(m_jump.fLongJumpInitialZVelocity) },
    { 30, Gravity, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 31, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 32, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 33, Gravity * 0.5f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 34, Gravity * 0.5f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 35, Gravity * 0.5f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 38, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 39, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 40, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 41, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 46, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 42, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 43, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 44, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 45, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 47, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 48, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 49, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 50, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 51, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 52, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 53, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 54, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 55, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 56, Gravity, 1.0f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 57, Gravity, 0.25f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 58, Gravity, 0.25f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 59, Gravity, 0.25f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 60, Gravity, 0.25f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 220, Gravity, 0.25f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 223, Gravity, 0.25f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 61, Gravity, 1.0f, 2.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 191, Gravity, 1.0f, 2.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 62, Gravity * 0.0f, 1.0f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 63, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 64, 0.0f, 1.0f, 0.0f, SPEED(m_swim.fMaxHVelocityUnderwaterSwim) },
    { 65, 0.0f, 1.0f, 0.0f, SPEED(m_swim.fMaxHVelocityUnderwaterSwim) },
    { 66, 0.0f, 1.0f, 0.0f, SPEED(m_swim.fMaxHVelocityUnderwaterSwim) },
    { 68, 0.0f, 1.0f, 0.0f, SPEED(m_swim.fMaxHVelocityUnderwaterSwim) },
    { 67, 0.0f, 1.0f, 0.0f, SPEED(m_swim.fMaxHVelocityUnderwaterSwim) },
    { 216, 0.0f, 1.0f, 0.0f, SPEED(m_swim.fMaxHVelocityUnderwaterSwim) },
    { 217, 0.0f, 1.0f, 0.0f, SPEED(m_swim.fMaxHVelocityUnderwaterSwim) },
    { 218, 0.0f, 1.0f, 0.0f, SPEED(m_swim.fMaxHVelocityUnderwaterSwim) },
    { 219, 0.0f, 1.0f, 0.0f, SPEED(m_swim.fMaxHVelocityUnderwaterSwim) },
    { 70, Gravity, 1.0f, 0.0f, SPEED(m_swim.fMaxHVelocityUnderwaterSwim) },
    { 71, Gravity, 1.0f, 0.0f, SPEED(m_swim.fMaxHVelocityUnderwaterSwim) },
    { 72, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 73, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 74, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 75, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 76, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 77, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 78, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 80, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 81, Gravity, 1.0f, 0.0f, SPEED(m_poleLeap.fPoleSitLeapInitialZVelocity) },
    { 79, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 82, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 83, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 84, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 85, Gravity, 1.0f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 88, Gravity, 0.2f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 86, Gravity, 0.2f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 87, Gravity, 0.2f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 89, Gravity, 0.75f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 90, Gravity, 0.75f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 91, Gravity * 3.0f, 1.0f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 92, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 100, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 101, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 107, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 102, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 103, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 104, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 105, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 106, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 96, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 97, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 98, Gravity * 1.5f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 99, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 108, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 110, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 111, Gravity * 0.5f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 109, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 112, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 114, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 115, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 116, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 117, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 118, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 119, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 120, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 121, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 122, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 123, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 124, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 125, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 189, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 190, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 130, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 126, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 127, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 128, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 129, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 206, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 207, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 208, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 151, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 152, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 153, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 154, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 155, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 156, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 157, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 158, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 159, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 160, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 131, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 132, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 133, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 134, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 135, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 136, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 137, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 138, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 139, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 140, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 141, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 142, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 143, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 144, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 145, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 146, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 147, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 148, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 149, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 150, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 161, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 162, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 187, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 188, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 192, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 193, 0.0f, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 194, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 195, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 196, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 197, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 198, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 199, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 200, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 201, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 202, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 203, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 204, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 205, 0.0f, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 209, Gravity, 0.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 210, Gravity, 0.75f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 211, Gravity * 1.5f, 1.0f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 212, Gravity, 0.25f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 213, Gravity, 0.25f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 214, Gravity, 0.25f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 229, Gravity, 1.0f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 241, 0.0f, 1.0f, 1.0f, SPEED(m_run.fMaxHVelocityRun) },
    { 230, Gravity, 1.0f, 1.0f, SPEED(m_last.unknown1316[2]) },
    { 231, Gravity, 1.0f, 1.0f, SPEED(m_last.unknown1316[2]) },
    { 232, Gravity, 1.0f, 1.0f, SPEED(m_last.unknown1316[2]) },
    { 233, Gravity, 1.0f, 1.0f, SPEED(m_last.unknown1316[2]) },
    { 234, Gravity, 1.0f, 1.0f, SPEED(m_last.unknown1316[2]) },
    { 240, Gravity, 1.0f, 1.0f, SPEED(m_last.unknown1316[2]) },
    { 242, Gravity, 1.0f, 1.0f, SPEED(m_last.unknown1316[2]) },
    { 113, Gravity, 1.0f, 1.0f, SPEED(m_last.unknown1316[2]) },
    { 0, Gravity, 1.0f, 0.0f, SPEED(m_run.fMaxHVelocityRun) },
};
#undef SPEED
#pragma implementation
#pragma interface

// 0x80193190 (12 bytes)
// Name INFERRED (not recovered): describes what the code does.
extern "C" inline const CActor::dynamic_cast_info_type* dynamic_cast_info__13CPlayerObjectCFv() {
    return &CPlayerObject::m_dynamic_cast_info;
}

// 0x8019319C (72 bytes)
inline void* CPlayerObject::Make(const char* name, const char* type, const char* description) {
    return new CPlayerObject(name, type, description);
}

// 0x801931E4 (12 bytes)
inline const CActorModeInfo* CPlayerObject::ModeTable() const {
    return m_ModeTable__13CPlayerObject;
}

// 0x801931F0 (12 bytes)
inline const CActorModeInfo* CPlayerObject::PrivateModeTable() {
    return m_ModeTable__13CPlayerObject;
}
extern "C" void destroy_safe_actor_pointer(void*, int) __asm__("_._t8safe_ptr1Z6CActor");
extern "C" void __builtin_delete(void*);

// 0x801931FC (116 bytes)
inline void CPlayerObject::DeleteWallClimbers() {
    char* obj1 = reinterpret_cast<char*>(m_leftClimber);
    if (obj1 != 0) {
        destroy_safe_actor_pointer(obj1 + 0x28, 2);
        __builtin_delete(obj1);
    }
    char* obj2 = reinterpret_cast<char*>(m_rightClimber);
    m_leftClimber = 0;
    if (obj2 != 0) {
        destroy_safe_actor_pointer(obj2 + 0x28, 2);
        __builtin_delete(obj2);
    }
    m_rightClimber = 0;
}

// 0x80193270 (52 bytes)
inline void CPlayerObject::Begin() {
    CActor::Begin();
    SnapToNearbyGround();
}
extern "C" void* GetBaseRenderStageFromMaterial__16CMaterialManagerCFii(void*, int, int);

// 0x801932A4 (120 bytes)
inline void CPlayerObject::HandleAllResourcesLoaded(CGeometry* geometry) {
    CActor::HandleAllResourcesLoaded(geometry);
    InitializeBoneOverrides();
    CMesh* res = Mesh();

    int material = res->GetPartMaterial(0);
    m_flashTexture = (*(short*)((char*)(GetBaseRenderStageFromMaterial__16CMaterialManagerCFii(_g_pMaterialManager, material, 0)) + 8)) - 1;
}
extern "C" const char lbl_80279EC0[];

// 0x8019331C (212 bytes)
  // "JINX_MODEL.ATF"
// Name INFERRED (not recovered): describes what the code does.
extern "C" inline void LoadGeometry__13CPlayerObjectFPCci(CPlayerObject* self, const char* name, int waits) {
    const char* jinx = lbl_80279EC0;
    char upper[128];
    x_strncpy__FPcPCcUi(upper, name, 127);
    upper[127] = 0;
    x_strupr__FPc(upper);
    bool isJinx = x_strstr__FPCcT0(upper, jinx) != 0;
    if (isJinx) {
        if (self->unknown3248 != 0) {
            self->SetGeometry(self->unknown3248);
            self->unknown3248 = 0;
            return;
        }
    } else if (self->unknown3248 == 0) {
        self->unknown3248 = self->m_geometry;
        self->m_geometry = 0;
        self->CActor::LoadGeometry(name, waits);
        return;
    }
    self->CActor::LoadGeometry(name, waits);
}

// 0x801933F0 (96 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline void SetPlayerNumber__13CPlayerObjectFi(CPlayerObject* self, int number) {
    CJoystick first(number);
    self->SetJoystick(first);
    CJoystick second(number);
    reinterpret_cast<CJoystick&>(self->m_joystickNumber) = second;
    self->SetJoystickNumber(number + 1);
    CJoystick third(number);
}
extern "C" void* __ct__16CMascotInventoryFv(void*);
extern "C" void SetInventory__6CActorFP10CInventory(void*, void*);

// 0x80193450 (64 bytes)
inline void CPlayerObject::InitializeInventory() {
    void* mem = __nw__FUi(0x14);
    void* inv = __ct__16CMascotInventoryFv(mem);
    SetInventory__6CActorFP10CInventory(this, inv);
}
extern "C" const float lbl_8027CC74;

// 0x80193490 (108 bytes)
  // 0
inline void CPlayerObject::HandleEntryIntoRegion(CRegion& source) {
    const CFloatingPhysics* physics = reinterpret_cast<const CActor&>(source).m_floatingPhysics.Get();
    float value = physics != 0
        ? physics->m_density
        : lbl_8027CC74;

    if (value > lbl_8027CC74 && IsOnWaterSurface() == 0)
        EnterWater();
}
extern "C" const float lbl_8027CC84;

// 0x801934FC (248 bytes)
  // 0
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline void ApplyYawStep__13CPlayerObjectFf(CPlayerObject* self, float limit) {
    if (self->m_yawStep == lbl_8027CC84) {
        return;
    }
    radian3 angles = RotationsOf(self);
    float yaw = angles.y;
    float change = x_ModAngle2__Ff(self->m_yawStep);
    self->m_yawStep = change;
    float zero = lbl_8027CC84;
    if (limit != zero) {
        float size = change < zero ? -change : change;
        if (size > limit) {
            if (change < zero) {
                limit = -limit;
            }
            size = change - limit;
            self->m_yawStep = size;
            yaw += limit;
        } else {
            yaw += change;
            self->m_yawStep = zero;
        }
    } else {
        yaw += change;
    }
    angles.y = yaw;
    self->SetRotations(angles);
}
extern "C" const float lbl_8027CCA0;
  // 0
extern "C" const float lbl_8027CCA4;

// 0x801935F4 (48 bytes)
  // 1
inline void CPlayerObject::LockoutAirControl(float value) {
    m_airControlLockoutTime = value;
    m_airControl = value == lbl_8027CCA0 ?
        lbl_8027CCA4 : lbl_8027CCA0;
    m_touchFrame = m_level->m_frame;
}
extern "C" const float lbl_8027CCA8;
  // -1
extern "C" const float lbl_8027CCAC;
  // 0
extern "C" const float lbl_8027CCB0;
  // 1
extern "C" const float lbl_8027CCB4;

// 0x80193624 (144 bytes)
  // 0.1
inline void CPlayerObject::UpdateAirControlLockout(float elapsed) {
    const float& unlocked = lbl_8027CCA8;
    float time = m_airControlLockoutTime;
    // INFERRED, approved exception (see AGENTS.md): the loop. It runs once, and a port can drop it.
    do {
        if (time == unlocked) {
            return;
        }
    } while (0);
    if (m_airControlLockoutTime > lbl_8027CCAC) {
        m_airControlLockoutTime -= elapsed;
        if (m_airControlLockoutTime < lbl_8027CCAC) {
            m_airControlLockoutTime = lbl_8027CCAC;
        }
    }
    if (m_airControlLockoutTime <= lbl_8027CCAC) {
        FloatBlend__FffRffi(m_airControl, lbl_8027CCB0, m_airControl, lbl_8027CCB4, 1);
    }
}
extern "C" void Reset__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_Fv(void* handler);
extern "C" void clear__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__Fv(void* presses);

// 0x801936B4 (64 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline void SetMiniGameAI__13CPlayerObjectFP6CActor(CPlayerObject* self, CActor* ai) {
    Reset__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_Fv(&self->unknown1328);
    clear__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__Fv(&self->m_pendingButtonPresses);
    self->m_miniGameAI = ai;
}
extern "C" const float lbl_8027CCE8;

// 0x801936F4 (84 bytes)
  // 0
inline void CPlayerObject::LinkEventModeSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    StopMoving(self, lbl_8027CCE8);
}
extern "C" const float lbl_8027CCEC;
  // -1
extern "C" const float lbl_8027CCF0;

// 0x80193748 (144 bytes)
  // 0
inline void CPlayerObject::IdleSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->SetStepping(1, fPLAYER_MAX_STEP_HEIGHT, fPLAYER_MAX_STEP_HEIGHT);
    self->unknown2808 = lbl_8027CCEC;
    if (self->unknown2616) {
        self->PlayAnyModeAnimationFrom(self->unknown2616);
        self->m_animationMode = self->unknown2616;
        self->unknown2616 = 0;
    }
    self->SetTwitchAnimTimer();
    self->unknown2624 = 0;
    self->unknown2628 = lbl_8027CCF0;
    self->ZeroPitchAndRoll();
}

// 0x801937D8 (68 bytes)
inline void CPlayerObject::IdleExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    float value = fPLAYER_MAX_STEP_HEIGHT;
    self->SetStepping(0, value, value);
    self->m_interests.m_isActive = 1;
}

// 0x8019381C (48 bytes)
inline void CPlayerObject::SneakSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
}

// 0x8019384C (48 bytes)
inline void CPlayerObject::SneakExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x8019387C (48 bytes)
inline void CPlayerObject::WalkSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
}

// 0x801938AC (48 bytes)
inline void CPlayerObject::WalkExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x801938DC (48 bytes)
inline void CPlayerObject::JogSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
}

// 0x8019390C (48 bytes)
inline void CPlayerObject::JogExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x8019393C (100 bytes)
inline void CPlayerObject::RunSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
    self->m_interests.m_isActive = 0;
    self->CalculateDesiredChangeInYawScreenRelative();
    self->unknown2632 = 1;
    self->CalculateUnitForwardAlongGround(1, self->m_groundForward);
}

// 0x801939A0 (48 bytes)
inline void CPlayerObject::RunExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x801939D0 (48 bytes)
inline void CPlayerObject::StoneRunSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
}

// 0x80193A00 (48 bytes)
inline void CPlayerObject::StoneRunExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x80193A30 (48 bytes)
inline void CPlayerObject::PushSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
}

// 0x80193A60 (68 bytes)
inline void CPlayerObject::PushExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
    self->m_pushedActor = 0;
}

// 0x80193AA4 (48 bytes)
inline void CPlayerObject::CrouchedIdleSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
}

// 0x80193AD4 (160 bytes)
inline void CPlayerObject::CrouchedIdleAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&self->unknown1328, 7) == 0 && self->CanStandFromCrouch()) {
        self->SetMode(1);
        return;
    }

    if (self->unknown2124 == 0)
        self->Fall(1);
    else
        self->ReduceVelocity(elapsed);
}

// 0x80193B74 (56 bytes)
inline void CPlayerObject::CrouchedIdleExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown2828 = 0;
    SetCrouched(self, 0);
}

// 0x80193BAC (56 bytes)
inline void CPlayerObject::SkidSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown2672 = 1;
    SetCrouched(self, 1);
}

// 0x80193BE4 (48 bytes)
inline void CPlayerObject::SkidExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}
extern "C" const float lbl_8027CCF8;
  // 0
extern "C" const float lbl_8027CCFC;

// 0x80193C14 (100 bytes)
  // -0.52359879
inline void CPlayerObject::FirstPersonExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    float value = fPLAYER_MAX_STEP_HEIGHT;
    CJinxedCamera* camera;

    self->SetStepping(0, value, value);
    camera = self->GetJinxedCamera();
    camera->FirstPersonOff();
    self->m_yawStep = lbl_8027CCF8;
    self->m_bones[0].m_min.x = x_ModAngle2__Ff(lbl_8027CCFC);
}
extern "C" const float lbl_8027CD00;
  // 0
extern "C" const float lbl_8027CD04;

// 0x80193C78 (76 bytes)
  // -0.52359879
inline void CPlayerObject::FirstPersonWaterExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CJinxedCamera* camera = self->GetJinxedCamera();

    camera->FirstPersonOff();
    self->m_yawStep = lbl_8027CD00;
    self->m_bones[0].m_min.x = x_ModAngle2__Ff(lbl_8027CD04);
}
extern "C" const float lbl_8027CD08;

// 0x80193CC4 (144 bytes)
  // 0
inline void CPlayerObject::FlyExit(CActor& owner) {
    CPlayerObject* actor = static_cast<CPlayerObject*>(&owner);
    if (actor->m_physics == 0)
        actor->AddPhysics();

    {
        vector3& velocity = actor->m_physics->m_velocity;
        velocity.z = lbl_8027CD08;
        velocity.y = lbl_8027CD08;
        velocity.x = lbl_8027CD08;
    }
    actor->SetCollides(1);
    actor->m_settings |= 0x20;

    if (actor->GetBlendedCamera() != 0) {
        actor->GetBlendedCamera()->m_flags &= ~2;
    }
}
extern "C" const float lbl_8027CD0C;
  // 0.1
extern "C" const float lbl_8027CD10;
  // 0
extern "C" const float lbl_8027CD14;
  // 0.1
extern "C" float lbl_8027CD18;
  // 0
extern "C" const float lbl_8027CD1C;
extern "C" void erase__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FPQ211CBaseVexxAI14AIPlayerAction(void* list, void* first);

// 0x80193D54 (144 bytes)
inline void CPlayerObject::JumpSetup(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    player->ZeroPitchAndRoll();
    float verticalSpeed = player->m_parameters.m_jump.fJumpInitialYVelocity;
    if (player->m_physics == 0)
        player->AddPhysics();
    CBasicPhysics* physics = player->m_physics;
    physics->m_velocity.y = verticalSpeed;
    player->unknown2668 = 0x0F;
    CActorMode* mode = player->m_mode.Get();
    int previousMode = mode != 0 ? mode->m_previous : 0;
    if (previousMode == 0x56)
        player->unknown1432 = 1;
    else
        player->unknown1432 = 0;
    player->m_cliffGrabDelay = lbl_8027CD0C;
}

// 0x80193DE4 (128 bytes)
inline void CPlayerObject::JumpExit(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    if ((player->unknown2668 & 0x20U) != 0) player->m_yawStep = lbl_8027CD10;
    char* owner = reinterpret_cast<char*>(player->m_miniGameAI);
    bool valid = owner != 0;
    if (valid) {
        VectorOf<PendingButtonPress>* list = reinterpret_cast<VectorOf<PendingButtonPress>*>(owner + 688);
        PendingButtonPress* first = list->m_first;
        PendingButtonPress* end = list->m_last;
        int remove = 0;
        if (end > first) remove = first->m_action == 0;
        if (remove) erase__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FPQ211CBaseVexxAI14AIPlayerAction(list, first);
    }
}

// 0x80193E64 (164 bytes)
inline void CPlayerObject::DoubleJumpSetup(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    float verticalSpeed = player->m_parameters.m_jump.fDoubleJumpInitialYVelocity;
    if (player->m_physics == 0)
        player->AddPhysics();

    CBasicPhysics* physics = player->m_physics;
    physics->m_velocity.y = verticalSpeed;
    unsigned int& jump = player->unknown2668;
    float& delay = player->m_cliffGrabDelay;
    jump = 0x0F;
    delay = lbl_8027CD14;
    float zero = lbl_8027CD18;
    if (!IsStickCentered(player, zero)) {
        player->CalculateDesiredChangeInYawScreenRelative();
        TurnPlayerToDesiredYawAndMaintainVelocityInDirectionOfTravel__13CPlayerObjectFf(player, zero);
    }
}

// 0x80193F08 (4 bytes)
inline void CPlayerObject::FallSetup(CActor&) {}

// 0x80193F0C (24 bytes)
inline void CPlayerObject::FallExit(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    player->unknown1432 = 0;
    player->unknown2808 = lbl_8027CD1C;
}

// 0x80193F24 (4 bytes)
inline void CPlayerObject::DeadFallingSetup(CActor&) {}
extern "C" const float lbl_8027CD20;
  // 0
extern "C" const float lbl_8027CD24;

// 0x80193F28 (184 bytes)
  // 2
inline void CPlayerObject::DeadFallingAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (ModeTime(self, lbl_8027CD20) > lbl_8027CD24) {
        LockMode(self, 0);
        self->SetMode(209);
        LockMode(self, 1);
    }
}

// 0x80193FE0 (4 bytes)
inline void CPlayerObject::DeadFallingExit(CActor&) {}

// 0x80193FE4 (4 bytes)
inline void CPlayerObject::GlideExit(CActor&) {}

// 0x80193FE8 (64 bytes)
inline void CPlayerObject::LedgePullupExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->m_privateSettings &= ~2;
    self->m_settings |= 32;
    self->AddPublicSetting(static_cast<PublicSettingType>(0x40000));
}

// 0x80194028 (56 bytes)
inline void CPlayerObject::GroundBlastSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->StartAttack(static_cast<CPlayerAttack::PlayerAttackType>(8));
    self->unknown2832 = 0;
}

// 0x80194060 (32 bytes)
inline void CPlayerObject::GroundBlastExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->ActivateAutoTargetSystem();
}

// 0x80194080 (68 bytes)
inline void CPlayerObject::PunchAttackExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
    self->ActivateAutoTargetSystem();
}
extern "C" const float lbl_8027CD28;

// 0x801940C4 (124 bytes)
  // 0
inline void CPlayerObject::FuryAttackSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->StartAttack(static_cast<CPlayerAttack::PlayerAttackType>(1));
    self->m_yawStep = lbl_8027CD28;
    SetCrouched(self, 1);
    self->m_furyHand = 1;
    self->m_furyEnds = 0;
    self->PlayAnyModeAnimationFrom(221);
    self->m_furyPunches = 1;
    self->m_furyTimer = self->m_parameters.m_attack.fFuryPunchEndHoldTime;
}

// 0x80194140 (84 bytes)
inline void CPlayerObject::FuryAttackExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
    if (!self->m_furyEnds) {
        self->m_target.Link(0);
    }
}

// 0x80194194 (72 bytes)
inline void CPlayerObject::FuryEndSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->StartAttack(static_cast<CPlayerAttack::PlayerAttackType>(3));
    SetCrouched(self, 1);
}

// 0x801941DC (72 bytes)
inline void CPlayerObject::FuryEndExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
    self->m_target.Link(0);
}

// 0x80194224 (68 bytes)
inline void CPlayerObject::Punch3AltChargeSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
    self->unknown1384[2] = 0;
}

// 0x80194268 (176 bytes)
inline void CPlayerObject::Punch3AltChargeAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (!IsPressed(self, 1)) {
        self->unknown1384[2] = 1;
    }
    if (self->m_animationHasEnded) {
        if (IsPressed(self, 1) && self->unknown1384[2] == 0) {
            self->SetMode(214);
        } else {
            self->SetMode(60);
        }
    }
}

// 0x80194318 (48 bytes)
inline void CPlayerObject::Punch3AltChargeExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x80194348 (68 bytes)
inline void CPlayerObject::Punch3AltChargeHoldSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
    self->unknown1384[3] = 0;
}

// 0x8019438C (48 bytes)
inline void CPlayerObject::Punch3AltChargeHoldExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x801943BC (36 bytes)
inline void CPlayerObject::UppercutSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->StartAttack(static_cast<CPlayerAttack::PlayerAttackType>(4));
}

// 0x801943E0 (68 bytes)
inline void CPlayerObject::UppercutAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2612) {
        self->ActivateAutoTargetSystem();
        self->Fall(1);
    }
}
extern "C" const float lbl_8027CD2C;
  // 0
extern "C" const float lbl_8027CD30;

// 0x80194424 (200 bytes)
  // -1
inline void CPlayerObject::DashUppercutSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 velocity = VelocityOf(self);
    velocity.y = lbl_8027CD2C;
    self->unknown3460[0] = velocity.Length();
    PhysicsOf(self)->m_velocity.y = lbl_8027CD2C;
    self->StartAttack(static_cast<CPlayerAttack::PlayerAttackType>(4));
    self->unknown3460[1] = lbl_8027CD30;
}

// 0x801944EC (4 bytes)
inline void CPlayerObject::DashUppercutExit(CActor&) {}
extern "C" const float lbl_8027CD34;

// 0x801944F0 (96 bytes)
  // -1
inline void CPlayerObject::WaterSurfaceIdleExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    const float& none = lbl_8027CD34;
    self->GetJinxedCamera()->SetFollowVerticalDifferenceRange(none, none);
    self->GetJinxedCamera()->SetDistanceBelowToBeginVerticalBlendSpeedRampUp(lbl_8027CD34);
}
extern "C" const float lbl_8027CD38;
  // 1
extern "C" const float lbl_8027CD3C;
  // 2
extern "C" const float lbl_8027CD40;

// 0x80194550 (104 bytes)
  // 0
inline void CPlayerObject::WaterSurfaceSwimSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->GetJinxedCamera()->SetFollowVerticalDifferenceRange(lbl_8027CD38, lbl_8027CD3C);
    self->GetJinxedCamera()->SetDistanceBelowToBeginVerticalBlendSpeedRampUp(lbl_8027CD40);
}
extern "C" const float lbl_8027CD44;

// 0x801945B8 (96 bytes)
  // -1
inline void CPlayerObject::WaterSurfaceSwimExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    const float& none = lbl_8027CD44;
    self->GetJinxedCamera()->SetFollowVerticalDifferenceRange(none, none);
    self->GetJinxedCamera()->SetDistanceBelowToBeginVerticalBlendSpeedRampUp(lbl_8027CD44);
}

// 0x80194618 (76 bytes)
inline void CPlayerObject::UnderwaterIdleSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (WasUnderwater__13CPlayerObjectCFv(self) == 0) {
        CJinxedCamera* cam = self->GetJinxedCamera();
        if (cam != 0) {
            cam->UseUnderwaterSwimCam(1);
        }
    }
}

// 0x80194664 (4 bytes)
inline void CPlayerObject::UnderwaterIdleExit(CActor&) {
    // Empty retail leaf confirmed by byte comparison.
}

// 0x80194668 (108 bytes)
inline void CPlayerObject::UnderwaterSwimSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    radian3 q = self->m_rotation.Angles();
    self->unknown2684 = x_ModAngle2__Ff(q.x);
}

// 0x801946D4 (4 bytes)
inline void CPlayerObject::UnderwaterSwimExit(CActor&) {
    // Empty retail leaf confirmed by byte comparison.
}
extern "C" const float lbl_8027CD48;

// 0x801946D8 (128 bytes)
  // 0
inline void CPlayerObject::WaterBurstLeapAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->CalculateAirborneMovement(time, 0);
    CBasicPhysics* phys = self->m_physics;
    const vector3* vel = (phys != 0) ? &phys->m_velocity : &CActor::m_ZeroVector;
    if (vel->y <= lbl_8027CD48) {
        self->SetMode(92);
    }
}

// 0x80194758 (68 bytes)
inline void CPlayerObject::WaterBurstLeapExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    FloatingPhysicsOf(self)->m_area = self->unknown2240;
}
extern "C" const float lbl_8027CD4C;
  // 0
extern "C" const float lbl_8027CD50;

// 0x8019479C (176 bytes)
  // -1
inline void CPlayerObject::WaterNormalLeapSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    radian3 angles = RotationsOf(self);
    angles.z = lbl_8027CD4C;
    self->SetRotations(angles);
    self->unknown3012[0] = angles.x;
    self->unknown3012[1] = VelocityOf(self).y;
    self->unknown3012[2] = lbl_8027CD50;
}

// 0x8019484C (4 bytes)
inline void CPlayerObject::WaterNormalLeapExit(CActor&) {}

// 0x80194850 (4 bytes)
inline void CPlayerObject::WaterLeapToShoreSetup(CActor&) {}

// 0x80194854 (48 bytes)
inline void CPlayerObject::WaterLeapToShoreAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2612 != 0) {
        self->Fall(1);
    }
}
extern "C" const float lbl_8027CD54;
  // 0
static inline void SetPushLength(vector3& push, float length) {
    float scale = push.Length();
    if (scale > lbl_8027CD54) {
        scale = length / scale;
    } else {
        scale = lbl_8027CD54;
    }
    push *= scale;
}

// 0x80194884 (180 bytes)
inline void CPlayerObject::WaterLeapToShoreExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 push = self->ForwardInWorld();
    SetPushLength(push, self->m_parameters.m_swim.fShoreLeapFinalVelocityPush);
    self->SetVelocityOverride(push, self->m_parameters.m_swim.fShoreLeapFinalVelocityDecelerateTime, 1);
}
extern "C" const float lbl_8027CD58;

// 0x80194938 (100 bytes)
  // 0
inline void CPlayerObject::PoleIdleSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_physics == 0) {
        self->AddPhysics();
    }
    CBasicPhysics* p = self->m_physics;
    float c = lbl_8027CD58;
    float* a = &p->m_velocity.x;
    float* b = &self->m_movement.x;
    a[2] = c;
    a[1] = c;
    a[0] = c;
    b[2] = c;
    b[1] = c;
    b[0] = c;
}
extern "C" const float lbl_8027CD5C;
  // 0
extern "C" const float lbl_8027CD60;

// 0x8019499C (200 bytes)
inline void CPlayerObject::PoleClimbOnSetup(CActor& actor) {
    CPlayerObject* p = static_cast<CPlayerObject*>(&actor);
    CActor* other = p->m_pole;
    *(vector3*)(reinterpret_cast<char*>(p) + 0x3880) = other->m_position;

    if (p->m_physics == 0)
        p->AddPhysics();
    float zero = lbl_8027CD5C;
    Zero(*(&p->m_physics->m_velocity), zero);
    Zero(*(&p->m_movement), zero);

    vector3 pos = p->m_position;
    pos.y -= lbl_8027CD60;
    p->SetPosition(pos);
}
extern "C" const float lbl_8027CD64;
  // 0.34999999
extern "C" const float lbl_8027CD68;

// 0x80194A64 (136 bytes)
  // 0.75
inline void CPlayerObject::PoleClimbOnExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 pos = self->m_position;
    pos.y += lbl_8027CD64;
    self->SetPosition(pos);
    if (self->GetBlendedCamera() != 0) {
        *(float*)((char*)self->GetBlendedCamera() + 0x528) = lbl_8027CD68;
    }
}

// 0x80194AEC (4 bytes)
inline void CPlayerObject::PoleClimbExit(CActor&) {
    // Empty retail leaf confirmed by byte comparison.
}
extern "C" const float lbl_8027CD6C;
  // 0.5
extern "C" const float lbl_8027CD70;

// 0x80194AF0 (132 bytes)
  // 0.050000001
inline int CPlayerObject::TestForGoingToPoleSit() {
    CActor* p = m_pole;
    float limit = p->m_scale.y * lbl_8027CD6C - lbl_8027CD70;
    if (!(unknown2712[0].y >= limit)) {
        return 0;
    }
    if (!(unknown2712[1].y >= limit)) {
        return 0;
    }

    typedef int (*VFn)(void*, int);
    struct Entry { short delta; short pad; VFn fn; };
    SetMode(76);
    return 1;
}

// 0x80194B74 (4 bytes)
inline void CPlayerObject::PoleSitExit(CActor&) {}
extern "C" const float lbl_8027CD74;
  // 3.1415927
extern "C" const float lbl_8027CD78;
  // 0
extern "C" const float lbl_8027CD7C;

// 0x80194B78 (180 bytes)
  // 0.25
inline void CPlayerObject::PoleClimbLeapSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->TurnPlayerByRadians(lbl_8027CD74);
    vector3 direction(lbl_8027CD78, self->m_parameters.m_poleLeap.fPoleClimbLeapInitialYVelocity, -self->m_parameters.m_poleLeap.fPoleClimbLeapInitialZVelocity);
    CBasicPhysics* physics = PhysicsOf(self);
    vector3& velocity = physics->m_velocity;
    velocity = self->WorldDirection(direction);
    self->unknown2668 = 15;
    self->unknown2708 = lbl_8027CD7C;
}

// 0x80194C2C (4 bytes)
inline void CPlayerObject::WallGrabSetup(CActor&) {}
extern "C" const float lbl_8027CD80;

// 0x80194C30 (80 bytes)
  // 0
inline void CPlayerObject::WallGrabAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (ModeTime(self, lbl_8027CD80) >= self->m_parameters.m_jump.fWallGrabTime) {
        self->Fall(1);
    }
}

// 0x80194C80 (32 bytes)
inline void CPlayerObject::WallGrabExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->ZeroPitchAndRoll();
}
extern "C" const float lbl_8027CD84;

// 0x80194CA0 (152 bytes)
  // 0
inline void CPlayerObject::WallJumpSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 direction(lbl_8027CD84, self->m_parameters.m_jump.fWallJumpInitialYVelocity, -self->m_parameters.m_jump.fWallJumpInitialZVelocity);
    CBasicPhysics* physics = PhysicsOf(self);
    vector3& velocity = physics->m_velocity;
    velocity = self->WorldDirection(direction);
    self->unknown2668 = 36;
}

// 0x80194D38 (4 bytes)
inline void CPlayerObject::WallJumpFallSetup(CActor&) {}

// 0x80194D3C (76 bytes)
inline void CPlayerObject::PulseJumpSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    PhysicsOf(self)->m_velocity.y = self->m_parameters.m_jump.fPulseJumpInitialYVelocity;
    self->unknown2668 = 5;
}

// 0x80194D88 (4 bytes)
inline void CPlayerObject::SSlideBellySplatSetup(CActor&) {}

// 0x80194D8C (72 bytes)
inline void CPlayerObject::SSlideBellySplatAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2612) {
        self->SetMode(87);
    }
}

// 0x80194DD4 (4 bytes)
inline void CPlayerObject::SSlideBellySplatExit(CActor&) {}
extern "C" const float lbl_8027CD88;

// 0x80194DD8 (184 bytes)
  // 0
inline void CPlayerObject::FlareKickAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->CalculateAirborneMovement(elapsed, 0);
    if (VelocityOf(self).y <= lbl_8027CD88) {
        self->m_physics->m_gravity = fPLAYER_GRAVITY_EFFECT;
    }
    if (self->unknown2612) {
        if (self->unknown2124) {
            self->SetMode(1);
        } else {
            self->Fall(1);
        }
    }
}

// 0x80194E90 (32 bytes)
inline void CPlayerObject::FlareKickExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->ActivateAutoTargetSystem();
}

// 0x80194EB0 (4 bytes)
inline void CPlayerObject::SwanDiveSetup(CActor&) {}

// 0x80194EB4 (72 bytes)
inline void CPlayerObject::SwanDiveAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2124) {
        self->SetMode(115);
    }
}

// 0x80194EFC (4 bytes)
inline void CPlayerObject::SwanDiveExit(CActor&) {}

// 0x80194F00 (56 bytes)
inline void CPlayerObject::CrouchedSkidSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown2672 = 2;
    SetCrouched(self, 1);
}
extern "C" const float lbl_8027CD8C;
  // 0
extern "C" const float lbl_8027CD90;

// 0x80194F38 (228 bytes)
  // 4
inline void CPlayerObject::CrouchedSkidAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CPlayerObject::SkidAdvance(*self, time);
    if (self->CanStandFromCrouch() == 0) {
        if (self->m_physics == 0) {
            self->AddPhysics();
        }
        CBasicPhysics* physics = self->m_physics;
        float c = lbl_8027CD8C;
        vector3* a = &physics->m_velocity;
        a->z = c;
        a->y = c;
        a->x = c;
    }

    CBasicPhysics* physics = self->m_physics;
    const vector3* velocity = physics != 0 ? &physics->m_velocity : &CActor::m_ZeroVector;
    float lengthSquared = velocity->x * velocity->x
        + velocity->y * velocity->y
        + velocity->z * velocity->z;
    if (lengthSquared < lbl_8027CD90) {
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&self->unknown1328, 7) != 0) {
            if (self->m_animationMode != 0x18) {
                self->PlayAnyModeAnimationFrom(0x18);
                self->m_animationMode = 0x18;
            }
        }
    }
}

// 0x8019501C (56 bytes)
inline void CPlayerObject::CrouchedSkidExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown2828 = 0;
    SetCrouched(self, 0);
}

// 0x80195054 (24 bytes)
inline void CPlayerObject::NudgedIntentionalSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown2668 = 5;
    self->unknown2836 = 1;
    self->unknown2832 = 1;
}

// 0x8019506C (4 bytes)
inline void CPlayerObject::NudgedIntentionalExit(CActor&) {}

// 0x80195070 (12 bytes)
inline void CPlayerObject::NudgedUnintentionalSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown2668 = 1;
}

// 0x8019507C (4 bytes)
inline void CPlayerObject::NudgedUnintentionalExit(CActor&) {}

// 0x80195080 (4 bytes)
inline void CPlayerObject::NudgedWaterSetup(CActor&) {}

// 0x80195084 (4 bytes)
inline void CPlayerObject::NudgedWaterAdvance(CActor&, float) {}

// 0x80195088 (4 bytes)
inline void CPlayerObject::NudgedWaterExit(CActor&) {}
extern "C" const float lbl_8027CD94;

// 0x8019508C (196 bytes)
inline void CPlayerObject::KnockedBackAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 direction = VelocityOf(self);
    direction.y = lbl_8027CD94;
    radian3 angles = RotationsOf(self);
    angles.y = Yaw(direction);
    self->SetRotations(angles);
}
extern "C" const float lbl_8027CD98;

// 0x80195150 (136 bytes)
  // 0.0099999998
inline void CPlayerObject::KnockedBackLandAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (VelocityOf(self).Length() < lbl_8027CD98) {
        self->SetMode(104);
    }
}
extern "C" const float lbl_8027CD9C;

// 0x801951D8 (124 bytes)
  // 0
inline void CPlayerObject::KnockedBackGetupAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    StopMoving(self, lbl_8027CD9C);
    if (self->unknown2612) {
        self->SetMode(1);
    }
}

// 0x80195254 (48 bytes)
inline void CPlayerObject::FlinchSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
}

// 0x80195284 (96 bytes)
inline void CPlayerObject::FlinchAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2124 == 0) {
        self->Fall(1);
    } else if (self->m_animationHasEnded != 0) {
        self->SetMode(1);
    }
}

// 0x801952E4 (48 bytes)
inline void CPlayerObject::FlinchExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x80195314 (4 bytes)
inline void CPlayerObject::LiftActorSetup(CActor&) {}

// 0x80195318 (4 bytes)
inline void CPlayerObject::LiftActorExit(CActor&) {}

// 0x8019531C (48 bytes)
inline void CPlayerObject::IdleCarryingActorSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
}

// 0x8019534C (48 bytes)
inline void CPlayerObject::IdleCarryingActorExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x8019537C (48 bytes)
inline void CPlayerObject::WalkCarryingActorSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
}

// 0x801953AC (48 bytes)
inline void CPlayerObject::WalkCarryingActorExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x801953DC (76 bytes)
inline void CPlayerObject::JumpCarryingActorSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CBasicPhysics* physics = self->m_physics;
    self->unknown2668 = 3;
    if (physics == 0) {
        self->AddPhysics();
    }
    self->m_physics->m_velocity.y = self->m_parameters.m_carry.fJumpCarryingActorInitialYVelocity;
}

// 0x80195428 (112 bytes)
inline void CPlayerObject::JumpCarryingActorAdvance(CActor& owner, float time) {
    CPlayerObject* actor = static_cast<CPlayerObject*>(&owner);
    if (actor->m_carried == 0)
    {
        actor->m_privateSettings &= 0xFEFFFFFF;

        actor->SetMode(0x1E);
    }
    else
    {
        JumpAdvance(owner, time);
        actor->SetCarriedActorPositionRotation();
    }
}

// 0x80195498 (4 bytes)
inline void CPlayerObject::FallCarryingActorSetup(CActor&) {
    // Empty retail leaf confirmed by byte comparison.
}

// 0x8019549C (112 bytes)
inline void CPlayerObject::FallCarryingActorAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_carried == 0) {
        self->m_privateSettings &= ~0x01000000U;
        self->SetMode(0x1E);
    } else {
        CPlayerObject::FallAdvance(*self, time);
        self->SetCarriedActorPositionRotation();
    }
}

// 0x8019550C (4 bytes)
inline void CPlayerObject::ThrowActorSetup(CActor&) {
    // Empty retail leaf confirmed by byte comparison.
}

// 0x80195510 (4 bytes)
inline void CPlayerObject::ThrowActorExit(CActor&) {
    // Empty retail leaf confirmed by byte comparison.
}
extern "C" const float lbl_8027CDA0;

// 0x80195514 (180 bytes)
  // 0
inline void CPlayerObject::WallKnockbackSetup(CActor& actor) {
    CPlayerObject* p = static_cast<CPlayerObject*>(&actor);
    float a = fPLAYER_MAX_STEP_HEIGHT;
    p->SetStepping(1, a, a);
    if (p->m_physics == 0)
        p->AddPhysics();
    float* phys =&p->m_physics->m_velocity.x;
    float z = lbl_8027CDA0;
    phys[2] = z;
    phys[1] = z;
    phys[0] = z;
    vector3 scaled;
    vector3 back = p->BackwardInWorld();
    float factor = p->m_parameters.m_wall.fWallKnockbackInitialZVelocity;
    scaled.x = back.x * factor;
    scaled.y = back.y * factor;
    scaled.z = back.z * factor;
    p->SetVelocityOverride(scaled, p->m_parameters.m_wall.fWallKnockbackTimeToDecelerate, 1);
}
extern "C" const float lbl_8027CDA4;
  // 0
static inline float TimeInMode(const CPlayerObject* self) {
    if (self->m_mode.Get()) return self->m_mode->m_time;
    float none = lbl_8027CDA4;
    float& r = none;
    return r;
}

// 0x801955C8 (156 bytes)
inline void CPlayerObject::WallKnockbackAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2124 == 0) {
        self->Fall(1);
        return;
    }

    if (self->GetVelocityOverrideRemaining() <= lbl_8027CDA4 || TimeInMode(self) > self->m_parameters.m_wall.fWallKnockbackTimeToDecelerate) {
        self->SetMode(1);
    }
}

// 0x80195664 (48 bytes)
inline void CPlayerObject::WallKnockbackExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x80195694 (72 bytes)
inline void CPlayerObject::DeathSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->m_isDying = 1;
    CActorMode* ptr = self->m_mode.Get();
    int type = ptr ? ptr->m_current : 0;
    if (type == 0x7c) {
        self->GetJinxedCamera()->HaltYTravel();
    }
}

// 0x801956DC (4 bytes)
inline void CPlayerObject::DeathExit(CActor&) {}

// 0x801956E0 (4 bytes)
inline void CPlayerObject::FallToDeathSetup(CActor&) {}

// 0x801956E4 (4 bytes)
inline void CPlayerObject::FallToDeathAdvance(CActor&, float) {}

// 0x801956E8 (4 bytes)
inline void CPlayerObject::FallToDeathExit(CActor&) {}
extern "C" const float lbl_8027CDB0;
  // 0.5
extern "C" const float lbl_8027CDB4;
extern "C" float *fn_8022DBB4(float *a, float *b) __asm__("min_f___5x_stdFRCfRCf");

// 0x801956EC (160 bytes)
inline void CPlayerObject::OnFireSetup(CActor& actor) {
    CPlayerObject* object = static_cast<CPlayerObject*>(&actor);
    float frame_arg0;
    float frame_arg1;
    object->unknown112 = 1;
    object->SetupFireBounce();

    CActorHealth* physics = object->m_health.Get();
    float first = physics != 0
        ? physics->m_hitStunLeft
        : lbl_8027CDB4;
    float second = lbl_8027CDB0;

    frame_arg0 = first;
    frame_arg1 = second;
    float *result = fn_8022DBB4(&frame_arg0, &frame_arg1);
    float value = *result;

    object->AddHealthInfoIntermediate()->m_hitStunLeft = value;

    object->m_fireCount = 1;
    reinterpret_cast<int&>(object->m_pole) = 0;
    object->unknown2708 = second;
}

// 0x8019578C (4 bytes)
inline void CPlayerObject::OnFireExit(CActor&) {
    // Empty retail leaf confirmed by byte comparison.
}

// 0x80195790 (40 bytes)
inline void CPlayerObject::PutHeartInGateSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CActorMode* target = self->m_mode.Get();
    int valid = 1;
    if (target == 0) {
        valid = 0;
    }
    if (valid) {
        target->m_isLocked = 1;
    }
}
extern "C" void Release__6CActor(void*);

// 0x801957B8 (120 bytes)
inline void CPlayerObject::PutHeartInGateAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_animationHasEnded == 0) {
        return;
    }

    self->Release();

    CActorMode* physics = self->m_mode.Get();
    int hasPhys = (physics != 0);
    if (hasPhys) {
        physics->m_isLocked = 0;
    }

    self->SetMode(1);
}
extern "C" const float lbl_8027CDB8;
  // -1
extern "C" void Hold__6CActorFf(CActor* actor, float time);

// 0x80195830 (76 bytes)
inline void CPlayerObject::CelebrateHeartSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    LockMode(self, 1);
    Hold__6CActorFf(self, lbl_8027CDB8);
}

// 0x8019587C (108 bytes)
inline void CPlayerObject::CelebrateHeartAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_animationHasEnded) {
        LockMode(self, 0);
        self->SetMode(117);
    }
}
extern "C" const float lbl_8027CDBC;
  // -1
extern "C" const float lbl_8027CDC0;

// 0x801958E8 (144 bytes)
  // 0
inline void CPlayerObject::SoftLandingSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
    self->unknown2808 = lbl_8027CDBC;
    if (self->unknown2616 != 0) {
        self->PlayAnyModeAnimationFrom(self->unknown2616);
        self->m_animationMode = self->unknown2616;
        self->unknown2616 = 0;
    }
    self->SetTwitchAnimTimer();
    const float& zero = lbl_8027CDC0;
    self->unknown2624 = 0;
    self->unknown2628 = zero;
    self->ZeroPitchAndRoll();
}
extern "C" const float lbl_8027CDC4;

// 0x80195978 (152 bytes)
  // 0
inline void CPlayerObject::SoftLandingAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_animationHasEnded || !IsStickCentered(self, lbl_8027CDC4)) {
        self->SetMode(1);
    }
    IdleAdvance(actor, elapsed);
}

// 0x80195A10 (68 bytes)
inline void CPlayerObject::SoftLandingExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
    self->m_interests.m_isActive = 1;
}
extern "C" const float lbl_8027CDC8;

// 0x80195A54 (112 bytes)
  // 0
inline void CPlayerObject::HardLandingSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3& velocity = PhysicsOf(self)->m_velocity;
    float zero = lbl_8027CDC8;
    SetToZero(velocity, zero);
    self->m_desiredSpeed = zero;
    SetCrouched(self, 1);
}

// 0x80195AC4 (108 bytes)
inline void CPlayerObject::HardLandingAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_animationHasEnded) {
        if (ModeOf(self) == 112) {
            self->unknown2616 = 113;
        }
        self->SetMode(1);
    }
}

// 0x80195B30 (48 bytes)
inline void CPlayerObject::HardLandingExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x80195B60 (76 bytes)
inline void CPlayerObject::CancelJumpSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    PhysicsOf(self)->m_velocity.y = self->m_parameters.m_jump.fCancelJumpInitialYVelocity;
    self->unknown2668 = 1;
}

// 0x80195BAC (168 bytes)
inline void CPlayerObject::CancelJumpAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2668 & 1) {
        self->CalculateAirborneMovement(elapsed, 0);
    }
    if (self->unknown2612) {
        if (self->unknown2124) {
            self->SetMode(1);
        } else if (self->m_powerup == 1) {
            StartGliding__13CPlayerObjectFv(self);
        } else {
            self->SetMode(30);
        }
    }
}
extern "C" const float lbl_8027CDCC;

// 0x80195C54 (84 bytes)
  // 0
inline void CPlayerObject::ShockedSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    StopMoving(self, lbl_8027CDCC);
}

// 0x80195CA8 (4 bytes)
inline void CPlayerObject::ShockedExit(CActor&) {}

// 0x80195CAC (100 bytes)
inline void CPlayerObject::InhibitorShakeAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_inhibitorBreakValue < self->m_parameters.m_break.fBreakValueToBeginShakeMode || reinterpret_cast<CActorList*>(&self->m_inhibitors)->empty() == true) {
        self->SetMode(1);
    }
}
extern "C" const float lbl_8027CDD0;

// 0x80195D10 (64 bytes)
  // 0
inline void CPlayerObject::InhibitorShakeExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->m_yawStep = lbl_8027CDD0;
    SetCrouched(self, 0);
}

// 0x80195D50 (4 bytes)
inline void CPlayerObject::InhibitorBreakExit(CActor&) {}
extern "C" const float lbl_8027CDD4;

// 0x80195D54 (72 bytes)
  // 0
extern "C" inline void GrabbedBySumo__13CPlayerObjectFP6CActori(CPlayerObject* self, CActor* inhibitor, int kind) {
    self->m_inhibitorBreakValue = lbl_8027CDD4;
    self->m_inhibitorDecayTime = lbl_8027CDD4;
    self->unknown2788.Link(inhibitor);
    self->unknown2800 = kind;
}
extern "C" const float lbl_8027CDD8;
  // 0
extern "C" const float lbl_8027CDDC;

// 0x80195D9C (120 bytes)
  // 0.5

inline void CPlayerObject::BeginDangling(CActor* linkedActor, int storedActor) {
    m_inhibitorBreakValue = lbl_8027CDD8;
    m_inhibitorDecayTime = lbl_8027CDD8;
    unknown2788.Link(linkedActor);
    unknown2800 = storedActor;
    reinterpret_cast<int&>(m_pole) = 0;
    unknown2708 = lbl_8027CDDC;

    SetMode(0x36);
}

// 0x80195E14 (4 bytes)
inline void CPlayerObject::DangleSetup(CActor&) {}

// 0x80195E18 (4 bytes)
inline void CPlayerObject::DangleExit(CActor&) {}
extern "C" const float lbl_8027CDE0;

// 0x80195E1C (84 bytes)
  // 0
inline void CPlayerObject::InteractSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    StopMoving(self, lbl_8027CDE0);
}

// 0x80195E70 (72 bytes)
inline void CPlayerObject::InteractAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2612) {
        self->SetMode(1);
    }
}

// 0x80195EB8 (84 bytes)
inline void CPlayerObject::WaitForAnimEndThenGoToIdleMode(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->ReduceVelocity(elapsed);
    if (self->unknown2612) {
        self->SetMode(1);
    }
}
extern "C" const float lbl_8027CDE4;

// 0x80195F0C (104 bytes)
  // 0
inline void CPlayerObject::GetPowerupSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3& velocity = PhysicsOf(self)->m_velocity;
    float zero = lbl_8027CDE4;
    SetToZero(velocity, zero);
    self->LoseCurrentPowerup();
    self->m_privateSettings |= 0x01000000;
}

// 0x80195F74 (72 bytes)
inline void CPlayerObject::GetPowerupAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2612) {
        self->SetMode(1);
    }
}

// 0x80195FBC (44 bytes)
inline void CPlayerObject::GetGlidePowerupExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->m_powerup = 1;
    self->GivePowerup(static_cast<PlayerPowerupType>(1));
}

// 0x80195FE8 (44 bytes)
inline void CPlayerObject::GetStonePowerupExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->m_powerup = 2;
    self->GivePowerup(static_cast<PlayerPowerupType>(2));
}

// 0x80196014 (44 bytes)
inline void CPlayerObject::GetSwimPowerupExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->m_powerup = 3;
    self->GivePowerup(static_cast<PlayerPowerupType>(3));
}

// 0x80196040 (32 bytes)
inline void CPlayerObject::LosePowerupSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->ZeroPitchAndRoll();
}

// 0x80196060 (32 bytes)
inline void CPlayerObject::LosePowerupExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->LoseCurrentPowerup();
}

// 0x80196080 (52 bytes)
inline void CPlayerObject::LoseGlidePowerupSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->ZeroPitchAndRoll();
    self->LoseCurrentPowerup();
}

// 0x801960B4 (56 bytes)
inline void CPlayerObject::LoseGlidePowerupAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->SetMode(1);
}

// 0x801960EC (4 bytes)
inline void CPlayerObject::LoseGlidePowerupExit(CActor&) {}

// 0x801960F0 (52 bytes)
inline void CPlayerObject::LoseSwimPowerupSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->ZeroPitchAndRoll();
    self->LoseCurrentPowerup();
}

// 0x80196124 (72 bytes)
inline void CPlayerObject::LoseSwimPowerupAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_animationHasEnded) {
        self->SetMode(1);
    }
}

// 0x8019616C (4 bytes)
inline void CPlayerObject::LoseSwimPowerupExit(CActor&) {}

// 0x80196170 (52 bytes)
inline void CPlayerObject::LoseStonePowerupSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->ZeroPitchAndRoll();
    self->LoseCurrentPowerup();
}

// 0x801961A4 (88 bytes)
inline void CPlayerObject::LoseStonePowerupAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_animationHasEnded) {
        int mode = 1;
        if (self->unknown105 & 32) {
            mode = 65;
        }
        self->SetMode(mode);
    }
}

// 0x801961FC (4 bytes)
inline void CPlayerObject::LoseStonePowerupExit(CActor&) {}

// 0x80196200 (4 bytes)
inline void CPlayerObject::MountAdvance(CActor&, float) {}
extern "C" const float lbl_8027CDE8;

// 0x80196204 (84 bytes)
  // 0
inline void CPlayerObject::WarpGateModeAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    StopMoving(self, lbl_8027CDE8);
}
extern "C" const float lbl_8027CDEC;

// 0x80196258 (108 bytes)
  // 0
inline void CPlayerObject::CinemaCrouchSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
    StopMoving(self, lbl_8027CDEC);
}

// 0x801962C4 (48 bytes)
inline void CPlayerObject::CinemaCrouchExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x801962F4 (56 bytes)
inline void CPlayerObject::SkidToStopSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->m_animationMode = 224;
    SetCrouched(self, 1);
}

// 0x8019632C (48 bytes)
inline void CPlayerObject::SkidToStopExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}
extern "C" const float lbl_8027CDF0;

// 0x8019635C (108 bytes)
  // 0
inline void CPlayerObject::WallSneakIdleSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
    StopMoving(self, lbl_8027CDF0);
}

// 0x801963C8 (48 bytes)
inline void CPlayerObject::WallSneakIdleExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x801963F8 (48 bytes)
inline void CPlayerObject::WallSneakMoveSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
}

// 0x80196428 (48 bytes)
inline void CPlayerObject::WallSneakMoveExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}
extern "C" const float lbl_8027CDF4;

// 0x80196458 (108 bytes)
  // 0
inline void CPlayerObject::WallSneakPeekSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 1);
    StopMoving(self, lbl_8027CDF4);
}

// 0x801964C4 (48 bytes)
inline void CPlayerObject::WallSneakPeekExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}
extern "C" const float lbl_8027CDF8;

// 0x801964F4 (84 bytes)
  // 0
inline void CPlayerObject::IgniteGauntletsSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    StopMoving(self, lbl_8027CDF8);
}

// 0x80196548 (72 bytes)
inline void CPlayerObject::IgniteGauntletsAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_animationHasEnded) {
        self->SetMode(1);
    }
}

// 0x80196590 (40 bytes)
inline void CPlayerObject::IgniteGauntletsExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    Activate__17CVexxFireBallModeFi(&self->m_gauntlets, 1);
}
extern "C" const float lbl_8027CDFC;

// 0x801965B8 (136 bytes)
  // 0
inline void CPlayerObject::SmartBombSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    StopMoving(self, lbl_8027CDFC);
    self->StartAttack(static_cast<CPlayerAttack::PlayerAttackType>(4));
    SetCrouched(self, 1);
    SetVexxPowerLevel__11CJinxedGameFi(_g_JinxedGame, 0);
}

// 0x80196640 (72 bytes)
inline void CPlayerObject::SmartBombAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_animationHasEnded) {
        self->SetMode(1);
    }
}

// 0x80196688 (48 bytes)
inline void CPlayerObject::SmartBombExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    SetCrouched(self, 0);
}

// 0x801966B8 (104 bytes)
extern "C" inline void PositionPlayerOnLedge__13CPlayerObjectFv(CPlayerObject* self) {
    vector3 movement = GetPositionBetweenGrabbers__13CPlayerObjectFv(self);
    self->MovePlayerWhileShimmyingOrClimbing(movement, fPLAYER_SHIMMY_MOVE_TEST_WALL_CLEARANCE);
}

// 0x80196720 (68 bytes)
inline int CPlayerObject::IsFlinching() {
    CActorMode* s = m_mode.Get();
    int v = 0;
    int ret = 0;
    int b = (s == 0);
    if (!b) v = s->m_current;
    if (v == 0x69) goto yes;
    int v2;
    v2 = 0;
    if (!b) v2 = s->m_current;
    if (v2 == 0x6a) {
    yes:
        ret = 1;
    }
    return ret;
}

// 0x80196764 (176 bytes)
inline void CPlayerObject::HandleFlyModeJustStarted(float, float) {
    if (!m_bPlayerCanUseFlyMode__13CPlayerObject) {
        return;
    }
    if (VexxPowerLevel__11CJinxedGameCFv(_g_JinxedGame) >= VexxPowerLimit__11CJinxedGameCFv(_g_JinxedGame)) {
        return;
    }
    if (ModeOf(this) == 27) {
        SetMode(1);
    } else {
        SetMode(27);
    }
}
extern "C" const float lbl_8027CE24;

// 0x80196814 (184 bytes)
  // 0
inline void CPlayerObject::HandleJumpButtonPress(float, float) {
    int action = 0;
    if (IsPressed(this, 7) && (unknown2124 || ModeOf(this) == 80) && m_powerup != 2) {
        VectorOf<PendingButtonPress>* presses = reinterpret_cast<VectorOf<PendingButtonPress>*>(&m_pendingButtonPresses);
        if (presses->m_last - presses->m_first != 0 && presses->m_first->m_action == 7) {
            erase__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FPQ213CPlayerObject18PendingButtonPress(presses, presses->m_first);
        }
        action = 3;
    }
    AddPendingButtonPress(static_cast<ePlayerAction>(action));
    unknown2676 = lbl_8027CE24;
}

// 0x801968CC (8 bytes)
inline void CPlayerObject::HandleJumpButtonHold(float value, float) {
    unknown2676 = value;
}
extern "C" const float lbl_8027CE28;

// 0x801968D4 (116 bytes)
  // 0
inline void CPlayerObject::HandleActionButtonPress(float, float) {
    unknown2656 = lbl_8027CE28;
    int action = 1;
    if (IsPressed(this, 7) && unknown2124 && m_powerup != 2) {
        action = 2;
    }
    AddPendingButtonPress(static_cast<ePlayerAction>(action));
}

// 0x80196948 (36 bytes)
inline void CPlayerObject::HandleCrouchButtonPress(float, float) {
    AddPendingButtonPress(static_cast<ePlayerAction>(7));
}

// 0x8019696C (36 bytes)
inline void CPlayerObject::HandleMightyGauntletsButtonPress(float, float) {
    AddPendingButtonPress(static_cast<ePlayerAction>(13));
}

// 0x80196990 (144 bytes)
inline void CPlayerObject::HandleFirstPersonToggle(float, float) {
    CActorMode* p = m_mode.Get();
    bool isNull = (p == 0);
    int t1 = 0;
    int t2;
    if (!isNull) t1 = p->m_current;
    if (t1 == 26) goto off;
    t2 = 0;
    if (!isNull) t2 = p->m_current;
    if (t2 == 215) goto off;
    if (unknown3036 == 0) goto cont;
off:
    FirstPersonOff();
    goto end;
cont:
    if (CanGoToFirstPersonMode()) FirstPersonOn();
end:
    ;
}

// 0x80196A20 (12 bytes)
inline void CPlayerObject::FirstPersonOff() {
    m_firstPersonIsOff = 1;
}

// 0x80196A2C (12 bytes)
inline void CPlayerObject::BattleCamOn() {
    m_battleCamIsOn = 1;
}

// 0x80196A38 (64 bytes)
inline void CPlayerObject::BattleCamOff() {
    m_battleCamIsOn = 0;
    CJinxedCamera* obj = GetJinxedCamera();
    obj->RemoveAllActorsToKeepInView();
}

// 0x80196A78 (8 bytes)
inline char* CPlayerObject::Summarize(char* value, int) const {
    return value;
}

// 0x80196A80 (4 bytes)
inline void CPlayerObject::PlayerPrintDebugInfo() {
    // Empty retail leaf confirmed by byte comparison.
}
struct Sub {
    int pad;
    int val;
};

// 0x80196A84 (140 bytes)
inline int CPlayerObject::IsOnWaterSurface() const {
    int ret = 0;
    int c = IsUnderwater__13CPlayerObjectCFv(const_cast<CPlayerObject*>(this));
    Sub* s2 = (Sub*)c;
    if (c != 0) {
        ret = 1;
    } else {
        Sub* s = reinterpret_cast<Sub*>(m_mode.Get());

        int either = 0;
        int v = 0;
        int b = (s == 0);
        s2 = s;
        if (!b) v = s2->pad;
        if (v == 0x3F) goto hit;
        {
            int v2 = 0;
            s2 = (Sub*)v2;
            if (!b) v2 = s->pad;
            s2 = (Sub*)v;
            if (v2 != 0x40) goto miss;
        }
    hit:
        either = 1;
    miss:
        if (either) ret = 1;
    }
    return ret;
}

// 0x80196B10 (124 bytes)
inline int CPlayerObject::WasInWater() const {
    int ret = 0;
    int c = WasUnderwater__13CPlayerObjectCFv(const_cast<CPlayerObject*>(this));
    Sub* s2 = (Sub*)c;
    if (c != 0) {
        ret = 1;
    } else {
        Sub* s = reinterpret_cast<Sub*>(m_mode.Get());
        int v = 0;
        int b = (s == 0);
        s2 = s;
        if (!b) v = s2->val;
        if (v == 0x3F) {
            ret = 1;
        } else {
            int v2 = 0;
            s2 = (Sub*)v2;
            if (!b) v2 = s->val;
            s2 = (Sub*)v;
            if (v2 == 0x40) {
                ret = 1;
            }
        }
    }
    return ret;
}
extern "C" const float lbl_8027CE78;
  // 0
struct CWaterForce;
extern "C" void UpdateSwimStroke__13CPlayerObjectFRQ213CPlayerObject10SwimStrokef(CPlayerObject* self, CWaterForce& force, float elapsed);

// 0x80196B8C (124 bytes)
inline void CPlayerObject::UpdateSwimStrokes(float strength) {
    float sum = lbl_8027CE78;
    float* value = (float*)(reinterpret_cast<char*>(this) + 0xC58);
    char* current = reinterpret_cast<char*>(this) + 0xC4C;
    for (int i = 5; i != 0; i--) {
        UpdateSwimStroke__13CPlayerObjectFRQ213CPlayerObject10SwimStrokef(this, *reinterpret_cast<CWaterForce*>(current), strength);
        sum += *value;
        value += 4;
        current += 0x10;
    }
    m_swimForce = sum;
}

// 0x80196C08 (32 bytes)
inline float CPlayerObject::SwimForceScale() {
    int mode = m_powerup;
    float divisor = m_parameters.m_swim.fMaxUnderwaterSwimForce;
    if (mode == 3)
        divisor = m_parameters.m_swim.fPowerupMaxUnderwaterSwimForce;
    return m_swimForce / divisor;
}

// 0x80196C28 (76 bytes)
inline float CPlayerObject::SwimmingTurnRate() {
    int mode = m_powerup;
    bool isMode3 = (mode == 3);
    float lower = m_parameters.m_swim.fUnderwaterTurnRate;
    if (isMode3)
        lower = m_parameters.m_swim.fPowerupUnderwaterTurnRate;
    float upper = m_parameters.m_swim.fUnderwaterMaxTurnRate;
    if (isMode3)
        upper = m_parameters.m_swim.fPowerupUnderwaterMaxTurnRate;
    float diff = upper - lower;
    float divisor = m_parameters.m_swim.fMaxUnderwaterSwimForce;
    if (isMode3)
        divisor = m_parameters.m_swim.fPowerupMaxUnderwaterSwimForce;
    float scale = m_swimForce / divisor;
    return lower + scale * diff;
}
extern "C" const float lbl_8027CE7C;
  // 0.34999999
extern "C" const float lbl_8027CE80;
  // 0
static inline vector3 World(const CActor* actor, const vector3& p) { return actor->WorldPosition(p); }
static inline void* Fluid(const CActor* actor, const vector3& p) { return FluidRegionContaining__6CLevelCFRC7vector3(actor->m_level, actor->WorldPosition(p)); }

// 0x80196C74 (108 bytes)
extern "C" inline bool HeadOutOfTheWater__13CPlayerObjectFv(CPlayerObject* self) {
    vector3 local(lbl_8027CE80, lbl_8027CE7C, lbl_8027CE80);
    vector3 position = World(self, local);
    return FluidRegionContaining__6CLevelCFRC7vector3(self->m_level, position) == 0;
}
extern "C" const float lbl_8027CE84;

// 0x80196CE0 (32 bytes)
  // 1
inline float CPlayerObject::FrictionUnderfoot() const {
    if (m_groundCollision == 0) {
        return lbl_8027CE84;
    }
    return m_groundFriction;
}
extern "C" const float lbl_8027CE94;

// 0x80196D00 (24 bytes)
  // 0.5
inline float CPlayerObject::PoleTopExtent(CActor* entry) {
    return entry->m_position.y +
        entry->m_scale.y * lbl_8027CE94;
}
extern "C" const float lbl_8027CE98;

// 0x80196D18 (28 bytes)
  // 0.5
inline float CPlayerObject::PoleBottomExtent(CActor* entry) {
    return entry->m_position.y -
        entry->m_scale.y * lbl_8027CE98;
}
extern "C" const float lbl_8027CE9C;

// 0x80196D34 (44 bytes)
  // 0
inline float CPlayerObject::DistanceFromRootToBottomOfFeet() const {
    float f = vPLAYER_COLL_SPHERE_FEET_POS.y;
    if (f < lbl_8027CE9C) {
        f = -f;
    }
    return f + fPLAYER_COLL_SPHERE_FEET_RADIUS;
}

// 0x80196D60 (140 bytes)
inline void CPlayerObject::TurnPlayerByRadians(float dt) {
    m_oldParts |= 2;
    m_rotation.EditAngles().y += dt;
}
extern "C" const float lbl_8027CEA0;

// 0x80196DEC (140 bytes)
extern "C" inline float OrientationOfPlayerTowardsPole__13CPlayerObjectCFP6CActor(CPlayerObject* self, CActor* other) {
    vector3 away(other->m_position);
    const vector3& from = self->m_position;
    away -= from;
    return x_ModAngle__Ff(Yaw(away) + lbl_8027CEA0);
}

// 0x80196E78 (100 bytes)
inline int CPlayerObject::SetMode(const char* arg) {
    int res = 0;
    if (arg != 0) {
        const CActorModeInfo* p = ModeInfo(arg);
        if (p != 0) {
            res = SetMode(p->m_id);
        }
    }
    return res;
}

// 0x80196EDC (56 bytes)
inline const PlayerModeDataStruct* CPlayerObject::GetModeData(eMascotAIMode id) const {
    for (int i = 0; i < 194; i++) {
        if (lbl_8031D470[i].m_mode == id) {
            return &lbl_8031D470[i];
        }
    }
    return 0;
}

// 0x80196F14 (104 bytes)
inline void CPlayerObject::SetModeData(const PlayerModeDataStruct* param) {
    if (m_powerup == 2) {
        SetGravityEffect__13CPlayerObjectFf(this, fPLAYER_GRAVITY_EFFECT * m_parameters.m_stoneAndGlide.fStoneGravityScale);
    } else {
        SetGravityEffect__13CPlayerObjectFf(this, param->m_gravity);
    }
    m_physics->m_friction = param->m_friction;
}

// 0x80196F7C (16 bytes)
inline void CPlayerObject::NoHeightTuningOnJump() {
    unknown2668 &= ~2;
}
// 0x80196F8C (164 bytes)
inline void CPlayerObject::SetStepping(int enabled, float up, float down) {
    // One variable for all three reads: the compiler then keeps both branches of each.
    CGroundStepper* found;
    UseStep__6CActorFi(this, enabled);
    if (enabled) {
        CGroundStepper* first;
        CGroundStepper* second;
        CGroundStepper* third;
        CActorSpecialties* specialties;
        CActorSpecialties* last;
        specialties = m_specialties.Get();
        if (specialties) {
            found = specialties->m_stepper;
            first = found;
        } else {
            first = 0;
        }
        first->m_up = up;
        specialties = m_specialties.Get();
        if (specialties) {
            found = specialties->m_stepper;
            second = found;
        } else {
            second = 0;
        }
        second->m_down = down;
        last = m_specialties.Get();
        if (last) {
            found = last->m_stepper;
            third = found;
        } else {
            third = 0;
        }
        third->m_height = up;
    }
}

// 0x80197030 (72 bytes)
inline int CPlayerObject::ShouldBeginGliding() {
    int res = 0;
    if (m_powerup == 1) {
        if (GroundClearanceToGlide() != 0) {
            res = 1;
        }
    }
    return res;
}
extern "C" const float lbl_8027CEA4;

// 0x80197078 (48 bytes)
  // 0
inline int CPlayerObject::SurfaceIsWall(vector3 entry) const {
    float value = entry.y;
    if (value < lbl_8027CEA4)
        value = -value;
    return value < fPLAYER_MIN_WALL_SLOPE_NORMAL_Y;
}

// 0x801970A8 (184 bytes)
inline int CPlayerObject::DetermineCurrentWalkMode() const {

    float value = CalculateDesiredHorizontalVelocityScale() * CurrentRateOfDeceleration();
    if (value < m_parameters.m_run.unknown656)
        goto ret1;
    if (value < m_parameters.m_run.fMaxHVelocitySneak)
        return 2;
    if (value < m_parameters.m_run.fMaxHVelocityWalk)
        return 3;
    if (value < m_parameters.m_run.fMaxHVelocityJog)
        return 4;
    if (m_powerup == 2) {
        if (value > m_parameters.m_run.fMaxHVelocityRun)
            return 36;
        goto ret1;
    }
    return 5;
ret1:
    return 1;
}
extern "C" const float lbl_8027CEA8;
static inline bool IsWallSlope(vector3 normal, const float& zero) {
    if (Abs(normal.y, zero) < fPLAYER_MIN_WALL_SLOPE_NORMAL_Y) {
        return true;
    }
    return false;
}

// 0x80197160 (184 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" inline int IsBlockedByWall__13CPlayerObjectF7vector3RC7vector3R10CCollision(CPlayerObject* self, vector3 position, const vector3& movement, CCollision& collision) {
    int isBlocked = 0;
    const float& zero = lbl_8027CEA8;
    if (self->m_level->FindClosestBlockingCollisionFromSphere(collision, self, 3, position, movement, zero)) {
        if (IsWallSlope(vector3(collision.m_contact.m_normal), lbl_8027CEA8)) {
            isBlocked = 1;
        }
    }
    return isBlocked;
}

// 0x80197218 (84 bytes)
inline int CPlayerObject::InFallingMode() const {
    const int* mode = *reinterpret_cast<const int* const*>(&m_mode);
    int value = 0;
    if (mode != 0) {
        value = *mode;
    }
    if (value == 0x1E || value == 0x0B || value == 0x21 ||
        value == 0x22 || value == 0x23 || value == 0x54)
    {
        return 1;
    }
    return 0;
}

// 0x8019726C (12 bytes)
inline void CPlayerObject::HandleEndOfAnimation() {
    unknown2612 = 1;
}

// 0x80197278 (8 bytes)
inline float CPlayerObject::Noise() const {
    return unknown2216;
}

// 0x80197280 (8 bytes)
inline void CPlayerObject::SetNoise(float noise) {
    unknown2216 = noise;
}

// 0x80197288 (64 bytes)
inline void CPlayerObject::AddNoise(float noise) {
    unknown2216 = x_std::max(noise, unknown2216);
}

// 0x801972C8 (112 bytes)
inline int CPlayerObject::CheckForCarriedActorDisappearing() {
    if (m_isCarrying != 0 &&
        m_carried == 0)
    {
        m_isCarrying = 0;
        m_privateSettings &= ~0x01000000U;
        SetMode(1);
        return 1;
    }
    return 0;
}

// 0x80197338 (200 bytes)
inline int CPlayerObject::ActorProximityAllowsActivation(const CActor& actor) const {
    vector3 delta;
    vector3* d = &delta;
    *d = actor.m_position;
    const vector3* base = &m_position;
    d->x -= base->x;
    d->y -= base->y;
    d->z -= base->z;
    if (x_sqrt__Ff(d->x * d->x + d->y * d->y + d->z * d->z) < fPLAYER_MAX_ACTOR_ACTIVATE_DISTANCE)
        if (YawTo(actor) < rPLAYER_MAX_ACTOR_ACTIVATE_YAW_DIFFERENCE) return 1;
    return 0;
}

// 0x80197400 (120 bytes)
inline void CPlayerObject::StartAttack(CPlayerAttack::PlayerAttackType attack) {
    unknown1980 = attack;
    ++unknown1984;
    unknown1988 = 0;
    const int* mode = *reinterpret_cast<const int* const*>(&m_mode);
    bool missing=mode==0;
    int current = !missing ? *mode : 0;
    if(current!=0xDC) { int second=0; if(!missing)second=*mode; if(second!=0xDF) m_target.Link(0); }
}

// 0x80197478 (12 bytes)
inline void CPlayerObject::EndAttack() {
    unknown1988 = 4;
}
extern "C" void __ct__17safe_ptr_6CActor_FP6CActor(void*, void*);
extern "C" void remove__Q25x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FRC17safe_ptr_6CActor_(void*, void*);

// 0x80197484 (196 bytes)
inline int CPlayerObject::HandleMessage(CActor* arg2, int arg3, const void* first, const void* second) {
    switch (arg3) {
    case 5:
        ContactWithInhibitor(arg2);
        break;
    case 7: {
        char tmp[16];
        __ct__17safe_ptr_6CActor_FP6CActor(tmp, arg2);
        remove__Q25x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FRC17safe_ptr_6CActor_(&m_inhibitors, tmp);
        destroy_safe_actor_pointer(tmp, 2);
        break;
    }
    case 9: {
        unknown2788.Link(0);
        void* game = _g_JinxedGame;
        int x = unknown2804;
        unknown2800 = 1;
        SetHistoryItem__5CGameFUiiiiiP6CLevel(game, x, -10, 0, 0, 1, 0);
        break;
    }
    default:
        CActor::HandleMessage(arg2, arg3, first, second);
        break;
    }
    return 0;
}

// 0x80197548 (44 bytes)
extern "C" inline void SetGravityEffect__13CPlayerObjectFf(CPlayerObject* self, float gravity) {
    self->m_interests.unknown100 = gravity;
    self->SetGravityEffect(gravity);
}
extern "C" const float lbl_8027CEAC;
extern "C" void push_back__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(void*, const void*);
struct safe_ptr {
    char data[12];
    safe_ptr(CActor* actor) __asm__("__ct__17safe_ptr_6CActor_FP6CActor");
    ~safe_ptr() __asm__("_._t8safe_ptr1Z6CActor");
};

// 0x80197574 (116 bytes)
inline void CPlayerObject::ContactWithInhibitor(CActor* actor) {
    void* list = &m_inhibitors;
    if (safe_list_empty(list) != 0) {
        float zero = lbl_8027CEAC;
        m_inhibitorBreakValue = zero;
        m_inhibitorDecayTime = zero;
    }
    safe_ptr sp(actor);
    push_back__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(list, &sp);
}
extern "C" const float lbl_8027CEB0;

// 0x801975E8 (184 bytes)
  // 0
inline void CPlayerObject::UpdateInhibitorBreakValue(float step, int) {
    if (m_carried == 0 && TestForJoystickDirectionSnap() != 0) {
        float z = lbl_8027CEB0;
        m_inhibitorBreakValue = m_inhibitorBreakValue + m_parameters.m_break.fBreakIncrease;
        m_inhibitorDecayTime = z;
    } else {
        float val = m_inhibitorDecayTime + step;
        m_inhibitorDecayTime = val;
        if (val > m_parameters.m_break.fBreakDecreaseTimeout) {
            float sub = m_inhibitorBreakValue - m_parameters.m_break.fBreakDecrease;
            m_inhibitorBreakValue = sub;
            float z = lbl_8027CEB0;
            float clamped = z;
            if (sub >= z) clamped = sub;
            m_inhibitorBreakValue = clamped;
            m_inhibitorDecayTime = z;
        }
    }
}
extern "C" const double lbl_8027CEB8;
  // 0
extern "C" const float lbl_8027CEC0;
  // 29
extern "C" const float lbl_8027CEC4;
  // 0
extern "C" const double lbl_8027CEC8;
  // 29
extern "C" const double lbl_8027CED0;
struct FrameLocals {
    double intpart;
};

// 0x801976A0 (208 bytes)
inline float CPlayerObject::GetLiftActorRotationForTime(float t) {
    FrameLocals locals;
    locals.intpart = lbl_8027CEB8;
    double dprod = (double)(t * lbl_8027CEC0);
    double frac = x_modf__FdPd(&locals.intpart, dprod);

    if (t < lbl_8027CEC4 || locals.intpart >= lbl_8027CEC8) {
        return m_climbLeans[29];
    }

    int i0 = (int)locals.intpart;
    int i1 = (int)(locals.intpart + lbl_8027CED0);
    float a = m_climbLeans[i0];
    float b = m_climbLeans[i1];
    float f = (float)frac;
    return a + (b - a) * f;
}

// 0x80197770 (16 bytes)
inline void CPlayerObject::UpdateTimeSinceLastLanding(float delta) {
    float* accumulated = &m_timeSinceLanding;

    *accumulated = *accumulated + delta;
}

// 0x80197780 (44 bytes)
inline int CPlayerObject::HealthInHistory() {
    return HistoryItemValue__5CGameFUi(_g_JinxedGame, m_healthItem);
}

// 0x801977AC (68 bytes)
inline void CPlayerObject::SetHealthInHistory(int val) {
    SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, m_healthItem, val, 0, 0, 1, 0);
}

// 0x801977F0 (44 bytes)
inline int CPlayerObject::LivesLeft() {
    return HistoryItemValue__5CGameFUi(_g_JinxedGame, m_livesItem);
}

// 0x8019781C (68 bytes)
inline void CPlayerObject::SetLivesLeft(int val) {
    SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, m_livesItem, val, 0, 0, 1, 0);
}

// 0x80197860 (28 bytes)
inline void CPlayerObject::SetSuggestedDeathMode(eMascotAIMode value) {

    if (value != 0) {
        unknown2108 = value;
    } else {
        unknown2108 = 0x6C;
    }
}
extern "C" { extern const CProperty MemberProperties__13CPlayerObject[]; }
extern "C" int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);

// 0x8019787C (104 bytes)
inline int CPlayerObject::ParseProperty(CTextFileParser& parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, this, MemberProperties__13CPlayerObject)) {
        res = 1;
    } else if (CActor::ParseProperty(parser)) {
        res = 1;
    }
    return res;
}
extern "C" const float lbl_8027CED8;

// 0x801978E4 (60 bytes)
  // 0
inline void CPlayerObject::AddPendingButtonPress(CPlayerObject::ePlayerAction id) {
    PendingButtonPress press;
    press.m_action = id;
    press.m_age = lbl_8027CED8;
    push_back__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FRCQ213CPlayerObject18PendingButtonPress(&m_pendingButtonPresses, press);
}

// 0x80197920 (96 bytes)
inline int CPlayerObject::AttemptToHandleFlareKick() {
    // INFERRED, approved exception (see AGENTS.md): the block that runs once, as a macro of the original could have made it. Only it gives the order of the first
    // two instructions of retail. It has no effect, and a port can drop it.
    do {
        int mode = VexxPowerIsOn__11CJinxedGameCFv(_g_JinxedGame) ? 211 : 91;
        SetMode(mode);
    } while (0);
    return 1;
}

// 0x80197980 (60 bytes)
inline int CPlayerObject::AttemptToHandleSwanDive() {
    SetMode(92);
    return 1;
}
extern "C" const float lbl_8027CEDC;

// 0x801979BC (64 bytes)
  // 0
// Name INFERRED (not recovered): describes what the code does.
inline void CPlayerObject::HandleSwingAgainButtonPress(float, float) {
    PendingButtonPress press;
    press.m_action = 11;
    press.m_age = lbl_8027CEDC;
    push_back__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FRCQ213CPlayerObject18PendingButtonPress(&m_pendingButtonPresses, press);
}

// 0x801979FC (56 bytes)
extern "C" inline void StartGliding__13CPlayerObjectFv(CPlayerObject* self) {
    self->SetMode(33);
}
extern "C" const float lbl_8027CEF4;

// 0x80197A34 (124 bytes)
  // 0
inline void CPlayerObject::ZeroPitchAndRoll() {
    radian3 q = m_rotation.Angles();
    q.x = lbl_8027CEF4;
    q.z = lbl_8027CEF4;
    SetRotations(q);
}

// 0x80197AB0 (184 bytes)
inline CJinxedCamera* CPlayerObject::GetJinxedCamera() {
    ActorRef* camera = &m_camera;
    if (camera->m_target == 0) {
        CActor* actor = m_level->Camera(0);
        CActor* target;
        if (actor != 0) {
            const CActor::dynamic_cast_info_type* info = actor->dynamic_cast_info();
            const CActor::dynamic_cast_info_type* type = &m_dynamic_cast_info__13CJinxedCamera;
            int isType = (type == info) ||
                (info != 0 && CActor::dynamic_cast_type_is_in_hierarchy(type, info->m_parent) != 0);
            if (isType == 0) {
                target = 0;
            } else {
                target = actor;
            }
        } else {
            target = 0;
        }
        camera->Link(target);
    }
    return static_cast<CJinxedCamera*>(m_camera.Get());
}

// 0x80197B68 (176 bytes)
inline vector3 CPlayerObject::CameraTrackingPosition() {
    vector3 result = m_trackingOffset;
    vector3* pos = &m_position;
    CActorMode* phys = m_mode.Get();

    result += *pos;

    int type;
    if (phys != 0) {
        type = phys->m_current;
    } else {
        type = 0;
    }
    if (type == 27) {
        result.y = pos->y;
    } else {
        result.y = m_trackingY;
    }
    return result;
}

// 0x80197C18 (192 bytes)
inline CActor* CPlayerObject::CheckForSpecialCarrier() const {
    CActorMode* sub = m_mode.Get();
    int mode = 0;
    if (sub != 0) {
        mode = sub->m_current;
    }
    switch (mode) {
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
        return m_grip.m_left;

    case 0x49:
    case 0x4a:
    case 0x4b:
        return m_pole;

    case 0x4c:
        return m_pole;

    case 0x50:
        return m_pole;

    case 0x2a:
    case 0x2c:
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x31:
    case 0x33:
    case 0x34:
    case 0x35: {
        CWallClimber* ptr = m_leftClimber;
        return ptr->m_carrier.Get();
    }

    default:
        return 0;
    }
}
extern "C" const float lbl_8027CEF8;
  // 0
extern "C" const float lbl_8027CEFC;
typedef void (*VFn)(void*, int);
struct Entry {
    short delta;
    short pad;
    VFn fn;
};

// 0x80197CD8 (160 bytes)
inline void CPlayerObject::HandleNudge(unsigned int flags, float f) {
    CActor::HandleNudge(flags, f);

    char* vtable;
    int mode;
    if (flags & 1) {
        vtable = *(char**)(reinterpret_cast<char*>(this) + 0x260);
        mode = 100;
    } else if (flags & 2) {
        vtable = *(char**)(reinterpret_cast<char*>(this) + 0x260);
        mode = 101;
    } else {
        return;
    }
    // SetMode, with one call for both modes
    Entry* entry = (Entry*)(vtable + 0x260);
    entry->fn(reinterpret_cast<char*>(this) + entry->delta, mode);

    m_airControlLockoutTime = f;
    const float& none = lbl_8027CEF8;
    float control = none;
    if (f == control) control = lbl_8027CEFC;
    m_airControl = control;
    m_touchFrame = m_level->m_frame;
}
extern "C" bool IsPlayerInFuryAttackMode__13CPlayerObjectCFv(CPlayerObject* self);

// 0x80197D78 (192 bytes)
inline void CPlayerObject::HandleCreatureAttacked(CPlayerAttack::PlayerAttackType mode, CCreature* actor, int flag) {
    switch (mode) {
    case 1: {
        unknown1380 = mode;
        if (IsPlayerInFuryAttackMode__13CPlayerObjectCFv(this) == 0) {
            ActorRef* sp = &m_target;
            void* target;
            if (flag == 0 || (*(int*)(reinterpret_cast<char*>(actor) + 0x268) & 0x100) == 0) {
                target = 0;
            } else {
                int b = 1;
                if ((*(unsigned int*)(reinterpret_cast<char*>(actor) + 0x34) & 0x40) == 0)
                    b = 0;
                if (b != 0)
                    target = 0;
                else
                    target = actor;
            }
            sp->Link(static_cast<CActor*>(target));
        }
        break;
    }
    case 2:
        *(int*)(unknown1384) = 1;
        break;
    case 3:
        *(int*)(reinterpret_cast<char*>(this) + 0x56c) = 1;
        break;
    }
}
extern "C" const float lbl_8027CF00;

// 0x80197E38 (56 bytes)
  // 0
inline void CPlayerObject::HandleBeingCrushed(CActor* actor) {
    if (!(m_crushTimer <= lbl_8027CF00)) {
        return;
    }
    StartCrushResponse(actor);
}
extern "C" const float lbl_8027CF04;
  // 0.30000001
extern "C" const float lbl_8027CF08;

// 0x80197E70 (132 bytes)
inline void CPlayerObject::StartCrushResponse(CActor* actor) {

    const float& amount = lbl_8027CF08;
    m_crushTimer = lbl_8027CF04;
    unknown3472.Link(actor);
    float dmg = amount;
    m_privateSettings |= 2;
    CDamageInfo damage(dmg, 2);
    HandleDamage(damage, 1);
    ClearShove();
}
extern "C" const float lbl_8027CF0C;

// 0x80197EF4 (120 bytes)
  // 0

inline void CPlayerObject::UpdateCrushResponse(float dt) {
    if (!(m_crushTimer > lbl_8027CF0C)) {
        return;
    }
    float rem = m_crushTimer - dt;
    m_crushTimer = rem;
    if (!(rem <= lbl_8027CF0C)) {
        return;
    }
    if ((Flags__6CLevelCFv(m_level) & 0x10) != 0) {
        return;
    }
    unknown3472.Link(0);
    m_privateSettings &= ~2;
}

// 0x80197F6C (176 bytes)
inline int CPlayerObject::ShouldCollideWith(const CActor& target) const {
    if (Flags__6CLevelCFv(m_level) & 0x10) {
        MiniGame::CMiniGameReferee* referee = *(MiniGame::CMiniGameReferee**)(reinterpret_cast<char*>(m_level) + 0x3ac);
        if (referee->NoCollisionWith(this, &target) != 0) {
            return 0;
        }
    }

    CActorMode* sub = m_mode.Get();
    int type = sub != 0 ? sub->m_current : 0;
    if (type == 0x29 && &target == m_grip.m_left) {
        return 0;
    }

    return unknown3472.m_target != &target;
}

// 0x8019801C (56 bytes)
inline int CPlayerObject::ModeAfterSkidComplete() {
    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(&unknown1328, 7) == 0) {
        return 1;
    }
    return 0x18;
}
extern "C" const float lbl_8027CF10;
  // 0
extern "C" const float lbl_8027CF14;

// 0x80198054 (40 bytes)
  // 1
inline void CPlayerObject::PauseDrowningTimer(int flag) {
    if (flag) {
        m_drowningRate = lbl_8027CF10;
        return;
    }
    m_drowningRate = lbl_8027CF14;
}
extern "C" int InterLevelPortal__7CPortalCFv(void* portal);

// 0x8019807C (72 bytes)
inline void CPlayerObject::HandleImpendingPortalCrossing(CPortal* portal) {
    CActor::HandleImpendingPortalCrossing(portal);
    if (InterLevelPortal__7CPortalCFv(portal) != 0) {
        m_id = 0;
    }
}
extern "C" const float lbl_8027CF18;
  // 0
extern "C" const float lbl_8027CF1C;
  // 0.0099999998
extern "C" const float lbl_8027CF20;

// 0x801980C4 (172 bytes)
  // 0.001
inline float CPlayerObject::RunningUphill() const {
    float ret = lbl_8027CF18;
    const CBasicPhysics* phys = m_physics;
    vector3 vel = phys ? phys->m_velocity : CActor::m_ZeroVector;
    vel.y = lbl_8027CF18;

    if (unknown2124 != 0 && vel.LengthSquared() > lbl_8027CF1C)
    {
        float val = m_moveDirection.y;
        if (val > lbl_8027CF20)
        {
            ret = val / fPLAYER_MIN_WALL_SLOPE_NORMAL_Y;
        }
    }
    return ret;
}

// 0x80198170 (40 bytes)
extern "C" inline void TwitchIdleAnimsOn__13CPlayerObjectFv(CPlayerObject* self) {
    self->unknown620 = 1;
    self->SetTwitchAnimTimer();
}

// 0x80198198 (12 bytes)
inline void CPlayerObject::TwitchIdleAnimsOff() {
    unknown620 = 0;
}

// 0x801981A4 (56 bytes)
inline void CPlayerObject::SetTwitchAnimTimer() {
    m_twitchAnimTimer = x_frand__Fff(m_parameters.m_twitch.fMinTimeBetweenIdleTwitches, m_parameters.m_twitch.fMaxTimeBetweenIdleTwitches);
}
extern "C" const float lbl_8027CF34;

// 0x801981DC (144 bytes)
  // 0
inline int CPlayerObject::BeginIdleTwitchAnim(float dt) {
    if (unknown620 != 0 && static_cast<unsigned int>(m_animationMode) <= 1) {
        float v = m_twitchAnimTimer - dt;
        m_twitchAnimTimer = v;
        if (v <= lbl_8027CF34) {
            int state = GetRandomIdleTwitchAnimMode();
            m_animationMode = state;
            PlayAnyModeAnimationFrom(m_animationMode);
            m_interests.m_isActive = 0;
            m_twitchAnimTimer =
                x_frand__Fff(m_parameters.m_twitch.fMinTimeBetweenIdleTwitches, m_parameters.m_twitch.fMaxTimeBetweenIdleTwitches);
        }
    }
    return 0;
}
extern "C" const float lbl_8027CF38;

// 0x8019826C (76 bytes)
  // 0
inline int CPlayerObject::TestForJoystickDirectionSnap() const {
    float dot = m_heading.Dot(unknown1484);
    int res = 0;
    if (dot < lbl_8027CF38) {
        res = 1;
    }
    return res;
}
extern "C" bool ClearanceForGroundBlast__13CPlayerObjectCFv(const CPlayerObject* self);

// 0x801982B8 (92 bytes)
// Name INFERRED (not recovered): describes what the code does.
extern "C" inline int CanGroundBlast__13CPlayerObjectCFv(CPlayerObject* self) {
    int isFree = 0;
    if (self->unknown2832 && ClearanceForGroundBlast__13CPlayerObjectCFv(self)) {
        bool isStone = self->m_powerup == 2;
        isFree = !isStone;
    }
    return isFree;
}

// 0x80198314 (64 bytes)
inline CActor* CPlayerObject::GetMiniGameAI() const {
    if (Flags__6CLevelCFv(m_level) & 0x10) {
        return static_cast<CActor*>(m_miniGameAI);
    }
    return 0;
}

// 0x80198354 (40 bytes)
extern "C" inline bool IsPlayerInLedgeGrabMode__13CPlayerObjectCFv(CPlayerObject* self) {
    int mode = ModeOf(self);
    return mode >= 38 && mode <= 40;
}

// 0x8019837C (80 bytes)
extern "C" inline int IsPlayerInSneakMode__13CPlayerObjectCFv(CPlayerObject* self) {
    int mode = ModeOf(self);
    return mode == 2 || mode == 230 || mode == 231 || mode == 232 || mode == 233 || mode == 234;
}

// 0x801983CC (40 bytes)
extern "C" inline bool IsPlayerInFuryAttackMode__13CPlayerObjectCFv(CPlayerObject* self) {
    unsigned int mode = ModeOf(self);
    return mode >= 220 && mode <= 223;
}
extern "C" const float lbl_8027CF3C;

// 0x801983F4 (104 bytes)
  // 0
inline void CPlayerObject::HandleRootTranslate(const vector3& in_vec) {
    vector3 vec = in_vec;
    if (unknown3360 != 0 || unknown2380 != 0) {
        vec.x = lbl_8027CF3C;
        vec.z = lbl_8027CF3C;
    }
    CActor::HandleRootTranslate(vec);
}
extern "C" const float lbl_8027CF40;
  // 5.25
extern "C" const float lbl_8027CF44;
  // 3.75
extern "C" const float lbl_8027CF48;
  // 2.25
extern "C" const float lbl_8027CF4C;
  // 0.69999999
extern "C" const float lbl_8027CF50;
  // 0
extern "C" const float lbl_8027CF54;

// 0x8019845C (240 bytes)
  // -1
inline int CPlayerObject::DesiredWalkAnimPair(float val, float& outFrac) const {
    (void)this;
    int tier;
    if (val > lbl_8027CF40) {
        tier = 5;
    } else if (val > lbl_8027CF44) {
        tier = 4;
    } else if (val > lbl_8027CF48) {
        tier = 3;
    } else {
        int t = 1;
        if (val > lbl_8027CF4C) {
            t = 2;
        }
        tier = t;
    }

    float low = lbl_8027CF50;
    outFrac = low;
    if (tier >= 2 && tier <= 4) {
        float high = lbl_8027CF54;
        switch (tier) {
        case 2:
            low = lbl_8027CF4C;
            high = lbl_8027CF48;
            break;
        case 3:
            low = lbl_8027CF48;
            high = lbl_8027CF44;
            break;
        case 4:
            low = lbl_8027CF44;
            high = lbl_8027CF40;
            break;
        }
        outFrac = (val - low) / (high - low);
    }
    return tier;
}

// 0x8019854C (68 bytes)
inline void CPlayerObject::UpdateDuringPerformance(float dt) {
    ManageCamera(dt);
    CActor::UpdateDuringPerformance(dt);
}
extern "C" const float lbl_8027CF58;
  // 144
extern "C" const float lbl_8027CF5C;

// 0x80198590 (84 bytes)
  // 0.017453292
inline void CPlayerObject::AdvanceSwimBob(float dt) {
    float angle = dt * lbl_8027CF58 * lbl_8027CF5C + m_swimBobAngle;
    m_swimBobAngle = angle;
    m_swimBobAngle = x_ModAngle__Ff(angle);
}

// 0x801985E4 (88 bytes)
inline int CPlayerObject::PointIsInFluidRegion(const vector3& pos) const {
    int state = PointIsWithinSameFluidRegionAsPlayer(pos);
    int result = 0;
    if (state || FluidRegionContaining__6CLevelCFRC7vector3(m_level, pos)) {
        result = 1;
    }
    return result;
}
extern "C" const float lbl_8027CF60;
  // 0.25
extern "C" const float lbl_8027CF64;

// 0x8019863C (156 bytes)
  // 1
inline void CPlayerObject::EnsureMinimumDistanceBelowWaterSurface() {
  float *posF = &m_position.x;
  float f18 = posF[1];
  if ((*(&unknown2468)) == 0)
  {
    float f1c = lbl_8027CF64;
    const float& depth = lbl_8027CF60;
    if (ApproximateNearbyWaterSurface(f18, f1c))
    {
      vector3 newPos;
      vector3 *pos = (vector3 *) (&m_position);
      newPos = *pos;
      *((float *) (&newPos.y)) = f18 - depth;
      SetPosition(newPos);
    }
  }
}
extern "C" const float lbl_8027CF68;

// 0x801986D8 (24 bytes)
  // 0.5
inline void CPlayerObject::MovedByLinkEvent() {
    m_trackingY = m_position.y + lbl_8027CF68;
}
extern "C" const float lbl_8027CF6C;

// 0x801986F0 (84 bytes)
  // 0
extern "C" inline void ReduceVelocityWhileSkidding__13CPlayerObjectFf(CPlayerObject* self, float elapsed) {
    float speed = self->ReduceVelocity(elapsed);
    self->m_desiredSpeed = lbl_8027CF6C;
    self->AccelerateToDesiredHorizontalVelocity(elapsed, speed);
}
extern "C" const float lbl_8027CF70;

// 0x80198744 (172 bytes)
inline void CPlayerObject::ClimbIdleSetup(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    CPlayerClimb* base = &player->m_climb;
    player->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_LR;
    base->m_isClimbing = 1;

    if (player->m_physics == 0)
        player->AddPhysics();
    float zero = lbl_8027CF70;
    Zero(*(&player->m_physics->m_velocity), zero);
    Zero(*(&player->m_movement), zero);
    player->m_movingHand = 2;
    base->m_handPositionSlot = base->GetClimbHandPosSlotFromMode(static_cast<eMascotAIMode>(46));
}

// 0x801987F0 (72 bytes)
inline void CPlayerObject::ClimbIdleExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
    CPlayerObject::ClimbExit(*self);
}

// 0x80198838 (100 bytes)
inline void CPlayerObject::ClimbRightSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_LR;
    self->CommonClimbSetup();
    CPlayerClimb* sub = &self->m_climb;
    sub->m_handPositionSlot = sub->GetClimbHandPosSlotFromMode(static_cast<eMascotAIMode>(0x2D));
}

// 0x8019889C (100 bytes)
inline void CPlayerObject::ClimbLeftSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_LR;
    self->CommonClimbSetup();
    CPlayerClimb* sub = &self->m_climb;
    sub->m_handPositionSlot = sub->GetClimbHandPosSlotFromMode(static_cast<eMascotAIMode>(0x2C));
}

// 0x80198900 (112 bytes)
inline void CPlayerObject::ClimbAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CPlayerClimb* climb = &self->m_climb;
    climb->SetClimbingMode();
    vector3 copy;
    vector3 delta = climb->ClimbGetNextHandDelta(static_cast<ePlayerCurrentlyMovingHand>(self->m_movingHand));
    copy = delta;
    self->CommonClimbAdvance(copy);
}

// 0x80198970 (112 bytes)
inline void CPlayerObject::ClimbRightAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CPlayerClimb* climb = &self->m_climb;
    climb->SetClimbingMode();
    vector3 copy;
    vector3 delta = climb->ClimbGetNextHandDelta(static_cast<ePlayerCurrentlyMovingHand>(self->m_movingHand));
    copy = delta;
    self->CommonClimbAdvance(copy);
}

// 0x801989E0 (112 bytes)
inline void CPlayerObject::ClimbLeftAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CPlayerClimb* climb = &self->m_climb;
    climb->SetClimbingMode();
    vector3 copy;
    vector3 delta = climb->ClimbGetNextHandDelta(static_cast<ePlayerCurrentlyMovingHand>(self->m_movingHand));
    copy = delta;
    self->CommonClimbAdvance(copy);
}
extern "C" const float lbl_8027CF74;

// 0x80198A50 (140 bytes)
  // 0.5
inline void CPlayerObject::ClimbExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->m_climb.m_isClimbing = 0;
    self->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;

    CCollisionGeometry* limb = self->m_collision.Get();
    CCollisionPart** table = limb->m_parts.m_first;
    CCollisionPart* obj = table[2];
    obj->SetRadius(fPLAYER_COLL_SPHERE_HEAD_RADIUS);

    self->m_cliffGrabDelay = lbl_8027CF74;
}
extern "C" const float lbl_8027CF78;

// 0x80198ADC (116 bytes)
  // 0
inline void CPlayerObject::CommonClimbSetup() {
    m_climb.m_isClimbing = 1;
    if (m_physics == 0) {
        AddPhysics();
    }
    CBasicPhysics* phys = m_physics;
    float zero = lbl_8027CF78;
    vector3* svel = &m_movement;
    vector3* pvel = &phys->m_velocity;
    pvel->z = zero;
    pvel->y = zero;
    pvel->x = zero;
    svel->z = zero;
    svel->y = zero;
    svel->x = zero;
    m_movingHand = 2;
}

// 0x80198B50 (136 bytes)
inline void CPlayerObject::LedgeShimmyLeftSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_SHIMMY;
    CPlayerClimb* sub = &self->m_climb;
    sub->m_handPositionSlot = sub->GetClimbHandPosSlotFromMode(static_cast<eMascotAIMode>(0x2C));
    x_memset__FPvii(self->unknown2472, 0, 0xC);
    unsigned int flags = self->m_settings;
    SetPublicSettings__6CActorFUi(self, flags & ~0x1C);
    sub->m_isClimbing = 1;
}

// 0x80198BD8 (136 bytes)
inline void CPlayerObject::LedgeShimmyRightSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_SHIMMY;
    CPlayerClimb* sub = &self->m_climb;
    sub->m_handPositionSlot = sub->GetClimbHandPosSlotFromMode(static_cast<eMascotAIMode>(0x2D));
    x_memset__FPvii(self->unknown2472, 0, 0xC);
    unsigned int flags = self->m_settings;
    SetPublicSettings__6CActorFUi(self, flags & ~0x1C);
    sub->m_isClimbing = 1;
}

// 0x80198C60 (108 bytes)
inline void CPlayerObject::LedgeHangSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_SHIMMY;
    SetPublicSettings__6CActorFUi(self, self->m_settings & ~0x1CU);
    self->m_climb.m_isClimbing = 1;
    self->PlayAnyModeAnimationFrom(0x32);
}

// 0x80198CCC (140 bytes)
inline void CPlayerObject::LedgeHangExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
    SetPublicSettings__6CActorFUi(self, self->m_settings | 0x1C);
    self->m_climb.m_isClimbing = 0;
    self->m_collision.Get()->m_parts.m_first[2]->SetRadius(fPLAYER_COLL_SPHERE_HEAD_RADIUS);
}
extern "C" const float lbl_8027CF7C;

// 0x80198D58 (172 bytes)
  // 0
inline void CPlayerObject::ClimbDownSetup(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    SetVelocity(player, vector3(lbl_8027CF7C, fPLAYER_CLIMB_DOWN_VELOCITY, lbl_8027CF7C));
    player->unknown14328[0] = 0;
    player->m_climb.StopClimbing();
    player->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_UP;
}
extern "C" const float lbl_8027CF80;

// 0x80198E04 (60 bytes)
  // 0.5
inline void CPlayerObject::ClimbDownExit(CActor& actor) {
    CPlayerObject* object = static_cast<CPlayerObject*>(&actor);
    object->m_climb.m_isClimbing = 0;
    object->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
    object->m_cliffGrabDelay = lbl_8027CF80;
}
extern "C" const float lbl_8027CF84;

// 0x80198E40 (116 bytes)
  // 0.1
inline void CPlayerObject::ClimbLeapAnticipateAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CMesh* r = self->Mesh();
    if (r->GetAnimReachedEnd() != 0) {
        float f = lbl_8027CF84;
        self->m_cliffGrabDelay = f;
        self->SetMode(0x30);
    }
}

// 0x80198EB4 (40 bytes)
inline void CPlayerObject::ClimbLeapAnticipateExit(CActor& actor) {
    CPlayerObject* object = static_cast<CPlayerObject*>(&actor);
    object->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
}

// 0x80198EDC (12 bytes)
inline void CPlayerObject::ClimbLeapFallExit(CActor& actor) {
    CPlayerObject* object = static_cast<CPlayerObject*>(&actor);
    object->m_climb.m_isClimbing = 0;
}

// 0x80198EE8 (48 bytes)
inline void CPlayerObject::ClimbLeapCatchExit(CActor& actor) {
    CPlayerObject* object = static_cast<CPlayerObject*>(&actor);
    object->m_climb.m_isClimbing = 0;
    object->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
}
extern "C" const float lbl_8027CF88;
  // 1
static inline void Set(vector3& to, vector3 from) { to = from; }

// 0x80198F18 (132 bytes)
inline void CPlayerObject::ClimbLeap(vector3 dir) {
    Set(m_climb.m_leapVelocity, WorldDirection(dir));
    unknown2668 = 4;
    m_cliffGrabDelay = lbl_8027CF88;

    SetMode(47);
}
extern "C" const float lbl_8027CF8C;
  // 3.1415927
extern "C" const float lbl_8027CF90;

// 0x80198F9C (184 bytes)
extern "C" inline void ClimbLeapAway__13CPlayerObjectFv(CPlayerObject* self) {
    RotateYaw(self, lbl_8027CF8C);
    self->SetMode(83);
    self->m_cliffGrabDelay = lbl_8027CF90;
}

// 0x80199054 (84 bytes)
inline int CPlayerObject::IsCollisionClimbable(const CCollision& r4) const {
    CMaterial* r9 = r4.m_material;
    if (r9 != 0) {
        int r0 = r9->m_flags;
        int flag = 1;
        if ((r0 & 1) == 0) flag = 0;
        if (flag != 0) return 1;
    }
    const CCollision::CFace* face = r4.m_face;
    if (face != 0) {
        if (reinterpret_cast<const unsigned char*>(face)[25] & 4)
            return 1;
    }
    return 0;
}

// 0x801990A8 (132 bytes)
inline void CPlayerObject::MonkeyBarForwardAdvance(CActor& actor, float arg) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CPlayerClimb* sub = &self->m_climb;
    if (sub->CheckHandsAreNotTooFarApartReleaseIfTheyAre() == 0 && self->CheckForDropFromWall() == 0) {
        float val = fPLAYER_MONKEYBAR_PROBE_LENGTH;
        self->m_climb.unknown9804 = val;
        *(float*)(reinterpret_cast<char*>(self) + 0x36c0) = val;
        sub->MonkeyBarForwardAdvance();
        self->CalculateDesiredChangeInYawScreenRelative();
        self->TurnPlayerWhileMonkeybarClimbing(arg);
    }
}
extern "C" const float lbl_8027CF94;

// 0x8019912C (184 bytes)
inline void CPlayerObject::MonkeyBarIdleSetup(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    CPlayerClimb* base = &player->m_climb;
    player->unknown14304[0] = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_MONKEYBAR;
    base->m_isClimbing = 1;

    if (player->m_physics == 0)
        player->AddPhysics();
    float zero = lbl_8027CF94;
    Zero(*(&player->m_physics->m_velocity), zero);
    Zero(*(&player->m_movement), zero);
    player->m_movingHand = 2;
    int res = base->GetClimbHandPosSlotFromMode(static_cast<eMascotAIMode>(52));
    base->m_handPositionSlot = res;
*(int*)(base->unknown88) = 1;
player->unknown3036 = 0;
}
extern "C" void MonkeyBarLook__13CPlayerObjectFf(CPlayerObject* self, float elapsed);

// 0x801991E4 (100 bytes)
inline void CPlayerObject::MonkeyBarIdleAdvance(CActor& actor, float f) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->CheckForDropFromWall() == 0)
    {
        if (self->unknown3036 != 0)
        {
            MonkeyBarLook__13CPlayerObjectFf(self, f);
        }
        else
        {
            self->m_climb.MonkeyBarIdleAdvance();
        }
    }
}
extern "C" const float lbl_8027CF98;

// 0x80199248 (180 bytes)
  // 0
inline int CPlayerObject::SlidesOnSurface(const CCollision& col) const {
    int r8 = 0;
    int ret = 0;
    int r10 = 0;
    int r0 = 0;

    CActorHealth* p512 = m_health.Get();
    if (p512 == 0 || p512->m_health <= lbl_8027CF98) {
        r0 = 1;
    }
    if (r0 == 0) {
        const CCollision::CFace* p0 = col.m_face;
        if (p0 != 0 && (p0->m_flags & 16) != 0) {
            r8 = 1;
        }

        const CMaterial* p80 = col.m_material;
        if (p80 != 0) {
            int r9 = 1;
            if ((p80->m_flags & 8) == 0) {
                r9 = 0;
            }
            if (r9 != 0) {
                r10 = 1;
            }
        }

        if (_g_JinxedGame->unknown336 != 0) {
            if (r10 != 0 || r8 != 0) {
                ret = 1;
            }
        }
    }
    return ret;
}
extern "C" const float lbl_8027CF9C;

// 0x801992FC (144 bytes)
  // 0

inline void CPlayerObject::SlopeSlideSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CBasicPhysics* phys = self->m_physics;
    const vector3* v = (phys != 0) ? &phys->m_velocity : &CActor::m_ZeroVector;
    float len = x_sqrt__Ff(v->x * v->x + v->y * v->y + v->z * v->z);
    float zero = lbl_8027CF9C;
    self->unknown3368 = len;
    self->unknown3364 = zero;
    CBasicPhysics* p276 = self->m_physics;
    p276->m_maximumSpeed = self->m_parameters.m_slide.fMaxSpeed;
    self->unknown14456 = zero;
    self->unknown14412 = 1;
    self->unknown14404 = 1;
    self->unknown14416[0] = self->m_parameters.m_slide.unknown1164[1];
}
extern "C" const float lbl_8027CFA0;
  // 12
extern "C" const float lbl_8027CFA4;
  // 40
extern "C" const float lbl_8027CFA8;

// 0x8019938C (108 bytes)
  // 0
inline void CPlayerObject::SlopeSlideExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CBasicPhysics* physics = self->m_physics;
    float speed;
    if (Flags__6CLevelCFv(self->m_level) & 16) {
        speed = lbl_8027CFA0;
    } else {
        speed = lbl_8027CFA4;
    }
    physics->m_maximumSpeed = speed;
    self->unknown14412 = 0;
    self->unknown14404 = 0;
    self->unknown14456 = lbl_8027CFA8;
}

// 0x801993F8 (100 bytes)
inline void CPlayerObject::UpdateFootTracking(float) {
    if (unknown14412 != 0) {
        ActivateOverrideBone__6CActorCFi(this, 0x33);
        ActivateOverrideBone__6CActorCFi(this, 0x2f);
    } else {
        DeactivateOverrideBone__6CActorCFi(this, 0x33);
        DeactivateOverrideBone__6CActorCFi(this, 0x2f);
    }
}
extern "C" const float lbl_8027CFAC;

// 0x8019945C (140 bytes)
  // 0

inline void CPlayerObject::SetVelocityOverride(const vector3& vec, float time, int kind) {
    m_velocityOverrideTime = time;
    vector3* dst = &m_velocityOverride;
    *dst = vec;
    m_velocityOverrideKind = kind;
    if (kind != 0) {
        float x = dst->x;
        float y = dst->y;
        float z = dst->z;
        float len = x_sqrt__Ff(x * x + y * y + z * z);
        m_velocityOverrideDeceleration = len / m_velocityOverrideTime;
    } else {
        m_velocityOverrideDeceleration = lbl_8027CFAC;
    }
}

// 0x801994E8 (60 bytes)
inline float CPlayerObject::GetVelocityOverrideRemaining() const {
    return m_velocityOverride.Length();
}
extern "C" const float lbl_8027CFB0;

// 0x80199524 (136 bytes)
  // 0.60000002
inline int CPlayerObject::ShouldBeCarriedBy(const CActor& p2, const CCollision& obj) const {
    int ret = 0;
    if (CActor::ShouldBeCarriedBy(p2, obj) != 0)
    {
        if (obj.m_sourcePart == 0)
        {
            CCollisionGeometry* a4 = m_collision.Get();
            CCollisionPart** c = a4->m_parts.m_first;
            const CCollisionPart* node = *c;
            float f13 = m_position.y;
            float f10 = obj.m_contact.m_touchPoint.y;
            float prod = node->m_radius * lbl_8027CFB0;
            float f12 = node->m_info.m_position.y;
            if (f10 < (f13 + f12) - prod)
            {
                ret = 1;
            }
        }
    }
    return ret;
}
extern "C" const float lbl_8027CFB4;

// 0x801995AC (112 bytes)
  // 0
inline int CPlayerObject::CanPickUp(const CActor& other) const {
    int ret = 0;
    CActorHealth* state = m_health.Get();
    int cond = 0;
    if (state == 0 || state->m_health <= lbl_8027CFB4) {
        cond = 1;
    }
    if (cond == 0) {
        if (CActor::CanPickUp(other) != 0) {
            ret = 1;
        }
    }
    return ret;
}

// The settings of the player. The names are from the PS2 build; it has them in the same order. Nothing reads those with an address for a name.
extern "C" {
float fPLAYER_COLL_SPHERE_FEET_RADIUS = 0.3f;
float fPLAYER_COLL_SPHERE_MIDDLE_RADIUS = 0.3f;
float fPLAYER_COLL_SPHERE_HEAD_RADIUS = 0.3f;
float fPLAYER_COLL_SPHERE_GRABTEST_RADIUS = 0.75f;
float lbl_802A7A30 = 0.4f;  // unread
float lbl_802A7A34 = 0.72f;  // unread
float fPLAYER_COLL_SPHERE_CROUCHEDMID_RADIUS = 0.3f;
float fPLAYER_MAX_STEP_HEIGHT = 0.36f;
float fPLAYER_GRAVITY_EFFECT = 2.85f;
float fPLAYER_MIN_WALL_SLOPE = 0.7853982f;
float fPLAYER_MIN_GRAB_WALL_SLOPE = 80.0f;
float lbl_802A7A4C = 1.0f;  // unread
float fPLAYER_TIME_AFTER_LANDING_INCREASED_DECELERATION = 0.25f;
float fPLAYER_DECELERATION_AFTER_LANDING = 0.075f;
float lbl_802A7A58 = 25.0f;  // unread
float lbl_802A7A5C = 0.7853982f;  // unread
float lbl_802A7A60 = 3.0f;  // unread
int lbl_802A7A64 = 150;  // unread
int lbl_802A7A68 = 15;  // unread
float lbl_802A7A6C = 0.5f;  // unread
float lbl_802A7A70 = 0.005f;  // unread
float lbl_802A7A74 = 3.0f;  // unread
float fPLAYER_MIN_USEFUL_HAND_SEPARATION_ON_LEDGE = 0.1f;
float fPLAYER_SHIMMY_INITIAL_HAND_SEPARATION = 0.5f;
float lbl_802A7A80 = 4.0f;  // unread
float fPLAYER_HAND_COLLRADIUS = 0.1f;
float lbl_802A7A88 = 30.0f;  // unread
float lbl_802A7A8C = 45.0f;  // unread
float lbl_802A7A90 = 275.0f;  // unread
float lbl_802A7A94 = 30.0f;  // unread
float lbl_802A7A98 = 1.8f;  // unread
float fPLAYER_SHIMMY_MOVE_TEST_WALL_CLEARANCE = 0.25f;
float fPLAYER_CLIMBING_LEAP_FALL_DELAY = 0.3f;
float fPLAYER_RELATIVE_MIDPOINT_BLEND_RATE = 0.1f;
float fPLAYER_CLIMB_DOWN_VELOCITY = -3.7f;
float fPLAYER_MONKEYBAR_GRAB_LENGTH = 0.8f;
float fPLAYER_MONKEYBAR_PROBE_LENGTH = 2.5f;
float lbl_802A7AB4 = -0.85f;  // unread
float fPLAYER_MONKEYBAR_Y_DANGLE_OFFSET = 0.8f;
float fPLAYER_MONKEYBAR_FORWARD_VELOCITY = -5.0f;
float fPLAYER_CLIMBING_REGRAB_DELAY = 0.5f;
float lbl_802A7AC4 = 1.0f;  // unread
float fPLAYER_CLIMB_MIN_WALL_SLOPE_DEG = 85.0f;
float fPLAYER_CLIMB_MAX_WALL_SLOPE_DEG = 185.0f;
float fPLAYER_CLIMB_MIN_INSIDE_CORNER_DEG = 70.0f;
float fPLAYER_CLIMB_MAX_OUTSIDE_CORNER_DEG = 330.0f;
float fPLAYER_CLIMB_MOVE_TEST_WALL_CLEARANCE = 0.4f;
float lbl_802A7ADC = 3.0f;  // unread
float lbl_802A7AE0 = 0.0f;  // unread
float lbl_802A7AE4 = 45.0f;  // unread
float lbl_802A7AE8 = 45.0f;  // unread
float lbl_802A7AEC = 225.0f;  // unread
float lbl_802A7AF0 = 0.5f;  // unread
float lbl_802A7AF4 = 30.0f;  // unread
float fPLAYER_TO_POLE_COLLISION_RADIUS = 0.75f;
float fPLAYER_POLE_CLIMB_HAND_SPEED_PER_SECOND = 3.0f;
float lbl_802A7B00 = 1.0f;  // unread
float fPLAYER_POLE_CLIMB_TURN_DEGS_PER_SECOND = 360.0f;
float lbl_802A7B08 = 3.0f;  // unread
float fPLAYER_CROUCHED_SKID_DECELERATE_TIME = 1.0f;
float fPLAYER_MAX_ACTOR_ACTIVATE_DISTANCE = 3.0f;
float rPLAYER_MAX_ACTOR_ACTIVATE_YAW_DIFFERENCE = 0.7853982f;
float lbl_802A7B18 = -16.0f;  // unread
float lbl_802A7B1C = 0.2617994f;  // unread
float lbl_802A7B20 = 90.0f;  // unread
float lbl_802A7B24 = 60.0f;  // unread
float lbl_802A7B28 = 80.0f;  // unread
float lbl_802A7B2C = 100.0f;  // unread
float lbl_802A7B30 = 90.0f;  // unread
float lbl_802A7B34 = 200.0f;  // unread
}
