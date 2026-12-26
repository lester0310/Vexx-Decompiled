// Vexx (GJXP51) - The shadow enemies that jump on the player: their base class, the Shadow Wraith and the Shadow Creep, which hides
// Range: 0x801DA3E4 - 0x801DC484 (8352 bytes, 77 functions). The file name is from the PS2 build (names of static variables).
// Built with -mps-float. Owns .rodata 0x802856B4-0x80285980 and .bss 0x8031EC5C-0x8031EC94, so the constants must stay literals.
// The compiler makes the method tables here. The build compares them with retail and links the retail ones (link order).
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802856B4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802856E0[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802856FC[] = "Filename not saved in release builds.";
extern const char lbl_80285724[] = "";

extern "C" {
extern const CActorModeInfo m_ModeTable__17CBaseShadowWraith[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
extern const CActorModeInfo m_ModeTable__13CShadowWraith[];
extern const CActorModeInfo m_ModeTable__12CShadowCreep[];
int DetermineCollisionStatus__6CActorFRC6CActorRC6CActorRC10CCollision(CActor*, const CActor&, const CActor&, const CCollision&);
void FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(vector3* velocity, const vector3& way, float time, float gravity);
void UseGroundInfo__6CActorFi(CActor*, int);
void sym_CActor_SetAnimationMultiplier(CActor*, int, float);  // the shared class does not have the first number
float AnimationMultiplier__6CActorCFv(const CActor*);
}

extern "C" const CActorModeInfoList m_ModeHierarchy__17CBaseShadowWraith = {m_ModeTable__17CBaseShadowWraith, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__17CBaseShadowWraith[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__17CBaseShadowWraith[] = {
    {0, 0, 0, 0},
};

static inline bool Has2(unsigned int kinds) {
    bool has = true;
    if (!(kinds & 2))
        has = false;
    return has;
}

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031EC88).
struct StaticObject {
    StaticObject() : m_value(0) {}

    int unknown0;
    int m_value;
};
static StaticObject staticObject;

namespace {
// Squares of distances. The compiler makes the two functions that set them: 0x801DB414 and 0x801DC458.
const float HIDE_DISTANCE_SQRD = Square(5.0f);
const float REAPPEAR_DISTANCE_SQRD = Square(6.0f);
}  // namespace

// 0x801DA3E4 (356 bytes)
void CBaseShadowWraith::HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response) {
    const float soonest = 0.1f;
    CCreature::HandleCollisionToActor(other, collision, response);
    if (Has2(other.m_kinds) && ModeNumber(this) == 5 && ModeAge(this) > soonest
        && (DetermineCollisionStatus__6CActorFRC6CActorRC6CActorRC10CCollision(this, *this, other, collision) & 1)) {
        if (HitStunLeft(Player(this)) > 0.0f || IsDead(Player(this)))
            HandleSuccessfulAttack();
        else
            DoRecover();
    }
}

// 0x801DA548 (548 bytes)
int CBaseShadowWraith::AttemptToAttackActor(CActor* actor) {
    static float farthest = Square(Motion()->m_jumpDistance);
    static const float minimumCosine = x_cos__Ff(0.3926991f);
    if (FlatDistanceSquared(this, actor) <= farthest) {
        vector3 forward = ForwardInWorld();
        vector3 way = actor->m_position;
        way -= Position();
        NormalizeFlat(forward);
        NormalizeFlat(way);
        if (Dot(forward, way) >= minimumCosine) {
            m_prey = actor;
            return SetMode(5);
        }
    }
    return 0;
}

// INFERRED: what the field means, and that a function sets it
static inline void SetSolid(CCreature* creature, int isSolid) { creature->m_collidesWithPlayer = isSolid; }

// 0x801DA76C (464 bytes)
void CBaseShadowWraith::EnterAttackMode() {
    const float farthest = 2.0f;
    const float time = 0.65f;
    float gravity = -Gravity(this) * GravityOf(m_level);
    CActor* prey = m_prey;
    float height;
    if (m_climbs && Absolute(Position().y - PositionOf(prey).y) > farthest)
        height = Position().y + Motion()->m_jumpHeight;
    else
        height = PositionOf(prey).y;
    vector3 way(PositionOf(prey).x, height, PositionOf(prey).z);
    way -= Position();
    vector3 velocity;
    FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(&velocity, way, time, gravity);
    SetVelocity(this, velocity);
    m_velocity = Velocity(this);
    m_lastVelocity = m_velocity;
    SetSolid(this, 0);
    UseGroundInfo__6CActorFi(this, 1);
    m_collidesWith &= ~0x103;
    m_ignores |= 0x103;
    ResetTargets();
    m_prey = 0;
}

// Like StepTowards(), with the target as a value
static inline float StepTo(float value, float target, float step) {
    float difference = target - value;
    if (difference < -step)
        return value - step;
    if (difference > step)
        return value + step;
    return target;
}

// 0x801DA93C (372 bytes)
void CBaseShadowWraith::AdvanceAttackMode(float time) {
    ResetTargets();
    float turn = x_MinAngleDiff__Fff(Pitch(m_velocity), Pitch(m_lastVelocity));
    float step = StepTo(0.0f, turn, time);
    ChangeAngles(this).x -= step;
    m_lastVelocity = m_velocity;
    m_velocity = Velocity(this);
}

extern "C" const CProperty MemberProperties__13CShadowWraith[] = {
    {0, 0, 0, 0},
};

extern "C" const CActorModeInfoList m_ModeHierarchy__13CShadowWraith = {m_ModeTable__13CShadowWraith, &m_ModeHierarchy__17CBaseShadowWraith};

extern "C" const CActorModeInfo m_ModeTable__13CShadowWraith[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// 0x801DAAB0 (228 bytes)
void CShadowWraith::Update(float time) {
    if (fn_801CD7E8()) {
        if (ModeNumber(this) == 5 || ModeNumber(this) == 12) {
            m_turnTarget.Set(0);
            m_moveTarget.Set(0);
        }
        if (MovesOnlyWhenSet(this))
            MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

// 0x801DAB94 (288 bytes)
void CShadowWraith::AdvanceApproachMode(float) {
    CCreature* player = Player(this);
    if (IsOutsidePatrolRange(m_position) && IgnoresTargetOutsideLeashRange(*player))
        SetMode(15);
    else if (IsDead(player) || !IsAttackable(player) || !IsHeld(player))
        SetMode(2);
    else
        AttemptToAttackActor(Player(this));
}

extern "C" const CActorModeInfoList m_ModeHierarchy__12CShadowCreep = {m_ModeTable__12CShadowCreep, &m_ModeHierarchy__17CBaseShadowWraith};

extern "C" const CActorModeInfo m_ModeTable__12CShadowCreep[] = {
    {19, "Sink", CShadowCreep::EnterSink, CShadowCreep::AdvanceSink, CShadowCreep::ExitSink, 0, 0, 0},
    {20, "IdleSink", CShadowCreep::EnterIdleSink, CShadowCreep::AdvanceIdleSink, CShadowCreep::ExitIdleSink, 0, 0, 0},
    {21, "Hide", CShadowCreep::EnterHide, CShadowCreep::AdvanceHide, CShadowCreep::ExitHide, 0, 0, 0},
    {22, "Rise1", CShadowCreep::EnterRise1, CShadowCreep::AdvanceRise1, CShadowCreep::ExitRise1, 0, 0, 0},
    {23, "Rise2", CShadowCreep::EnterRise2, CShadowCreep::AdvanceRise2, CShadowCreep::ExitRise2, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__12CShadowCreep[] = {
    {0, 0, 0, 0},
};

// 0x801DACB4 (284 bytes)
int CShadowCreep::DoRecover() {
    if (Absolute(YawTo(*Player(this))) > 2.0943952f) {
        return EnterMode(this, 12);
    } else {
        static float nearest = Square(3.0f);
        const float wait = 1.5f;
        if (!(FlatDistanceSquared(this, Player(this)) < nearest))
            return DoApproach();
        m_ignorePlayerTimeLeft = wait;
        return EnterMode(this, 19);
    }
}

// 0x801DADD0 (280 bytes)
void CShadowCreep::AdvanceIdleMode(float) {
    m_turnTarget.Set(Player(this));
    CCreature* player = Player(this);
    if (IsHeld(player) && IsAttackable(player)) {
        if (m_ignorePlayerTimeLeft > 0.0f || (!IgnoreThisTarget(*Player(this)) && !PlayerHasBackTurned()))
            SetMode(19);
        else if (ShouldApproachPlayer())
            SetMode(4);
    }
}

// 0x801DAEE8 (212 bytes)
// Name INFERRED (not recovered): describes what the code does.
int CShadowCreep::EnterApproachOrNextBestMode() {
    int changed = CCreature::EnterApproachOrNextBestMode();
    if (!changed && ModeId() == 18) {
        m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
        changed = SetMode(19);
    }
    return changed;
}

// 0x801DAFBC (252 bytes)
void CShadowCreep::AdvanceHideMode(float) {
    if (m_animationHasEnded) {
        if (ChecksForCliffs()) {
            m_collidesWithPlayer = 0;
            SetRendered(0);
        }
        if (FlatDistanceSquared(this, Player(this)) > REAPPEAR_DISTANCE_SQRD) {
            if (!DetectPlayer())
                SetMode(23);
            else if (ShouldApproachPlayer())
                SetMode(23);
        }
    }
}

// 0x801DB0B8 (540 bytes)
void CShadowCreep::AdvanceApproachMode(float) {
    CCreature* player = Player(this);
    if (IsOutsidePatrolRange(m_position) && IgnoresTargetOutsideLeashRange(*player)) {
        SetMode(15);
    } else if (!IsAttackable(player) || !IsHeld(player)) {
        SetMode(1);
    } else if (!PlayerHasBackTurned()) {
        static float nearest = Square(6.0f);
        vector3 velocity = Velocity(player);
        velocity.y = 0.0f;
        if (AnimationMultiplier__6CActorCFv(this) <= 0.0f || FlatDistanceSquared(this, player) < nearest) {
            SetMode(19);
        } else {
            const float step = 0.015f;
            sym_CActor_SetAnimationMultiplier(this, 1, maxFloat(AnimationMultiplier__6CActorCFv(this) - step, 0.0f));
            ResetTargets();
        }
    } else {
        sym_CActor_SetAnimationMultiplier(this, 1, 1.0f);
        m_turnTarget.Set(player);
        AttemptToAttackActor(player);
    }
}

// 0x801DB2D4 (320 bytes)
int CShadowCreep::PlayerHasBackTurned() const {
    static float minimumCosine = x_cos__Ff(1.0471976f);
    CCreature* player = Player(this);
    vector3 view = player->ForwardInWorld();
    const vector3& seen = view;
    vector3 way = player->Position();
    SubtractFlat(way, m_position);
    NormalizeOnly(way);
    return Dot(way, seen) >= minimumCosine;
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_802858FC[] = "Blocking on an async load for CRC=%x.\n";

// The functions from here on are inline: the compiler writes them out behind the initializer, in the order of their definitions.

// 0x801DB464 (12 bytes)
inline const CActorModeInfo* CBaseShadowWraith::ModeTable() const {
    return m_ModeTable__17CBaseShadowWraith;
}

// 0x801DB470 (12 bytes)
inline const CActorModeInfoList* CBaseShadowWraith::ModeHierarchy() const {
    return &m_ModeHierarchy__17CBaseShadowWraith;
}

static inline void SetFlag(unsigned char& flag, int on) { flag = on; }

// 0x801DB47C (132 bytes). The compiler also expands it in both Make functions.
inline CBaseShadowWraith::CBaseShadowWraith(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {
    m_lastVelocity.Set(0.0f, 0.0f, 0.0f);
    m_velocity.Set(0.0f, 0.0f, 0.0f);
    m_prey = 0;
    m_climbs = 1;
    unknown1192 = -1.0f;
    SetFlag(unknown944, 1);
}

// 0x801DB500 (48 bytes)
CBaseShadowWraith::~CBaseShadowWraith() {}

// 0x801DB530 (132 bytes)
inline void CBaseShadowWraith::Update(float time) {
    if (MovesOnlyWhenSet(this))
        MoveTowardsTarget(time);
    TurnTowardsTarget(time);
    CCreature::Update(time);
}

// 0x801DB5B4 (104 bytes)
inline int CBaseShadowWraith::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__17CBaseShadowWraith) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

static inline bool ParseWraith(CCreature* creature, CTextFileParser& parser) {
    bool parsed = false;
    if (parser.GetProperty(creature, MemberProperties__17CBaseShadowWraith) || creature->CCreature::ParseProperty(parser))
        parsed = true;
    return parsed;
}

// 0x801DB61C (144 bytes)
inline void CBaseShadowWraith::HandleCollisionWithPlayer(CActor& player, const CCollision&) {
    if (Attacker(*Player(this)).m_bounceKind == 2) {
        m_isDying = 1;
        SetHealth__6CActorFfii(this, 1, 1, 0.0f);
    } else if (ModeId() == 5) {
        BounceAndDamage(player);
    }
}

// 0x801DB6AC (4 bytes)
inline void CBaseShadowWraith::TargetPlayer(CActor*) {}

// 0x801DB6B0 (8 bytes)
inline int CBaseShadowWraith::EnterAttackOrNextBestMode() {
    return 0;
}

// 0x801DB6B8 (220 bytes)
inline void CBaseShadowWraith::ExitAttackMode() {
    ChangeAngles(this).x = 0.0f;
    if (!m_physics)
        AddPhysics();
    vector3& velocity = m_physics->m_velocity;
    velocity.x = velocity.y = velocity.z = 0.0f;
    m_collidesWithPlayer = 1;
    UseGroundInfo__6CActorFi(this, 0);
    m_ignores &= ~0x103;
    m_collidesWith |= 0x103;
}

// 0x801DB794 (12 bytes)
inline const CActorModeInfo* CShadowWraith::ModeTable() const {
    return m_ModeTable__13CShadowWraith;
}

// 0x801DB7A0 (12 bytes)
inline const CActorModeInfoList* CShadowWraith::ModeHierarchy() const {
    return &m_ModeHierarchy__13CShadowWraith;
}


// 0x801DB7AC (48 bytes)
CShadowWraith::~CShadowWraith() {}

// The original linker removed the separate copy of the constructor, but kept its constants (0x8028593C). The game runs the copy that is expanded in Make.
inline STRIPPED_BY_LINKER CShadowWraith::CShadowWraith(const char* name, const char* className, const char* geometryFileName) : CBaseShadowWraith(name, className, geometryFileName) {}

// 0x801DB7DC (176 bytes)
inline CActor* CShadowWraith::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CShadowWraith(name, className, geometryFileName);
}

// 0x801DB88C (172 bytes)
inline void CShadowWraith::HandleSuccessfulAttack() {
    m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
    SetMode(2);
}

// 0x801DB938 (148 bytes)
inline int CShadowWraith::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__13CShadowWraith) || ParseWraith(this, parser))
        parsed = 1;
    return parsed;
}

// 0x801DB9CC (4 bytes)
inline void CShadowWraith::HandleBeingHurt() {}

// 0x801DB9D0 (32 bytes)
inline void CShadowWraith::TargetPlayer(CActor* player) {
    CCreature::TargetPlayer(player);
}

// 0x801DB9F0 (64 bytes)
inline int CShadowWraith::EnterAttackOrNextBestMode() {
    return AttemptToAttackActor(Player(this));
}

// 0x801DBA30 (12 bytes)
inline const CActorModeInfo* CShadowCreep::ModeTable() const {
    return m_ModeTable__12CShadowCreep;
}

// 0x801DBA3C (12 bytes)
inline const CActorModeInfoList* CShadowCreep::ModeHierarchy() const {
    return &m_ModeHierarchy__12CShadowCreep;
}

// 0x801DBA48 (32 bytes)
inline void CShadowCreep::EnterSink(CActor& actor) {
    static_cast<CShadowCreep&>(actor).EnterSinkMode();
}

// 0x801DBA68 (32 bytes)
inline void CShadowCreep::AdvanceSink(CActor& actor, float time) {
    static_cast<CShadowCreep&>(actor).AdvanceSinkMode(time);
}

// 0x801DBA88 (32 bytes)
inline void CShadowCreep::ExitSink(CActor& actor) {
    static_cast<CShadowCreep&>(actor).ExitSinkMode();
}

// 0x801DBAA8 (32 bytes)
inline void CShadowCreep::EnterIdleSink(CActor& actor) {
    static_cast<CShadowCreep&>(actor).EnterIdleSinkMode();
}

// 0x801DBAC8 (32 bytes)
inline void CShadowCreep::AdvanceIdleSink(CActor& actor, float time) {
    static_cast<CShadowCreep&>(actor).AdvanceIdleSinkMode(time);
}

// 0x801DBAE8 (32 bytes)
inline void CShadowCreep::ExitIdleSink(CActor& actor) {
    static_cast<CShadowCreep&>(actor).ExitIdleSinkMode();
}

// 0x801DBB08 (32 bytes)
inline void CShadowCreep::EnterHide(CActor& actor) {
    static_cast<CShadowCreep&>(actor).EnterHideMode();
}

// 0x801DBB28 (32 bytes)
inline void CShadowCreep::AdvanceHide(CActor& actor, float time) {
    static_cast<CShadowCreep&>(actor).AdvanceHideMode(time);
}

// 0x801DBB48 (32 bytes)
inline void CShadowCreep::ExitHide(CActor& actor) {
    static_cast<CShadowCreep&>(actor).ExitHideMode();
}

// 0x801DBB68 (32 bytes)
inline void CShadowCreep::EnterRise1(CActor& actor) {
    static_cast<CShadowCreep&>(actor).EnterRise1Mode();
}

// 0x801DBB88 (32 bytes)
inline void CShadowCreep::AdvanceRise1(CActor& actor, float time) {
    static_cast<CShadowCreep&>(actor).AdvanceRise1Mode(time);
}

// 0x801DBBA8 (32 bytes)
inline void CShadowCreep::ExitRise1(CActor& actor) {
    static_cast<CShadowCreep&>(actor).ExitRise1Mode();
}

// 0x801DBBC8 (32 bytes)
inline void CShadowCreep::EnterRise2(CActor& actor) {
    static_cast<CShadowCreep&>(actor).EnterRise2Mode();
}

// 0x801DBBE8 (32 bytes)
inline void CShadowCreep::AdvanceRise2(CActor& actor, float time) {
    static_cast<CShadowCreep&>(actor).AdvanceRise2Mode(time);
}

// 0x801DBC08 (32 bytes)
inline void CShadowCreep::ExitRise2(CActor& actor) {
    static_cast<CShadowCreep&>(actor).ExitRise2Mode();
}


// 0x801DBC28 (48 bytes)
CShadowCreep::~CShadowCreep() {}

// As above; the constants are at 0x80285954.
inline STRIPPED_BY_LINKER CShadowCreep::CShadowCreep(const char* name, const char* className, const char* geometryFileName) : CBaseShadowWraith(name, className, geometryFileName) { m_canTurn = 1; }

// 0x801DBC58 (180 bytes)
inline CActor* CShadowCreep::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CShadowCreep(name, className, geometryFileName);
}

// 0x801DBD0C (148 bytes)
inline int CShadowCreep::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__12CShadowCreep) || ParseWraith(this, parser))
        parsed = 1;
    return parsed;
}

