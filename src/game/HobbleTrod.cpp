// Vexx (GJXP51) - Hobble Trod: holds on to the player with lightning, and backs away from it
// Range: 0x801D4A14 - 0x801D59EC (4056 bytes, 19 functions). The file name is from the PS2 build (names of static variables).
// Built with -mps-float. Owns .rodata 0x80284D28-0x80284E6C, .data 0x802A7DD0-0x802A7DD8 and .bss 0x8031EBE8-0x8031EC14, so the constants must
// stay literals.
#include "game/creature_species.hpp"
#include "game/collision_record.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80284D28[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80284D54[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80284D70[] = "Filename not saved in release builds.";
extern const char lbl_80284D98[] = "";

extern "C" {
extern const void* const __vt__11CHobbleTrod[];  // the method table of CHobbleTrod
extern const CActorModeInfo m_ModeTable__11CHobbleTrod[];
int IsOnWaterSurface__13CPlayerObjectCFv(const CActor*);
CActor* FindFirstInstance__10CLightningFPC6CActor(CActor*);
void destroyPointer(ActorRef*, int) __asm__("_._t8safe_ptr1Z6CActor");
void destroyCreature(CCreature*, int) __asm__("__dt__9CCreatureFv");
void __dt__9CCreatureFv(CCreature* self);
}

static const char* DETACH_CAUSE_NAME = "DetachFromPlayer";  // INFERRED: the name

extern "C" const CActorModeInfo m_ModeTable__11CHobbleTrod[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

static const char* ATTACH_CAUSE_NAME = "AttachToPlayer";  // INFERRED: the name

static inline int IsSet(const ActorRef& actor) {
    int isSet = 1;
    if (actor.m_target == 0)
        isSet = 0;
    return isSet;
}
static inline bool IsEmpty(const ActorRef& actor) { return actor.m_target == 0; }

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031EBFC).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;
extern "C" {
// Squares of distances: 4, 3, 4, 5 and 10. fn_801D5494 sets them.
float lbl_8031EC00, DISTANCE_SQRD_TO_EVADE__24_unnamed_HobbleTrod_cpp_, MIN_SAFE_DISTANCE_SQRD__24_unnamed_HobbleTrod_cpp_, DISTANCE_SQRD_TO_APPROACH__24_unnamed_HobbleTrod_cpp_, lbl_8031EC10;
}

// 0x801D4A14 (1044 bytes): holds on to the player when it is near enough, and lets go when the two get apart
void CHobbleTrod::Update(float time) {
    if (!fn_801CD7E8())
        return;
    if (!m_waits)
        m_ignorePlayerTimeLeft = 0.0f;
    CCreature* player = Player(this);
    if (IsEmpty(m_lightning)) {
        if (IsOnWaterSurface__13CPlayerObjectCFv(player) || !IsAttackable(player)) {
            if (ModeId() != 1)
                SetMode(1);
        } else if (!IsDead(player) && ModeId() != 9 && !(m_ignorePlayerTimeLeft > 0.0f) && DistanceSquared(this, player) < m_scale.x * lbl_8031EC00) {
            HandleCause(6, this, ATTACH_CAUSE_NAME);
            player->HandleMessage(this, 5, 0, 0);
            m_lightning.Link(FindFirstInstance__10CLightningFPC6CActor(this));
            SetMode(1);
            m_waits = 0;
            m_holdTime = 0.0f;
        }
    } else if (player->ModeId() != 41) {
        if (!IsAttackable(player) || IsOnWaterSurface__13CPlayerObjectCFv(player) || IsDead(player) || DistanceSquared(this, player) > lbl_8031EC10) {
            BreakHoldOnPlayer();
        } else {
            m_holdTime += time;
            if (m_holdTime > 1.0f) {
                vector3 way = player->Position();
                way -= Position();
                vector3 from = Position();
                from.y += 0.5f;
                CCollision collision;
                if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(m_level, collision, this, 2, from, way, 0.0f))
                    BreakHoldOnPlayer();
            }
        }
    }
    MoveTowardsTarget(time);
    TurnTowardsTarget(time);
    CCreature::Update(time);
    if (IsSet(m_lightning))
        AddPublicSetting(static_cast<PublicSettingType>(0x80000));
}

