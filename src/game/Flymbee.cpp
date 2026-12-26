// Vexx (GJXP51) - Flymbee: attacks from behind; Flink: carries the player to its drop point
// Range: 0x801D1B88 - 0x801D3288 (5888 bytes, 41 functions). The file name is from the PS2 build.
// Built with -mps-float. Owns .rodata 0x80284884-0x80284A84 and .bss 0x8031EBDC-0x8031EBE8, so the constants must stay literals.
#include "game/creature_species.hpp"

class CGame;

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80284884[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802848B0[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802848CC[] = "Filename not saved in release builds.";
extern const char lbl_802848F4[] = "";

extern "C" {
extern const void* const __vt__8CFlymbee[];  // the method table of CFlymbee
extern const CActorModeInfo m_ModeTable__8CFlymbee[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
extern const void* const __vt__6CFlink[];  // the method table of CFlink
extern const CActorModeInfo m_ModeTable__6CFlink[];
extern const float lbl_802831A4;  // 0.5
extern CGame* _g_JinxedGame;
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
void BeginDangling__13CPlayerObjectFP6CActori(CActor* player, CActor* from, int);
void ConstantBlend__8BlendingFR7vector3RC7vector3ff(vector3& point, const vector3& center, float radius, float time);
void __dt__9CCreatureFv(CCreature* self);
}

// At the end of the constants, behind those of the functions
extern const int ApproachAnimationOverlays[3];
extern const int FlankAnimationOverlays[3];

extern "C" const CActorModeInfoList m_ModeHierarchy__8CFlymbee = {m_ModeTable__8CFlymbee, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__8CFlymbee[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__8CFlymbee[] = {
    {0, 0, 0, 0},
};

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031EBE0).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;
static float MIN_FACING_ANGLE_COSINE;  // cosine of 45 degrees

// 0x801D1B88 (644 bytes)
void CFlymbee::AdvanceApproachMode(float time) {
    const float longest = 1.0f;
    SetTargets(Player(this));
    if (m_approachTime >= 0.0f)
        m_approachTime += time;
    if (IgnoreThisTarget(*m_enemy.Actor())) {
        EnterPatrolOrNextBestMode();
        return;
    }
    m_increaseScale = 1.0f;
    if (TargetIsWithinAttackRange(1.0f)) {
        int ready = 0;
        if (m_approachTime < 0.0f || m_approachTime > longest)
            ready = 1;
        vector3 way = m_position;
        way -= Player(this)->Position();
        vector3 forward = Player(this)->ForwardInWorld();
        NormalizeFlat(way);
        const vector3& view = forward;
        if (Dot(view, way) > MIN_FACING_ANGLE_COSINE) {
            if (ready)
                SetMode(7);
        } else if (ready && x_rand2__Fii(0, 1) == 0) {
            m_chargesAgain = 1;
            SetMode(7);
        } else {
            EnterAttackOrNextBestMode();
        }
    }
}

// 0x801D1E0C (348 bytes)
void CFlymbee::AdvanceAttackMode(float) {
    int lost = 0;
    CCreature* player = Player(this);
    if (!IsAttackable(player) || !IsHeld(player))
        lost = 1;
    if (HitStunLeft(player) > 0.0f || lost) {
        m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
        if (lost)
            SetMode(1);
    }
    if (m_animationHasEnded)
        SetMode(2);
}

// 0x801D1F68 (560 bytes)
void CFlymbee::AdvanceFlankMode(float) {
    m_increaseScale = 1.0f;
    if (IgnoreThisTarget(*Player(this))) {
        EnterReturnOrNextBestMode();
    } else if (m_countdown.m_hasExpired) {
        if (m_chargesAgain) {
            m_chargesAgain = 0;
            EnterAttackOrNextBestMode();
            return;
        }
        if (m_charges <= 1) {
            vector3 way = m_position;
            way -= Player(this)->Position();
            vector3 forward = Player(this)->ForwardInWorld();
            NormalizeFlat(way);
            const vector3& view = forward;
            if (Dot(view, way) > MIN_FACING_ANGLE_COSINE) {
                SetMode(0);
                SetMode(7);
                return;
            }
        }
        if (TargetIsWithinAttackRange(1.0f))
            EnterAttackOrNextBestMode();
        else
            SetMode(4);
    } else {
        FlankTarget();
    }
}

// 0x801D2198 (492 bytes)
void CFlymbee::AdvanceEvadeMode(float) {
    CActor* target = m_enemy.Actor();
    m_increaseScale = 1.0f;
    if (!target || IgnoreThisTarget(*target)) {
        EnterReturnOrNextBestMode();
    } else if (m_countdown.m_hasExpired) {
        SetMode(4);
    } else if (HitStunLeft(target) > 0.0f && m_canTaunt) {
        EnterTauntOrNextBestMode();
    } else if (!m_isStopped && Absolute(m_position.y - target->m_position.y) < 3.25f) {
        vector3 velocity;
        vector3 backward = BackwardInWorld();
        velocity.x = backward.x * 5.0f;
        velocity.y = 5.0f;
        velocity.z = backward.z * 5.0f;
        if (!m_physics)
            AddPhysics();
        m_physics->m_velocity = velocity;
    } else {
        if (!m_physics)
            AddPhysics();
        vector3& velocity = m_physics->m_velocity;
        velocity.x = velocity.y = velocity.z = 0.0f;
        m_moveTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
        m_isStopped = 1;
    }
}

extern "C" const CActorModeInfoList m_ModeHierarchy__6CFlink = {m_ModeTable__6CFlink, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__6CFlink[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__6CFlink[] = {
    {0, 0, 0, 0},
};

static inline CActor* DropPoint(const CActor* actor) { return actor->m_associates.Get() ? actor->m_associates->m_fingered.Get() : 0; }

// 0x801D2384 (164 bytes)
void CFlink::DetectAndTargetPlayer() {
    if (ModeId() != 5 && IsAttackable(Player(this))) {
        if (DropPoint(this))
            CCreature::DetectAndTargetPlayer();
        else
            LogWarning__5CGameFPCce(_g_JinxedGame, "No specified drop-point actor for Flink. You should be using the FlinkAndDropPoint actor Group");
    }
}

// 0x801D2428 (372 bytes)
void CFlink::EnterAttackMode() {
    CCreature::EnterAttackMode();
    m_offset = Player(this)->m_position;
    m_offset -= Position();
    vector3 point = DropPoint(this)->m_position;
    point.y += Absolute(m_offset.y) + 3.0f;
    m_moveTarget.Set(point);
    m_turnTarget.Set(point);
    BeginDangling__13CPlayerObjectFP6CActori(Player(this), this, 1);
    Player(this)->RemovePublicSetting(static_cast<PublicSettingType>(0x40000));
    m_liftTime = -1.0f;
    m_speed = Motion()->m_forwardSpeed;
    m_start = m_position;
}

static inline float SquaredDistance(const vector3& a, const vector3& b) {
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return x * x + y * y + z * z;
}
static inline float Mix(float from, float to, float part) { return (to - from) * part + from; }
// The speed goes a small part of the way to the speed of the current mode.
static inline void EaseSpeed(CFlink* self) {
    const float rate = 0.1f;
    self->m_speed = Mix(self->m_speed, self->CCreature::MovingSpeed(), Square(rate));
}
static inline vector3 Minus(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }

// 0x801D259C (1144 bytes)
void CFlink::AdvanceAttackMode(float time) {
    const float longest = 1.5f;
    m_increaseScale = 1.0f;
    if (m_liftTime >= 0.0f) {
        m_liftTime += time;
        if (m_liftTime > longest) {
            ReleasePlayer();
            Player(this)->HandleMessage(this, 9, 0, 0);
        } else {
            vector3 point = m_position;
            point += m_offset;
            vector3 center = m_position;
            center.y -= 3.0f;
            ConstantBlend__8BlendingFR7vector3RC7vector3ff(point, center, 3.0f, time);
            Player(this)->SetPosition(point);
            m_offset = point;
            m_offset -= Position();
        }
    } else if (HasReachedMoveTarget(lbl_802831A4)) {
        m_liftTime = 0.0f;
        m_moveTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
        m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
    } else {
        vector3 point = m_position;
        point += m_offset;
        vector3 center = m_position;
        const float radius = 2.75f;
        const vector3& next = m_lastPosition;
        vector3 move = Minus(next, Position());
        center.y -= 3.0f;
        move *= MovingSpeed();
        move *= longest;
        center.x += move.x;
        center.z += move.z;
        ConstantBlend__8BlendingFR7vector3RC7vector3ff(point, center, radius, time);
        Player(this)->SetPosition(point);
        m_offset = point;
        m_offset -= Position();
        float left = DistanceSquared(this, DropPoint(this));
        float all = SquaredDistance(m_start, PositionOf(DropPoint(this)));
        float part = all > 0.0f ? left / all : 0.0f;
        // Retail has the start of EaseSpeed() in both branches.
        if (part < 0.15f) {
            m_increaseScale = 0.0f;
            EaseSpeed(this);
        } else {
            EaseSpeed(this);
        }
    }
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80284A20[] = "Blocking on an async load for CRC=%x.\n";

// 0x801D2A14 (92 bytes): the compiler made it in the original, for the static variables
extern "C" void fn_801D2A14(int construct, int priority) {
    if (priority == 0xFFFF && construct != 0) {
        staticObject.m_value = 0;
        float& cosine = MIN_FACING_ANGLE_COSINE;
        cosine = x_cos__Ff(0.7853982f);
    }
}

// 0x801D2A70 (72 bytes)
CActor* CFlymbee::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CFlymbee(name, className, geometryFileName);
}

// 0x801D2AB8 (8 bytes)
// Name INFERRED (not recovered): describes what the code does.
extern "C" int MovesTowardsTargetDuringAttack__8CFlymbeeCFv() {
    return 0;
}

// 0x801D2AC0 (72 bytes)
CActor* CFlink::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CFlink(name, className, geometryFileName);
}

// 0x801D2B08 (64 bytes)
int CFlymbee::ChooseApproachAnimationOverlay() {
    return ApproachAnimationOverlays[x_rand2__Fii(0, 2)];
}

// 0x801D2B48 (64 bytes)
int CFlymbee::ChooseFlankAnimationOverlay() {
    return FlankAnimationOverlays[x_rand2__Fii(0, 2)];
}

// 0x801D2B88 (12 bytes)
const CActorModeInfo* CFlymbee::ModeTable() const {
    return m_ModeTable__8CFlymbee;
}

// 0x801D2B94 (12 bytes)
const CActorModeInfoList* CFlymbee::ModeHierarchy() const {
    return &m_ModeHierarchy__8CFlymbee;
}

// 0x801D2BA0 (88 bytes)
CFlymbee::CFlymbee(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {
    m_approachTime = -1.0f;
    m_charges = 0;
    m_isStopped = 0;
    m_chargesAgain = 0;
}

// 0x801D2BF8 (48 bytes): the destructor
extern "C" void __dt__8CFlymbeeFv(CFlymbee* self) {
    SetMethodTable(self, __vt__8CFlymbee);
    __dt__9CCreatureFv(self);
}

// 0x801D2C28 (52 bytes)
void CFlymbee::Setup() {
    CCreature::Setup();
    m_collidesWithPlayer = 0;
}

// 0x801D2C5C (116 bytes)
void CFlymbee::Update(float time) {
    if (fn_801CD7E8()) {
        MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

// 0x801D2CD0 (104 bytes)
int CFlymbee::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__8CFlymbee) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D2D38 (8 bytes)
int CFlymbee::EnterFlankOrNextBestMode() {
    return 0;
}

// 0x801D2D40 (72 bytes)
int CFlymbee::EnterApproachOrNextBestMode() {
    int mode = ModeId();
    int result = 0;
    if (mode != 7)
        result = CCreature::EnterApproachOrNextBestMode();
    return result;
}

// 0x801D2D88 (4 bytes)
void CFlymbee::EnterModeAfterCollisionWithPlayer(CActor&) {}

// 0x801D2D8C (72 bytes)
int CFlymbee::SetMode(int mode) {
    if (mode != 0) {
        if (mode == 7)
            m_charges++;
        else
            m_charges = 0;
    }
    return CCreature::SetMode(mode);
}

// 0x801D2DD4 (72 bytes)
void CFlymbee::EnterApproachMode() {
    int last = m_mode.Get() ? m_mode->m_previous : 0;
    if (last == 7)
        m_approachTime = 0.0f;
    CCreature::EnterApproachMode();
}

// 0x801D2E1C (48 bytes)
void CFlymbee::ExitApproachMode() {
    m_approachTime = -1.0f;
    CCreature::ExitApproachMode();
}

// 0x801D2E4C (52 bytes)
void CFlymbee::ExitFlankMode() {
    CCreature::ExitFlankMode();
    m_chargesAgain = 0;
}

// 0x801D2E80 (40 bytes)
void CFlymbee::ExitEvadeMode() {
    m_isStopped = 0;
    CCreature::ExitEvadeMode();
}

// 0x801D2EA8 (12 bytes)
const CActorModeInfo* CFlink::ModeTable() const {
    return m_ModeTable__6CFlink;
}

// 0x801D2EB4 (12 bytes)
const CActorModeInfoList* CFlink::ModeHierarchy() const {
    return &m_ModeHierarchy__6CFlink;
}

// 0x801D2EC0 (116 bytes)
CFlink::CFlink(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {
    m_offset.Set(0.0f, 0.0f, 0.0f);
    m_start.Set(0.0f, 0.0f, 0.0f);
    m_liftTime = -1.0f;
    m_speed = 0.0f;
}

// 0x801D2F34 (48 bytes): the destructor
extern "C" void __dt__6CFlinkFv(CFlink* self) {
    SetMethodTable(self, __vt__6CFlink);
    __dt__9CCreatureFv(self);
}

// 0x801D2F64 (52 bytes)
void CFlink::Setup() {
    CCreature::Setup();
    m_collidesWithPlayer = 0;
}

// 0x801D2F98 (156 bytes)
void CFlink::Update(float time) {
    if (fn_801CD7E8()) {
        if (ModeId() != 5)
            m_increaseScale = 0.0f;
        MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

// 0x801D3034 (104 bytes)
int CFlink::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__6CFlink) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D309C (64 bytes)
int CFlink::ChooseApproachAnimationOverlay() {
    return ApproachAnimationOverlays[x_rand2__Fii(0, 2)];
}

// 0x801D30DC (52 bytes)
int CFlink::HandleMessage(CActor* from, int message, const void* first, const void* second) {
    int result;
    if (message != 8) {
        result = CActor::HandleMessage(from, message, first, second);
    } else {
        ReleasePlayer();
        result = 0;
    }
    return result;
}

// 0x801D3110 (72 bytes)
int CFlink::DetectPlayer() {
    int mode = ModeId();
    int result = 1;
    if (mode != 5)
        result = CCreature::DetectPlayer();
    return result;
}

// 0x801D3158 (68 bytes)
float CFlink::MovingSpeed() const {
    float speed;
    if (ModeId() != 5)
        speed = CCreature::MovingSpeed();
    else
        speed = m_speed;
    return speed;
}

// 0x801D319C (192 bytes)
void CFlink::ReleasePlayer() {
    SetMode(2);
    Player(this)->AddPublicSetting(static_cast<PublicSettingType>(0x40000));
    m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
}

// 0x801D325C (44 bytes)
extern "C" void fn_801D325C() {
    fn_801D2A14(1, 0xFFFF);
}

extern const int ApproachAnimationOverlays[3] = {1, 18, 19};
extern const int FlankAnimationOverlays[3] = {2, 3, 4};
