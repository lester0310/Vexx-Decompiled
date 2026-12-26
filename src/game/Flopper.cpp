// Vexx (GJXP51) - Flopper: dives at the player, then looks around and jumps back
// Range: 0x801D0618 - 0x801D1B88 (5488 bytes, 51 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80284630-0x80284884, .data 0x802A7DC0-0x802A7DC4 and .bss 0x8031EBB4-0x8031EBDC, so the constants must
// stay literals.
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80284630[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028465C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80284678[] = "Filename not saved in release builds.";
extern const char lbl_802846A0[] = "";

extern "C" {
extern const void* const __vt__8CFlopper[];  // the method table of CFlopper
extern const CActorModeInfo m_ModeTable__8CFlopper[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
void UseGroundInfo__6CActorFi(CActor*, int);
void FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(vector3* velocity, const vector3& way, float time, float gravity);
void __dt__9CCreatureFv(CCreature* self);
}

static const char* HIT_GROUND_PARTICLE_SPAWN = "HitGroundParticleSpawn";

extern "C" const CActorModeInfoList m_ModeHierarchy__8CFlopper = {m_ModeTable__8CFlopper, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__8CFlopper[] = {
    {19, "Dive", CFlopper::EnterDive, CFlopper::AdvanceDive, CFlopper::ExitDive, 0, 0, 0},
    {20, "Bump", CFlopper::EnterBump, CFlopper::AdvanceBump, CFlopper::ExitBump, 0, 0, 0},
    {21, "LookAround", CFlopper::EnterLookAround, CFlopper::AdvanceLookAround, CFlopper::ExitLookAround, 0, 0, 0},
    {22, "Jump", CFlopper::EnterJump, CFlopper::AdvanceJump, CFlopper::ExitJump, 0, 0, 0},
    {23, "HoldPosition", CFlopper::EnterHoldPosition, CFlopper::AdvanceHoldPosition, CFlopper::ExitHoldPosition, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__8CFlopper[] = {
    {0, 0, 0, 0},
};

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031EBD8).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

// 0x801D0618 (232 bytes)
void CFlopper::HandleCollisionWithPlayer(CActor& player, const CCollision&) {
    if (Attacker(player).m_bounceKind == 2) {
        m_isDying = 1;
        SetHealth__6CActorFfii(this, 1, 1, 0.0f);
    } else {
        const float shortest = 0.15f;
        if (ModeNumber(this) == 19) {
            m_playerBounceUpScale = 0.0f;
            m_playerBounceBackScale = 0.0f;
            BounceAndDamage(player);
            m_playerBounceUpScale = 1.0f;
            m_playerBounceBackScale = 1.0f;
        } else if (ModeNumber(this) == 20 && ModeAge(this) > shortest) {
            BounceAndDamage(player);
        }
    }
}

// 0x801D0700 (1064 bytes)
void CFlopper::AdvanceAttackMode(float) {
    CCreature* player = Player(this);
    SetTargets(player->m_position);
    unknown1192 = -1.0f;
    if (IgnoresTargetOutsideLeashRange(*player)) {
        ResetTargets();
        SetMode(15);
    } else if (!(m_ignorePlayerTimeLeft > 0.0f) && HitStunLeft(player) < 0.0001f && !IsDead(player)
        && Absolute(Position().y - player->Position().y) <= Motion()->m_jumpHeight) {
        static float farthest = Motion()->m_jumpDistance * Motion()->m_jumpDistance;
        static float nearest = farthest - 0.5f;
        const float touching = 0.25f;
        const float close = 2.5f;
        float squared = DistanceSquared(Position(), player->Position());
        if (squared <= farthest) {
            if (squared >= nearest) {
                vector3 way(player->Position().x - Position().x, 0.0f, player->Position().z - Position().z);
                float turn = x_MinAngleDiff__Fff(Heading(way) + 3.1415927f, m_rotation.Angles().y);
                if (Absolute(turn) < 0.3926991f) {
                    ChangeAngles(this).y += turn;
                    SetMode(19);
                }
            } else if (squared <= touching) {
                SetMode(20);
            } else if (squared < close) {
                static float slow = Square(0.1f);
                if (Velocity(player).LengthSquared() < slow && Absolute(YawTo(*Player(this))) > 1.0471976f) {
                    SetMode(2);
                    m_ignorePlayerTimeLeft = 0.5f;
                    m_enemy.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
                }
            }
        }
    }
}

// 0x801D0B28 (480 bytes)
void CFlopper::EnterDiveMode() {
    const float time = 0.75f;
    ResetTargets();
    TurnOnCollisionWithPlayer();
    SetRendered(1);
    ChangeAngles(this).x += 0.7853982f;
    vector3 way = Player(this)->m_position;
    way -= Position();
    vector3 velocity;
    FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(&velocity, way, time, -Gravity(this) * GravityOf(m_level));
    SetVelocity(this, velocity);
    m_isNudged = 1;
    m_collidesWithPlayer = 0;
    m_velocity = Velocity(this);
    m_lastVelocity = m_velocity;
}

// 0x801D0D08 (540 bytes)
void CFlopper::AdvanceDiveMode(float time) {
    float turn = x_MinAngleDiff__Fff(Pitch(m_velocity), Pitch(m_lastVelocity));
    if (Absolute(turn) > 0.17453292f)
        turn = StepTowards(0.0f, turn, time);
    ChangeAngles(this).x -= turn;
    m_lastVelocity = m_velocity;
    m_velocity = Velocity(this);
    if (Touched(this) && Touched(this)->m_isValid && Touched(this)->m_actor.Get() != Player(this))
        SetMode(23);
}

// 0x801D0F24 (324 bytes)
void CFlopper::ExitDiveMode() {
    HandleCause(6, this, HIT_GROUND_PARTICLE_SPAWN);
    ChangeAngles(this).Set(0.0f, 0.0f, 0.0f);
    m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
    m_collidesWithPlayer = 1;
    SetRendered(0);
    TurnOffCollisionWithPlayer(0.0f);
}

// 0x801D1068 (344 bytes)
void CFlopper::AdvanceJumpMode(float) {
    const float shortest = 0.2f;
    if (ModeTime() > shortest && Touched(this) && Touched(this)->m_isValid
        && Touched(this)->m_actor.Get() != Player(this)) {
        HandleCause(6, this, HIT_GROUND_PARTICLE_SPAWN);
        SetMode(23);
    } else if (m_animationHasEnded) {
        HandleCause(6, this, HIT_GROUND_PARTICLE_SPAWN);
        SetMode(23);
    }
}

// 0x801D11C0 (264 bytes)
void CFlopper::AdvanceHoldPositionMode(float) {
    static float farthest = Square(5.0f);
    if (HitStunLeft(Player(this)) < 0.0001f || DistanceSquared(this, Player(this)) > farthest)
        SetMode(5);
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_8028482C[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80284854 = 0.0f;  // of the constructor, whose separate copy the original linker removed

// 0x801D12C8 (40 bytes): the compiler made it in the original, for a static variable of a header
extern "C" void fn_801D12C8(int initialize, int priority) {
    if (priority != 0xFFFF)
        return;
    if (initialize == 0)
        return;
    staticObject.m_value = 0;
}

// 0x801D12F0 (12 bytes)
const CActorModeInfo* CFlopper::ModeTable() const {
    return m_ModeTable__8CFlopper;
}

// 0x801D12FC (12 bytes)
const CActorModeInfoList* CFlopper::ModeHierarchy() const {
    return &m_ModeHierarchy__8CFlopper;
}

// 0x801D1308 (32 bytes)
void CFlopper::EnterDive(CActor& actor) {
    static_cast<CFlopper&>(actor).EnterDiveMode();
}

// 0x801D1328 (32 bytes)
void CFlopper::AdvanceDive(CActor& actor, float time) {
    static_cast<CFlopper&>(actor).AdvanceDiveMode(time);
}

// 0x801D1348 (32 bytes)
void CFlopper::ExitDive(CActor& actor) {
    static_cast<CFlopper&>(actor).ExitDiveMode();
}

// 0x801D1368 (32 bytes)
void CFlopper::EnterBump(CActor& actor) {
    static_cast<CFlopper&>(actor).EnterBumpMode();
}

// 0x801D1388 (32 bytes)
void CFlopper::AdvanceBump(CActor& actor, float time) {
    static_cast<CFlopper&>(actor).AdvanceBumpMode(time);
}

// 0x801D13A8 (32 bytes)
void CFlopper::ExitBump(CActor& actor) {
    static_cast<CFlopper&>(actor).ExitBumpMode();
}

// 0x801D13C8 (32 bytes)
void CFlopper::EnterLookAround(CActor& actor) {
    static_cast<CFlopper&>(actor).EnterLookAroundMode();
}

// 0x801D13E8 (32 bytes)
void CFlopper::AdvanceLookAround(CActor& actor, float time) {
    static_cast<CFlopper&>(actor).AdvanceLookAroundMode(time);
}

// 0x801D1408 (32 bytes)
void CFlopper::ExitLookAround(CActor& actor) {
    static_cast<CFlopper&>(actor).ExitLookAroundMode();
}

// 0x801D1428 (32 bytes)
void CFlopper::EnterJump(CActor& actor) {
    static_cast<CFlopper&>(actor).EnterJumpMode();
}

// 0x801D1448 (32 bytes)
void CFlopper::AdvanceJump(CActor& actor, float time) {
    static_cast<CFlopper&>(actor).AdvanceJumpMode(time);
}

// 0x801D1468 (32 bytes)
void CFlopper::ExitJump(CActor& actor) {
    static_cast<CFlopper&>(actor).ExitJumpMode();
}

// 0x801D1488 (32 bytes)
void CFlopper::EnterHoldPosition(CActor& actor) {
    static_cast<CFlopper&>(actor).EnterHoldPositionMode();
}

// 0x801D14A8 (32 bytes)
void CFlopper::AdvanceHoldPosition(CActor& actor, float time) {
    static_cast<CFlopper&>(actor).AdvanceHoldPositionMode(time);
}

// 0x801D14C8 (32 bytes)
void CFlopper::ExitHoldPosition(CActor& actor) {
    static_cast<CFlopper&>(actor).ExitHoldPositionMode();
}

// 0x801D14E8 (48 bytes): the destructor
extern "C" void __dt__8CFlopperFv(CFlopper* self) {
    SetMethodTable(self, __vt__8CFlopper);
    __dt__9CCreatureFv(self);
}

inline CFlopper::CFlopper(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {
    m_lastVelocity.Set(0.0f, 0.0f, 0.0f);
    m_velocity.Set(0.0f, 0.0f, 0.0f);
}

// 0x801D1518 (180 bytes)
void CFlopper::Setup() {
    CCreature::Setup();
    TurnOffCollisionWithPlayer(0.0f);
    SetMode(1);
    ResetTargets();
    unknown1192 = -1.0f;
    unknown944 = 1;
    m_speedMultiplier = 2.0f;
    m_privateSettings |= kParticlesAreIndependent;
    SetRendered(0);
    UseGroundInfo__6CActorFi(this, 1);
}

// 0x801D15CC (116 bytes)
void CFlopper::Update(float time) {
    if (fn_801CD7E8()) {
        MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

// 0x801D1640 (104 bytes)
int CFlopper::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__8CFlopper) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D16A8 (132 bytes)
CActor* CFlopper::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CFlopper(name, className, geometryFileName);
}

// 0x801D172C (4 bytes)
void CFlopper::EnterModeAfterCollisionWithPlayer(CActor&) {}

// 0x801D1730 (8 bytes)
int CFlopper::ShouldIgnoreObstacleHandling() const {
    return 1;
}

// 0x801D1738 (84 bytes)
void CFlopper::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    int mode = ModeId();
    if (!(mode >= 19 && mode <= 22) && mode != 10)
        damage = 0.0f;
    CCreature::HandleAttackFromPlayer(player, attack, damage);
}

// 0x801D178C (104 bytes)
int CFlopper::SetMode(int mode) {
    if (mode != 16 && mode != 10 && mode != 23 && mode != 21 && ModeId() == 20)
        return 0;
    return CCreature::SetMode(mode);
}

// 0x801D17F4 (16 bytes)
void CFlopper::TurnOnCollisionWithPlayer() {
    m_alsoIgnores &= ~8;
}

// 0x801D1804 (16 bytes)
void CFlopper::TurnOffCollisionWithPlayer(float) {
    m_alsoIgnores |= 8;
}

// 0x801D1814 (56 bytes)
int CFlopper::EnterPatrolOrNextBestMode() {
    return SetMode(1);
}

// 0x801D184C (56 bytes)
void CFlopper::ExitAttackMode() {
    CCreature::ExitAttackMode();
    unknown1192 = -1.0f;
}

// 0x801D1884 (104 bytes)
void CFlopper::EnterBumpMode() {
    ResetTargets();
    TurnOnCollisionWithPlayer();
    SetRendered(1);
    m_playerBounceUpScale = 1.5f;
    m_playerBounceBackScale = 0.01f;
}

// 0x801D18EC (72 bytes)
void CFlopper::AdvanceBumpMode(float) {
    if (m_animationHasEnded)
        SetMode(21);
}

// 0x801D1934 (20 bytes)
void CFlopper::ExitBumpMode() {
    m_playerBounceUpScale = 1.0f;
    m_playerBounceBackScale = 1.0f;
}

// 0x801D1948 (64 bytes)
void CFlopper::EnterLookAroundMode() {
    m_collidesWith |= 8;
    m_ignores &= ~8;
    AddPublicSetting(static_cast<PublicSettingType>(512));
}

// 0x801D1988 (72 bytes)
void CFlopper::AdvanceLookAroundMode(float) {
    if (m_animationHasEnded)
        SetMode(22);
}

// 0x801D19D0 (64 bytes)
void CFlopper::ExitLookAroundMode() {
    m_collidesWith &= ~8;
    m_ignores |= 8;
    RemovePublicSetting(static_cast<PublicSettingType>(512));
}

// 0x801D1A10 (12 bytes)
void CFlopper::EnterJumpMode() {
    m_collidesWithPlayer = 0;
}

// 0x801D1A1C (92 bytes)
void CFlopper::ExitJumpMode() {
    TurnOffCollisionWithPlayer(0.0f);
    SetRendered(0);
    m_collidesWithPlayer = 1;
}

// 0x801D1A78 (32 bytes)
void CFlopper::EnterHoldPositionMode() {
    ResetTargets();
}

// 0x801D1A98 (4 bytes)
void CFlopper::ExitHoldPositionMode() {}

// 0x801D1A9C (92 bytes)
void CFlopper::EnterStunHighMode() {
    CCreature::EnterStunHighMode();
    m_alsoIgnores &= ~8;
    m_ignores |= 8;
    m_kinds |= 1;
    SetRendered(1);
}

// 0x801D1AF8 (100 bytes)
void CFlopper::ExitStunHighMode() {
    CCreature::ExitStunHighMode();
    TurnOffCollisionWithPlayer(0.0f);
    m_ignores &= ~8;
    SetRendered(0);
}

// 0x801D1B5C (44 bytes)
extern "C" void fn_801D1B5C() {
    fn_801D12C8(1, 0xFFFF);
}