extern "C" const CProperty MemberProperties__11CHobbleTrod[] = {
    {0, 0, 0, 0},
};

// 0x801D4E28 (176 bytes)
int CHobbleTrod::CheckForBackToCliff() const {
    const float depth = 0.2f;
    static float distance = Motion()->m_wallHeight;
    static float height = Motion()->m_stepHeight;
    vector3 back = BackwardInWorld();
    return CliffCheckSphereCast(back, distance, depth, height, 0.0f);
}

// 0x801D4ED8 (356 bytes)
void CHobbleTrod::AdvanceIdleMode(float) {
    CCreature* player = Player(this);
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(player);
    m_moveTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
    if (!IgnoreThisTarget(*Player(this)) && !IsDead(player) && (m_lightning.m_target || !IsOutsideLeashRange(player->Position()))) {
        float square = FlatDistanceSquared(this, player);
        if (square > DISTANCE_SQRD_TO_APPROACH__24_unnamed_HobbleTrod_cpp_) {
            SetMode(4);
        } else if (square < DISTANCE_SQRD_TO_EVADE__24_unnamed_HobbleTrod_cpp_) {
            m_isAtCliff = CheckForBackToCliff();
            if (!m_isAtCliff)
                SetMode(6);
        }
    }
}

static inline vector3 Normalized(const vector3& v) {
    float square = v.LengthSquared();
    if (square >= 1e-25f) {
        float scale = x_1oversqrt__Ff(square);
        return vector3(v.x * scale, v.y * scale, v.z * scale);
    }
    return vector3(1.0f, 0.0f, 0.0f);
}

// 0x801D503C (780 bytes): backs away from the player
void CHobbleTrod::AdvanceEvadeMode(float) {
    if (m_isAtCliff || FlatDistanceSquared(this, Player(this)) > MIN_SAFE_DISTANCE_SQRD__24_unnamed_HobbleTrod_cpp_) {
        if (m_animationHasEnded)
            SetMode(1);
    } else if (m_animationHasEnded) {
        SetMode(0);
        SetMode(6);
    } else {
        m_isAtCliff = CheckForBackToCliff();
        if (!m_isAtCliff) {
            m_increaseScale = 1.0f;
            float nearest = DISTANCE_SQRD_TO_EVADE__24_unnamed_HobbleTrod_cpp_;
            if (DistanceSquared(this, Player(this)) < Square(nearest)) {
                vector3 away = Position();
                away -= Player(this)->Position();
                vector3 direction = Normalized(away);
                if (Dot(Velocity(this), away) < 1.0f) {
                    if (!m_physics)
                        AddPhysics();
                    m_physics->m_velocity += Times(away, 1.0f - Dot(m_physics->m_velocity, away));
                }
                m_moveTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
            }
        }
    }
}

