// Vexx (GJXP51) - CCreature: every enemy and every boss, and CSimpleCreature and CBossCreature
// Range: 0x801C3410 - 0x801CFA48 (50744 bytes, 256 functions)
// Built with -mps-float. Owns .rodata 0x80283108-0x80284430, so the constants must stay literals.
#pragma implementation "creature_object_class"
#include "game/creature_species.hpp"
#include "game/CDamageInfo.hpp"

// INFERRED: nothing reads it. Retail has it here, perhaps of a source file that is otherwise gone.
static int lbl_802A7CF8[2] __attribute__((aligned(8))) = {0, 0};

// The first strings of the file: of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80283108[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80283134[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80283150[] = "Filename not saved in release builds.";
extern const char lbl_80283178[] = "";
}

class CActorInstanceValues {
public:
    int FindValue(const CActor& actor) const;
};
class CGame {
public:
    void LogWarning(const char* format, ...);

    char unknown0[132];
    float m_frameTime;                       // 132
    char unknown136[8];
    unsigned int m_frame;                    // 144
    char unknown148[8];
    struct CDrawDistances {
        void Set(float normal, float maximum) {
            m_normal = normal;
            m_maximum = maximum;
        }

        char unknown0[52];
        float m_normal;   // 52
        float m_maximum;  // 56
    };
    CDrawDistances* m_drawDistances;         // 156: a part of the settings
    CActorInstanceValues* m_instanceValues;  // 160
};
class CNavNode {
public:
    const vector3& Position() const;

    char unknown0[104];
    float m_radius;  // 104
};
class CNavData {
public:
    int GetClosestNode(const vector3& position) const;
    CNavNode* GetNode(int index) const;
    void ClearPathfindData();
    void AddGoalNode(int node);
    int DoAStarPathfind(int start, CActor* actor);
    void FillPathfindList(int* list, int count);
};
class CRegion : public CActor {
public:
    int ContainsPoint(const vector3& point) const;
};
// A list in a buffer of the caller
template <class T>
class CQuickVector {
public:
    CQuickVector(T* buffer, int count) : m_first(buffer), m_last(buffer), m_end(buffer + count) {}
    T& operator[](int i) const { return m_first[i]; }

    T* m_first;
    T* m_last;
    T* m_end;
};
struct DebugFlag {
    int m_isAllowed, unknown4, m_isWanted;
    bool IsOn() const {
        bool isOn = false;
        if (m_isWanted && m_isAllowed) isOn = true;
        return isOn;
    }
};
struct CDebugColor {
    unsigned char r, g, b, a;
    CDebugColor(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        a = alpha;
        r = red;
        g = green;
        b = blue;
    }
};
// How often something happened in the last frames
class CCounter {
public:
    void Add(int count);
    int unknown0[5];
};
struct SkinTexture {
    int m_geometry;
    int m_id;  // 4
};
struct CRenderStage {
    int unknown0[2];
    short m_frameCount;  // 8
};
class CMaterialManager {
public:
    CRenderStage* GetBaseRenderStageFromMaterial(int material, int stage) const;
};

extern "C" {
extern CGame* _g_Game;
extern CGame* _g_JinxedGame;
extern CMaterialManager* _g_pMaterialManager;
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__6CActor;
CActor::dynamic_cast_info_type m_dynamic_cast_info__9CCreature = {&m_dynamic_cast_info__6CActor};
int m_AllCreaturesAreBrainDead __asm__("m_AllCreaturesAreBrainDead__9CCreature") = 0;  // stops the thinking of all creatures
CCreatureAnimationOverlays* g_overlays __asm__("CreatureAnimationOverlays__22_unnamed_Creature_cpp_") = 0;  // shared by all creatures
int g_creatureCount __asm__("NumberOfCreaturesConstructed__22_unnamed_Creature_cpp_") = 0;
int ModeSelectionRecursion = 0;       // depth of nested mode changes
extern const char lbl_80284014[];
const char* lbl_802A7D14 = lbl_80284014;         // "vexxbounce", the name of a cause
unsigned char lbl_802A7D18 = 0;       // MakeNextInfrequentUpdateMask
extern const SkinTexture s_FlashMaterials[];
extern DebugFlag Show__13DebugSettings;
extern int Rendering__13DebugSettings[];  // options, 19 numbers
extern CCounter SimpleShadowsRenderedCounter__13GameProfiling, SimpleShadowsCulledCounter__13GameProfiling;
extern int m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage;
extern int m_bPlayerIsInvincible__13CPlayerObject;

int PauseScreenActive__11CJinxedGameFv(CGame* game);
void fill_Pf_f___5x_stdFPfPfRCf(float* first, float* last, const float& value);  // x_std::fill
void fill_Pi_Q28CNavData21_enum_577Creature_cpp___5x_stdFPiPiRCQ28CNavData21_enum_577Creature_cpp(int* first, int* last, const int& value);        // x_std::fill
void Erase__22CActorList_9CCreature_FPC9CCreature(ActorList*, CCreature*);                         // takes the creature out of the list
void Add__22CActorList_9CCreature_FP9CCreature(ActorList*, CCreature*);                         // puts it in
int PointIsInFluid__6CLevelCFRC7vector3(CLevel*, const vector3*);
float IncreaseScaleOf(const CCreature*) __asm__("IncreaseScale__9CCreatureCFv");
int targetIsSet(const CGeneralAi::CTarget*) __asm__("sym_CGeneralAi_CTarget_operator");

int IsFlinching__13CPlayerObjectFv(const CActor*);
int IsOnWaterSurface__13CPlayerObjectCFv(const CActor*);
int IsPlayerInSneakMode__13CPlayerObjectCFv(const CActor* player);
int IsPlayerInFuryAttackMode__13CPlayerObjectCFv(const CActor* player);
float DistanceFromRootToBottomOfFeet__13CPlayerObjectCFv(const CActor*);
void NoHeightTuningOnJump__13CPlayerObject(CActor*);
void SetVelocityOverride__13CPlayerObjectFRC7vector3fi(CActor*, const vector3&, int, float);
void HandleKnocked__13CPlayerObjectFv(CActor*);
void HandleFlinch__13CPlayerObjectFRC7vector3(CActor*, const vector3& from);
void HandleCreatureAttacked__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackTypeP9CCreaturei(CActor*, int attack, CCreature*, int isHurt);
}

