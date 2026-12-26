#ifndef GAME_ENEMIES_TIKTOK_HPP
#define GAME_ENEMIES_TIKTOK_HPP
// The base creature as src/game/enemies_ctiktok.cpp sees it.
//
// INFERRED: field names come from what the code does with them. Virtual functions are named by table slot. This view gives the results
// of the slots that this unit uses; creature.hpp declares some of them without a result.
#include "game/creature.hpp"

struct CreatureTables : ActorBase {
    virtual const void* V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5(); virtual void V6();
    virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(int, ActorBase*, void*); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual int V30(ActorBase*); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64(); virtual void V65();
    virtual void V66(); virtual void V67(); virtual void V68(); virtual void V69(); virtual void V70(); virtual void V71();
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75(); virtual int V76(int); virtual void V77();
    virtual void V78(); virtual void V79(); virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87(); virtual void V88(); virtual void V89();
    virtual void V90(); virtual void V91(); virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95();
    virtual void V96(); virtual void V97(); virtual void V98(); virtual int V99(); virtual int V100(); virtual void V101();
    virtual int V102(); virtual int V103(); virtual void V104(); virtual void V105(); virtual void V106();
    virtual void V107(); virtual void V108(); virtual int V109(); virtual int V110(); virtual int V111(); virtual void V112();
    virtual void V113(); virtual void V114(ActorBase*, struct Contact*); virtual void V115(ActorBase*); virtual void V116(); virtual void V117();
    virtual void V118(); virtual void V119(); virtual int V120(); virtual void V121(int); virtual void V122();
    virtual void V123(); virtual float V124(); virtual float V125(); virtual int V126(); virtual void V127();
    virtual void V128(); virtual void V129(); virtual void V130(); virtual void V131(); virtual void V132();
    virtual void V133(); virtual void V134(); virtual void V135(); virtual void V136(); virtual int V137();
    virtual int V138(); virtual int V139(); virtual int V140(); virtual void V141(); virtual void V142();
    virtual int V143(const Vec3*); virtual void V144(); virtual int V145(ActorBase*);
};

struct CreatureCore : CreatureTables {
    char pad612[4];
    unsigned stateHigh : 13;        // 616
    unsigned movesOnlyAhead : 1;    // 0x40000
    unsigned state20000 : 1;
    unsigned inWater : 1;
    unsigned state8000 : 1;
    unsigned state4000 : 1;
    unsigned state2000 : 1;
    unsigned state1000 : 1;
    unsigned state800 : 1;
    unsigned stateLow : 11;
    int settings620;                // 620
    char pad624[16];
    float property640[2];           // 640: angle of view, base and scale
    HomeRange range;                // 648
    char pad680[88];
    RandomRange attackTime;         // 768
    char pad776[44];
    int targetKinds;                // 820
    int word824;
    int word828;                    // 828
    char pad832[24];
    float highestPitch;             // 856
    float lowestPitch;              // 860
    float reach864;                 // 864
    float height868;                // 868
    float dodgeReach;               // 872
    char pad876[8];
    float dodgeChance;              // 884
    char pad888[8];
    float retreatDistance;          // 896
    float speed;                    // 900
    float scale904;                 // 904
    float turnScale;                // 908
    int lastAttack;                 // 912
    char pad916[25];
    unsigned char dying;            // 941
    char pad942[2];
    unsigned char byte944;          // 944: moves straight ahead
    char pad945[7];
    unsigned char hasLookPoint;     // 952
    Vec3 lookPoint;                 // 956
    char pad968[144];
    float pushScale;                // 1112
    char pad1116[20];
    float bounceTimer;              // 1136
    char pad1140[52];
    float minimumCosine;            // 1192: how far to the side it can move
    char pad1196[52];
    Vec3 pathPoint;                 // 1248
    int node;                       // 1260
    int lastNode;                   // 1264
    int path[4];                    // 1268
    float timer1284;                // 1284
    float timer1288;                // 1288
    char pad1292[4];
    float bodyScale;                // 1296
    Countdown countdown;            // 1300
    float value1308;                // 1308
    ActorTarget target1312;         // 1312
    ActorTarget target;             // 1340
    ActorTarget target1368;         // 1368