// 0x801D5348 (332 bytes)
void CHobbleTrod::AdvanceApproachMode(float) {
    if (!m_animationHasEnded)
        return;
    int mode = 4;
    if (!m_lightning.m_target && IsOutsideLeashRange(Player(this)->Position()) && IgnoresTargetOutsideLeashRange(*Player(this))) {
        mode = 1;
    } else {
        m_increaseScale = 1.0f;
        if (m_isAtCliff || FlatDistanceSquared(this, Player(this)) < MIN_SAFE_DISTANCE_SQRD__24_unnamed_HobbleTrod_cpp_)
            mode = 1;
    }
    if (mode == 4)
        SetMode(0);
    SetMode(mode);
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80284E18[] = "Blocking on an async load for CRC=%x.\n";

// 0x801D5494 (128 bytes): the compiler made it in the original, for the static variables
extern "C" void fn_801D5494(int initialize, unsigned short priority) {
    if (priority != 0xFFFF || !initialize)
        return;
    staticObject.m_value = 0;
    lbl_8031EC00 = Square(4.0f);
    DISTANCE_SQRD_TO_EVADE__24_unnamed_HobbleTrod_cpp_ = Square(3.0f);
    MIN_SAFE_DISTANCE_SQRD__24_unnamed_HobbleTrod_cpp_ = Square(4.0f);
    DISTANCE_SQRD_TO_APPROACH__24_unnamed_HobbleTrod_cpp_ = Square(5.0f);
    lbl_8031EC10 = Square(10.0f);
}

// 0x801D5514 (12 bytes)
const CActorModeInfo* CHobbleTrod::ModeTable() const {
    return m_ModeTable__11CHobbleTrod;
}

extern const float lbl_80284E50 = -1.0f;  // of the constructor, whose separate copy the original linker removed

// 0x801D5520 (80 bytes): the destructor
extern "C" void __dt__11CHobbleTrodFv(CHobbleTrod* self, int flags) {
    SetMethodTable(self, __vt__11CHobbleTrod);
    destroyPointer(&self->m_lightning, 2);
    destroyCreature(self, flags);
}

// 0x801D5570 (104 bytes)
int CHobbleTrod::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__11CHobbleTrod) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

inline CHobbleTrod::CHobbleTrod(const char* name, const char* className, const char* geometryFileName)
    : CCreature(name, className, geometryFileName), m_lightning(0) {
    m_isAtCliff = 0;
    m_waits = 0;
    m_holdTime = -1.0f;
}

// 0x801D55D8 (128 bytes)
CActor* CHobbleTrod::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CHobbleTrod(name, className, geometryFileName);
}

// 0x801D5658 (4 bytes)
void CHobbleTrod::DetectAndTargetPlayer() {}

// 0x801D565C (272 bytes)
int CHobbleTrod::HandleMessage(CActor* from, int message, const void* first, const void* second) {
    int handled;
    if (message != 6) {
        handled = CActor::HandleMessage(from, message, first, second);
    } else {
        m_lightning->End();
        m_lightning.Link(0);
        SetMode(9);
        CCreature* player = Player(this);
        float scale = player->m_nudgeScale;
        player->m_nudgeScale = scale * 0.25f;
        BounceThisAndPlayer(*Player(this));
        player->m_nudgeScale = scale;
        m_holdTime = -1.0f;
        RemovePublicSetting(static_cast<PublicSettingType>(0x80000));
        HandleCause(6, this, DETACH_CAUSE_NAME);
        handled = 0;
    }
    return handled;
}

// 0x801D576C (232 bytes)
void CHobbleTrod::BreakHoldOnPlayer() {
    Player(this)->HandleMessage(this, 7, 0, 0);
    m_lightning->End();
    m_lightning.Link(0);
    SetMode(1);
    m_holdTime = -1.0f;
    RemovePublicSetting(static_cast<PublicSettingType>(0x80000));
    HandleCause(6, this, DETACH_CAUSE_NAME);
}

// 0x801D5854 (100 bytes)
void CHobbleTrod::HandleDeath() {
    Player(this)->HandleMessage(this, 7, 0, 0);
    CCreature::HandleDeath();
}

// 0x801D58B8 (32 bytes)
void CHobbleTrod::EnterIdleMode() {
    ResetTargets();
}

// 0x801D58D8 (4 bytes)
void CHobbleTrod::EnterEvadeMode() {}

// 0x801D58DC (72 bytes)
void CHobbleTrod::EnterApproachMode() {
    SetTargets(Player(this));
    m_isAtCliff = 0;
}

// 0x801D5924 (156 bytes)
void CHobbleTrod::ExitStunFarMode() {
    CCreature::ExitStunFarMode();
    m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
    m_waits = 1;
}

// 0x801D59C0 (44 bytes)
extern "C" void fn_801D59C0() {
    fn_801D5494(1, 0xFFFF);
}
