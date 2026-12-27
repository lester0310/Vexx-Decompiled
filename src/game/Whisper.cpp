// Vexx (GJXP51) - Ghost, and the two enemies that are made from it: Whisper and Snicker
// Range: 0x801E17C4 - 0x801E3218 (6740 bytes, 53 functions). The file name is from the PS2 build (names of static variables).
// Built with -mps-float. Owns .rodata 0x802863F4-0x80286638 and .data 0x802A7E10-0x802A7E20, so the constants must stay literals.
// The compiler makes the method tables here. The build compares them with retail and links them from units of their own (link order).
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802863F4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80286420[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028643C[] = "Filename not saved in release builds.";
extern const char lbl_80286464[] = "";

extern "C" {
extern const CActorModeInfo m_ModeTable__6CGhost[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
extern const CActorModeInfo m_ModeTable__8CWhisper[];
extern const CActorModeInfo m_ModeTable__8CSnicker[];
extern const float lbl_802831A4;  // 0.5
}

// The causes of link events. INFERRED: the first two names. The original tools aligned each data section to 8 bytes, ours only to 4;
// the attribute puts the pointers at the retail address. A port can drop it.
static const char* FADEOUT_CAUSE_NAME __attribute__((aligned(8))) = "Vanish";
static const char* FADEOUT_FAST_CAUSE_NAME = "VanishFast";
static const char* FADEOUT_STUNNED_CAUSE_NAME = "VanishStunned";
static const char* FADEIN_CAUSE_NAME = "Appear";

extern "C" const CActorModeInfoList m_ModeHierarchy__6CGhost = {m_ModeTable__6CGhost, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__6CGhost[] = {
    {19, "FadeAway", CGhost::EnterFadeAway, CGhost::AdvanceFadeAway, CGhost::ExitFadeAway, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

static inline void turnAround(vector3& v, float angle) {
    float sine, cosine;
    x_sincos__FfRfRf(angle, sine, cosine);
    float turned = cosine * v.x + sine * v.z;
    v.z = cosine * v.z - sine * v.x;
    v.x = turned;
}

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031ECC8).
struct StaticObject {
    StaticObject() : m_value(0) {}

    int unknown0;
    int m_value;
};
static StaticObject staticObject;  // the compiler makes the two functions of its initializer: 0x801E25F4 and 0x801E31EC

// 0x801E17C4 (980 bytes)
void CGhost::AdvancePatrolMode(float) {
    const float shortest = 0.0001f;
    ResetTargets();
    SetAlpha(0.0f);
    CCreature* target = Player(this);
    if (m_countdown.m_hasExpired != 0 && !(m_ignorePlayerTimeLeft > 0.0f) && HitStunLeft(target) < shortest) {
        if (IsOutsidePatrolRange(m_position))
            SetPosition(m_startPosition);
        if (!IgnoreThisTarget(*Player(this))) {
            CActor* camera = Camera__6CLevelCFi(m_level, 0);
            vector3 forward = camera->ForwardInWorld();
            float reach = m_approachDistance;
            CCreature* player = Player(this);
            CCollision collision;
            vector3 place = forward;
            place *= reach;
            if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                    m_level, collision, camera, 2, player->m_position, place, 0.1f)) {
                place = forward;
                turnAround(place, 0.7853982f);
                place *= reach;
                if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                        m_level, collision, camera, 2, player->m_position, place, 0.1f)) {
                    place = forward;
                    turnAround(place, -0.7853982f);
                    place *= reach;
                    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                            m_level, collision, camera, 2, player->m_position, place, 0.1f))
                        return;
                }
            }
            DoAlert();
            place += player->m_position;
            const vector3& start = m_startPosition;
            float highest = start.y + (m_leash.m_patrolHeightIncrease * IncreaseScale() + m_leash.m_patrolHeight);
            float lowest = start.y - (m_leash.m_patrolHeightIncrease * IncreaseScale() + m_leash.m_patrolHeight);
            if (place.y > highest)
                place.y = highest;
            if (place.y < lowest)
                place.y = lowest;
            SetPosition(place);
            m_oldParts |= kRotated;
            m_rotation.EditAngles().y += YawTo(player->m_position);
            HandleCause(6, this, FADEIN_CAUSE_NAME);
        }
    }
}