    bool InWater() const { return inWater; }
    int ModeId() const { return mode ? mode->id : 0; }
    bool Setting(int mask) const {
        bool set = true;
        if (!(settings620 & mask))
            set = false;
        return set;
    }
};

struct Surface {
    char pad0[24];
    int flags;                      // 24
    float damage;                   // 28
};
struct Contact {
    char pad0[36];
    Vec3 normal;                    // 36
    char pad48[20];
    Vec3 motion;                    // 68
    Surface* surface;               // 80
    int word84;
    int part88, part92;             // 88
};
struct AttackHit { int words[25]; };

struct PlayerActor : CreatureTables {
    char pad612[1368];
    int attack;                     // 1980
    int attackNumber;               // 1984
    int word1988;
    int attackRecord[57];           // 1992: INFERRED
    int bounceKind;                 // 2220
    char pad2224[1152];
    int held3376;                   // 3376
};

struct DebugFlag {
    int allowed, unused, wanted;
    bool IsOn() const {
        bool on = false;
        if (wanted && allowed)
            on = true;
        return on;
    }
};
struct Color {
    unsigned char r, g, b, a;
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) { a = alpha; r = red; g = green; b = blue; }
};
struct NavData;
struct NavNode {
    char pad0[104];
    float radius;                   // 104
};