// 0x801DBDA0 (144 bytes)
// Name INFERRED (not recovered): describes what the code does.
inline void CShadowCreep::Update(float time) {
    if (fn_801CD7E8()) {
        if (MovesOnlyWhenSet(this))
            MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

// 0x801DBE30 (56 bytes)
inline int CShadowCreep::TurnTowardsTarget(float time) {
    return m_canTurn ? CCreature::TurnTowardsTarget(time) : 1;
}

// 0x801DBE68 (72 bytes)
inline void CShadowCreep::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    if (ModeId() == 21)
        damage = 0.0f;
    CCreature::HandleAttackFromPlayer(player, attack, damage);
}

// 0x801DBEB0 (28 bytes)
inline void CShadowCreep::TurnOnCollisionWithPlayer() {
    m_kinds |= 1;
    m_collidesWith |= 8;
}

// 0x801DBECC (28 bytes)
inline void CShadowCreep::TurnOffCollisionWithPlayer(float) {
    m_kinds &= ~1;
    m_collidesWith &= ~8;
}

// 0x801DBEE8 (68 bytes)
inline int CShadowCreep::ShouldIgnoreObstacleHandling() const {
    return ModeNumber(this) != 15 && ModeNumber(this) != 4;
}

// 0x801DBF2C (72 bytes)
inline void CShadowCreep::EnterSinkMode() {
    ResetTargets();
    m_turnTarget.Set(Player(this));
}

// 0x801DBF74 (72 bytes)
inline void CShadowCreep::AdvanceSinkMode(float) {
    if (m_animationHasEnded)
        SetMode(20);
}

// 0x801DBFBC (4 bytes)
inline void CShadowCreep::ExitSinkMode() {}

// 0x801DBFC0 (4 bytes)
inline void CShadowCreep::EnterIdleSinkMode() {}

// 0x801DBFC4 (172 bytes)
inline void CShadowCreep::AdvanceIdleSinkMode(float) {
    if (ShouldHide())
        SetMode(21);
    else if (!DetectPlayer())
        SetMode(22);
    else if (ShouldApproachPlayer())
        SetMode(22);
}

// 0x801DC070 (4 bytes)
inline void CShadowCreep::ExitIdleSinkMode() {}

// 0x801DC074 (60 bytes)
inline void CShadowCreep::EnterHideMode() {
    TurnOffCollisionWithPlayer(0.0f);
}

// 0x801DC0B0 (84 bytes)
inline void CShadowCreep::ExitHideMode() {
    SetSolid(this, 1);
    SetRendered(1);
    TurnOnCollisionWithPlayer();
    m_canTurn = 1;
}

// 0x801DC104 (84 bytes)
inline void CShadowCreep::AdvanceRecoverMode(float) {
    m_increaseScale = 1.0f;
    if (m_animationHasEnded)
        SetMode(1);
}

// 0x801DC158 (180 bytes)
inline void CShadowCreep::HandleSuccessfulAttack() {
    m_canTurn = 0;
    m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
    SetMode(1);
}

// The player is near and looks at it, or it must wait.
static inline bool MustHide(const CShadowCreep* self) {
    bool mustHide = false;
    if (self->m_ignorePlayerTimeLeft > 0.0f || (FlatDistanceSquared(self, Player(self)) < HIDE_DISTANCE_SQRD && !self->PlayerHasBackTurned()))
        mustHide = true;
    return mustHide;
}

// 0x801DC20C (148 bytes)
inline int CShadowCreep::ShouldHide() const {
    return MustHide(this);
}

// 0x801DC2A0 (128 bytes)
inline int CShadowCreep::ShouldApproachPlayer() {
    if (!IgnoreThisTarget(*Player(this)) && PlayerHasBackTurned() && DetectPlayer())
        return 1;
    return 0;
}

// 0x801DC320 (4 bytes)
inline void CShadowCreep::EnterRise1Mode() {}

// 0x801DC324 (224 bytes)
inline void CShadowCreep::AdvanceRise1Mode(float) {
    if (MustHide(this))
        SetMode(21);
    else if (m_animationHasEnded)
        SetMode(1);
}

// 0x801DC404 (4 bytes)
inline void CShadowCreep::ExitRise1Mode() {}

// 0x801DC408 (4 bytes)
inline void CShadowCreep::EnterRise2Mode() {}

// 0x801DC40C (72 bytes)
inline void CShadowCreep::AdvanceRise2Mode(float) {
    if (m_animationHasEnded)
        SetMode(20);
}

// 0x801DC454 (4 bytes)
inline void CShadowCreep::ExitRise2Mode() {}