// Tests and small functions of this file. INFERRED: all names.
inline CAttackingPlayer* PlayerOf(const CActor* actor) { return static_cast<CAttackingPlayer*>(Player__6CLevelCFi(actor->m_level, 0)); }
template <class T>
inline bool Exists(T* object) {
    bool exists = true;
    if (!object) exists = false;
    return exists;
}
inline bool Exists(const CGeneralAi::CTarget& target) {
    int isSet = targetIsSet(&target);
    bool exists = true;
    if (!isSet) exists = false;
    return exists;
}
inline bool HasTarget(const CGeneralAi::CTarget& target) { return targetIsSet(&target) != 0; }
inline bool HasMode(const CActor* actor, int mode) {
    const CActorModeInfo* info = actor->ModeInfo(mode);
    bool has = true;
    if (!info) has = false;
    return has;
}
inline bool HasAnyMode(const CActor* actor) {
    bool has = true;
    if (!actor->m_mode.Get()) has = false;
    return has;
}
inline void LockMode(CActor* actor, int isLocked) {
    if (HasAnyMode(actor)) actor->m_mode->m_isLocked = isLocked;
}
inline const CActorMotion* ReadMotion(const CActor* actor) { return actor->m_motion; }
inline bool MotionHas(const CActorMotion* motion, int flags) {
    bool has = true;
    if (!(motion->m_kind & flags)) has = false;
    return has;
}
inline vector3& ChangeVelocity(CActor* actor) {
    if (!actor->m_physics) actor->AddPhysics();
    return actor->m_physics->m_velocity;
}
inline CGroundStepper* StepperOf(const CActor* actor) {
    return HasNoSpecialties(actor) ? 0 : actor->m_specialties->m_stepper;
}
inline CGroundInfo* GroundOf(const CActor* actor) { return HasNoSpecialties(actor) ? 0 : actor->m_specialties->m_groundInfo; }
inline CActor* SpawnerOf(const CActor* actor) {
    return HasNoSpecialties(actor) ? 0 : static_cast<CActor*>(const_cast<void*>(actor->m_specialties->m_trackingId));
}
// The stepper through a method, as in retail
inline CGroundStepper* Stepper(const CActor* actor) {
    const CActorSpecialties* specialties = actor->m_specialties.Get();
    return actor->m_specialties.Get() ? specialties->Stepper() : 0;
}
inline bool IsNudged(const CActor* actor) {
    bool isNudged = true;
    if (!actor->m_isNudged && !actor->unknown111) isNudged = false;
    return isNudged;
}
inline bool IsA(const CActor::dynamic_cast_info_type* type, const CActor::dynamic_cast_info_type* wanted) {
    return wanted == type || (type && CActor::dynamic_cast_type_is_in_hierarchy(wanted, type->m_parent));
}
inline bool IsCreature(const CActor* actor) { return IsA(actor->dynamic_cast_info(), &m_dynamic_cast_info__9CCreature); }
inline CCreature* AsCreature(CActor* actor) { return actor && IsCreature(actor) ? static_cast<CCreature*>(actor) : 0; }
inline unsigned int TextLength(const char* text) { return reinterpret_cast<const unsigned int*>(text)[-2]; }
// Goes one step to the wanted value.
inline float Approach(float value, const float& wanted, float step) {
    float way = wanted - value;
    return way < -step ? value - step : way > step ? value + step : wanted;
}
inline float Larger(float a, float b) { return maxFloat(a, b); }
inline bool IsStunMode(const CActor* actor, int mode) {
    bool is = false;
    if (Mode(actor) == mode || Mode(actor) == 11) is = true;
    return is;
}
inline bool StunsAgain(int mode) {
    bool again = false;
    if (mode == 8 || mode == 11) again = true;
    return again;
}
inline float FirstOf(float first, float second, float fallback) { return first != 0.0f ? first : second != 0.0f ? second : fallback; }
inline float FirstSet(float first, float second, float fallback) {
    if (first == 0.0f) first = second != 0.0f ? second : fallback;
    return first;
}
inline int KindBit(int kind) { return 1 << (kind - 1); }
inline bool IsLinked(const ActorRef& actor) {
    bool isLinked = true;
    if (!actor.m_target) isLinked = false;
    return isLinked;
}
inline bool HasKind(const CActor& actor, int kind) {
    bool has = true;
    if (!(actor.m_kinds & kind)) has = false;
    return has;
}
inline bool PointsToPlayer(const ActorRef& actor) {
    bool isPlayer = false;
    if (IsLinked(actor) && HasKind(*actor.operator->(), 8)) isPlayer = true;
    return isPlayer;
}
// Keeps a value within a distance of a center.
inline float ClampAround(float value, float center, float limit) {
    if (value - center < -limit) return center - limit;
    if (value - center > limit) return limit + center;
    return value;
}
// Makes the direction one unit long; false when it is too short.
inline bool NormalizeOnce(vector3& v) {
    float square = v.LengthSquared();
    bool isValid = square >= 1e-25f;
    if (isValid) v *= x_1oversqrt__Ff(square);
    return isValid;
}
inline vector3 Normalized(const vector3& v) {
    float square = v.LengthSquared();
    if (square >= 1e-25f) {
        float scale = x_1oversqrt__Ff(square);
        return vector3(v.x * scale, v.y * scale, v.z * scale);
    }
    return vector3(1.0f, 0.0f, 0.0f);
}
inline void SetLength(vector3& v, float wanted) {
    float length = v.Length();
    v *= length > 0.0f ? wanted / length : 0.0f;
}
inline void Add(vector3& v, const vector3& offset) {
    float x = offset.x, y = offset.y, z = offset.z;
    v.x += x;
    v.y += y;
    v.z += z;
}
inline void Subtract(vector3& v, const vector3& offset) {
    float x = offset.x, y = offset.y, z = offset.z;
    v.x -= x;
    v.y -= y;
    v.z -= z;
}
inline float DistanceSquared(const CActor* a, const vector3& b) { return DistanceSquared(PositionOf(a), b); }
inline float FlatDistanceSquared(const CActor* a, const vector3& b) {
    float x = a->m_position.x - b.x, z = a->m_position.z - b.z;
    return x * x + z * z;
}
inline float DistanceTo(const vector3& a, const vector3& b) {
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline bool Within(float squared, float distance) { return squared <= distance * distance; }
inline bool IsBetween(float value, float low, float high) { return value >= low && value <= high; }
// A vector that an inline function returns is addressed directly on the stack, as in retail.
inline vector3 CopyOf(const vector3& v) { return v; }
inline float TargetDistanceSquared(const CCreature* creature) {
    float distance;
    if (creature->IsInWater())
        distance = DistanceSquared(creature, creature->m_enemy.Position());
    else
        distance = FlatDistanceSquared(creature, creature->m_enemy.Position());
    return distance;
}
inline float TargetHeight(const CCreature* creature, const CActor* actor, float height) {
    if (!actor) return creature->m_enemy.Position().y + height;
    return actor->BasePosition().y + height;
}
inline float PatrolDistance(const CCreature* creature) {
    return creature->m_leash.m_patrolDistanceIncrease * creature->IncreaseScale() + creature->m_leash.m_patrolDistance;
}
inline float PatrolHeight(const CCreature* creature) {
    return creature->m_leash.m_patrolHeightIncrease * creature->IncreaseScale() + creature->m_leash.m_patrolHeight;
}
inline bool IsOutsideHome(const CCreature* creature) {
    bool isOutside = false;
    if (creature->m_leash.m_patrolDistance > 0.0f && creature->IsOutsidePatrolRange(creature->Position())) isOutside = true;
    return isOutside;
}
// INFERRED: it turns back to its first direction at home.
inline bool StandsStill(const CCreature* creature) {
    bool stands = true;
    if (!(creature->m_creatureSettings & 8)) stands = false;
    return stands;
}
// Flying creatures count the height too.
inline float PlayerDistanceSquared(const CCreature* creature) {
    if (creature->m_motion && creature->MotionHas(0x180)) return DistanceSquared(creature, Player(creature));
    return FlatDistanceSquared(creature, Player(creature));
}
inline float PickAround(float base, float variation) {
    float value = base;
    if (variation > 0.0f) {
        value += x_frand__Fff(-variation, variation);
        value = maxFloat(value, 0.0f);
    }
    return value;
}
inline bool CanBeTouched(const CActor* actor) { return !(actor->m_settings & 0x2000); }
inline bool MovesOnlyAhead(const CCreature* creature) { return creature->m_movesOnlyAhead; }
inline bool IsAbove(const CActor* actor, const CActor* other) {
    vector3 top = actor->BasePosition();
    vector3 otherTop = other->BasePosition();
    return top.y - otherTop.y >= 0.7f;
}
// Slows the part of the speed along a normal.
inline void SlowAlong(vector3& velocity, const vector3& normal, float kept) {
    float speed = Dot(velocity, normal);
    velocity += normal * (speed * kept - speed);
}
inline void ShowSkinFrames(CCreature* creature) {
    creature->m_skinTime = 0.0f;
    creature->m_showsSkinFrames = 1;
}
inline void Set(unsigned char& flag, int isSet) { flag = isSet; }
inline void FacePlayer(CCreature* creature) { ChangeAngles(creature).y += creature->YawTo(*Player(creature)); }
inline CBasicPhysics* PhysicsOf(CActor* actor) {
    if (!actor->m_physics) actor->AddPhysics();
    return actor->m_physics;
}
inline void Zero(vector3& v) { v.x = v.y = v.z = 0.0f; }
struct FreeWay {
    FreeWay() {
        direction.Set(0.0f, 0.0f, 0.0f);
        blocked = 0;
    }

    vector3 direction;
    int blocked;
};
// Do the two actors stop each other?
inline bool HasSetting(const CActor* actor, unsigned int setting) {
    bool has = true;
    if (!(actor->m_settings & setting)) has = false;
    return has;
}
inline bool HasPrivateSetting(const CActor* actor, unsigned int setting) {
    bool has = true;
    if (!(actor->m_privateSettings & setting)) has = false;
    return has;
}
inline bool CollidesWith(const CActor* actor, const CActor* other) {
    bool collides = true;
    int kinds = actor->m_collidesWith;
    if (!(other->m_kinds & kinds)) collides = false;
    return collides;
}
inline bool Ignores(const CActor* actor, int kinds) {
    bool ignores = true;
    if (!(kinds & (actor->m_onlyTouches | actor->m_ignores))) ignores = false;
    return ignores;
}
inline bool HasShape(const CActor* actor) {
    bool has = true;
    if (!actor->m_collision.Get()) has = false;
    return has;
}
inline bool IsSolid(const CActor* actor) {
    bool isSolid = false;
    if (HasSetting(actor, 128) && actor->m_isActive && HasShape(actor)) isSolid = true;
    return isSolid;
}
inline bool CanCollide(const CActor& a, const CActor& b) {
    bool can = false;
    if (IsSolid(&a) && IsSolid(&b) && CollidesWith(&a, &b) && !Ignores(&b, a.m_kinds) && !Ignores(&a, b.m_kinds)
        && (!HasPrivateSetting(&a, 2) || a.ShouldCollideWith(b)) && (!HasPrivateSetting(&b, 2) || b.ShouldCollideWith(a)))
        can = true;
    return can;
}

// The compiler writes these behind the constants of the functions. INFERRED: the names of the numbers.
static const CProperty kUnreadProperties = {0, 0, 0, 0};
static const float kDegrees = 0.017453292f;
static const float kPercent = 0.01f;
static const float kPlayerBounceBack = 5.0f;
static const float kPlayerBounceUp = 8.0f;
static const float kBounceBack = 1.0f;
static const float kBounceUp = 1.0f;

// What the creature does in each frame of a mode
static const CActor::ModeTask IdleTasks[] = {&CCreature::DetectAndTargetPlayer, 0};
static const CActor::ModeTask PatrolTasks[] = {&CCreature::DetectAndTargetPlayer, CCreature::CheckPatrolTarget, 0};
static const CActor::ModeTask AlertTasks[] = {&CCreature::DetectPlayerAttack, 0};
static const CActor::ModeTask ApproachTasks[] = {&CCreature::DetectAndTargetPlayer, &CCreature::DetectPlayerAttack, 0};
static const CActor::ModeTask AttackTasks[] = {&CCreature::DetectAndTargetPlayer, 0};
static const CActor::ModeTask EvadeTasks[] = {0};
static const CActor::ModeTask FlankTasks[] = {&CCreature::DetectPlayerAttack, 0};
static const CActor::ModeTask StunnedTasks[] = {0};
static const CActor::ModeTask RecoverTasks[] = {0};
static const CActor::ModeTask TauntTasks[] = {0};
static const CActor::ModeTask RetreatTasks[] = {CCreature::CheckRetreatTarget, 0};
static const CActor::ModeTask ReturnTasks[] = {&CCreature::DetectAndTargetPlayer, CCreature::CheckPatrolTarget, 0};

// 0x801C3410
static float GetDefaultNudgeBackMultiplier(CPlayerAttack::PlayerAttackType attack) {
    const float slow = 0.3f, walk = 0.7f, full = 1.0f, half = 0.5f;
    switch (attack) {
    case 1:
        return slow;
    case 2:
        return walk;
    case 3:
        return full;
    case 4:
        return full;
    case 5:
        return half;
    case 6:
        return half;
    case 7:
        return full;
    case 8:
        return full;
    case 9:
        return half;
    case 10:
        return 0.0f;
    }
    return 0.0f;
}

// 0x801C34C4
static float GetDefaultNudgeUpMultiplier(CPlayerAttack::PlayerAttackType attack) {
    const float slow = 0.3f, half = 0.5f, twice = 2.0f, full = 1.0f;
    switch (attack) {
    case 1:
        return slow;
    case 2:
        return half;
    case 3:
        return twice;
    case 4:
        return full;
    case 5:
        return full;
    case 6:
        return half;
    case 7:
        return full;
    case 8:
        return full;
    case 9:
        return full;
    case 10:
        return full;
    }
    return 0.0f;
}
// No function here reads these: they belong to a function that the original linker removed.
extern "C" const float lbl_802831A4[] = {0.5f, 0.5f};

extern "C" const CProperty lbl_802831B8[] = {
    {"vva", 13, 0, &kDegrees}, {"vvai", 13, 4, &kDegrees}, {0, 0, 0, 0},
};

extern "C" const CProperty m_MemberProperties__Q29CCreature14CCreatureLeash[] = {
    {"led", 13, 0, 0}, {"ledi", 13, 4, 0}, {"lear", 8, 24, 0}, {"pad", 13, 8, 0}, {"padi", 13, 12, 0}, {"pahd", 13, 16, 0}, {"pahdi", 13, 20, 0},
    {0, 0, 0, 0},
};

// 0x801C356C
CCreature::CTimings::CTimings() {
    m_idle.m_base = 0.0f;
    m_idle.m_variation = 0.0f;
    m_patrol.m_base = 0.0f;
    m_patrol.m_variation = 0.0f;
    m_alert.m_base = 0.0f;
    m_alert.m_variation = 0.0f;
    m_approach.m_base = 0.0f;
    m_approach.m_variation = 0.0f;
    m_evade.m_base = 0.0f;
    m_evade.m_variation = 0.0f;
    m_flank.m_base = 0.0f;
    m_flank.m_variation = 0.0f;
    m_attack.m_base = 0.0f;
    m_attack.m_variation = 0.0f;
    m_stunned.m_base = 0.0f;
    m_stunned.m_variation = 0.0f;
    m_recover.m_base = 0.0f;
    m_recover.m_variation = 0.0f;
    m_taunt.m_base = 0.0f;
    m_taunt.m_variation = 0.0f;
    m_retreat.m_base = 0.0f;
    m_retreat.m_variation = 0.0f;
    m_ignorePlayer.m_base = 0.0f;
    m_ignorePlayer.m_variation = 0.0f;
}

extern "C" const CProperty m_MemberProperties__Q29CCreature8CTimings[] = {
    {"cit", 13, 0, 0}, {"citv", 13, 4, 0}, {"cpt", 13, 8, 0}, {"cptv", 13, 12, 0}, {"capt", 13, 24, 0}, {"captv", 13, 28, 0}, {"calt", 13, 16, 0},
    {"caltv", 13, 20, 0}, {"catt", 13, 48, 0}, {"cattv", 13, 52, 0}, {"cevt", 13, 32, 0}, {"cevtv", 13, 36, 0}, {"cflt", 13, 40, 0},
    {"cfltv", 13, 44, 0}, {"cstt", 13, 56, 0}, {"csttv", 13, 60, 0}, {"crct", 13, 64, 0}, {"crctv", 13, 68, 0}, {"ctat", 13, 72, 0},
    {"ctav", 13, 76, 0}, {"crtt", 13, 80, 0}, {"crttv", 13, 84, 0}, {"cipt", 13, 88, 0}, {"cipv", 13, 92, 0}, {0, 0, 0, 0},
};

const CActorModeInfoList CCreature::m_ModeHierarchy = {CCreature::m_ModeTable, 0};
const CActorModeInfo CCreature::m_ModeTable[] = {
    {1, "Idle", CCreature::EnterIdle, CCreature::AdvanceIdle, CCreature::ExitIdle, 0, 0, IdleTasks},
    {3, "Alert", CCreature::EnterAlert, CCreature::AdvanceAlert, CCreature::ExitAlert, 0, 0, AlertTasks},
    {2, "Patrol", CCreature::EnterPatrol, CCreature::AdvancePatrol, CCreature::ExitPatrol, 0, 0, PatrolTasks},
    {4, "Approach", CCreature::EnterApproach, CCreature::AdvanceApproach, CCreature::ExitApproach, 0, 0, ApproachTasks},
    {5, "Attack", CCreature::EnterAttack, CCreature::AdvanceAttack, CCreature::ExitAttack, 0, 0, AttackTasks},
    {7, "Flank", CCreature::EnterFlank, CCreature::AdvanceFlank, CCreature::ExitFlank, 0, 0, FlankTasks},
    {6, "Evade", CCreature::EnterEvade, CCreature::AdvanceEvade, CCreature::ExitEvade, 0, 0, EvadeTasks},
    {12, "Recover", CCreature::EnterRecover, CCreature::AdvanceRecover, CCreature::ExitRecover, 0, 0, RecoverTasks},
    {13, "Taunt", CCreature::EnterTaunt, CCreature::AdvanceTaunt, CCreature::ExitTaunt, 0, 0, TauntTasks},
    {8, "Stunned", CCreature::EnterStunned, CCreature::AdvanceStunned, CCreature::ExitStunned, 0, 0, StunnedTasks},
    {9, "StunnedFar", CCreature::EnterStunFar, CCreature::AdvanceStunFar, CCreature::ExitStunFar, 0, 0, StunnedTasks},
    {10, "StunnedHigh", CCreature::EnterStunHigh, CCreature::AdvanceStunHigh, CCreature::ExitStunHigh, 0, 0, StunnedTasks},
    {11, "StunnedFury", CCreature::EnterStunFury, CCreature::AdvanceStunFury, CCreature::ExitStunFury, 0, 0, StunnedTasks},
    {14, "Retreat", CCreature::EnterRetreat, CCreature::AdvanceRetreat, CCreature::ExitRetreat, 0, 0, RetreatTasks},
    {15, "Return", CCreature::EnterReturn, CCreature::AdvanceReturn, CCreature::ExitReturn, 0, 0, ReturnTasks},
    {16, "Die", CCreature::EnterDie, CCreature::AdvanceDie, CCreature::ExitDie, 0, 0, 0},
    {17, "TumbleHitReaction", 0, 0, 0, 0, 0, 0},
    {18, "TurnAwayFromObstacle", CCreature::EnterTurnAwayFromObstacle, CCreature::AdvanceTurnAwayFromObstacle, CCreature::ExitTurnAwayFromObstacle, 0, 0, 0},
    {0, 0, 0, 0, 0, 0},
};

// 0x801C35DC
void CCreature::Initialize() {
    m_hasLookPoint = 0;
    Zero(m_lookPoint);
    m_skinTime = -1.0f;
    m_showsSkinFrames = 0;
    m_lastSkinFrame = -1;
    unknown780 = -0.35f;
    unknown776 = -1.0f;
    reinterpret_cast<int*>(&m_creatureSettings)[-1] = 0;  // all the bits before it
    m_seenAttack = 0;
    m_touchTimer = 0.0f;
    m_lifeTime = 0.0f;
    m_isDying = 0;
    unknown942 = 0;
    m_playerBounceBackScale = 1.0f;
    unknown1284 = 100.0f;
    m_playerBounceUpScale = 1.0f;
    unknown828 = 0;
    m_lostTime = -1.0f;
    unknown824 = 0;
    unknown1288 = 1.0f;
    m_pickedRetreatDistance = 0.0f;
    m_speedMultiplier = 1.0f;
    m_turningScale = 1.0f;
    m_movementScale = 1.0f;
    m_fallTime = -1.0f;
    m_collidesWithPlayer = 1;
    unknown928 = 0.0f;
    Zero(unknown1168);
    Zero(unknown1180);
    m_nudgeScale = 1.0f;
    m_firstOverlay = 0;
    m_nextOverlay = 0;
    unknown944 = 0;
    m_movementMultiplierRate = 0.0f;
    m_nudgeScaleRate = 1.0f;
    m_respawnTime = 0.0f;
    unknown1192 = 0.8f;
    m_canBeStunnedFar = 0;
    m_copyNumber = 1;
    m_canBeStunnedHigh = 0;
    m_savedAnimationMultiplier = 0.0f;
    m_savedGravity = 0.0f;
    m_movementMultiplier = 1.0f;
    m_savedElasticity = 0.0f;
    unknown1136 = 0.0f;
    m_stunCount = 0;
    m_originatingActorId = 0;
    unknown948 = 0;
    m_hasFixedNudges = 0;
    Set(unknown945, 1);
    Set(m_reportsFailedSteps, 1);
    Zero(m_pathPoint);
    m_node = -1;
    m_lastNode = -1;
    m_increaseScale = 0.0f;
    m_countdown.m_left = 0.0f;
    m_countdown.m_hasExpired = 0;
    m_ignorePlayerTimeLeft = 0.0f;
    m_lastAttack = 0;
    unknown924 = 0.0f;
    fill_Pf_f___5x_stdFPfPfRCf(m_damageMultipliers, m_damageMultipliers + 11, 0.0f);
    fill_Pf_f___5x_stdFPfPfRCf(m_nudgeBackMultipliers, m_nudgeBackMultipliers + 11, 0.0f);
    fill_Pf_f___5x_stdFPfPfRCf(m_nudgeUpMultipliers, m_nudgeUpMultipliers + 11, 0.0f);
    m_creatureSettings = 0;
    unknown920 = 0.0f;
    m_obstacleDistance = 0.0f;
    m_groundOffset = 0.0f;
    m_obstacleRadius = 0.0f;
    m_obstacleOffset = 0.0f;
    m_approachRampUpTime = 0.0f;
    m_approachDistance = 0.0f;
    m_approachHeight = 0.0f;
    unknown624 = 0.0f;
    m_attackRampUpTime = 0.0f;
    m_evadeDistance = 0.0f;
    m_evadedAttacks = 0;
    m_evadeProbability = 0.0f;
    m_flankDistance = 0.0f;
    m_flankProbability = 0.0f;
    m_retreatDistance = 0.0f;
    m_retreatDistanceVariation = 0.0f;
    m_turningSpeedIncrease = 0.0f;
    m_pitchingSpeedIncrease = 0.0f;
    m_movingSpeedIncrease = 0.0f;
    unknown856 = 0.0f;
    unknown860 = 0.0f;
    m_playerBounceUp = 0.0f;
    m_playerBounceBack = 0.0f;
    m_bounceUp = 0.0f;
    m_bounceBack = 0.0f;
    m_touchDamage = 0.0f;
    m_touchInterval = 0.0f;
    m_reincarnationsLeft = 0;
    fill_Pi_Q28CNavData21_enum_577Creature_cpp___5x_stdFPiPiRCQ28CNavData21_enum_577Creature_cpp(m_path, m_path + 4, -1);
}

// 0x801C3840
CCreature::CCreature(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) {
    g_creatureCount++;
    Initialize();
}

// 0x801C3900
CCreature::~CCreature() {
    if (--g_creatureCount == 0) {
        delete g_overlays;
        g_overlays = 0;
    }
}

// 0x801C3A0C
void CCreature::Setup() {
    AddPublicSetting(static_cast<PublicSettingType>(0x40000));
    m_restartsAnimations = 1;
    m_privateSettings |= 0x200000;
    m_infrequentUpdateFrame = MakeNextInfrequentUpdateMask();
    if (m_times.m_idle.m_base != 0.0f && HasMode(this, 1))
        m_canIdle = 1;
    if (m_times.m_patrol.m_base != 0.0f && HasMode(this, 2))
        m_canPatrol = 1;
    if (m_times.m_approach.m_base != 0.0f && HasMode(this, 4))
        m_canApproach = 1;
    if (m_times.m_attack.m_base != 0.0f && HasMode(this, 5))
        m_canAttack = 1;
    if (m_times.m_evade.m_base != 0.0f && HasMode(this, 6))
        m_canEvade = 1;
    if (m_times.m_flank.m_base != 0.0f && HasMode(this, 7))
        m_canFlank = 1;
    if (m_times.m_stunned.m_base != 0.0f && HasMode(this, 8))
        m_canBeStunned = 1;
    if (m_canBeStunnedFar && HasMode(this, 9))
        m_canStunFar = 1;
    if (m_canBeStunnedHigh && HasMode(this, 10))
        m_canStunHigh = 1;
    if (m_times.m_recover.m_base != 0.0f && HasMode(this, 12))
        m_canRecover = 1;
    if (m_times.m_taunt.m_base != 0.0f && HasMode(this, 13))
        m_canTaunt = 1;
    if (m_times.m_retreat.m_base != 0.0f && HasMode(this, 14))
        m_canRetreat = 1;
    if (m_times.m_alert.m_base != 0.0f && HasMode(this, 3))
        m_canAlert = 1;
    if (HasMode(this, 18))
        m_canTurnAwayFromObstacle = 1;
    if (m_obstacleDistance > 0.0f || (m_motion && Motion()->m_wallHeight > 0.0f))
        unknown616_8000 = 1;
    if (ReadMotion(this) && ::MotionHas(ReadMotion(this), 0xBB))
        unknown616_4000 = 1;
    if (!g_overlays)
        g_overlays = new CCreatureAnimationOverlays;
    if (m_id && _g_JinxedGame->m_instanceValues->FindValue(*this))
        m_copyNumber++;
    CActor::Setup();
    if (m_motion) {
        if (MotionHas(0x20))
            m_isInWater = 1;
        if (MotionHas(0x80))
            m_isInAir = 1;
        if (MotionHas(1))
            m_movesOnlyAhead = 1;
    }
    if (SpawnerOf(this) && unknown945) {
        CCreature* spawner = AsCreature(SpawnerOf(this));
        if (spawner)
            spawner->HandleCreatureSpawn(this);
    }
    if (m_movesOnlyAhead) {
        UseGroundInfo(1);
        float reach = Motion()->m_stepHeight;
        if (reach > 0.0f) {
            UseStep(1);
            Stepper(this)->m_up = reach;
            Stepper(this)->m_down = reach;
        }
    }
    if (ModeId() == 0 && m_typeInfo && TextLength(m_typeInfo->m_geometryName) == 0)
        EnterIdleOrNextBestMode();
    if (m_obstacleRadius == 0.0f)
        m_obstacleRadius = 0.3f;
    if ((IsInWater() || IsInAir()) && m_obstacleDistance != 0.0f) {
        m_obstacleTask.Set(new CCollisionTestTask);
        vector3 from(0.0f, m_obstacleOffset, 0.0f);
        vector3 to(0.0f, m_obstacleOffset, -m_obstacleDistance);
        m_obstacleTask->Set(m_level, this, from, this, to, m_obstacleRadius, 3);
        m_obstacleTask->End();
    }
    if (m_groundOffset != 0.0f) {
        m_groundTask.Set(new CCollisionTestTask);
        vector3 from(0.0f, 0.0f, 0.0f);
        vector3 to(0.0f, -(m_groundOffset + m_obstacleRadius), 0.0f);
        m_groundTask->Set(m_level, this, from, this, to, m_obstacleRadius, 3);
        m_groundTask->End();
    }
    float none = 0.0f;
    AddHealthInfoIntermediate()->m_hitStunTime = none;
    if (!(m_kinds & 64))
        SetUpdateDistance(m_updateDistance * 1.2f);
    SetNormalDrawDistance(m_normalDrawDistance * 0.9f);
    SetMaxDrawDistance(m_maximumDrawDistance * 0.9f);
}

// 0x801C42D0
void CCreature::Begin() {
    CActor::Begin();
    if (m_leash.m_usesRegion) {
        CRegion* buffer[10];
        CQuickVector<CRegion*> regions(buffer, 10);
        int count = m_level->FindRegions(regions, m_position, 0, 0);
        if (count <= 0)
            _g_JinxedGame->LogWarning("Creature leashed to region but was not in a region");
        else {
            CRegion* lowest = 0;
            float height = 0.0f;
            for (int i = 0; i < count; i++) {
                CRegion* region = regions[i];
                const CCollisionGeometry* shape = static_cast<CActor*>(region)->m_collision.Get();
                if (shape && (!lowest || shape->m_radius < height)) {
                    lowest = region;
                    height = shape->m_radius;
                }
            }
            m_leash.m_region = lowest;
        }
    }
    if (HasCreatureSetting(0x40)) {
        CNavData* nav = m_level->m_navData;
        if (nav)
            m_node = nav->GetClosestNode(m_position);
    }
}

// 0x801C43E4
void CCreature::FlankTarget() {
    CActor* enemy = m_enemy.Actor();
    m_increaseScale = 1.0f;
    float nearest = FirstOf(m_flankDistance, m_approachDistance, 3.0f) * 0.9f;
    float farthest = nearest * 1.5f;
    float away;
    if (IsInWater())
        away = DistanceSquared(this, enemy);
    else
        away = FlatDistanceSquared(this, enemy);
    if (away < nearest * nearest) {
        vector3 way = m_position;
        way -= enemy->m_position;
        if (!IsInWater())
            way.y = 0.0f;
        NormalizeOnce(way);
        if (Dot(Velocity(this), way) < 3.0f) {
            vector3& velocity = ChangeVelocity(this);
            velocity += way * (3.0f - Dot(velocity, way));
        }
        m_moveTarget.Set(0);
    } else if (away > farthest * farthest)
        m_moveTarget.Set(enemy);
}

// 0x801C46DC
void CCreature::HandleEndOfAnimationOverlay() {
    m_overlay.Set(0);
    if (!m_nextOverlay) {
        if (Mode(this) == 6 || Mode(this) == 7)
            EnterApproachOrNextBestMode();
    } else if (!m_nextOverlay->m_animation)
        HandleEndOfAnimationOverlayPlayList();
    else {
        PlayAnimationOverlay(static_cast<CCreatureAnimationOverlays::IdType>(m_nextOverlay->m_animation), m_nextOverlay->m_speed,
                             static_cast<Anim::ePlayMode>(m_nextOverlay->m_flags));
        m_nextOverlay++;
    }
}

// 0x801C47C8
int CCreature::SetMode(int id) {
    if (id != ModeId()) {
        StopAnimationOverlay();
        SetAnimationOverlayPlayListBegin(0);
    }
    m_movementMultiplier = 1.0f;
    if (id == 9 || id == 10) {
        if (Mode(this) != 8 && Mode(this) != 9 && Mode(this) != 10)
            m_stunCount = 1;
    }
    if (Mode(this) == 8 || Mode(this) == 11) {
        bool again = StunsAgain(id);
        if (again || m_countdown.m_hasExpired || (m_times.m_stunned.IsUnlimited() && m_animationHasEnded) || IsAbleToLeaveStunModeToEnter(id)) {
            LockMode(this, 0);
            if (again)
                CActor::SetMode(0);
        } else
            return 0;
        if (id != 8 && id != 9 && id != 10)
            m_stunCount = 0;
    } else if (Mode(this) == 10 || Mode(this) == 9) {
        if (id != 8 && id != 9 && id != 10)
            m_stunCount = 0;
    }
    if (HasCreatureSetting(8) && id == 2)
        return DoIdle();
    return CActor::SetMode(id);
}

// 0x801C4A18
void CCreature::Update(float time) {
    UseStep(StepperOf(this) && GroundOf(this) && GroundOf(this)->m_isValid && !IsNudged(this));
    bool over = false;
    CActorMotion* motion = Motion();
    if (unknown928 > 0.0f) {
        unknown928 -= time;
        if (unknown928 <= 0.0f)
            TurnOnCollisionWithPlayer();
    }
    if (m_movementMultiplierRate != 0.0f) {
        m_movementMultiplier += m_movementMultiplierRate * time;
        if (m_movementMultiplier <= 0.0f) {
            m_movementMultiplier = 0.0f;
            m_movementMultiplierRate = 0.0f;
        } else if (m_movementMultiplier >= 1.0f) {
            m_movementMultiplier = 1.0f;
            m_movementMultiplierRate = 0.0f;
        }
    }
    if ((IsInAir() || IsInWater()) && Exists(m_obstacleTask.Get()) && !m_AllCreaturesAreBrainDead && m_obstacleTask->m_isDone) {
        if (m_obstacleTask->m_hasHit) {
            const CCollision& collision = m_obstacleTask->m_collision;
            if (collision.m_target && !::HasKind(*collision.m_target, 8)) HandleObstacle(*collision.m_target, collision);
        }
        m_obstacleTask->Restart();
        m_level->AddExpensiveTask(m_obstacleTask.Get(), 0, this);
    }
    if (Exists(m_groundTask.Get()) && !m_AllCreaturesAreBrainDead && m_groundTask->m_isDone) {
        if (m_groundTask->m_hasHit) {
            const CCollision& collision = m_groundTask->m_collision;
            if (collision.m_target && !::HasKind(*collision.m_target, 8)) HandleTooCloseToGround(*collision.m_target, collision);
        }
        m_groundTask->Restart();
        m_level->AddExpensiveTask(m_groundTask.Get(), 0, this);
    }
    UpdateOutsideOfLeashBehavior(time);
    if (m_lifeTime > 0.0f) {
        m_lifeTime -= time;
        if (m_lifeTime <= 0.0f)
            over = true;
    }
    if (over)
        End();
    else {
        if (m_touchTimer > 0.0f)
            m_touchTimer -= time;
        if (m_increaseScale > 0.0f) {
            const float scale = m_increaseScale;
            m_increaseScale = Approach(scale, 0.0f, 1.0f / Larger(unknown624, 1.0f) * time);
        }
    }
    static float fastest = Square(10.0f);
    if (unknown1168.LengthSquared() > fastest)
        unknown1168 *= 0.25f;
    m_movement += unknown1180;
    vector3 movement = unknown1168 * time;
    Add(m_movement, movement);
    if (Exists(m_overlay.Get()) && m_overlay->IsSetup()) {
        quaternion turn;
        if (m_overlay->Update(movement, turn, AnimationMultiplier() * time) == 3)
            HandleEndOfAnimationOverlay();
        else
            Add(m_movement, WorldDirection(movement));
    } else if (!m_overlay.Get() && m_nextOverlay)
        HandleEndOfAnimationOverlay();
    // INFERRED: nothing uses this. Retail keeps 96 bytes of the stack here for something that left no code; the type is a guess.
    char unused[96];
    if (m_ignorePlayerTimeLeft > 0.0f)
        m_ignorePlayerTimeLeft -= time;
    if (m_countdown.m_left > 0.0f) {
        m_countdown.m_left -= time;
        if (m_countdown.m_left <= 0.0f) {
            m_countdown.m_hasExpired = 1;
            m_countdown.m_left = 0.0f;
        }
    }
    CActor::Update(time);
    if ((_g_JinxedGame->m_frame & 31) == m_infrequentUpdateFrame)
        DoInfrequentUpdate();
    if (motion && ::MotionHas(motion, 0x180) && ModeId() != 10) {
        ChangeVelocity(this).x = Approach(Velocity(this).x, 0.0f, time * 10.0f);
        ChangeVelocity(this).z = Approach(Velocity(this).z, 0.0f, time * 10.0f);
        ChangeVelocity(this).y = Approach(Velocity(this).y, 0.0f, time * 10.0f);
    }
    unknown1168.x = Approach(unknown1168.x, 0.0f, time);
    unknown1168.y = Approach(unknown1168.y, 0.0f, time);
    unknown1168.z = Approach(unknown1168.z, 0.0f, time);
    unknown1180.x = Approach(unknown1180.x, 0.0f, time);
    unknown1180.y = Approach(unknown1180.y, 0.0f, time);
    unknown1180.z = Approach(unknown1180.z, 0.0f, time);
    if (!::HasKind(*this, 64)) {
        RemovePublicSetting(static_cast<PublicSettingType>(0x4000));
        if (Velocity(this).y < 0.0f || IsDead(this) || m_lostTime >= 0.0f)
            AddPublicSetting(static_cast<PublicSettingType>(0x80000));
        else
            RemovePublicSetting(static_cast<PublicSettingType>(0x80000));
    }
    if (unknown1284 < 0.5f)
        unknown1284 += time;
    if (m_skinTime >= 0.0f && !PauseScreenActive__11CJinxedGameFv(_g_JinxedGame)) {
        m_skinTime += time;
        if (m_skinTime > 0.2f) {
            m_showsSkinFrames = 0;
            m_skinTime = -1.0f;
            if (m_geometry)
                m_geometry->m_mesh->ForceMaterial(-1);
        }
    }
}

// 0x801C5484
void CCreature::UpdateOutsideOfLeashBehavior(float time) {
    CActor* player = static_cast<CJinxedLevel*>(m_level)->m_administrator.Get();
    if (!m_isDying && IsOutsideLeashRange() && !DetectPlayer() && player && !::HasKind(*this, 64)) {
        if (m_lostTime < 0.0f && !HasCreatureSetting(16) && !m_hasLookPoint)
            m_lostTime = 0.0f;
        const CActorMotion* motion = Motion();
        if (Velocity(this).y < 0.0f
            && (!motion || (!::MotionHas(motion, 0x20) && (!::MotionHas(motion, 0x80) || ModeId() == 10)))) {
            if (m_fallTime < 0.0f)
                m_fallTime = 0.0f;
        } else
            m_fallTime = -1.0f;
    } else
        m_lostTime = -1.0f;
    if (m_lostTime >= 0.0f) {
        m_lostTime += time;
        if (m_lostTime > 20.0f) {
            m_isDying = 1;
            const char* message = "DespawnLostCreature";
            player->AddAssociatesIntermediate()->m_fingered.Link(this);
            player->HandleCause(6, player, message);
        }
    }
    if (!HasCreatureSetting(128) && m_fallTime >= 0.0f) {
        if (m_fallTime > 2.5f) {
            m_isDying = 1;
            LockMode(this, 0);
            if (IsDead(this))
                HandleDeath();
            else
                SetHealth(0.0f, 1, 1);
        } else
            m_fallTime += time;
    }
}

// 0x801C578C
void CCreature::HandleEntryIntoWater() {
    if (unknown464 <= 0.2f) {
        _g_Game->LogWarning("Removing creature %s which drowned almost immediately", IdText());
        End();
    } else if (IsDead(this)) {
        m_isDying = 1;
        HandleDeath();
    } else if (Mode(this) == 10 || Mode(this) == 9) {
        const float slower = 0.3f;
        SetHealth(0.0f, 1, 0);
        m_isDying = 1;
        SetAnimationMultiplier(AnimationMultiplier() * slower, 1);
    } else {
        m_isDying = 1;
        SetHealth(0.0f, 1, 1);
    }
    CActor* player = static_cast<CJinxedLevel*>(m_level)->m_administrator.Get();
    if (player)
        player->HandleCause(6, this, "CreatureHitWater");
}

// 0x801C5934
void CCreature::Render() {
    if (!Player(this))
        return;
    if (!PauseScreenActive__11CJinxedGameFv(_g_JinxedGame) && m_skinTime >= 0.0f && m_geometry) {
        CMesh* mesh = m_geometry->m_mesh;
        if (m_showsSkinFrames)
            mesh->ForceMaterial((s_FlashMaterials + m_lastSkinFrame)->m_id);
        else
            mesh->ForceMaterial(-1);
        m_showsSkinFrames = !m_showsSkinFrames;
    }
    CActor::Render();
}

// 0x801C5A20
int CCreature::EnterIdleOrNextBestMode() {
    int result = 0;
    if (++ModeSelectionRecursion > 5)
        result = DoIdle();
    else if (ModeId() != 1) {
        if (m_canIdle)
            result = DoIdle();
        else if (m_canPatrol)
            result = EnterPatrolOrNextBestMode();
    }
    ModeSelectionRecursion--;
    return result;
}

// 0x801C5AD0
int CCreature::EnterPatrolOrNextBestMode() {
    int result = 0;
    if (++ModeSelectionRecursion > 5)
        result = DoIdle();
    else if (ModeId() != 2) {
        if (m_canPatrol)
            result = DoPatrol();
        else if (m_canIdle)
            result = EnterIdleOrNextBestMode();
    }
    ModeSelectionRecursion--;
    return result;
}

// 0x801C5B90
int CCreature::EnterAlertOrNextBestMode() {
    int result = 0;
    if (++ModeSelectionRecursion > 5)
        result = DoIdle();
    else if (ModeId() != 3) {
        if (m_canAlert)
            result = DoAlert();
        else
            result = EnterApproachOrNextBestMode();
    }
    ModeSelectionRecursion--;
    return result;
}

// 0x801C5C48
int CCreature::EnterApproachOrNextBestMode() {
    int result = 0;
    if (++ModeSelectionRecursion > 5)
        result = DoIdle();
    else if (!targetIsSet(&m_enemy))
        EnterIdleOrNextBestMode();
    else if (ModeId() != 4) {
        if (m_canApproach && !TargetIsWithinAttackRange(1.0f))
            result = DoApproach();
        else if (CanAttack() || CanFlank())
            result = EnterFlankOrNextBestMode();
        else
            result = EnterRetreatOrNextBestMode();
    }
    ModeSelectionRecursion--;
    return result;
}

// 0x801C5D7C
int CCreature::EnterFlankOrNextBestMode() {
    int result = 0;
    CActor* enemy = m_enemy.Actor();
    if (++ModeSelectionRecursion > 5)
        result = DoIdle();
    else if (!enemy)
        result = EnterIdleOrNextBestMode();
    else if (m_canFlank && unknown824 > 0
        && (HitStunLeft(enemy) > 0.0f || x_frand__Fff(0.0f, 1.0f) <= m_flankProbability)) {
        if (ModeId() == 7) {
            SetMode(0);
            StopAnimationOverlay();
        }
        result = DoFlank();
    }
    if (!result)
        result = EnterAttackOrNextBestMode();
    ModeSelectionRecursion--;
    return result;
}

// 0x801C5EF8
int CCreature::EnterAttackOrNextBestMode() {
    int result = 0;
    CActor* enemy = m_enemy.Actor();
    if (++ModeSelectionRecursion > 5)
        result = DoIdle();
    else if (ModeId() != 5) {
        if (HitStunLeft(enemy) > 0.0f) {
            if (m_canTaunt && EnterTauntOrNextBestMode())
                result = 1;
            else {
                m_ignorePlayerTimeLeft = 2.0f;
                result = EnterIdleOrNextBestMode();
            }
        } else if (m_canAttack) {
            if (TargetIsWithinAttackRange(1.0f))
                result = DoAttack();
            else
                result = EnterApproachOrNextBestMode();
        } else
            result = EnterRecoverOrNextBestMode();
    }
    ModeSelectionRecursion--;
    return result;
}

// 0x801C6084
int CCreature::EnterStunnedOrNextBestMode() {
    int result = 0;
    if (++ModeSelectionRecursion > 5)
        result = DoIdle();
    else
        switch (m_damageKind) {
        case 1:
        case 2:
            if (m_canBeStunned) {
                SetMode(0);
                int held = IsPlayerInFuryAttackMode__13CPlayerObjectCFv(Player(this));
                if (Mode(this) == 10 || Mode(this) == 9) {
                    LockMode(this, 0);
                    if (held)
                        result = DoStunFury();
                    else
                        result = DoStunFar();
                    if (!result)
                        LockMode(this, 1);
                } else if (held)
                    result = DoStunFury();
                else
                    result = DoStunned();
            }
            break;
        case 3:
        case 5:
        case 8:
            if (m_canStunFar) {
                bool stunned = IsStunMode(this, 10);
                if (stunned)
                    LockMode(this, 0);
                result = DoStunFar();
                if (result)
                    PlayAnyModeAnimationFrom(17);
                else if (stunned)
                    LockMode(this, 1);
            } else if (m_canBeStunned) {
                SetMode(0);
                result = DoStunned();
            }
            break;
        case 4:
        case 7:
        case 10:
            if (m_canStunHigh) {
                bool stunned = IsStunMode(this, 9);
                if (stunned)
                    LockMode(this, 0);
                result = DoStunHigh();
                if (result)
                    PlayAnyModeAnimationFrom(17);
                else if (stunned)
                    LockMode(this, 1);
            } else if (m_canBeStunned) {
                SetMode(0);
                result = DoStunned();
            }
            break;
        }
    if (!result)
        result = EnterRecoverOrNextBestMode();
    ModeSelectionRecursion--;
    return result;
}

// 0x801C63F4
int CCreature::EnterTauntOrNextBestMode() {
    int result = 0;
    if (++ModeSelectionRecursion > 5)
        result = DoIdle();
    else if (ModeId() != 13) {
        if (m_canTaunt && !unknown828)
            result = DoTaunt();
        else
            result = EnterApproachOrNextBestMode();
    }
    ModeSelectionRecursion--;
    return result;
}

// 0x801C64B8
int CCreature::EnterRecoverOrNextBestMode() {
    int result = 0;
    if (++ModeSelectionRecursion > 5)
        result = DoIdle();
    else if (ModeId() != 12) {
        if (m_canRecover)
            result = DoRecover();
        else
            EnterApproachOrNextBestMode();
    }
    ModeSelectionRecursion--;
    return result;
}

// 0x801C6580
int CCreature::EnterRetreatOrNextBestMode() {
    int result = 0;
    if (++ModeSelectionRecursion > 5)
        result = DoIdle();
    else if (ModeId() != 14) {
        if (m_canRetreat) {
            m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
            result = DoRetreat();
        } else {
            m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
            result = EnterReturnOrNextBestMode();
        }
    }
    ModeSelectionRecursion--;
    return result;
}

// 0x801C6710
int CCreature::EnterReturnOrNextBestMode() {
    int result = 0;
    ModeSelectionRecursion++;
    CActor* enemy = m_enemy.Actor();
    if (ModeSelectionRecursion > 5)
        result = DoIdle();
    else if (enemy && !IgnoreThisTarget(*enemy))
        EnterApproachOrNextBestMode();
    else if (ModeId() != 15) {
        if (unknown616_4000)
            result = DoReturn();
        else
            result = EnterIdleOrNextBestMode();
    }
    ModeSelectionRecursion--;
    return result;
}

extern "C" const CProperty m_MemberProperties__9CCreature[] = {
    {"cf", 4, 620, 0}, {"cccdd", 13, 920, 0}, {"coad", 13, 1152, 0}, {"cogo", 13, 1164, 0}, {"coar", 13, 1156, 0}, {"coao", 13, 1160, 0},
    {"carut", 13, 812, 0}, {"capd", 13, 864, 0}, {"caph", 13, 868, 0}, {"cadt", 13, 624, 0}, {"catut", 13, 816, 0}, {"cevd", 13, 872, 0},
    {"cevat", 4, 820, 0}, {"cevp", 13, 884, &kPercent}, {"cfld", 13, 876, 0}, {"cflp", 13, 880, &kPercent}, {"crd", 13, 888, 0},
    {"crdv", 13, 892, 0}, {"ctui", 13, 632, &kDegrees}, {"cpsi", 13, 636, &kDegrees}, {"cmsi", 13, 628, 0}, {"cmup", 13, 856, &kDegrees},
    {"cmdp", 13, 860, &kDegrees}, {"cpbu", 13, 792, &kPlayerBounceUp}, {"cpbb", 13, 788, &kPlayerBounceBack}, {"ccbu", 13, 808, &kBounceUp},
    {"ccbb", 13, 804, &kBounceBack}, {"ctpd", 13, 832, 0}, {"ctst", 13, 836, 0}, {"pdms1", 13, 976, 0}, {"pdms2", 13, 980, 0}, {"pdms3", 13, 984, 0},
    {"pdmu", 13, 988, 0}, {"pdme", 13, 992, 0}, {"pdmt", 13, 996, 0}, {"pdmk", 13, 1000, 0}, {"pdmo", 13, 1004, 0}, {"pdmh", 13, 1008, 0},
    {"pdms", 13, 1012, 0}, {"cnb_s1", 13, 1020, 0}, {"cnb_s2", 13, 1024, 0}, {"cnb_s3", 13, 1028, 0}, {"cnb_upp", 13, 1032, 0},
    {"cnb_elb", 13, 1036, 0}, {"cnb_tac", 13, 1040, 0}, {"cnb_kick", 13, 1044, 0}, {"cnb_pou", 13, 1048, 0}, {"cnb_thr", 13, 1052, 0},
    {"cnb_slam", 13, 1056, 0}, {"cnu_s1", 13, 1064, 0}, {"cnu_s2", 13, 1068, 0}, {"cnu_s3", 13, 1072, 0}, {"cnu_upp", 13, 1076, 0},
    {"cnu_elb", 13, 1080, 0}, {"cnu_tac", 13, 1084, 0}, {"cnu_kick", 13, 1088, 0}, {"cnu_pou", 13, 1092, 0}, {"cnu_thr", 13, 1096, 0},
    {"cnu_slam", 13, 1100, 0}, {"creic", 4, 784, 0}, {"pbmys", 13, 1288, 0}, {"cfapyo", 13, 780, 0}, {"ccbsf", 8, 1240, 0}, {"ccbsh", 8, 1244, 0},
    {"cmrt", 13, 1120, 0}, {0, 0, 0, 0},
};

// 0x801C6828
// Does the creature see the player? If not, it can go home.
int CCreature::DetectPlayer() {
    int seen = 0;
    if (!m_AllCreaturesAreBrainDead) {
        CActor* player = Player(this);
        if (player && !IgnoreThisTarget(*player))
            seen = HowWellPlayerIsSeen() > 0.0f;
    }
    if (!seen && HasCreatureSetting(8) && ModeId() != 15) {
        m_moveTarget.Set(m_startPosition);
        if (!HasReachedMoveTarget(0.5f))
            DoReturn();
        else
            m_moveTarget.Set(0);
    }
    return seen;
}

// 0x801C693C
void CCreature::DetectAndTargetPlayer() {
    if (!m_AllCreaturesAreBrainDead) {
        if (DetectPlayer())
            TargetPlayer(0);
        else if (PointsToPlayer(m_enemy.m_actor))
            m_enemy.Set(0);
    }
}

// 0x801C6A10
// A new attack of the player near this creature: it can dodge.
void CCreature::DetectPlayerAttack() {
    if (m_evadeProbability > 0.0f && ModeId() != 6) {
        CAttackingPlayer* player = PlayerOf(this);
        if (player && player->m_attackKind) {
            int attack = player->m_attackKind;
            int number = player->m_attackNumber;
            float reach = FirstSet(m_evadeDistance, m_approachDistance, 2.0f);
            float reachSquared = reach * reach;
            if (attack && number != m_seenAttack && (!m_evadedAttacks || (KindBit(attack) & m_evadedAttacks))
                && FlatDistanceSquared(m_position, player->m_position) <= reachSquared
                && Absolute(YawTo(*player)) <= 1.39626336f) {
                m_seenAttack = number;
                if (x_frand__Fff(0.0f, 1.0f) <= m_evadeProbability) {
                    TargetPlayer(player);
                    DoEvade();
                }
            }
        }
    }
}

// 0x801C6BAC
// Turns toward the look point or the target.
int CCreature::TurnTowardsTarget(float time) {
    if (!m_AllCreaturesAreBrainDead) {
        if (HasTarget(m_turnTarget) && m_turningScale > 0.0f) {
            bool direct = true;
            vector3 point;
            if (HasCreatureSetting(64) && m_path[0] != -1 && HasTarget(m_moveTarget) && m_level->m_navData) {
                direct = false;
                point = m_pathPoint;
            }
            if (direct)
                point = !m_hasLookPoint ? m_turnTarget.Position() : m_lookPoint;
            float angle = YawTo(point);
            float turn = ClampAround(angle, 0.0f, TurningSpeed() * m_speedMultiplier * time);
            ChangeAngles(this).y += turn * m_turningScale;
        }
    }
    return 1;
}

// 0x801C6DAC
// Turns up or down toward the target.
int CCreature::PitchTowardsTarget(float time) {
    CTarget* target = &m_turnTarget;
    if (!m_AllCreaturesAreBrainDead && targetIsSet(target) && PitchingSpeed() != 0.0f && m_turningScale > 0.0f) {
        vector3 point = target->Position();
        if (m_turnTarget.Actor() && ::HasKind(*target->Actor(), 8)) {
            float above = 0.7f;
            vector3 top = target->Actor()->BasePosition();
            point.y = top.y + above;
        }
        float angle = PitchTo(point);
        float scale = m_turningScale;
        float turn = scale * ClampAround(angle, 0.0f, PitchingSpeed() * m_speedMultiplier * time);
        if (turn != 0.0f) {
            radian3& angles = ChangeAngles(this);
            angles.x = Clamp(x_ModAngle2__Ff(m_rotation.Angles().x) + turn, -unknown860, unknown856);
        }
    }
    return 1;
}

// No function here reads these: they belong to functions that the original linker removed.
extern "C" const float lbl_80283F98[] = {0.0f, 1.5707964f, 0.7853982f, 0.0f, -0.7853982f};

// 0x801C7020
// Turns toward the player.
int CCreature::TurnTowardsPlayer(float time) {
    CActor* player = Player(this);
    if (player) {
        vector3 point = player->m_position;
        float angle = YawTo(point);
        float turn = ClampAround(angle, 0.0f, TurningSpeed() * m_speedMultiplier * time);
        ChangeAngles(this).y += turn;
    }
    return 1;
}

// 0x801C7148
// Moves toward the target, or along the path to it.
int CCreature::MoveTowardsTarget(float time) {
    CTarget* target = &m_moveTarget;
    if (!m_AllCreaturesAreBrainDead && targetIsSet(target) && m_movementScale > 0.0f) {
        vector3 point = !m_hasLookPoint ? target->Position() : m_lookPoint;
        if (HasCreatureSetting(64)) {
            CNavData* nav = m_level->m_navData;
            if (nav) {
                m_lastNode = m_node;
                m_node = nav->GetClosestNode(point);
                if (m_node != -1) {
                    NavigateToTarget();
                    point = m_pathPoint;
                }
            }
        }
        if (target->Actor() && ::HasKind(*target->Actor(), 8)) {
            {
                float above = 0.7f;
                vector3 top = target->Actor()->BasePosition();
                point.y = top.y + above;
            }
            if (m_approachHeight != 0.0f && (Mode(this) == 4 || Mode(this) == 7)) {
                float above = m_approachHeight;
                vector3 top = target->Actor()->BasePosition();
                point.y = top.y + above;
            }
        }
        const CActorMotion* motion = Motion();
        vector3 way;
        if (unknown944)
            way = ForwardInWorld();
        else {
            way = point;
            const vector3& position = m_position;
            Subtract(way, position);
        }
        way.y *= m_speedMultiplier;
        if (!motion || !::MotionHas(motion, 178))
            way.y = 0.0f;
        NormalizeOnce(way);
        bool blocked = false;
        if (!motion || (m_movesOnlyAhead && unknown1192 > -1.0f))
            blocked = Dot(ForwardInWorld(), way) <= unknown1192;
        if (!blocked) {
            float pace = ModeId() != 18 ? MovingSpeed() : 4.0f;
            way *= pace * time * m_movementScale * m_movementMultiplier;
            vector3& push = m_movement;
            Add(push, way);
        }
    }
    return 1;
}

// 0x801C75D8
// Picks the point to walk to: the target itself, or the next node of a path to it.
void CCreature::NavigateToTarget() {
    CNavData* nav = m_level->m_navData;
    int node = nav->GetClosestNode(m_position);
    if (node == m_node)
        m_pathPoint = m_moveTarget.Position();
    else if (m_path[0] != -1 && m_lastNode == m_node) {
        CNavNode* next = nav->GetNode(m_path[0]);
        m_pathPoint = next->Position();
        float radius = next->m_radius * next->m_radius;
        if (FlatDistanceSquared(this, next->Position()) <= radius) {
            for (int i = 1; i < 4; i++)
                m_path[i - 1] = m_path[i];
            m_path[3] = -1;
        }
    } else if (node != -1) {
        nav->ClearPathfindData();
        nav->AddGoalNode(m_node);
        nav->DoAStarPathfind(node, this);
        nav->FillPathfindList(m_path, 4);
        m_lastNode = m_node;
        m_pathPoint = nav->GetNode(m_path[0])->Position();
    } else
        m_pathPoint = nav->GetNode(m_node)->Position();
}

// 0x801C7760
// 1 when the creature can see the player, else 0.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
float CCreature::HowWellPlayerIsSeen() {
    float seen = 0.0f;
    CAttackingPlayer* player = PlayerOf(this);
    bool waiting = m_ignorePlayerTimeLeft > 0.0f;
    float sight = waiting ? 0.0f : 1.0f;
    if (player && sight > 0.0f) {
        float away = DistanceSquared(this, player);
        float angle = m_viewAngle.m_increase * IncreaseScale() + m_viewAngle.m_angle;
        float reach = 20.0f;
        if (IsPlayerInSneakMode__13CPlayerObjectCFv(player))
            reach *= 0.5f;
        if (!(away > reach * reach)) {
            if (m_increaseScale > 0.0f || !(angle < 3.14159274f) || !(Absolute(PitchTo(*player)) > angle * 0.5f))
                seen = 1.0f;
        }
    }
    return seen;
}

// 0x801C78E4
// Is the target near enough?
int CCreature::TargetIsWithinAttackRange(float factor) const {
    bool near = false;
    if (HasTarget(m_enemy)) {
        float reach = m_approachDistance;
        if (reach <= 0.0f || TargetDistanceSquared(this) <= Square(factor * reach))
            near = true;
        if (near && m_approachHeight != 0.0f) {
            CActor* actor = m_enemy.Actor();
            near = Absolute(m_position.y - TargetHeight(this, actor, m_approachHeight)) <= 0.3f;
        }
    }
    return near;
}

// 0x801C7A98
// Is a point outside the home range?
int CCreature::IsOutsidePatrolRange(const vector3& position) const {
    bool walks = false;
    float reach = PatrolDistance(this);
    if (!m_motion || !MotionHas(0xA0))
        walks = true;
    vector3 place = position;
    vector3 home = m_startPosition;
    int outside = 0;
    if ((reach <= 0.0f && !IsNearStart(0.5f))
        || (PatrolHeight(this) > 0.0f && !IsBetween(position.y, home.y - PatrolHeight(this), home.y + PatrolHeight(this)))
        || (reach > 0.0f && walks && FlatDistanceSquared(home, place) >= reach * reach)
        || (reach > 0.0f && !walks && DistanceTo(place, home) >= reach * reach)
        || (m_leash.m_region && !m_leash.m_region->ContainsPoint(position)))
        outside = 1;
    return outside;
}

// 0x801C7CC8
// Picks a random point in the home range to walk to and to look at.
void CCreature::PickNewPatrolTarget(const vector3*) {
    const float most = 0.99f;
    float reach = PatrolDistance(this) * x_frand__Fff(0.0f, most);
    float height = PatrolHeight(this);
    vector3 point(0.0f, 0.0f, 0.0f);
    if (reach > 0.0f) {
        float sine, cosine;
        x_sincos__FfRfRf(x_frand__Fff(0.0f, 6.28318548f), sine, cosine);
        point.x += reach * cosine;
        point.z += reach * sine;
        if (height > 0.0f)
            point.y += height * x_frand__Fff(-1.0f, 1.0f);
        const vector3& origin = m_startPosition;
        Add(point, origin);
        if (IsOutsidePatrolRange(point))
            point = origin;
    }
    const vector3& goal = point;
    m_moveTarget.Set(goal);
    m_turnTarget.Set(goal);
    // The original drew the point here in debug builds.
    if (Show__13DebugSettings.IsOn())
        CDebugColor color(255, 255, 255, 255);
}

// 0x801C7E88
// Runs away from the player.
void CCreature::PickNewRetreatTarget(const vector3*) {
    const vector3& position = m_position;
    const vector3& player = Player(this)->m_position;
    vector3 away;
    float x = position.x - player.x, z = position.z - player.z;
    away.x = x;
    away.z = z;
    away.y = 0.0f;
    if (!NormalizeOnce(away))
        away = CLevel::XAxis();
    vector3 goal = away;
    goal.x = goal.x * m_pickedRetreatDistance + position.x;
    goal.z = goal.z * m_pickedRetreatDistance + position.z;
    goal.y = m_startPosition.y;
    SetTargets(goal);
}

// 0x801C7FD0
// Must the creature give up the chase and go home?
int CCreature::IgnoresTargetOutsideLeashRange(const CActor& target) const {
    const vector3& point = target.m_position;
    bool leave = m_leash.m_distance > 0.0f;
    float away = FlatDistanceSquared(this, point);
    if (Within(away, Larger(m_approachDistance, 5.0f)))
        leave = false;
    else {
        float home = FlatDistanceSquared(this, m_startPosition);
        if (home >= FlatDistanceSquared(m_startPosition, point) && away <= home * 0.5f)
            leave = false;
    }
    return leave;
}

// 0x801C80E4
// Must the creature leave this actor alone?
int CCreature::IgnoreThisTarget(const CActor& target) const {
    int ignore = 0;
    CAttackingPlayer* player = PlayerOf(this);
    if (m_ignorePlayerTimeLeft > 0.0f || !(target.m_settings & 0x40000)
        || (::HasKind(target, 8) && (!IsHeld(player) || IsDead(&target) || (IsInWater() && !IsOnWaterSurface__13CPlayerObjectCFv(player))
            || (!IsInWater() && IsOnWaterSurface__13CPlayerObjectCFv(player))))
        || ModeId() == 8 || (IgnoresTargetOutsideLeashRange(target) && IsOutsideLeashRange(target.m_position)))
        ignore = 1;
    return ignore;
}

// 0x801C8264
void CCreature::EnterModeAfterCollisionWithPlayer(CActor& player) {
    switch (ModeId()) {
    case 4:
        EnterTauntOrNextBestMode();
        break;
    case 5:
        EnterTauntOrNextBestMode();
        break;
    case 14:
        EnterRetreatOrNextBestMode();
        break;
    case 15:
        EnterAlertOrNextBestMode();
        break;
    case 1:
        EnterAlertOrNextBestMode();
        break;
    case 2:
        EnterAlertOrNextBestMode();
        break;
    case 3:
        EnterAlertOrNextBestMode();
        break;
    default:
        EnterTauntOrNextBestMode();
        break;
    case 8:
    case 12:
    case 16:
        break;
    }
}

extern "C" const char lbl_80284014[] = "vexxbounce";  // lbl_802A7D14 points to it

// 0x801C8368
// The player lands on the head of this creature and jumps off it.
void CCreature::PlayerBounceOffOfHeadEffect(CActor& actor) {
    CAttackingPlayer& player = static_cast<CAttackingPlayer&>(actor);
    if (!IsFlinching__13CPlayerObjectFv(&player)) {
        if (Mode(&player) != 56) {
            int jump = 29;
            bool isHeld = true;
            if (!player.m_isJumpHeld) isHeld = false;
            if (isHeld) jump = 10;
            player.SetMode(jump);
            if (!player.m_physics) player.AddPhysics();
            vector3& velocity = player.m_physics->m_velocity;
            velocity.y *= 0.75f;
            NoHeightTuningOnJump__13CPlayerObject(&player);
        }
        if (unknown1288 < 1.0f) unknown1284 = 0.0f;
        player.HandleCause(6, this, lbl_802A7D14);
        HandleCause(6, &player, lbl_802A7D14);
    }
}

// 0x801C84A0
// The player touches the creature: bounce off its head, be hurt, or be pushed away.
void CCreature::HandleCollisionWithPlayer(CActor& actor, const CCollision&) {
    CAttackingPlayer& player = static_cast<CAttackingPlayer&>(actor);
    if (player.m_bounceKind == 2 && !::HasKind(*this, 64)) {
        m_isDying = 1;
        SetHealth(0.0f, 1, 1);
        return;
    }
    float feet = PositionOf(&player).y - DistanceFromRootToBottomOfFeet__13CPlayerObjectCFv(&player);
    float top = Position().y;
    const CCollisionGeometry* shape = m_collision.Get();
    if (shape) top += shape->m_radius * 0.5f;
    bool collides = CanCollide(*this, player);
    if (feet > top && !::HasKind(*this, 64)) {
        PlayerBounceOffOfHeadEffect(player);
    } else if (BounceAndDamagePlayerOnCollision() && !IgnoreThisTarget(player)) {
        BounceAndDamage(player);
        EnterModeAfterCollisionWithPlayer(player);
    } else if (collides) {
        vector3 way = PositionOf(&player);
        SubtractFlat(way, Position());
        if (!NormalizeOnly(way)) way.Set(1.0f, 0.0f, 0.0f);
        const float speed = 6.0f, time = 0.1f;
        if (!HasCreatureSetting(1) && !IsFlinching__13CPlayerObjectFv(&player))
            SetVelocityOverride__13CPlayerObjectFRC7vector3fi(&player, way * speed, 0, time);
    }
}

// 0x801C88B8
// The creature hits another actor.
void CCreature::HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response) {
    if (collision.m_material && (collision.m_material->m_damageKinds & 8) && collision.m_material->m_damage > 0.0f && !::HasKind(*this, 64)) {
        m_isDying = 1;
        if (!IsDead(this))
            SetHealth(0.0f, 1, 1);
        else
            HandleDeath();
        return;
    }
    if (::HasKind(other, 8)) {
        CActor::HandleCollisionToActor(other, collision, response);
        CCollision hit;
        if (!static_cast<CAttackingPlayer&>(other).m_recentAttacks.FindAttack(hit, other, other.m_position, *this))
            HandleCollisionWithPlayer(other, collision);
        return;
    }
    if (Mode(this) == 10 || Mode(this) == 9) {
        CActor::HandleCollisionToActor(other, collision, response);
        int state = unknown105 | unknown104;
        bool changed = !(state & 1);
        if (changed && (state & 2) && (unknown1136 < 0.0f || unknown1136 > 0.2f) && ModeTime() > 0.2f) {
            const float speed = 5.0f;
            vector3 way = collision.m_movement;
            const vector3& normal = collision.m_contact.m_normal;
            vector3 along = normal * Dot(way, normal);
            way -= along * 2.0f;
            NormalizeOnce(way);
            way *= speed;
            ChangeVelocity(this) = way;
            unknown1136 = 0.0f;
        }
        return;
    }
    if (MovesOnlyAhead(this) && (::HasKind(other, 2) || ::HasKind(other, 256)) && (collision.m_targetEdge >= 0 || collision.m_targetVertex >= 0)) {
        CActor::HandleCollisionToActor(other, collision, response);
        if (ChecksForCliffs()) {
            vector3 way = m_position;
            SubtractFlat(way, m_lastPosition);
            if (!NormalizeOnly(way)) {
                way = m_Forward;
                NormalizeFlat(way);
            }
            vector3 normal = collision.m_contact.m_normal;
            NormalizeFlat(normal);
            if (Mode(this) == 7 || Mode(this) == 6 || Dot(normal, way) >= -0.1) {
                if (CheckForCliff(way, 1, 1, &collision, 0)) HandleCliffAhead(way, way);
            }
        }
        return;
    }
    if (m_movesOnlyAhead) {
        CCreature* creature = AsCreature(&other);
        if (creature && CanCollide(*this, *creature)) {
            const float kept = 0.3f;
            SlowAlong(ChangeVelocity(&other), collision.m_contact.m_normal, kept);
            SlowAlong(ChangeVelocity(this), collision.m_contact.m_normal, kept);
            if (IsAbove(this, creature) && Velocity(this).LengthSquared() <= Square(3.0f)) {
                ChangeVelocity(this).y = 0.0f;
                vector3 away = m_position;
                away -= creature->m_position;
                away.y = 0.0f;
                SetLength(away, 2.0f);
                ChangeVelocity(this) += away;
                ChangeVelocity(this).y = 2.0f;
            }
        }
    }
    CActor::HandleCollisionToActor(other, collision, response);
}