extern "C" {
extern int m_AllCreaturesAreBrainDead__9CCreature;            // stops the thinking of all creatures
extern int ModeSelectionRecursion;            // depth of nested mode changes
extern void* lbl_802A7D14;
extern DebugFlag Show__13DebugSettings;

PlayerActor* FindPlayer(Level*, int) __asm__("Player__6CLevelCFi");
ActorBase* __cl__Ct8safe_ptr1Z6CActor(const ActorPtr*);
ActorBase* __rf__17safe_ptrCFv(const ActorPtr*);
int FindsTarget(const ActorTarget*) __asm__("sym_CGeneralAi_CTarget_operator");
const Vec3& Position__Q210CGeneralAi7CTargetCFv(ActorTarget*);
void Set__Q210CGeneralAi7CTargetFP6CActor(ActorTarget*, ActorBase*);
void Set__Q210CGeneralAi7CTargetFRC7vector3(ActorTarget*, const Vec3&);
int HasReachedMoveTarget__10CGeneralAiCFf(CreatureCore*, float);
float IncreaseScale__9CCreatureCFv(CreatureCore*);
float PitchingSpeed__9CCreatureCFv(CreatureCore*);
void SetTargets__10CGeneralAiFRC7vector3(CreatureCore*, const Vec3&);
int IsNearStart__9CCreatureCFf(CreatureCore*, float);
float YawTo__6CActorCFRC7vector3(const ActorBase*, const Vec3&);
float PitchTo__6CActorCFRC7vector3(const ActorBase*, const Vec3&);
float YawTo__6CActorCFRC6CActor(const ActorBase*, const ActorBase*);
float PitchTo__6CActorCFRC6CActor(const ActorBase*, const ActorBase*);
Vec3 BasePosition__6CActorCFv(const ActorBase*);
int JoystickIsActive__6CActorCFv(const ActorBase*);
int IsOnWaterSurface__13CPlayerObjectCFv(PlayerActor*);
int IsFlinching__13CPlayerObjectFv(PlayerActor*);
int IsPlayerInSneakMode__13CPlayerObjectCFv(PlayerActor*);
float x_1oversqrt__Ff(float);
float x_ModAngle2__Ff(float);
void AddPhysics__6CActorFv(ActorBase*);
void NoHeightTuningOnJump__13CPlayerObject(PlayerActor*);
const Vec3& XAxis__6CLevelFv();
int ContainsPoint__7CRegionCFRC7vector3(Region*, const Vec3&);
int GetClosestNode__8CNavDataCFRC7vector3(NavData*, const Vec3&);
NavNode* GetNode(NavData*, int) __asm__("sym_CNavData_GetNode");
const Vec3& NodePosition(NavNode*) __asm__("sym_CNavNode_Position");
void ClearPathfindData__8CNavDataFv(NavData*);
void AddGoalNode__8CNavDataFi(NavData*, int);
int DoAStarPathfind__8CNavDataFiP6CActor(NavData*, int, CreatureCore*);
void FillPathfindList__8CNavDataFPii(NavData*, int*, int);

void SetHealth__6CActorFfii(ActorBase*, int, int, float);
float DistanceFromRootToBottomOfFeet__13CPlayerObjectCFv(PlayerActor*);
void BounceAndDamage__9CCreatureFR6CActor(CreatureCore*, PlayerActor*);
void SetVelocityOverride__13CPlayerObjectFRC7vector3fi(PlayerActor*, const Vec3&, int, float);
extern const int m_dynamic_cast_info__9CCreature;      // type of CCreature
extern const Vec3 m_Forward__6CActor, m_ZeroVector__6CActor;
float x_sqrt__Ff(float);
int IsDerived(const void*, const void*)
    __asm__("dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type");
void HandleCollision(ActorBase*, ActorBase*, Contact*, void*)
    __asm__("HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse");
int FindAttack__20CRecentPlayerAttacksCFR10CCollisionRC6CActorRC7vector3RC6CActor(void*, AttackHit&, ActorBase*, const Vec3&, ActorBase*);
int ChecksForCliffs__9CCreatureCFv(CreatureCore*);
int CheckForCliff__9CCreatureFRC7vector3iiPC10CCollisionP7vector3(CreatureCore*, Vec3&, int, int, Contact*, int);
void HandleCliffAhead__9CCreatureFRC7vector3RC7vector3(CreatureCore*, const Vec3&, Vec3&);
Vec3 ForwardInWorld__6CActorCFv(const ActorBase*);
void NavigateToTarget__9CCreatureFv(CreatureCore*);
float HowWellPlayerIsSeen__9CCreatureFv(CreatureCore*);
int IsOutsidePatrolRange__9CCreatureCFRC7vector3(CreatureCore*, const Vec3&);
int IgnoreThisTarget__9CCreatureCFRC6CActor(CreatureCore*, ActorBase*);
}

inline ActorBase* TargetActor(const ActorTarget& target) {
    return target.kind == 1 ? __cl__Ct8safe_ptr1Z6CActor(&target.actor) : 0;
}


inline bool IsPlayer(const ActorBase* actor) {
    bool player = true;
    if (!(actor->kinds & 8))
        player = false;
    return player;
}

inline bool HasTarget(const ActorTarget* target) {
    return FindsTarget(target) != 0;
}

inline float FlatDistance(const ActorBase* self, const Vec3& point) {
    float x = self->position.x - point.x, z = self->position.z - point.z;
    return x * x + z * z;
}

inline float ActorDistanceSquared(const ActorBase* a, const ActorBase* b) { return distanceSquared(a->Position(), b->Position()); }

inline float FirstSet(float first, float second, float fallback) {
    if (first == 0.0f)
        first = second != 0.0f ? second : fallback;
    return first;
}

inline int KindBit(int kind) { return 1 << (kind - 1); }

inline bool IsSet(const ActorPtr& pointer) {
    bool set = true;
    if (!pointer.words[2])
        set = false;
    return set;
}

inline bool PointsToPlayer(const ActorPtr& pointer) {
    bool player = false;
    if (IsSet(pointer) && IsPlayer(__rf__17safe_ptrCFv(&pointer)))
        player = true;
    return player;
}

// Keeps a value within a distance of a center.
inline float ClampAround(float value, float center, float limit) {
    if (value - center < -limit)
        return center - limit;
    if (value - center > limit)
        return limit + center;
    return value;
}

