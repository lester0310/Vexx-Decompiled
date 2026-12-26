// Vexx (GJXP51) - Yabu guard: evades attacks, swings its axe
// Range: 0x801E3218 - 0x801E41A0 (3976 bytes, 41 functions). The file name is from the PS2 build.
// Built with -mps-float. Owns .rodata 0x80286638-0x80286804 and .bss 0x8031ECCC-0x8031ECDC, so the constants must stay literals.
// The compiler makes the method tables here. The build compares them with retail and links them from units of their own (link order).
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80286638[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80286664[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80286680[] = "Filename not saved in release builds.";
extern const char lbl_802866A8[] = "";

extern "C" {
extern const CActorModeInfo m_ModeTable__10CYabuGuard[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
}

// The compiler writes these out at the end of the constants (0x802867F8 and 0x80286800).
namespace {
const int FlankAnimationOverlays[2] = {12, 13};
const float kFromPercent = 0.01f;
}  // namespace

extern "C" const CActorModeInfoList m_ModeHierarchy__10CYabuGuard = {m_ModeTable__10CYabuGuard, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__10CYabuGuard[] = {
    {19, "SwingAxe", CYabuGuard::EnterSwingAxe, CYabuGuard::AdvanceSwingAxe, CYabuGuard::ExitSwingAxe, 0, 0, 0},
    {20, "PullAxe", CYabuGuard::EnterPullAxe, CYabuGuard::AdvancePullAxe, CYabuGuard::ExitPullAxe, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031ECD8).
struct StaticObject {
    StaticObject() : m_value(0) {}

    int unknown0;
    int m_value;
};
static StaticObject staticObject;

// 0x801E3218 (312 bytes)
void CYabuGuard::Update(float time) {
    if (HasReachablePlayer()) {
        if (!IsDead(this) && Mode(this) != 5 && Mode(this) != 20 && Mode(this) != 19 && Mode(this) != 8 && Mode(this) != 7) {
            MoveTowardsTarget(time);
            TurnTowardsTarget(time);
            DetectPlayerAttack();
        }
        CCreature::Update(time);
    }
}

extern "C" const CProperty MemberProperties__10CYabuGuard[] = {
    {"gxwt", 13, 1400, 0},
    {"csp", 13, 1408, &kFromPercent},
    {0, 0, 0, 0},
};

static inline int KindBit(int kind) { return 1 << (kind - 1); }

// 0x801E3350 (396 bytes)
void CYabuGuard::DetectPlayerAttack() {
    CCreature* player = Player(this);
    if (Attacker(*player).m_attackKind && Mode(this) != 5 && Mode(this) != 20 && Mode(this) != 7 && Mode(this) != 11) {
        const float reachSquared = Square(4.0f);
        int number = Attacker(*player).m_attackNumber;
        if (number != m_seenAttack && (m_evadedAttacks == 0 || (KindBit(Attacker(*player).m_attackKind) & m_evadedAttacks))
            && FlatDistanceSquared(m_position, player->m_position) <= reachSquared
            && Absolute(YawTo(*player)) <= 1.3962634f) {
            m_seenAttack = number;
            SetTargets(player);
            SetMode(0);
            SetMode(6);
        }
    }
}

// 0x801E34DC (448 bytes)
int CYabuGuard::TargetIsWithinAttackRange(float factor) const {
    static float minimumCosine = x_cos__Ff(0.5235988f);
    vector3 toPlayer = Player(this)->m_position;
    toPlayer -= Position();
    vector3 forward = ForwardInWorld();
    NormalizeFlat(toPlayer);
    NormalizeFlat(forward);
    if (Dot(forward, toPlayer) > minimumCosine)
        return CCreature::TargetIsWithinAttackRange(factor);
    return 0;
}

// 0x801E369C (248 bytes)
void CYabuGuard::EnterEvadeMode() {
    CCreature* player = Player(this);
    StartCountdown(m_times.m_evade.Pick());
    m_enemy.Set(player);
    m_turnTarget.Set(player);
    m_moveTarget.Set(0);
    m_increaseScale = 1.0f;
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_8028678C[] = "Blocking on an async load for CRC=%x.\n";
// The functions from here on are inline: the compiler writes them out behind the initializer, in the order of their definitions.

// 0x801E37BC (12 bytes)
inline const CActorModeInfo* CYabuGuard::ModeTable() const {
    return m_ModeTable__10CYabuGuard;
}

// 0x801E37C8 (12 bytes)
inline const CActorModeInfoList* CYabuGuard::ModeHierarchy() const {
    return &m_ModeHierarchy__10CYabuGuard;
}

// 0x801E37D4 (32 bytes)
inline void CYabuGuard::EnterSwingAxe(CActor& actor) {
    static_cast<CYabuGuard&>(actor).EnterSwingAxeMode();
}

// 0x801E37F4 (32 bytes)
inline void CYabuGuard::AdvanceSwingAxe(CActor& actor, float time) {
    static_cast<CYabuGuard&>(actor).AdvanceSwingAxeMode(time);
}

// 0x801E3814 (32 bytes)
inline void CYabuGuard::ExitSwingAxe(CActor& actor) {
    static_cast<CYabuGuard&>(actor).ExitSwingAxeMode();
}

// 0x801E3834 (32 bytes)
inline void CYabuGuard::EnterPullAxe(CActor& actor) {
    static_cast<CYabuGuard&>(actor).EnterPullAxeMode();
}

// 0x801E3854 (32 bytes)
inline void CYabuGuard::AdvancePullAxe(CActor& actor, float time) {
    static_cast<CYabuGuard&>(actor).AdvancePullAxeMode(time);
}

// 0x801E3874 (32 bytes)
inline void CYabuGuard::ExitPullAxe(CActor& actor) {
    static_cast<CYabuGuard&>(actor).ExitPullAxeMode();
}

// 0x801E3894 (48 bytes): the destructor
CYabuGuard::~CYabuGuard() {}

// The original linker removed the separate copy of the constructor, but kept its constant (0x802867B4). The game runs the copy that is expanded in Make.
inline STRIPPED_BY_LINKER CYabuGuard::CYabuGuard(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {
    m_swingElapsed = 0.0f;
    m_swingTime = 0.0f;
    m_swingProbability = 0.0f;
    m_hasFixedNudges = 1;
}

// 0x801E38C4 (120 bytes)
inline CActor* CYabuGuard::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CYabuGuard(name, className, geometryFileName);
}

// 0x801E393C (52 bytes)
inline void CYabuGuard::Setup() {
    CCreature::Setup();
    m_restartsAnimations = 0;
}

// 0x801E3970 (104 bytes)
inline int CYabuGuard::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__10CYabuGuard) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801E39D8 (64 bytes)
inline int CYabuGuard::ChooseFlankAnimationOverlay() {
    const int* overlays = FlankAnimationOverlays;
    return overlays[x_rand2__Fii(0, 1)];
}

// 0x801E3A18 (68 bytes)
inline int CYabuGuard::ShouldIgnoreObstacleHandling() const {
    return Mode(this) == 19 || Mode(this) == 20;
}

// 0x801E3A5C (44 bytes)
inline int CYabuGuard::IsAbleToLeaveStunModeToEnter(int mode) const {
    int result = 0;
    if (mode == 6 || (mode == 16 && m_isDying != 0))
        result = 1;
    return result;
}

// 0x801E3A88 (60 bytes)
inline void CYabuGuard::HandleDamage(CDamageInfo& damage, int option) {
    if (ModeId() != 6)
        CCreature::HandleDamage(damage, option);
}

// 0x801E3AC4 (108 bytes)
inline int CYabuGuard::DoAttack() {
    float value = x_frand__Fff(0.0f, 1.0f);
    int mode = value <= m_swingProbability ? 19 : 5;
    return SetMode(mode);
}

// 0x801E3B30 (116 bytes)
inline void CYabuGuard::HandleCollisionWithPlayer(CActor& player, const CCollision& collision) {
    if (ModeId() != 6) {
        CCreature::HandleCollisionWithPlayer(player, collision);
    } else if (Attacker(player).m_bounceKind == 2) {
        m_isDying = 1;
        SetHealth__6CActorFfii(this, 1, 1, 0.0f);
    }
}

// 0x801E3BA4 (8 bytes)
inline int CYabuGuard::BounceAndDamagePlayerOnCollision() const {
    return 0;
}

// 0x801E3BAC (8 bytes)
inline int CYabuGuard::MovesTowardsTargetDuringAttack() const {
    return 0;
}

// 0x801E3BB4 (168 bytes)
inline int CYabuGuard::EnterRecoverOrNextBestMode() {
    if (ModeId() == 8)
        return EnterMode(this, 6);
    if (x_rand2__Fii(0, 99) > 69)
        return EnterMode(this, 12);
    m_ignorePlayerTimeLeft = 0.5f;
    return EnterMode(this, 1);
}

// 0x801E3C5C (56 bytes)
inline int CYabuGuard::EnterRetreatOrNextBestMode() {
    return SetMode(1);
}

// 0x801E3C94 (116 bytes)
inline void CYabuGuard::EnterSwingAxeMode() {
    m_swingElapsed = 0.0f;
    m_increaseScale = 1.0f;
    m_moveTarget = m_enemy;
}

// 0x801E3D08 (204 bytes)
inline void CYabuGuard::AdvanceSwingAxeMode(float time) {
    CActor* enemy = m_enemy.Actor();
    m_increaseScale = 1.0f;
    if (!enemy) {
        m_turningScale = 1.0f;
        m_movementScale = 1.0f;
        EnterIdleOrNextBestMode();
    } else if (m_animationHasEnded) {
        m_swingElapsed += time;
        if (m_swingElapsed >= m_swingTime)
            SetMode(20);
    }
}

// 0x801E3DD4 (4 bytes)
inline void CYabuGuard::ExitSwingAxeMode() {
}

// 0x801E3DD8 (4 bytes)
inline void CYabuGuard::EnterPullAxeMode() {
}

// 0x801E3DDC (212 bytes)
inline void CYabuGuard::AdvancePullAxeMode(float) {
    CActor* enemy = m_enemy.Actor();
    m_increaseScale = 1.0f;
    if (!enemy) {
        EnterIdleOrNextBestMode();
    } else if (m_animationHasEnded) {
        if (HitStunLeft(enemy) > 0.0f)
            EnterRecoverOrNextBestMode();
        else
            EnterApproachOrNextBestMode();
    }
}

// 0x801E3EB0 (4 bytes)
inline void CYabuGuard::ExitPullAxeMode() {
}

// 0x801E3EB4 (128 bytes)
inline void CYabuGuard::AdvanceEvadeMode(float) {
    m_increaseScale = 1.0f;
    if (m_countdown.m_hasExpired != 0) {
        if (Player(this)->ModeId() != 214)
            EnterApproachOrNextBestMode();
    }
}

// 0x801E3F34 (164 bytes)
inline void CYabuGuard::AdvanceFlankMode(float) {
    if (m_animationHasEnded) {
        if (!IgnoreThisTarget(*Player(this)))
            EnterApproachOrNextBestMode();
        else
            EnterReturnOrNextBestMode();
    } else {
        m_enemy.Set(Player(this));
        FlankTarget();
    }
}

// 0x801E3FD8 (56 bytes)
inline void CYabuGuard::EnterRecoverMode() {
    CCreature::EnterRecoverMode();
    m_speedMultiplier = 1.5f;
}

// 0x801E4010 (72 bytes)
inline void CYabuGuard::AdvanceRecoverMode(float time) {
    CTarget* turnTarget = &m_turnTarget;
    CCreature::AdvanceRecoverMode(time);
    turnTarget->Set(Player(this));
}

// 0x801E4058 (68 bytes)
inline void CYabuGuard::ExitRecoverMode() {
    m_increaseScale = 1.0f;
    CCreature::ExitRecoverMode();
    m_speedMultiplier = 1.0f;
}

// 0x801E409C (112 bytes)
inline void CYabuGuard::AdvanceIdleMode(float time) {
    if (HowWellPlayerIsSeen() > 0.0f)
        m_turnTarget.Set(Player(this));
    CCreature::AdvanceIdleMode(time);
}

// 0x801E410C (104 bytes)
inline void CYabuGuard::AdvanceStunnedMode(float) {
    const float shortest = 0.5f;
    if (ModeTime() > shortest)
        SetMode(6);
}