// 0x801C9414
// Touches the player: pushes both of them away.
void CCreature::BounceThisAndPlayer(CActor& actor) {
    CAttackingPlayer& player = static_cast<CAttackingPlayer&>(actor);
    bool isReady = m_touchTimer <= 0.0f;
    if (isReady && CanBeTouched(&player) && player.m_touchTime <= 0.0f) {
        bool isThrown = false;
        if (m_playerBounceBackScale * m_playerBounceBack != 0.0f || m_bounceBack != 0.0f) {
            vector3 way = PositionOf(&player);
            way -= Position();
            way.y = 0.0f;
            if (NormalizeOnce(way)) {
                if (m_playerBounceBackScale * m_playerBounceBack != 0.0f) {
                    ChangeVelocity(&player).y = 0.0f;
                    ChangeVelocity(&player) = way;
                    ChangeVelocity(&player) *= m_playerBounceBackScale * m_playerBounceBack;
                    isThrown = true;
                }
                way *= -m_bounceBack;
                ChangeVelocity(this) += way;
            }
        }
        if (m_playerBounceUpScale * m_playerBounceUp != 0.0f) {
            ChangeVelocity(&player).y = m_playerBounceUpScale * m_playerBounceUp;
            isThrown = true;
        }
        if (m_bounceUp != 0.0f) ChangeVelocity(this).y += m_bounceUp;
        if (isThrown)
            HandleKnocked__13CPlayerObjectFv(&player);
        else
            HandleFlinch__13CPlayerObjectFRC7vector3(&player, Position());
    }
}