inline Vec3& EditAngles(ActorBase* self) {
    self->flags50 |= 2;
    return self->rotation.Angles();
}

inline Vec3 CopyAngles(const ActorBase* self) {
    if (self->rotation.isQuaternion)
        return BuildAngles__15CSchizoRotationFRC10quaternion(self->rotation.quaternion);
    return self->rotation.angles;
}

inline float Clamp(float value, float low, float high) { return value <= low ? low : value >= high ? high : value; }

inline bool Normalize(Vec3& v) {
    float lengthSquared = v.SquaredLength();
    bool valid = lengthSquared >= 1e-25f;
    if (valid)
        v *= x_1oversqrt__Ff(lengthSquared);
    return valid;
}

inline bool NormalizeOnly(Vec3& v) {
    float lengthSquared = v.x * v.x + v.z * v.z;
    bool valid = lengthSquared >= 1e-25f;
    if (valid) {
        float scale = x_1oversqrt__Ff(lengthSquared);
        v.x *= scale;
        v.z *= scale;
    }
    return valid;
}

struct Shape {
    int word0;
    float height;                   // 4
};
struct ShapedActor {
    char pad0[46];
    unsigned char solid;            // 46
    char pad47[117];
    Shape* shape;                   // 164
};
inline const ShapedActor* ShapeOf(const ActorBase* actor) { return reinterpret_cast<const ShapedActor*>(actor); }

inline bool IsKind(const ActorBase* actor, int mask) {
    bool set = true;
    if (!(actor->kinds & mask))
        set = false;
    return set;
}
inline bool HasFlag(const ActorBase* actor, int mask) {
    bool set = true;
    if (!(actor->flags & mask))
        set = false;
    return set;
}
inline bool HasFlag68(const ActorBase* actor, int mask) {
    bool set = true;
    if (!(actor->flags68 & mask))
        set = false;
    return set;
}
inline bool Collides(const ActorBase* actor, const ActorBase* other) {
    bool set = true;
    int kinds = actor->collisionKinds;
    if (!(other->kinds & kinds))
        set = false;
    return set;
}
inline bool Avoids(const ActorBase* actor, int kinds) {
    bool set = true;
    if (!(kinds & (actor->collisionMask | actor->settings548)))
        set = false;
    return set;
}
inline bool HasShape(const ActorBase* actor) {
    bool set = true;
    if (!ShapeOf(actor)->shape)
        set = false;
    return set;
}
inline bool IsSolid(const ActorBase* actor) {
    bool solid = false;
    if (HasFlag(actor, 128) && ShapeOf(actor)->solid && HasShape(actor))
        solid = true;
    return solid;
}
inline bool CanCollide(CreatureTables* a, CreatureTables* b) {
    bool can = false;
    if (IsSolid(a) && IsSolid(b) && Collides(a, b) && !Avoids(b, a->kinds) && !Avoids(a, b->kinds)
        && (!HasFlag68(a, 2) || a->V30(b)) && (!HasFlag68(b, 2) || b->V30(a)))
        can = true;
    return can;
}

inline Vec3 operator*(const Vec3& v, float s) { return Vec3(v.x * s, v.y * s, v.z * s); }
inline bool AnimationHas(const Animation* animation, int mask) {
    bool set = true;
    if (!(animation->flags & mask))
        set = false;
    return set;
}

inline float Dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// The mode as a test in two steps: is there a mode, then which one.
inline bool HasNoMode(const ActorBase* self) { return self->mode == 0; }
inline int Mode(const ActorBase* self) { return HasNoMode(self) ? 0 : self->mode->id; }

inline void Add(Vec3& v, const Vec3& offset) {
    float x = offset.x, y = offset.y, z = offset.z;
    v.x += x;
    v.y += y;
    v.z += z;
}
inline void Subtract(Vec3& v, const Vec3& offset) {
    float x = offset.x, y = offset.y, z = offset.z;
    v.x -= x;
    v.y -= y;
    v.z -= z;
}
inline float Square(float value) { return value * value; }
inline float Absolute(float value) { return value < 0.0f ? -value : value; }

