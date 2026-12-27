// Vexx (GJXP51) - Boulder Dasher: rolls to the player and jumps
// Range: 0x801C27F4 - 0x801C3410 (3100 bytes, 42 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80282F7C-0x80283108 and .bss 0x8031EB9C-0x8031EBA4, so the constants must stay literals.
// The compiler makes the method table here. The build compares it with retail and links it from a unit of its own (link order).
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80282F7C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80282FA8[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80282FC4[] = "Filename not saved in release builds.";
extern const char lbl_80282FEC[] = "";

extern "C" {
extern const CActorModeInfo m_ModeTable__14CBoulderDasher[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
int FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff(vector3* velocity, const vector3& way, float, float, float gravity);
void CommonStunSetup__9CCreatureFv(CCreature*);
}

extern "C" const CActorModeInfoList m_ModeHierarchy__14CBoulderDasher = {m_ModeTable__14CBoulderDasher, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__14CBoulderDasher[] = {
    {19, "PrepareToJump", CBoulderDasher::EnterPrepareToJump, CBoulderDasher::AdvancePrepareToJump, CBoulderDasher::ExitPrepareToJump, 0, 0, 0},
    {20, "HitGround", CBoulderDasher::EnterHitGround, CBoulderDasher::AdvanceHitGround, CBoulderDasher::ExitHitGround, 0, 0, 0},
    {21, "Uncurl", CBoulderDasher::EnterUncurl, CBoulderDasher::AdvanceUncurl, CBoulderDasher::ExitUncurl, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__14CBoulderDasher[] = {
    {0, 0, 0, 0},
};

// Bits of the property "cf". INFERRED: the names
static inline bool StaysAtHome(const CCreature* creature) {
    bool isSet = true;
    if (!(creature->m_creatureSettings & CCreature::kStaysAtHome))
        isSet = false;
    return isSet;
}

static inline float DistanceSquaredBetween(const CCreature* a, const CCreature* b) {
    float x = a->Position().x - b->Position().x, y = a->Position().y - b->Position().y, z = a->Position().z - b->Position().z;
    vector3 way;
    way.x = x;
    way.y = y;
    way.z = z;
    return way.LengthSquared();
}

// 0x801C27F4 (272 bytes)
void CBoulderDasher::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    bool isOpen = ModeNumber(this) == 21 || ModeNumber(this) == 8;
    if (!isOpen || attack != 8) {
        damage = 0.0f;
        if (ModeNumber(this) == 2 || ModeNumber(this) == 15 || ModeNumber(this) == 1)
            SetMode(4);
    }
    CCreature::HandleAttackFromPlayer(player, attack, damage);
}

// 0x801C2904 (204 bytes)
void CBoulderDasher::AdvanceApproachMode(float) {
    static float nearest = Square(m_approachDistance);
    if (DistanceSquaredBetween(this, Player(this)) < nearest)
        SetMode(19);
}

// 0x801C29D0 (336 bytes)
void CBoulderDasher::EnterAttackMode() {
    CCreature::EnterAttackMode();
    const vector3& to = Player(this)->Position();
    ResetTargets();
    m_turnTarget.Set(to);
    m_speedMultiplier = 4.0f;
    m_collidesWithPlayer = 0;
    float gravity = -Gravity(this) * GravityOf(m_level);
    vector3 way(to.x, Position().y, to.z);
    way -= Position();
    vector3 velocity;
    FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff(&velocity, way, 0.5f, Motion()->m_jumpHeight, gravity);
    SetVelocity(this, velocity);
    m_ignores |= 0x20;
    m_collidesWith &= ~8;
    m_onlyTouches |= 8;
}

// 0x801C2B20 (232 bytes)
void CBoulderDasher::AdvanceAttackMode(float) {
    m_moveTarget.Set(0);
    if (ModeTime() > 0.1f && Touched(this) && Touched(this)->m_isValid && Touched(this)->m_actor.Get() != Player(this))
        SetMode(20);
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_802830C4[] = "Blocking on an async load for CRC=%x.\n";

// 0x801C2C08 (12 bytes)
const CActorModeInfo* CBoulderDasher::ModeTable() const {
    return m_ModeTable__14CBoulderDasher;
}

// 0x801C2C14 (12 bytes)
const CActorModeInfoList* CBoulderDasher::ModeHierarchy() const {
    return &m_ModeHierarchy__14CBoulderDasher;
}

// 0x801C2C20 (32 bytes)
void CBoulderDasher::EnterPrepareToJump(CActor& actor) {
    static_cast<CBoulderDasher&>(actor).EnterPrepareToJumpMode();
}

// 0x801C2C40 (32 bytes)
void CBoulderDasher::AdvancePrepareToJump(CActor& actor, float time) {
    static_cast<CBoulderDasher&>(actor).AdvancePrepareToJumpMode(time);
}

// 0x801C2C60 (32 bytes)
void CBoulderDasher::ExitPrepareToJump(CActor& actor) {
    static_cast<CBoulderDasher&>(actor).ExitPrepareToJumpMode();
}

// 0x801C2C80 (32 bytes)
void CBoulderDasher::EnterHitGround(CActor& actor) {
    static_cast<CBoulderDasher&>(actor).EnterHitGroundMode();
}

// 0x801C2CA0 (32 bytes)
void CBoulderDasher::AdvanceHitGround(CActor& actor, float time) {
    static_cast<CBoulderDasher&>(actor).AdvanceHitGroundMode(time);
}

// 0x801C2CC0 (32 bytes)
void CBoulderDasher::ExitHitGround(CActor& actor) {
    static_cast<CBoulderDasher&>(actor).ExitHitGroundMode();
}

// 0x801C2CE0 (4 bytes)
void CBoulderDasher::EnterUncurl(CActor&) {}

// 0x801C2CE4 (32 bytes)
void CBoulderDasher::AdvanceUncurl(CActor& actor, float time) {
    static_cast<CBoulderDasher&>(actor).AdvanceUncurlMode(time);
}

// 0x801C2D04 (4 bytes)
void CBoulderDasher::ExitUncurl(CActor&) {}

// 0x801C2D08 (48 bytes)
CBoulderDasher::~CBoulderDasher() {}

// Retail has no separate copy of the constructor. It has no constant that could have left a trace; the PS2 build has the copy. The game runs the one that is
// expanded in Make.
STRIPPED_BY_LINKER CBoulderDasher::CBoulderDasher(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {}

// 0x801C2D38 (92 bytes)
CActor* CBoulderDasher::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CBoulderDasher(name, className, geometryFileName);
}

// 0x801C2D94 (60 bytes)
void CBoulderDasher::Setup() {
    unknown944 = 1;
    m_hasFixedNudges = 1;
    unknown1192 = -1.0f;
    CCreature::Setup();
}

// 0x801C2DD0 (144 bytes)
void CBoulderDasher::Update(float time) {
    if (HasReachablePlayer()) {
        if (MovesOnlyWhenSet(this))
            MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

// 0x801C2E60 (60 bytes)
void CBoulderDasher::DetectAndTargetPlayer() {
    if (ModeId() != 5)
        CCreature::DetectAndTargetPlayer();
}

// 0x801C2E9C (104 bytes)
int CBoulderDasher::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__14CBoulderDasher) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801C2F04 (36 bytes)
int CBoulderDasher::BounceAndDamagePlayerOnCollision() const {
    return ModeId() == 20;
}

// 0x801C2F28 (4 bytes)
void CBoulderDasher::EnterModeAfterCollisionWithPlayer(CActor&) {}

// 0x801C2F2C (68 bytes)
int CBoulderDasher::ShouldIgnoreObstacleHandling() const {
    return ModeNumber(this) == 20 || ModeNumber(this) == 21;
}

// 0x801C2F70 (4 bytes)
void CBoulderDasher::HandleBeingHurt() {}

// 0x801C2F74 (148 bytes)
void CBoulderDasher::AdvanceIdleMode(float time) {
    if (StaysAtHome(this) && m_animationHasEnded) {
        SetMode(0);
        SetMode(1);
    } else {
        CCreature::AdvanceIdleMode(time);
    }
}

// 0x801C3008 (148 bytes)
int CBoulderDasher::EnterApproachOrNextBestMode() {
    if (!IgnoreThisTarget(*Player(this)))
        return SetMode(4);
    if (ModeId() == 18)
        return SetMode(2);
    return 0;
}

// 0x801C309C (8 bytes)
int CBoulderDasher::EnterAttackOrNextBestMode() {
    return 0;
}

// 0x801C30A4 (68 bytes)
void CBoulderDasher::EnterApproachMode() {
    CCreature::EnterApproachMode();
    SetTargets(Player(this));
}

// 0x801C30E8 (32 bytes)
void CBoulderDasher::EnterPrepareToJumpMode() {
    ResetTargets();
}

// 0x801C3108 (72 bytes)
void CBoulderDasher::AdvancePrepareToJumpMode(float) {
    if (m_animationHasEnded)
        SetMode(5);
}

// 0x801C3150 (4 bytes)
void CBoulderDasher::ExitPrepareToJumpMode() {}

// 0x801C3154 (48 bytes)
void CBoulderDasher::ExitAttackMode() {
    m_speedMultiplier = 1.0f;
    CCreature::ExitAttackMode();
}

// 0x801C3184 (4 bytes)
void CBoulderDasher::EnterHitGroundMode() {}

// 0x801C3188 (116 bytes)
void CBoulderDasher::AdvanceHitGroundMode(float) {
    const float shortest = 0.1f;
    ResetTargets();
    if (ModeTime() > shortest)
        SetMode(21);
}

// 0x801C31FC (40 bytes)
void CBoulderDasher::ExitHitGroundMode() {
    m_ignores &= ~0x20;
    m_onlyTouches &= ~8;
    m_collidesWith |= 8;
}

// 0x801C3224 (84 bytes)
void CBoulderDasher::AdvanceUncurlMode(float) {
    ResetTargets();
    if (m_animationHasEnded)
        SetMode(8);
}

// 0x801C3278 (68 bytes)
void CBoulderDasher::EnterStunnedMode() {
    CommonStunSetup__9CCreatureFv(this);
    TurnOnCollisionWithPlayer();
}

// 0x801C32BC (84 bytes)
void CBoulderDasher::AdvanceStunnedMode(float) {
    ResetTargets();
    if (m_countdown.m_hasExpired)
        SetMode(12);
}

// 0x801C3310 (32 bytes)
void CBoulderDasher::EnterRecoverMode() {
    ResetTargets();
}

// 0x801C3330 (72 bytes)
void CBoulderDasher::AdvanceRecoverMode(float) {
    if (m_animationHasEnded)
        SetMode(2);
}

// 0x801C3378 (152 bytes)
void CBoulderDasher::ExitRecoverMode() {
    m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
    m_collidesWithPlayer = 1;
}