// 0x801C9754
// Takes damage.
void CCreature::HandleDamage(CDamageInfo& damage, int option) {
    int isBlocked = 0;
    CAttackingPlayer* player;
    if (damage.m_source) {
        bool isPlayer = ::HasKind(*damage.m_source, 8);
        player = 0;
        if (isPlayer) player = static_cast<CAttackingPlayer*>(damage.m_source);
    } else {
        player = 0;
    }
    float amount = damage.m_amount;
    int kind = 0;
    if (player) {
        int number = player->m_attackNumber;
        bool isRepeated = isBlocked || m_lastAttack == number || !CanBeTouched(this);
        m_seenAttack = number;
        kind = m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage;
        m_lastAttack = number;
        if (!kind) kind = player->m_attackKind;
        if (!kind) {
            isBlocked = 1;
        } else {
            if (!isRepeated && IsPlayerInFuryAttackMode__13CPlayerObjectCFv(player) && this != player->m_heldActor.Get()) return;
            amount *= m_damageMultipliers[kind];
            HandleAttackFromPlayer(reinterpret_cast<CPlayerObject&>(*player), static_cast<CPlayerAttack::PlayerAttackType>(kind), amount);
            int isStopped = isRepeated || amount == 0.0f;
            isBlocked = isStopped;
            if (ModeNumber(this) == 9 || ModeNumber(this) == 10) m_stunCount++;
        }
    }
    bool isHurt = false;
    if (!isBlocked && amount > 0.0f) {
        if (!m_isDying) m_isDying = HealthOf(this) - amount <= 0.0f && !IgnoreDeath(static_cast<CPlayerAttack::PlayerAttackType>(kind));
        float before = HealthOf(this);
        damage.m_amount = amount;
        CActor::HandleDamage(damage, option);
        isHurt = HealthOf(this) < before;
        if (isHurt) {
            m_touchTimer = m_touchInterval;
            ShowSkinFrames(this);
        }
    }
    if (player) {
        HandleBeingHurt();
        HandleCreatureAttacked__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackTypeP9CCreaturei(player, kind, this, isHurt);
    }
}