inline int ModeOf(const ActorBase* self) { return self->mode ? self->mode->id : 0; }

inline float ActorDistanceSquared(const ActorBase* a, const Vec3& b) { return distanceSquared(a->Position(), b); }
inline float TargetDistanceSquared(CreatureCore* self) {
    float away;
    if (self->InWater())
        away = ActorDistanceSquared(self, Position__Q210CGeneralAi7CTargetCFv(&self->target1312));
    else
        away = FlatDistance(self, Position__Q210CGeneralAi7CTargetCFv(&self->target1312));
    return away;
}
inline float TargetHeight(CreatureCore* self, const ActorBase* actor, float height) {
    if (!actor)
        return Position__Q210CGeneralAi7CTargetCFv(&self->target1312).y + height;
    return BasePosition__6CActorCFv(actor).y + height;
}

extern "C" {
inline float HomeReach(CreatureCore* self) { return self->range.scale660 * IncreaseScale__9CCreatureCFv(self) + self->range.reach656; }
inline float HomeHeight(CreatureCore* self) { return self->range.heightScale * IncreaseScale__9CCreatureCFv(self) + self->range.height; }
inline bool IsBetween(float value, float low, float high) { return value >= low && value <= high; }
inline float SquaredDistance(const Vec3& a, const Vec3& b) {
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float Larger(float a, float b) { return maxFloat(a, b); }
inline bool Within(float squared, float reach) { return squared <= reach * reach; }
inline bool IsDead(const ActorBase* actor) {
    bool dead = false;
    if (!actor->health || actor->health->points <= 0.0f)
        dead = true;
    return dead;
}
inline bool IsHeld(PlayerActor* player) {
    bool held = false;
    if (player->hold && JoystickIsActive__6CActorCFv(player))
        held = true;
    return held;
}
struct ActorState {
    char pad0[104];
    unsigned char now, before;      // 104
};
inline int AnimationState(const ActorBase* self) {
    const ActorState* state = reinterpret_cast<const ActorState*>(self);
    return state->before | state->now;
}
inline float ModeTime(const ActorBase* self) { return self->mode ? self->mode->time : 0.0f; }
inline Vec3& Velocity(ActorBase* self) {
    if (!self->physics)
        AddPhysics__6CActorFv(self);
    return self->physics->velocity;
}
inline const Vec3& CurrentVelocity(const ActorBase* self) { return self->physics ? self->physics->velocity : m_ZeroVector__6CActor; }
inline void SetLength(Vec3& v, float length) {
    float old = x_sqrt__Ff(v.SquaredLength());
    v *= old > 0.0f ? length / old : 0.0f;
}
inline bool IsA(const void* type, const void* base) {
    return base == type || (type && IsDerived(base, *(const void* const*)type));
}
inline bool IsCreature(CreatureTables* actor) { return IsA(actor->V1(), &m_dynamic_cast_info__9CCreature); }
inline CreatureTables* AsCreature(CreatureTables* actor) { return actor && IsCreature(actor) ? actor : 0; }
// Slows the part of the speed along a normal.
inline void SlowAlong(Vec3& velocity, const Vec3& normal, float kept) {
    float speed = Dot(velocity, normal);
    velocity += normal * (speed * kept - speed);
}
inline bool IsAbove(const ActorBase* actor, const ActorBase* other) {
    Vec3 top = BasePosition__6CActorCFv(actor);
    Vec3 otherTop = BasePosition__6CActorCFv(other);
    return top.y - otherTop.y >= 0.7f;
}
inline bool NormalizeFlat(Vec3& v) {
    v.y = 0.0f;
    return NormalizeOnly(v);
}
inline bool MovesOnlyAhead(const CreatureCore* self) { return self->movesOnlyAhead; }
}

#endif