// 0x801E1B98 (252 bytes)
void CGhost::EnterFadeAwayMode() {
    if (m_wasHit) {
        m_wasHit = 0;
        HandleCause(6, this, FADEOUT_FAST_CAUSE_NAME);
    } else {
        HandleCause(6, this, FADEOUT_CAUSE_NAME);
    }
    SetTargets(Plus(Position(), Times(ForwardInWorld(), 25.0f)));
}

extern "C" const CActorModeInfoList m_ModeHierarchy__8CWhisper = {m_ModeTable__8CWhisper, &m_ModeHierarchy__6CGhost};

extern "C" const CActorModeInfo m_ModeTable__8CWhisper[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__8CWhisper[] = {
    {0, 0, 0, 0},
};

// 0x801E1C94 (208 bytes)
void CWhisper::EnterAttackMode() {
    const float distance = 15.0f;
    AimBeyondPlayer(this, distance);
}

extern "C" const CActorModeInfoList m_ModeHierarchy__8CSnicker = {m_ModeTable__8CSnicker, &m_ModeHierarchy__6CGhost};

extern "C" const CActorModeInfo m_ModeTable__8CSnicker[] = {
    {20, "SwoopAttack", CSnicker::EnterSwoopAttack, CSnicker::AdvanceSwoopAttack, CSnicker::ExitSwoopAttack, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__8CSnicker[] = {
    {0, 0, 0, 0},
};

// Can it hurt the player? It cannot while it is nearly invisible.
static inline bool IsDangerous(const CActor* actor) {
    bool dangerous = false;
    if (Mode(actor) == 5 || (Mode(actor) == 19 && actor->Alpha() > 0.4f))
        dangerous = true;
    return dangerous;
}

// 0x801E1D64 (1076 bytes)
void CSnicker::Update(float time) {
    const float maximumLean = 0.7853982f;
    if (HasReachablePlayer()) {
        if (Mode(this) == 19) {
            ChangeAngles(this).z = StepTowards(m_rotation.Angles().z, 0.0f, time * 0.61086524f);
        } else if (Mode(this) == 20 || Mode(this) == 5) {
            vector3 toTarget = m_moveTarget.Position();
            toTarget -= Position();
            float turn;
            {
                vector3 forward = ForwardInWorld();
                float heading = Heading(forward);
                turn = x_MinAngleDiff__Fff(heading, Heading(toTarget));
            }
            if (turn > 0.0f)
                turn = -turn;
            ChangeAngles(this).z = StepTowards(m_rotation.Angles().z, x_ModAngle2__Ff(m_rotation.Angles().z + turn), time * 0.08726646f);
            ChangeAngles(this).z = Clamp(m_rotation.Angles().z, -0.7853982f, maximumLean);
        }
        m_increaseScale = Mode(this) != 5 && Mode(this) != 19 ? 0.0f : 1.0f;
        MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

// 0x801E2198 (164 bytes)
int CSnicker::BounceAndDamagePlayerOnCollision() const {
    bool result = false;
    if (Mode(this) == 20 || IsDangerous(this))
        result = true;
    return result;
}

// 0x801E223C (720 bytes)
void CSnicker::AdvanceAttackMode(float) {
    if (m_countdown.m_hasExpired || !(Player(this)->m_settings & 0x40000)) {
        SetMode(19);
    } else if (!m_isLunging) {
        SetTargets(Player(this));
        if (FlatDistanceSquared(this, Player(this)) < Square(2.0f)) {
            vector3 forward = ForwardInWorld();
            vector3 toPlayer = Player(this)->m_position;
            forward.y = 0.0f;
            SubtractFlat(toPlayer, Position());
            if (AngleBetween(forward, toPlayer) < 0.5235988f) {
                AimBeyondPlayer(this, 2.5f);
                m_isLunging = 1;
            }
        }
    } else if (HasReachedMoveTarget(lbl_802831A4)) {
        m_isLunging = 0;
    }
}

// 0x801E250C (232 bytes)
void CSnicker::ExitFadeAwayMode() {
    ResetTargets();
    m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
    ChangeAngles(this).z = 0.0f;
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_802865DC[] = "Blocking on an async load for CRC=%x.\n";

// 0x801E261C (12 bytes)
const CActorModeInfo* CGhost::ModeTable() const {
    return m_ModeTable__6CGhost;
}

// 0x801E2628 (12 bytes)
const CActorModeInfoList* CGhost::ModeHierarchy() const {
    return &m_ModeHierarchy__6CGhost;
}

// 0x801E2634 (52 bytes)
void CGhost::EnterFadeAway(CActor& actor) {
    static_cast<CGhost&>(actor).EnterFadeAwayMode();
}

// 0x801E2668 (52 bytes)
void CGhost::AdvanceFadeAway(CActor& actor, float time) {
    static_cast<CGhost&>(actor).AdvanceFadeAwayMode(time);
}

// 0x801E269C (52 bytes)
void CGhost::ExitFadeAway(CActor& actor) {
    static_cast<CGhost&>(actor).ExitFadeAwayMode();
}

// 0x801E26D0 (72 bytes)
void CGhost::Setup() {
    CCreature::Setup();
    unknown944 = 1;
    m_hasFixedNudges = 1;
    SetAlpha(0.0f);
}

// 0x801E2718 (96 bytes)
void CGhost::Update(float time) {
    MoveTowardsTarget(time);
    TurnTowardsTarget(time);
    CCreature::Update(time);
}

// 0x801E2778 (164 bytes)
void CGhost::HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response) {
    bool stuns = true;
    if (!(other.m_kinds & 2))
        stuns = false;
    if (stuns && ModeId() != 19) {
        m_wasHit = 1;
        SetMode(19);
    }
    CCreature::HandleCollisionToActor(other, collision, response);
}

// 0x801E281C (160 bytes)
void CGhost::HandleCollisionWithPlayer(CActor& player, const CCollision&) {
    if (Attacker(player).m_bounceKind == 2) {
        m_isDying = 1;
        SetHealth__6CActorFfii(this, 1, 1, 0.0f);
    } else if (BounceAndDamagePlayerOnCollision()) {
        BounceAndDamage(player);
        SetMode(19);
    }
}

// 0x801E28BC (124 bytes)
int CGhost::BounceAndDamagePlayerOnCollision() const {
    return IsDangerous(this);
}

// 0x801E2938 (116 bytes)
void CGhost::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    if (!BounceAndDamagePlayerOnCollision())
        damage = 0.0f;
    CCreature::HandleAttackFromPlayer(player, attack, damage);
}

// 0x801E29AC (4 bytes)
void CGhost::HandleBeingHurt() {}

// 0x801E29B0 (4 bytes)
void CGhost::EnterModeAfterCollisionWithPlayer(CActor&) {}

// 0x801E29B4 (4 bytes)
void CGhost::DetectAndTargetPlayer() {}

// 0x801E29B8 (28 bytes)
void CGhost::TurnOnCollisionWithPlayer() {
    m_ignores &= ~8;
    m_onlyTouches |= 10;
}

// 0x801E29D4 (32 bytes)
void CGhost::TurnOffCollisionWithPlayer(float) {
    m_onlyTouches &= ~8;
    m_onlyTouches &= ~2;
    m_ignores |= 8;
}

// 0x801E29F4 (68 bytes)
void CGhost::EnterAlertMode() {
    HandleCause(6, this, FADEIN_CAUSE_NAME);
}

// 0x801E2A38 (176 bytes)
void CGhost::AdvanceAlertMode(float) {
    const float visible = 0.15f;
    m_turnTarget.Set(Player(this));
    m_moveTarget.Set(0);
    if (Alpha() > visible && (m_ignores & 8))
        TurnOnCollisionWithPlayer();
    if (m_animationHasEnded)
        DoAttack();
}

// 0x801E2AE8 (4 bytes)
void CGhost::ExitAttackMode() {}

// 0x801E2AEC (144 bytes)
void CGhost::AdvanceFadeAwayMode(float) {
    if (Alpha() < 0.4f) {
        TurnOffCollisionWithPlayer(0.0f);
        if (Alpha() < 0.001f)
            SetMode(2);
    }
}

// 0x801E2B7C (148 bytes)
void CGhost::ExitFadeAwayMode() {
    ResetTargets();
    m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
}

// 0x801E2C10 (120 bytes)
void CGhost::EnterDieMode() {
    HandleCause(6, this, FADEOUT_STUNNED_CAUSE_NAME);
    TurnOffCollisionWithPlayer(0.0f);
    ResetTargets();
}

// 0x801E2C88 (68 bytes)
void CGhost::AdvanceDieMode(float) {
    if (m_animationHasEnded)
        End();
}

// 0x801E2CCC (12 bytes)
const CActorModeInfo* CWhisper::ModeTable() const {
    return m_ModeTable__8CWhisper;
}

// 0x801E2CD8 (12 bytes)
const CActorModeInfoList* CWhisper::ModeHierarchy() const {
    return &m_ModeHierarchy__8CWhisper;
}

// Retail has no separate copy of the constructor. It has no constant that could have left a trace; the PS2 build has the copy. The game runs the one that is
// expanded in the constructors of CWhisper and CSnicker.
STRIPPED_BY_LINKER CGhost::CGhost(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) { m_wasHit = 0; }
// Pure in the method table. As with the constructor, only the PS2 build has a separate copy.
STRIPPED_BY_LINKER CGhost::~CGhost() {}

// 0x801E2CE4 (48 bytes)
CWhisper::~CWhisper() {}

// Retail has no separate copy of the constructor. It has no constant that could have left a trace; the PS2 build has the copy. The game runs the one that is
// expanded in Make.
STRIPPED_BY_LINKER CWhisper::CWhisper(const char* name, const char* className, const char* geometryFileName) : CGhost(name, className, geometryFileName) {}
// Retail has no separate copy of the constructor. It has no constant that could have left a trace; the PS2 build has the copy. The game runs the one that is
// expanded in Make.
STRIPPED_BY_LINKER CSnicker::CSnicker(const char* name, const char* className, const char* geometryFileName) : CGhost(name, className, geometryFileName) { m_isLunging = 0; }

// 0x801E2D14 (100 bytes)
CActor* CWhisper::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CWhisper(name, className, geometryFileName);
}

// 0x801E2D78 (104 bytes)
int CWhisper::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__8CWhisper) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801E2DE0 (116 bytes)
void CWhisper::Update(float time) {
    if (HasReachablePlayer()) {
        MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

// 0x801E2E54 (56 bytes)
int CWhisper::DoAttack() {
    return SetMode(5);
}

// 0x801E2E8C (104 bytes)
void CWhisper::AdvanceAttackMode(float) {
    if (m_animationHasEnded || !IsAttackable(Player(this)))
        SetMode(19);
}

// 0x801E2EF4 (12 bytes)
const CActorModeInfo* CSnicker::ModeTable() const {
    return m_ModeTable__8CSnicker;
}

// 0x801E2F00 (12 bytes)
const CActorModeInfoList* CSnicker::ModeHierarchy() const {
    return &m_ModeHierarchy__8CSnicker;
}

// 0x801E2F0C (32 bytes)
void CSnicker::EnterSwoopAttack(CActor& actor) {
    static_cast<CSnicker&>(actor).EnterSwoopAttackMode();
}

// 0x801E2F2C (32 bytes)
void CSnicker::AdvanceSwoopAttack(CActor& actor, float time) {
    static_cast<CSnicker&>(actor).AdvanceSwoopAttackMode(time);
}

// 0x801E2F4C (32 bytes)
void CSnicker::ExitSwoopAttack(CActor& actor) {
    static_cast<CSnicker&>(actor).ExitSwoopAttackMode();
}

// 0x801E2F6C (48 bytes)
CSnicker::~CSnicker() {}

// 0x801E2F9C (104 bytes)
CActor* CSnicker::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CSnicker(name, className, geometryFileName);
}

// 0x801E3004 (104 bytes)
int CSnicker::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__8CSnicker) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801E306C (56 bytes)
int CSnicker::DoAttack() {
    return SetMode(20);
}

// 0x801E30A4 (64 bytes)
void CSnicker::EnterSwoopAttackMode() {
    SetTargets(Player(this));
}

// 0x801E30E4 (72 bytes)
void CSnicker::AdvanceSwoopAttackMode(float) {
    if (m_animationHasEnded)
        SetMode(5);
}

// 0x801E312C (4 bytes)
void CSnicker::ExitSwoopAttackMode() {}

// 0x801E3130 (188 bytes)
void CSnicker::EnterAttackMode() {
    StartCountdown(m_times.m_attack.Pick());
    m_isLunging = 0;
}