// 0x801C9A50
void CCreature::HandleDeath() {
    if (m_isDying && !unknown942) {
        LockMode(this, 0);
        DoDie();
        CActor::HandleDeath();
        unknown942 = 1;
        if (!::HasKind(*this, 64) && ::HasKind(*this, 32)) {
            CActor* administrator = static_cast<CJinxedLevel*>(m_level)->m_administrator.Get();
            if (administrator) administrator->HandleCause(6, this, "CreatureDied");
        }
    } else {
        CActor* player = Player(this);
        if (player) player->HandleCause(51, 0, this);
    }
}

// 0x801C9B84
int CCreature::ChecksForCliffs() const {
    int ready = 0;
    if (m_collidesWithPlayer)
        ready = ModeNumber(this) != 8 && ModeNumber(this) != 9 && ModeNumber(this) != 10 && ModeNumber(this) != 11;
    return ready;
}

// 0x801C9C04
// Is there no ground in this direction?
int CCreature::CheckForCliff(const vector3& direction, int, int, const CCollision*, vector3*) const {
    float speed = m_motion ? Motion()->m_wallHeight : 0.0f;
    float ahead = 0.3f;
    if (speed != 0.0f) ahead = speed;
    const float lift = 0.2f;
    float tall = 0.0f;
    if (unknown920 != 0.0f)
        tall = unknown920;
    else if (m_motion)
        tall = Motion()->m_stepHeight;
    float height = 0.5f;
    if (tall != 0.0f) height = tall;
    vector3 from = CopyOf(direction);
    from.x = from.x * ahead + Position().x;
    from.y = from.y * ahead + Position().y + lift;
    from.z = from.z * ahead + Position().z;
    float radius = unknown924;
    vector3 way = CopyOf(CLevel::YAxis());
    way *= -(height + lift);
    CCollision collision;
    return !m_level->FindClosestBlockingCollisionFromSphere(collision, this, m_collidesWith, from, way, radius);
}

// 0x801C9D88
void CCreature::HandleCliffAhead(const vector3& direction, const vector3& way) {
    float cosine = Dot(direction, way);
    vector3 home = m_startPosition;
    // INFERRED: nothing uses this vector. Retail keeps 16 bytes of the stack for it, so a removed calculation or a leftover stood here.
    vector3 unused;
    if (cosine >= 0.9f)
        SetMode(15);
    else if (!(cosine < -0.9f))
        SetMode(15);
    SetTargets(home);
    m_ignorePlayerTimeLeft = 2.5f;
    if (Exists(m_turnTarget)) ChangeAngles(this).y = WorldYawTo(m_turnTarget.Position());
}

// 0x801C9EF0
// Something is in its way: it goes around it or gives up.
void CCreature::HandleObstacle(CActor& other, const CCollision& collision) {
    if (ShouldIgnoreObstacleHandling() || ModeNumber(this) == 8 || ModeNumber(this) == 9 || ModeNumber(this) == 10 || ModeNumber(this) == 11
        || ModeNumber(this) == 16)
        return;
    if (!::HasKind(other, 8) && ModeNumber(this) != 18 && !(ModeNumber(this) == 5 && AsCreature(&other)) && m_canTurnAwayFromObstacle) {
        vector3 way;
        if (FindBestDirectionToMove(way)) {
            SetMode(18);
            way *= 1.4f;
            way += Position();
            m_moveTarget.Set(way);
            m_turnTarget.Set(way);
            unknown1228 = way;
            m_ignorePlayerTimeLeft = 0.5f;
        } else if (ModeId() != 1) {
            m_ignorePlayerTimeLeft = 0.5f;
            DoIdle();
        }
    }
    unknown1168 += collision.m_contact.m_normal * 0.2f;
}

// 0x801CA1F4
// Looks for a free way around: to the right, back or to the left, the one that leads best to the target.
int CCreature::FindBestDirectionToMove(vector3& direction) const {
    if (!targetIsSet(&m_moveTarget) && !m_enemy.Actor())
        return 0;
    const vector3& goal = m_enemy.Actor() ? PositionOf(m_enemy.Actor()) : m_moveTarget.Position();
    FreeWay ways[3];
    int side;    // a variable: retail computes the places of the results from the first one
    vector3 from = Position();
    from.y += Motion()->m_stepHeight;
    CCollision collision;
    side = 0;
    {
        vector3 way = RightwardInWorld();
        NormalizeOnce(way);
        ways[side].direction = way;
        way *= 2.0f;
        ways[side].blocked = m_level->FindClosestBlockingCollisionFromSphere(collision, this, m_collidesWith, from, way, 0.0f);
    }
    side = 1;
    {
        vector3 way = BackwardInWorld();
        NormalizeOnce(way);
        ways[side].direction = way;
        way *= 2.0f;
        ways[side].blocked = m_level->FindClosestBlockingCollisionFromSphere(collision, this, m_collidesWith, from, way, 0.0f);
    }
    side = 2;
    {
        vector3 way = LeftwardInWorld();
        NormalizeOnce(way);
        ways[side].direction = way;
        way *= 2.0f;
        ways[side].blocked = m_level->FindClosestBlockingCollisionFromSphere(collision, this, m_collidesWith, from, way, 0.0f);
    }
    vector3 way = goal;
    SubtractFlat(way, Position());
    NormalizeOnly(way);
    float bestCosine = -1.0f;
    int i = 0;
    int best = -1;
    for (; i < 3; i++) {
        if (!ways[i].blocked) {
            float cosine = Dot(ways[i].direction, way);
            if (cosine > bestCosine) {
                bestCosine = cosine;
                best = i;
            }
        }
    }
    if (best >= 0) {
        direction = ways[best].direction;
        return 1;
    }
    return 0;
}

// 0x801CA6A8
void CCreature::HandleTooCloseToGround(CActor& other, const CCollision& collision) {
    if (ModeId() != 10 && Velocity(this).y <= 0.0f) {
        float speed = maxFloat(m_motion ? Motion()->m_verticalSpeed : 0.0f, 1.0f);
        unknown1168.Set(0.0f, speed, 0.0f);
        unknown1180.Set(0.0f, speed * _g_JinxedGame->m_frameTime, 0.0f);
    }
}

// 0x801CA790
void CCreature::EnterAlertMode() {
    StartCountdown(m_times.m_alert.Pick());
    m_increaseScale = 1.0f;
    m_moveTarget.Set(0);
    unknown824 = 0;
    unknown828 = 0;
}

// 0x801CA868
void CCreature::EnterPatrolMode() {
    StartCountdown(m_times.m_patrol.Pick());
    ResetTargets();
    PickNewPatrolTarget(0);
    unknown824 = 0;
    unknown828 = 0;
}

// 0x801CA94C
void CCreature::AdvancePatrolMode(float time) {
    if (m_enemy.Actor() && !IgnoreThisTarget(*Player(this))) {
        EnterAlertOrNextBestMode();
    } else if (IsOutsideHome(this) && IsOutsidePatrolRange(m_moveTarget.Position())) {
        EnterReturnOrNextBestMode();
    } else if (m_countdown.m_hasExpired) {
        SetMode(0);
        EnterIdleOrNextBestMode();
    } else if (HasReachedMoveTarget(0.5f)) {
        PickNewPatrolTarget(0);
    }
}

// 0x801CAAA4
void CCreature::EnterApproachMode() {
    StartCountdown(m_times.m_approach.Pick());
    m_moveTarget = m_enemy;
    SetModeTaskList(ApproachTasks);
    m_increaseScale = 1.0f;
    int overlay = ChooseApproachAnimationOverlay();
    if (overlay)
        PlayAnimationOverlay(static_cast<CCreatureAnimationOverlays::IdType>(overlay), 1.0f, static_cast<Anim::ePlayMode>(0));
    m_movementMultiplier = 0.0f;
    RampUpMovementMultiplier(m_approachRampUpTime);
}

// 0x801CAC00
// The player hits it: it flies away from the player.
void CCreature::EnterEvadeMode() {
    CActor* player = Player(this);
    StartCountdown(m_times.m_evade.Pick());
    SetTargets(player);
    m_moveTarget = m_enemy;
    SetModeTaskList(EvadeTasks);
    m_increaseScale = 1.0f;
    int overlay = ChooseEvadeAnimationOverlay();
    if (overlay)
        PlayAnimationOverlay(static_cast<CCreatureAnimationOverlays::IdType>(overlay), 1.0f, static_cast<Anim::ePlayMode>(1));
    if (player) {
        vector3 away = Position() - PositionOf(player);
        away.y *= 0.1f;
        SetLength(away, 2.0f);
        unknown1168 += away;
        vector3& push = m_movement;
        push += away * 0.2f;
    }
}

// 0x801CAE9C
// Follows the prey, but keeps some distance.
void CCreature::AdvanceEvadeMode(float time) {
    CActor* prey = m_enemy.Actor();
    m_increaseScale = 1.0f;
    if (!prey || IgnoreThisTarget(*prey)) {
        EnterReturnOrNextBestMode();
    } else if (m_countdown.m_hasExpired) {
        EnterAttackOrNextBestMode();
    } else if (HitStunLeft(prey) > 0.0f && m_canTaunt) {
        EnterTauntOrNextBestMode();
    } else {
        m_increaseScale = 1.0f;
        float near = m_evadeDistance;
        float far = near * 1.5f;
        float square = DistanceSquared(this, prey);
        if (square < Square(near)) {
            vector3 away = Position() - PositionOf(prey);
            vector3 direction = Normalized(away);
            if (Dot(Velocity(this), away) < 1.0f) {
                if (!m_physics)
                    AddPhysics();
                m_physics->m_velocity += away * (1.0f - Dot(m_physics->m_velocity, away));
            }
            m_moveTarget.Set(0);
        } else if (square > Square(far)) {
            m_moveTarget.Set(prey);
        }
    }
}

// 0x801CB194
void CCreature::EnterFlankMode() {
    StartCountdown(m_times.m_flank.Pick());
    m_increaseScale = 1.0f;
    int overlay = ChooseFlankAnimationOverlay();
    if (overlay)
        PlayAnimationOverlay(static_cast<CCreatureAnimationOverlays::IdType>(overlay), 1.0f, static_cast<Anim::ePlayMode>(1));
}

// 0x801CB290
void CCreature::AdvanceFlankMode(float time) {
    CActor* prey = m_enemy.Actor();
    m_increaseScale = 1.0f;
    if (!prey || IgnoreThisTarget(*prey))
        EnterReturnOrNextBestMode();
    else if (m_countdown.m_hasExpired)
        EnterApproachOrNextBestMode();
    else if (HitStunLeft(prey) > 0.0f && m_canTaunt && !unknown828)
        EnterTauntOrNextBestMode();
    else
        FlankTarget();
}

// 0x801CB394
void CCreature::EnterAttackMode() {
    m_increaseScale = 1.0f;
    m_moveTarget = m_enemy;
    StartCountdown(m_times.m_attack.Pick());
    unknown824++;
    unknown828 = 0;
    if (!MovesTowardsTargetDuringAttack()) {
        m_turningScale = 0.0f;
        m_movementScale = 0.0f;
    } else {
        m_movementMultiplier = 0.0f;
        RampUpMovementMultiplier(m_attackRampUpTime);
    }
}

// 0x801CB4E0
void CCreature::AdvanceAttackMode(float time) {
    // Not m_enemy.Actor(): the two tests below must read the same variable.
    CActor* prey = m_enemy.m_kind == 1 ? m_enemy.m_actor() : 0;
    m_increaseScale = 1.0f;
    if (!prey || !(prey->m_settings & 0x40000)) {
        EnterIdleOrNextBestMode();
    } else if (m_times.m_attack.IsUnlimited()) {
        if (m_animationHasEnded) {
            SetMode(0);
            if (!(HitStunLeft(prey) > 0.0f && m_canTaunt && EnterTauntOrNextBestMode()))
                EnterRecoverOrNextBestMode();
        }
    } else if (HitStunLeft(prey) > 0.0f && m_canTaunt) {
        EnterTauntOrNextBestMode();
    } else if (m_countdown.m_hasExpired || !prey || IgnoreThisTarget(*prey)) {
        EnterRecoverOrNextBestMode();
    } else if (MovesTowardsTargetDuringAttack() && !TargetIsWithinAttackRange(1.1f) && m_canApproach) {
        EnterApproachOrNextBestMode();
    }
}

// 0x801CB6F0
void CCreature::CommonStunSetup() {
    Zero(unknown1168);
    StartCountdown(m_times.m_stunned.Pick());
    ResetTargets();
    m_increaseScale = 1.0f;
    TurnOffCollisionWithPlayer(0.0f);
    LockMode(this, 1);
    Add__22CActorList_9CCreature_FP9CCreature(&TargetsOf(m_level), this);
}

// 0x801CB824
void CCreature::AdvanceStunFarMode(float time) {
    if (m_animationHasEnded)
        PlayAnyModeAnimationFrom(9);
    if (((unknown105 | unknown104) & 1) && ModeTime() > 0.2f) {
        LockMode(this, 0);
        if (IsDead(this)) {
            m_isDying = 1;
            HandleDeath();
        } else {
            EnterRecoverOrNextBestMode();
        }
    } else if (unknown1136 >= 0.0f) {
        unknown1136 += time;
    }
}

// 0x801CB964
void CCreature::EnterStunHighMode() {
    CommonStunSetup();
    m_savedGravity = Gravity(this);
    SetGravityEffect(1.0f);
    m_savedElasticity = m_physics->m_elasticity;
    m_physics->m_elasticity = 1.5f;
    unknown1136 = -1.0f;
    ChangeAngles(this).y += YawTo(*Player(this));
}

// 0x801CBA50
void CCreature::AdvanceStunHighMode(float time) {
    if (m_animationHasEnded)
        PlayAnyModeAnimationFrom(10);
    if (((unknown105 | unknown104) & 1) && ModeTime() > 0.2f) {
        LockMode(this, 0);
        if (IsDead(this)) {
            m_isDying = 1;
            HandleDeath();
        } else if (MotionHas(0x180)) {
            m_isDying = 1;
            SetHealth(0.0f, 1, 1);
        } else {
            EnterRecoverOrNextBestMode();
        }
    } else if (unknown1136 >= 0.0f) {
        unknown1136 += time;
    }
}

// 0x801CBBD4
void CCreature::AdvanceStunFuryMode(float time) {
    if ((m_times.m_stunned.IsUnlimited() && m_animationHasEnded) || m_countdown.m_hasExpired) {
        if (unknown776 < 0.0f)
            unknown776 = 0.0f;
        if (unknown776 > 0.5f) {
            if (IsDead(this)) {
                m_isDying = 1;
                HandleDeath();
            } else {
                EnterRecoverOrNextBestMode();
            }
        } else {
            unknown776 += time;
        }
    } else {
        const float ahead = 0.8f;
        CActor* player = Player(this);
        vector3 point = player->ForwardInWorld();
        point *= ahead;
        point += PositionOf(player);
        point.y += unknown780;
        SetMovementTowards(point);
        ChangeAngles(this).y = player->m_rotation.Angles().y - 3.1415927f;
    }
}

// 0x801CBDF8
void CCreature::EnterRetreatMode() {
    StartCountdown(m_times.m_retreat.Pick());
    m_pickedRetreatDistance = m_retreatDistance > 0.0f ? PickAround(m_retreatDistance, m_retreatDistanceVariation) : 1.0f;
    PickNewRetreatTarget(0);
    m_increaseScale = 1.0f;
    unknown824 = 0;
    unknown828 = 0;
}

// 0x801CBF4C
void CCreature::AdvanceRetreatMode(float time) {
    if ((m_retreatDistance > 0.0f && PlayerDistanceSquared(this) >= Square(m_pickedRetreatDistance)) || m_countdown.m_hasExpired) {
        EnterIdleOrNextBestMode();
    } else if (IsOutsideHome(this) || HasReachedMoveTarget(0.5f) || IsOutsideLeashRange()) {
        PickNewRetreatTarget(0);
    }
}

// 0x801CC0F8
// Goes back to its home.
void CCreature::AdvanceReturnMode(float time) {
    if (m_hasLookPoint) {
        m_moveTarget.Set(m_lookPoint);
        if (HasReachedMoveTarget(0.5f)) {
            LockMode(this, 0);
            EnterIdleOrNextBestMode();
            m_hasLookPoint = 0;
        }
    } else {
        CActor* prey = m_enemy.Actor();
        const float shortest = 1.0f;
        if (!(ModeTime() < shortest)) {
            if (prey && !IgnoreThisTarget(*prey)) {
                EnterAlertOrNextBestMode();
            } else if (!IsOutsideHome(this)) {
                if (StandsStill(this)) {
                    if (HasReachedMoveTarget(0.5f)) {
                        ChangeAngles(this).y = m_startAngles.y;
                        EnterIdleOrNextBestMode();
                    }
                } else {
                    EnterPatrolOrNextBestMode();
                }
            }
        }
    }
}

// 0x801CC2F4: squeezes the body after the player bounced off it. It gets lower and wider in a wave.
inline void Stretch(matrix4& m, const vector3& scale) {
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
const matrix4& CCreature::RenderMatrix(matrix4& matrix) const {
    if (unknown1284 <= 0.5f) {
        matrix4 space;
        matrix = CActor::RenderMatrix(space);
        float height = (x_cos__Ff(2.0f * unknown1284 * 6.2831855f) + 1.0f) * 0.5f * (1.0f - unknown1288) + unknown1288;
        float width = 1.0f - height + 1.0f;
        vector3 scale(width, height, width);
        Stretch(matrix, scale);
        return matrix;
    } else {
        return CActor::RenderMatrix(matrix);
    }
}

const CActorModeInfoList CSimpleCreature::m_ModeHierarchy = {CSimpleCreature::m_ModeTable, &CCreature::m_ModeHierarchy};
const CActorModeInfo CSimpleCreature::m_ModeTable[] = {{0, 0, 0, 0, 0, 0, 0, 0}};

// 0x801CC49C
void CSimpleCreature::Update(float time) {
    if (::HasReachablePlayer(this)) {
        MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        if (Motion() && Motion()->m_turnSpeeds.x > 0.0f) PitchTowardsTarget(time);
        CCreature::Update(time);
    }
}

extern "C" const CProperty m_MemberProperties__15CSimpleCreature = {0, 0, 0, 0};

// 0x801CC5B0
int CSimpleCreature::ParseProperty(CTextFileParser& parser) { return parser.GetProperty(this, &m_MemberProperties__15CSimpleCreature) || ParseCreatureProperty(this, parser); }

// 0x801CC6C8: draws the shadow too when the camera can see this boss.
// Name INFERRED (not recovered): describes what the code does.
void CBossCreature::Render() {
    RemovePublicSetting(static_cast<PublicSettingType>(0x200000));
    CCreature::Render();
    if (m_drawsShadow && HasShadow(this) && Rendering__13DebugSettings[9]) {
        const vector3& position = m_position;
        bool rendered = false;
        CActor* camera = Camera__6CLevelCFi(m_level, 0);
        if (camera->IsFacing2D(position)) {
            rendered = true;
            float distance = x_sqrt__Ff(DistanceSquared(position, camera->m_position));
            m_privateSettings |= 0x10;
            AddPublicSetting(static_cast<PublicSettingType>(0x200000));
            CGame::CDrawDistances* distances = _g_Game->m_drawDistances;
            float normal = distances->m_normal;
            float maximum = distances->m_maximum;
            distances->Set(1.0f, 1.0f);
            RenderShadow(distance);
            distances->Set(normal, maximum);
        }
        SimpleShadowsRenderedCounter__13GameProfiling.Add(rendered);
        SimpleShadowsCulledCounter__13GameProfiling.Add(!rendered);
    }
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_802841EC[] = "Blocking on an async load for CRC=%x.\n";
// No function here reads these: they belong to functions that the original linker removed.
extern "C" const float lbl_80284214[55] = {0.7f,  0.0f, 0.0f,  0.0f, 0.0f,  0.0f, 0.0f,  0.0f, 0.0f,  0.0f, 0.0f,  0.0f, 0.0f,  0.0f, 0.0f,  0.0f, 0.0f,  0.0f, 0.0f,
                                           0.0f,  0.0f, 0.0f,  0.0f, 0.0f,  0.0f, 0.0f,  0.01f, 0.0f, 0.01f, 0.0f, 0.01f, 0.0f, 0.01f, 0.0f, 0.01f, 0.0f, 0.01f, 0.0f,
                                           0.01f, 0.0f, 0.01f, 0.0f, 0.01f, 0.0f, 0.01f, 0.0f, 0.01f, 0.0f, 0.01f};

// 0x801CC82C: is the target within range? The height counts only for a creature that swims or flies.
int CCreature::HasReachedMoveTarget(float range) const {
    if (HasTarget(m_moveTarget)) {
        float squared;
        if (MovesVertically()) {
            const vector3& target = m_moveTarget.Position();
            const vector3& position = m_position;
            squared = DistanceSquared(position, target);
        } else {
            const vector3& target = m_moveTarget.Position();
            squared = FlatDistanceSquared(m_position, target);
        }
        return squared <= range * range;
    }
    return true;
}

// INFERRED: an object of 8 bytes, whose constructor sets the second word to 0. Nothing else uses it.
static struct CStartsAtZero {
    CStartsAtZero() : m_value(0) {}

    int unknown0;
    int m_value;  // 4
} lbl_8031EBAC;

// The rest are inline functions. The compiler writes them behind the others, in this order.
#pragma implementation
#pragma interface
// Name INFERRED (not recovered): describes what the code does.
inline const CActor::dynamic_cast_info_type* CCreature::dynamic_cast_info() const { return &m_dynamic_cast_info__9CCreature; }
inline CActor* CSimpleCreature::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CSimpleCreature(name, className, geometryFileName);
}
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline float CCreature::IncreaseScale() const { return m_increaseScale; }

inline float CCreature::NudgeBackMultiplier(CPlayerAttack::PlayerAttackType attack) const {
    float multiplier;
    if (HasFixedNudges() || m_hasFixedNudges)
        multiplier = m_nudgeBackMultipliers[attack];
    else
        multiplier = GetDefaultNudgeBackMultiplier(attack);
    return m_nudgeScale * multiplier;
}
inline float CCreature::NudgeUpMultiplier(CPlayerAttack::PlayerAttackType attack) const {
    float multiplier;
    if (HasFixedNudges() || m_hasFixedNudges)
        multiplier = m_nudgeUpMultipliers[attack];
    else
        multiplier = GetDefaultNudgeUpMultiplier(attack);
    return m_nudgeScale * multiplier;
}

// The tasks and the functions of the modes: each runs one virtual function.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline int CCreature::DetectAndTargetPlayer(CActor& actor) {
    static_cast<CCreature&>(actor).DetectAndTargetPlayer();
    return 1;
}
inline const CActorModeInfo* CCreature::ModeTable() const { return m_ModeTable; }
inline const CActorModeInfoList* CCreature::ModeHierarchy() const { return &m_ModeHierarchy; }
inline int CCreature::DetectPlayerAttack(CActor& actor) {
    static_cast<CCreature&>(actor).DetectPlayerAttack();
    return 1;
}
inline void CCreature::EnterIdle(CActor& actor) { static_cast<CCreature&>(actor).EnterIdleMode(); }
inline void CCreature::AdvanceIdle(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceIdleMode(time); }
inline void CCreature::ExitIdle(CActor& actor) { static_cast<CCreature&>(actor).ExitIdleMode(); }
inline void CCreature::EnterAlert(CActor& actor) { static_cast<CCreature&>(actor).EnterAlertMode(); }
inline void CCreature::AdvanceAlert(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceAlertMode(time); }
inline void CCreature::ExitAlert(CActor& actor) { static_cast<CCreature&>(actor).ExitAlertMode(); }
inline void CCreature::EnterPatrol(CActor& actor) { static_cast<CCreature&>(actor).EnterPatrolMode(); }
inline void CCreature::AdvancePatrol(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvancePatrolMode(time); }
inline void CCreature::ExitPatrol(CActor& actor) { static_cast<CCreature&>(actor).ExitPatrolMode(); }
inline void CCreature::EnterApproach(CActor& actor) { static_cast<CCreature&>(actor).EnterApproachMode(); }
inline void CCreature::AdvanceApproach(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceApproachMode(time); }
inline void CCreature::ExitApproach(CActor& actor) { static_cast<CCreature&>(actor).ExitApproachMode(); }
inline void CCreature::EnterAttack(CActor& actor) { static_cast<CCreature&>(actor).EnterAttackMode(); }
inline void CCreature::AdvanceAttack(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceAttackMode(time); }
inline void CCreature::ExitAttack(CActor& actor) { static_cast<CCreature&>(actor).ExitAttackMode(); }
inline void CCreature::EnterFlank(CActor& actor) { static_cast<CCreature&>(actor).EnterFlankMode(); }
inline void CCreature::AdvanceFlank(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceFlankMode(time); }
inline void CCreature::ExitFlank(CActor& actor) { static_cast<CCreature&>(actor).ExitFlankMode(); }
inline void CCreature::EnterEvade(CActor& actor) { static_cast<CCreature&>(actor).EnterEvadeMode(); }
inline void CCreature::AdvanceEvade(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceEvadeMode(time); }
inline void CCreature::ExitEvade(CActor& actor) { static_cast<CCreature&>(actor).ExitEvadeMode(); }
inline void CCreature::EnterStunned(CActor& actor) { static_cast<CCreature&>(actor).EnterStunnedMode(); }
inline void CCreature::AdvanceStunned(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceStunnedMode(time); }
inline void CCreature::ExitStunned(CActor& actor) { static_cast<CCreature&>(actor).ExitStunnedMode(); }
inline void CCreature::EnterStunFar(CActor& actor) { static_cast<CCreature&>(actor).EnterStunFarMode(); }
inline void CCreature::AdvanceStunFar(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceStunFarMode(time); }
inline void CCreature::ExitStunFar(CActor& actor) { static_cast<CCreature&>(actor).ExitStunFarMode(); }
inline void CCreature::EnterStunHigh(CActor& actor) { static_cast<CCreature&>(actor).EnterStunHighMode(); }
inline void CCreature::AdvanceStunHigh(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceStunHighMode(time); }
inline void CCreature::EnterStunFury(CActor& actor) { static_cast<CCreature&>(actor).EnterStunFuryMode(); }
inline void CCreature::AdvanceStunFury(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceStunFuryMode(time); }
inline void CCreature::ExitStunFury(CActor& actor) { static_cast<CCreature&>(actor).ExitStunFuryMode(); }
inline void CCreature::ExitStunHigh(CActor& actor) { static_cast<CCreature&>(actor).ExitStunHighMode(); }
inline void CCreature::EnterRecover(CActor& actor) { static_cast<CCreature&>(actor).EnterRecoverMode(); }
inline void CCreature::AdvanceRecover(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceRecoverMode(time); }
inline void CCreature::ExitRecover(CActor& actor) { static_cast<CCreature&>(actor).ExitRecoverMode(); }
inline void CCreature::EnterTaunt(CActor& actor) { static_cast<CCreature&>(actor).EnterTauntMode(); }
inline void CCreature::AdvanceTaunt(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceTauntMode(time); }
inline void CCreature::ExitTaunt(CActor& actor) { static_cast<CCreature&>(actor).ExitTauntMode(); }
inline void CCreature::EnterRetreat(CActor& actor) { static_cast<CCreature&>(actor).EnterRetreatMode(); }
inline void CCreature::AdvanceRetreat(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceRetreatMode(time); }
inline void CCreature::ExitRetreat(CActor& actor) { static_cast<CCreature&>(actor).ExitRetreatMode(); }
inline void CCreature::EnterReturn(CActor& actor) { static_cast<CCreature&>(actor).EnterReturnMode(); }
inline void CCreature::AdvanceReturn(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceReturnMode(time); }
inline void CCreature::ExitReturn(CActor& actor) { static_cast<CCreature&>(actor).ExitReturnMode(); }
inline void CCreature::EnterDie(CActor& actor) { static_cast<CCreature&>(actor).EnterDieMode(); }
inline void CCreature::AdvanceDie(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceDieMode(time); }
inline void CCreature::ExitDie(CActor& actor) { static_cast<CCreature&>(actor).ExitDieMode(); }
inline void CCreature::EnterTurnAwayFromObstacle(CActor& actor) { static_cast<CCreature&>(actor).EnterTurnAwayFromObstacleMode(); }
inline void CCreature::AdvanceTurnAwayFromObstacle(CActor& actor, float time) { static_cast<CCreature&>(actor).AdvanceTurnAwayFromObstacleMode(time); }
inline void CCreature::ExitTurnAwayFromObstacle(CActor& actor) { static_cast<CCreature&>(actor).ExitTurnAwayFromObstacleMode(); }

// 0x801CD598: leaves the mode 0 and remembers the last frame of the skin material.
inline void CCreature::HandleAllResourcesLoaded(CGeometry* geometry) {
    CActor::HandleAllResourcesLoaded(geometry);
    if (ModeId() == 0) EnterIdleOrNextBestMode();
    int index = Mesh()->GetPartMaterial(0);
    if (index != -1)
        m_lastSkinFrame = _g_pMaterialManager->GetBaseRenderStageFromMaterial(index, 0)->m_frameCount - 1;
    else
        m_lastSkinFrame = 0;
}

// 0x801CD650: is there no ground below a point ahead?
inline int CCreature::CliffCheckSphereCast(const vector3& direction, float distance, float height, float depth, float radius) const {
    vector3 start = direction;
    const vector3& position = m_position;
    start *= distance;
    start += position;
    start.y += height;
    vector3 down = CLevel::YAxis();
    down *= -(depth + height);
    CCollision collision;
    return !m_level->FindClosestBlockingCollisionFromSphere(collision, this, m_collidesWith, start, down, radius);
}

// 0x801CD790: takes this creature out of the level's list of chasers, or puts it in.
inline void CCreature::HandleChangeInUpdateStatus(int isUpdated) {
    CActor::HandleChangeInUpdateStatus(isUpdated);
    CLevel* level = m_level;
    if (!isUpdated)
        Erase__22CActorList_9CCreature_FPC9CCreature(&ChasersOf(level), this);
    else
        Add__22CActorList_9CCreature_FP9CCreature(&ChasersOf(level), this);
}
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline int CCreature::HasReachablePlayer() { return ::HasReachablePlayer(this); }
inline void CCreature::HandleEndOfAnimationOverlayPlayList() { SetAnimationOverlayPlayListNext(0); }
inline void CCreature::UpdateMode(float time) {
    if (!m_AllCreaturesAreBrainDead) CActor::UpdateMode(time);
}
inline int CCreature::PlayAnyModeAnimation() {
    int handled = CActor::PlayAnyModeAnimation();
    if (!handled) {
        switch (ModeId()) {
        case 9:
        case 10:
            handled = PlayAnyModeAnimationFrom(8);
            break;
        }
    }
    return handled;
}
inline int CCreature::BounceAndDamagePlayerOnCollision() const { return ModeId() == 5; }
// Name INFERRED (not recovered): describes what the code does.
inline void CCreature::HandleBeingRemovedFromLevel() {
    CActor::HandleBeingRemovedFromLevel();
    Erase__22CActorList_9CCreature_FPC9CCreature(&ChasersOf(m_level), this);
    Erase__22CActorList_9CCreature_FPC9CCreature(&TargetsOf(m_level), this);
}
inline void CCreature::DoInfrequentUpdate() {
    if (!IsDead(this) && !IsInWater() && !(m_settings & 0x20) && PointIsInFluid__6CLevelCFRC7vector3(m_level, &m_position)) HandleEntryIntoWater();
}

inline int CCreature::DoIdle() { return SetMode(1); }
inline int CCreature::DoPatrol() { return SetMode(2); }
inline int CCreature::DoApproach() { return SetMode(4); }
inline int CCreature::DoEvade() { return SetMode(6); }
inline int CCreature::DoFlank() { return SetMode(7); }
inline int CCreature::DoAlert() { return SetMode(3); }
inline int CCreature::DoAttack() { return SetMode(5); }
inline int CCreature::DoStunned() { return SetMode(8); }
inline int CCreature::DoStunFar() { return SetMode(9); }
inline int CCreature::DoStunHigh() { return SetMode(10); }
inline int CCreature::DoStunFury() { return SetMode(11); }
inline int CCreature::DoRecover() { return SetMode(12); }
inline int CCreature::DoTaunt() { return SetMode(13); }
inline int CCreature::DoRetreat() { return SetMode(14); }
inline int CCreature::DoReturn() { return SetMode(15); }
inline int CCreature::DoDie() { return SetMode(16); }

// 0x801CDDC4: chooses the next mode; the counter stops an endless recursion.
inline int CCreature::EnterEvadeOrNextBestMode() {
    int result;
    if (++ModeSelectionRecursion > 5)
        result = DoIdle();
    else if (m_canEvade)
        result = DoEvade();
    else
        result = EnterAttackOrNextBestMode();
    --ModeSelectionRecursion;
    return result;
}

inline int CCreature::CheckPatrolTarget(CActor& actor) {
    CCreature& creature = static_cast<CCreature&>(actor);
    if (targetIsSet(&creature.m_moveTarget) && creature.IsOutsidePatrolRange(creature.m_moveTarget.Position())) creature.PickNewPatrolTarget(0);
    return 1;
}
inline int CCreature::CheckRetreatTarget(CActor& actor) {
    CCreature& creature = static_cast<CCreature&>(actor);
    if (targetIsSet(&creature.m_moveTarget) && creature.IsOutsidePatrolRange(creature.m_moveTarget.Position())) creature.PickNewRetreatTarget(0);
    return 1;
}
inline int CCreature::ParseProperty(CTextFileParser& parser) { return ParseCreatureProperty(this, parser); }
inline void CCreature::TargetPlayer(CActor* player) {
    if (!player) player = Player__6CLevelCFi(m_level, 0);
    if (player) SetTargets(player);
}

inline int CCreature::CanCrossNavigationLink(const CNavLink&, int) const { return 1; }
inline void CCreature::CommandCreatureToPosition(const vector3& point) {
    m_hasLookPoint = 1;
    m_lookPoint = point;
    SetMode(15);
}

inline float CCreature::TurningSpeed() const {
    CActorMotion* motion = Motion();
    float speed;
    if (motion) {
        float scale = m_increaseScale;
        float base = motion->m_turnSpeeds.y;
        speed = base + m_turningSpeedIncrease * scale;
    } else {
        speed = 0.0f;
    }
    return speed;
}
inline float CCreature::PitchingSpeed() const {
    CActorMotion* motion = Motion();
    float speed;
    if (motion) {
        float scale = m_increaseScale;
        float base = motion->m_turnSpeeds.x;
        speed = base + m_pitchingSpeedIncrease * scale;
    } else {
        speed = 0.0f;
    }
    return speed;
}
inline float CCreature::MovingSpeed() const {
    CActorMotion* motion = Motion();
    float speed;
    if (motion) {
        float scale = m_increaseScale;
        float base = motion->m_forwardSpeed;
        speed = base + m_movingSpeedIncrease * scale;
    } else {
        speed = 0.0f;
    }
    return speed;
}

// The original linker removed the separate copies of this function and of LeaveStun, which nothing called, but kept their constants (0x80284308 and
// 0x80284334). The attribute puts those copies in a section that tools/symfix.py removes after compiling. The game uses the expanded copies.
// A port leaves MATCHING_BUILD undefined and keeps both functions. INFERRED: both names.
#ifdef MATCHING_BUILD
#define STRIPPED_BY_LINKER __attribute__((section(".stripped")))
float DensityOf(const CActor* actor) STRIPPED_BY_LINKER;
void LeaveStun(CCreature* creature) STRIPPED_BY_LINKER;
#endif
inline float DensityOf(const CActor* actor) { return actor->m_floatingPhysics.Get() ? actor->m_floatingPhysics->m_density : 0.0f; }

inline int CCreature::IsOutsideLeashRange() const { return IsOutsideLeashRange(m_position); }

// 0x801CE1A8: is the point outside the range or the region of this creature?
inline int CCreature::IsOutsideLeashRange(const vector3& position) const {
    vector3 point = position;
    const vector3& start = m_startPosition;
    float squared = DistanceTo(point, start);
    // Through its C name: here retail calls the function that it expands or could expand.
    float distance = m_leash.m_distanceIncrease * IncreaseScaleOf(this) + m_leash.m_distance;
    bool isOutside = false;
    if (squared >= distance * distance || (m_leash.m_region && !m_leash.m_region->ContainsPoint(point))) isOutside = true;
    return isOutside;
}
inline void CCreature::HandleCreatureSpawn(CCreature* creature) { creature->m_copyNumber = m_copyNumber + 1; }

inline int CCreature::HandleCollisionFromActor(CActor& other, const CCollision& collision) {
    int result = CActor::HandleCollisionFromActor(other, collision);
    if (::HasKind(other, 8)) {
        CAttackingPlayer& player = static_cast<CAttackingPlayer&>(other);
        CCollision hit;
        CCollision& found = hit;
        const CPlayerAttackDamageInfo* attack = player.m_recentAttacks.FindAttack(found, player, collision.SourcePosition(), *this);
        if (!attack)
            HandleCollisionWithPlayer(player, collision);
        else
            attack->m_attack->ApplyPlayerAttack(*this, hit.m_contact.m_touchPoint, found.m_targetPart, reinterpret_cast<CPlayerObject&>(player));
    }
    return result;
}

inline void CCreature::CopyStateFrom(const CCreature& other) {
    SetOriginatingActorId(other.m_id);
    reinterpret_cast<vector3&>(m_updateInfo) = reinterpret_cast<const vector3&>(other.m_updateInfo);
    CActor* fingered = other.m_associates.Get() ? other.m_associates->m_fingered.Get() : 0;
    AddAssociatesIntermediate()->m_fingered.Link(fingered);
    m_respawnTime = other.m_respawnTime;
    SetNormalDrawDistance(other.m_normalDrawDistance);
    SetMaxDrawDistance(other.m_maximumDrawDistance);
    m_creatureSettings = other.m_creatureSettings;
    unknown920 = other.unknown920;
}

inline void CCreature::HandleEntryIntoRegion(CRegion& region) {
    if (!IsInWater() && DensityOf(&region) > 0.0f) HandleEntryIntoWater();
    CActor::HandleEntryIntoRegion(region);
}

inline void CCreature::BounceAndDamage(CActor& player) {
    if (HitStunLeft(&player) == 0.0f && !m_bPlayerIsInvincible__13CPlayerObject) {
        BounceThisAndPlayer(player);
        ApplyTouchDamageToPlayer(player, 0);
    }
}
inline void CCreature::ApplyTouchDamageToPlayer(CActor& player, int option) {
    if (m_touchDamage > 0.0f) {
        CDamageInfo info(m_touchDamage, option);
        CDamageInfo* damage = &info;
        damage->m_source = this;
        player.HandleDamage(*damage, 1);
        m_touchTimer = m_touchInterval;
    }
}
inline void CCreature::HandleAttackFromPlayer(CPlayerObject&, CPlayerAttack::PlayerAttackType attack, float&) { m_damageKind = attack; }
inline void CCreature::HandleBeingHurt() {
    if (!m_isDying) EnterStunnedOrNextBestMode();
}
inline void CCreature::TurnOnCollisionWithPlayer() {
    m_collidesWith |= 8;
    m_onlyTouches &= ~8;
    unknown928 = 0.0f;
}
inline void CCreature::TurnOffCollisionWithPlayer(float time) {
    unknown928 = time;
    m_collidesWith &= ~8;
    m_onlyTouches |= 8;
}

// 0x801CE608: does it survive this attack? A creature that can be stunned by it flies away first.
inline int CCreature::IgnoreDeath(CPlayerAttack::PlayerAttackType attack) const {
    switch (ModeId()) {
    case 9:
    case 10:
        return 1;
    }
    int ignores;
    switch (attack) {
    case 4:
    case 7:
    case 10:
        ignores = m_canStunHigh;
        break;
    case 3:
    case 5:
    case 8:
        ignores = m_canStunFar;
        break;
    case 1:
        ignores = IsPlayerInFuryAttackMode__13CPlayerObjectCFv(Player(this));
        break;
    default:
        ignores = 0;
        break;
    }
    return ignores;
}

inline int CCreature::HandleFailedStep(int tries, const CCollision& collision, vector3& movement) {
    if (m_reportsFailedSteps) HandleObstacle(*collision.m_target, collision);
    return CActor::HandleFailedStep(tries, collision, movement);
}
inline int CCreature::ShouldIgnoreObstacleHandling() const { return 0; }
inline int CCreature::IsAbleToLeaveStunModeToEnter(int mode) const {
    bool isAble = false;
    if ((mode >= 9 && mode <= 11) || (mode == 16 && m_isDying)) isAble = true;
    return isAble;
}

inline void CCreature::EnterIdleMode() {
    StartCountdown(m_times.m_idle.Pick());
    ResetTargets();
    unknown824 = 0;
    unknown828 = 0;
}
inline void CCreature::AdvanceIdleMode(float) {
    CActor* enemy = m_enemy.Actor();
    if (enemy && !IgnoreThisTarget(*enemy)) {
        EnterAlertOrNextBestMode();
    } else if (m_countdown.m_hasExpired || (m_times.m_idle.IsUnlimited() && m_animationHasEnded)) {
        EnterPatrolOrNextBestMode();
    }
}
inline void CCreature::ExitIdleMode() {}
inline void CCreature::AdvanceAlertMode(float) {
    if (m_countdown.m_hasExpired || (m_times.m_alert.IsUnlimited() && m_animationHasEnded)) EnterApproachOrNextBestMode();
}
inline void CCreature::ExitAlertMode() {}
inline void CCreature::ExitPatrolMode() {}
inline void CCreature::AdvanceApproachMode(float) {
    CActor* enemy = m_enemy.Actor();
    if (!enemy || IgnoreThisTarget(*enemy)) {
        EnterReturnOrNextBestMode();
    } else {
        m_increaseScale = 1.0f;
        if (TargetIsWithinAttackRange(1.0f)) EnterFlankOrNextBestMode();
    }
}
inline void CCreature::ExitApproachMode() {}
inline void CCreature::ExitEvadeMode() {}
inline void CCreature::ExitFlankMode() {}
inline void CCreature::ExitAttackMode() {
    m_turningScale = 1.0f;
    m_movementScale = 1.0f;
}

// Same as DensityOf: the separate copy is stripped.
inline void LeaveStun(CCreature* creature) {
    creature->TurnOnCollisionWithPlayer();
    creature->m_increaseScale = 1.0f;
    creature->m_ignorePlayerTimeLeft = 0.0f;
    Erase__22CActorList_9CCreature_FPC9CCreature(&TargetsOf(creature->m_level), creature);
}

inline void CCreature::EnterStunnedMode() {
    CommonStunSetup();
    FacePlayer(this);
    m_stunCount++;
}
inline void CCreature::AdvanceStunnedMode(float) {
    if (m_countdown.m_hasExpired || (m_times.m_stunned.IsUnlimited() && m_animationHasEnded)) {
        if (IsDead(this)) {
            m_isDying = 1;
            HandleDeath();
        } else {
            EnterRecoverOrNextBestMode();
        }
    }
}

inline void CCreature::ExitStunnedMode() { LeaveStun(this); }
inline void CCreature::EnterStunFarMode() {
    CommonStunSetup();
    m_savedElasticity = m_physics->m_elasticity;
    m_physics->m_elasticity = 1.5f;
    unknown1136 = -1.0f;
    FacePlayer(this);
}
inline void CCreature::ExitStunFarMode() {
    LeaveStun(this);
    Zero(PhysicsOf(this)->m_velocity);
    m_physics->m_elasticity = m_savedElasticity;
    m_savedElasticity = 0.0f;
}
inline void CCreature::ExitStunHighMode() {
    LeaveStun(this);
    Zero(PhysicsOf(this)->m_velocity);
    SetGravityEffect(m_savedGravity);
    m_physics->m_elasticity = m_savedElasticity;
    m_savedGravity = 0.0f;
    m_savedElasticity = 0.0f;
}
inline void CCreature::EnterStunFuryMode() {
    const float fast = 2.0f;
    CommonStunSetup();
    PlayAnyModeAnimationFrom(8);
    m_savedAnimationMultiplier = AnimationMultiplier();
    SetAnimationMultiplier(fast, 1);
    unknown776 = -1.0f;
}
inline void CCreature::ExitStunFuryMode() {
    LeaveStun(this);
    SetAnimationMultiplier(m_savedAnimationMultiplier, 1);
}

inline void CCreature::EnterRecoverMode() {
    StartCountdown(m_times.m_recover.Pick());
    m_moveTarget.Set(0);
    m_increaseScale = 1.0f;
}
inline void CCreature::AdvanceRecoverMode(float) {
    m_increaseScale = 1.0f;
    if (m_countdown.m_hasExpired || (m_times.m_recover.IsUnlimited() && m_animationHasEnded)) EnterRetreatOrNextBestMode();
}
inline void CCreature::ExitRecoverMode() {}
inline void CCreature::EnterTauntMode() {
    StartCountdown(m_times.m_taunt.Pick());
    m_moveTarget.Set(0);
    unknown828++;
}
inline void CCreature::AdvanceTauntMode(float) {
    m_increaseScale = 1.0f;
    if (m_countdown.m_hasExpired || (m_times.m_taunt.IsUnlimited() && m_animationHasEnded)) EnterApproachOrNextBestMode();
}
inline void CCreature::ExitTauntMode() {}
inline void CCreature::ExitRetreatMode() {}

inline void CCreature::EnterReturnMode() {
    if (m_hasLookPoint) {
        LockMode(this, 1);
        m_moveTarget.Set(m_lookPoint);
        m_turnTarget.Set(m_lookPoint);
    } else {
        m_moveTarget.Set(m_startPosition);
        m_turnTarget.Set(m_startPosition);
    }
    unknown824 = 0;
    unknown828 = 0;
}
inline void CCreature::ExitReturnMode() { ResetTargets(); }
inline void CCreature::EnterDieMode() {
    ResetTargets();
    unknown824 = 0;
    unknown828 = 0;
    m_nudgeScale = 0.0f;
    m_nudgeScaleRate = 0.0f;
    LockMode(this, 1);
}
inline void CCreature::AdvanceDieMode(float) {
    ResetTargets();
    if (m_animationHasEnded) End();
}
inline void CCreature::ExitDieMode() {}
inline void CCreature::EnterTumbleMode() { EnterStunHighMode(); }
inline void CCreature::AdvanceTumbleMode(float time) { AdvanceStunHighMode(time); }
inline void CCreature::ExitTumbleMode() { ExitStunHighMode(); }
inline void CCreature::EnterTurnAwayFromObstacleMode() {}
inline void CCreature::AdvanceTurnAwayFromObstacleMode(float) {
    const vector3& point = unknown1228;
    m_turnTarget.Set(point);
    m_moveTarget.Set(point);
    if (ModeTime() > 0.5f) {
        CLevel* level = m_level;
        CTarget& enemy = m_enemy;
        enemy.Set(Player__6CLevelCFi(level, 0));
        EnterApproachOrNextBestMode();
    }
}
inline void CCreature::ExitTurnAwayFromObstacleMode() {}

inline int CCreature::ChooseEvadeAnimationOverlay() { return 0; }
inline int CCreature::ChooseFlankAnimationOverlay() { return 0; }
inline int CCreature::ChooseApproachAnimationOverlay() { return 0; }
inline void CCreature::StopAnimationOverlay() { m_overlay.Set(0); }
inline void CCreature::SetAnimationOverlayPlayListBegin(const CCreatureAnimationOverlays::CPlayListItem* item) {
    m_firstOverlay = item;
    m_nextOverlay = item;
}
inline void CCreature::SetAnimationOverlayPlayListNext(const CCreatureAnimationOverlays::CPlayListItem* item) {
    if (!item)
        m_nextOverlay = m_firstOverlay;
    else
        m_nextOverlay = item;
}
inline int CCreature::PlayAnimationOverlay(CCreatureAnimationOverlays::IdType overlay, float speed, Anim::ePlayMode playMode) {
    bool isPlaying = false;
    if (!overlay) {
        m_overlay.Set(0);
        isPlaying = true;
    } else {
        if (!m_overlay.Get()) m_overlay.Set(new CSimpleAnimation);
        CSimpleAnimation* started = g_overlays->Start(*m_overlay, overlay, speed, playMode);
        if (started)
            isPlaying = true;
        else
            m_overlay.Set(started);
    }
    return isPlaying;
}

inline int CCreature::MovesTowardsTargetDuringAttack() const { return 1; }
inline void CCreature::HandleRootTranslate(const vector3& translation) {
    vector3 scaled = translation;
    scaled *= m_movementMultiplier;
    CActor::HandleRootTranslate(scaled);
}
inline void CCreature::RampUpMovementMultiplier(float time) {
    if (time <= 0.0f) {
        m_movementMultiplier = 1.0f;
        m_movementMultiplierRate = 0.0f;
    } else {
        m_movementMultiplier = minFloat(m_movementMultiplier, 1.0f);
        m_movementMultiplierRate = (1.0f - m_movementMultiplier) / time;
    }
}
inline void CCreature::GetLeashAndPatrolPropertiesFrom(const CCreature& other) { m_leash = other.m_leash; }
inline unsigned char CCreature::MakeNextInfrequentUpdateMask() { return lbl_802A7D18++ & 31; }
inline int CCreature::NumberOfReincarnationsLeft() const { return m_reincarnationsLeft; }
inline void CCreature::SetNumberOfReincarnationsLeft(int count) { m_reincarnationsLeft = count; }
inline int CCreature::OriginatingActorId() const { return m_originatingActorId; }
inline void CCreature::SetOriginatingActorId(int id) { m_originatingActorId = id; }

inline const CActorModeInfo* CSimpleCreature::ModeTable() const { return m_ModeTable; }
inline const CActorModeInfoList* CSimpleCreature::ModeHierarchy() const { return &m_ModeHierarchy; }
// Name INFERRED (not recovered): describes what the code does.
inline CSimpleCreature::CSimpleCreature(const char* name, const char* className, const char* geometryFileName)
    : CCreature(name, className, geometryFileName) {}
// Name INFERRED (not recovered): describes what the code does.
inline CSimpleCreature::~CSimpleCreature() {}
inline CBossCreature::CBossCreature(const char* name, const char* className, const char* geometryFileName)
    : CCreature(name, className, geometryFileName), m_drawsShadow(1) {}
inline CBossCreature::~CBossCreature() {}

inline CActor* CCreature::Generator() const { return unknown1196.GetTarget(); }
inline void CCreature::SetGenerator(CActor* actor) { unknown1196.Link(actor); }

inline void CCreature::SetTargets(const vector3& point) {
    m_enemy.Set(point);
    m_turnTarget.Set(point);
    m_moveTarget.Set(point);
}
inline void CCreature::SetTargets(CActor* actor) {
    m_enemy.Set(actor);
    m_turnTarget.Set(actor);
    m_moveTarget.Set(actor);
}
inline void CCreature::ResetTargets() {
    m_enemy.Set(0);
    m_turnTarget.Set(0);
    m_moveTarget.Set(0);
}

// INFERRED: retail has 16 bytes of 0 at 0x802843A8, behind the constants of the last functions, and nothing refers to them. So a removed function
// did. What it did with them and the type are guesses. Same exception as DensityOf.
#ifdef MATCHING_BUILD
const CProperty* UnreadProperties() STRIPPED_BY_LINKER;
inline const CProperty* UnreadProperties() { return &kUnreadProperties; }
#endif

// 0x801CF9AC: is it near its start?
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline int CCreature::IsNearStart(float distance) const {
    const vector3& position = m_position;
    const vector3& start = m_startPosition;
    vector3 way;
    way.x = position.x - start.x;
    way.y = position.y - start.y;
    way.z = position.z - start.z;
    return way.LengthSquared() <= distance * distance;
}
