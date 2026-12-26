// Vexx (GJXP51) - The boss Mummy: jumps on the player, and rolls up into a ball that bounces
// Range: 0x801AE064 - 0x801B0C6C (11272 bytes, 84 functions). The original file is Mummy.cpp; its name and the classes are from the PS2 build.
// Built with -mps-float. Owns .rodata 0x80281198-0x8028164C, .data 0x802A7BB0-0x802A7BD8 and .bss 0x8031EAC4-0x8031EADC.
//
// The PS2 build has the functions in the order of the source file. Retail has the large ones first; the others follow in that order.
#include "game/creature_bosses.hpp"

// INFERRED: the names
class CDamageInfo {
public:
    float m_amount;   // 0
    int unknown4;
    CActor* m_actor;  // 8: who does the damage
};

class CGame;

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80281198[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802811C4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802811E0[] = "Filename not saved in release builds.";
extern const char lbl_80281208[] = "";


extern "C" {
extern const void* const __vt__Q26Bosses10CBaseMummy[];  // the method table of CBaseMummy
extern const CActorModeInfo m_ModeTable__Q26Bosses6CMummy[];
extern const CActorModeInfo m_ModeTable__Q26Bosses10CMummyBall[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
extern const float lbl_80281648;
extern const float lbl_802831A4;  // 0.5
extern const char MummyBallAtr__13ResourceNames[];  // ""
extern int m_AllCreaturesAreBrainDead__9CCreature;
extern CGame* _g_JinxedGame;
int fn_801555B4(CGame*);  // is the game paused?
int x_strcmp__FPCcT0(const char*, const char*);
float SignedDistanceToBoundary__7CRegionCFRC7vector3(const CRegion*, const vector3& position);  // negative inside
void UseGroundInfo__6CActorFi(CActor*, int);
int FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff(vector3* velocity, const vector3& way, float, float, float gravity);  // did it find one?
void FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(vector3* velocity, const vector3& way, float time, float gravity);
void fn_80244798(matrix4*, const matrix4*);  // operator*=
void __dt__13CBossCreatureFv(CBossCreature* self);       // the destructor of CBossCreature
}

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031EAD8).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

namespace Bosses {

inline void CBaseMummy::UpdateInArena(float time) {
    if (!Player(this)) return;
    if (!m_arena) {
        int count = RegionCountOf(this);
        for (int i = 0; i < count; i++) {
            CActor* region = Region__6CActorCFi(this, i);
            if (region && x_strcmp__FPCcT0("ArenaBounds", region->m_name) == 0) {
                m_arena = reinterpret_cast<CRegion*>(region);
                break;
            }
        }
    }
    TurnTowardsTarget(time);
    MoveTowardsTarget(time);
    CCreature::Update(time);
}

// INFERRED: the names of the messages
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
static const char* PLAYER_ENTERED __attribute__((aligned(8))) = "Entered";
static const char* PLAYER_EXITED = "Exited";

extern "C" const CProperty MemberProperties__Q26Bosses6CMummy[] = {
    {0, 0, 0, 0},
};

extern "C" const CActorModeInfoList m_ModeHierarchy__Q26Bosses6CMummy = {m_ModeTable__Q26Bosses6CMummy, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__Q26Bosses6CMummy[] = {
    {19, "RollUp", CMummy::EnterRollUp, CMummy::AdvanceRollUp, CMummy::ExitRollUp, 0, 0, 0},
    {20, "Unroll", CMummy::EnterUnroll, CMummy::AdvanceUnroll, CMummy::ExitUnroll, 0, 0, 0},
    {21, "SlamAttackJump", CMummy::EnterSlamAttackJump, CMummy::AdvanceSlamAttackJump, CMummy::ExitSlamAttackJump, 0, 0, 0},
    {22, "SlamAttackLand", CMummy::EnterSlamAttackLand, CMummy::AdvanceSlamAttackLand, CMummy::ExitSlamAttackLand, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

inline CMummyBall* CMummy::SpawnBall() {
    return static_cast<CMummyBall*>(SpawnActor("MummyBall", MummyBallAtr__13ResourceNames, 0, 0));
}

inline void CBaseMummy::SetupBase() {
    CCreature::Setup();
    unknown1192 = -1.0f;
    unknown944 = 1;
    AddPublicSetting(static_cast<PublicSettingType>(32));
    AddPublicSetting(static_cast<PublicSettingType>(0x80000));
}

inline void CBaseMummy::NoticePlayer(CActor* other, const char* message) {
    if (message) {
        CActor* player = Player__6CLevelCFi(m_level, 0);
        if (other != this && other == player) {
            if (x_strcmp__FPCcT0(message, PLAYER_ENTERED) == 0)
                m_playerIsInArena = 1;
            else if (x_strcmp__FPCcT0(message, PLAYER_EXITED) == 0)
                m_playerIsInArena = 0;
        }
    }
}

// 0x801AE064 (332 bytes)
void CMummy::Update(float time) {
    if (!Player(this)) return;
    if (m_AllCreaturesAreBrainDead__9CCreature) {
        if (ModeId() != 1) SetMode(1);
        return;
    }
    UpdateInArena(time);
}

// 0x801AE1B0 (272 bytes): only every second hit counts, and only while it is stunned or recovers
void CMummy::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    if (Mode(this) == 12 || (Mode(this) == 8 && m_stunCountInRow <= 1)) {
        if (!m_ignoresNextHit) {
            damage = 0.0f;
            m_skinTime = 0.0f;
            m_showsSkinFrames = 1;
        }
        m_ignoresNextHit = m_ignoresNextHit == 0;
        SetModeLocked(this, 0);
        SetMode(8);
    } else {
        damage = 0.0f;
    }
    CCreature::HandleAttackFromPlayer(player, attack, damage);
}

// 0x801AE2C0 (364 bytes)
void CMummy::HandleHey(CActor& caller, CActor* other, const char* message, float range) {
    static const char* START_FADE_IN = "StartFadeIn";
    static const char* SHADOW_SPAWNED = "ShadowSpawned";
    if (ModeId() == 16) return;
    int handled = 0;
    if (message) {
        if (x_strcmp__FPCcT0(START_FADE_IN, message) == 0) {
            m_startsFadeIn = 1;
            handled = 1;
        } else if (x_strcmp__FPCcT0(SHADOW_SPAWNED, message) == 0) {
            m_drawsShadow = 0;
            handled = 1;
        }
    }
    if (!handled) m_ball->HandleHey(caller, other, message, range);
    NoticePlayer(other, message);
    CActor::HandleHey(caller, other, message, range);
}

// 0x801AE42C (244 bytes)
void CMummy::EnterRecoverMode() {
    Clear(unknown1168);
    StartCountdown(m_times.m_recover.Pick());
    ResetTargets();
    SetModeLocked(this, 1);
}

// 0x801AE520 (496 bytes): the ball appears while the mummy disappears
void CMummy::AdvanceRollUpMode(float) {
    static const char* FADE_IN = "FadeIn";
    static const char* FADE_OUT = "FadeOut";
    m_ball->SetMode(0);
    if (m_startsFadeIn) {
        const float height = 0.35f;
        m_startsFadeIn = 0;
        RemovePublicSetting(static_cast<PublicSettingType>(0x200000));
        m_ball->SetActive(1);
        vector3 position = m_position;
        position.y += height;
        m_ball->SetPosition(position);
        ChangeAngles(m_ball).y = m_rotation.Angles().y;
        m_ball->ResetTargets();
        m_ball->HandleCause(6, m_ball, FADE_IN);
        HandleCause(6, this, FADE_OUT);
    }
    if (m_animationHasEnded) {
        SetMode(0);
        SetActive(0);
        m_ball->SetMode(5);
    }
}

// 0x801AE710 (600 bytes): moves over the player, or to the edge of the arena when the player is outside
void CMummy::AdvanceSlamAttackJumpMode(float time) {
    const float delay = 0.4f;
    if (ModeTime() > delay) {
        TurnOffCollisionWithPlayer(0.0f);
        m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
    }
    if (!m_animationHasEnded) return;
    if (m_timeOverTarget < 0.0f) {
        m_timeOverTarget = 0.0f;
        const float margin = -5.0f;
        const float distance = 5.0f;
        vector3 target = Player(this)->m_position;
        if (SignedDistanceToBoundary__7CRegionCFRC7vector3(m_arena, target) < margin) {
            target.y = m_position.y;
            SetPosition(target);
            return;
        }
        vector3 place = target;
        place -= PositionOf(reinterpret_cast<CActor*>(m_arena));
        NormalizeFlat(place);
        place *= distance;
        place += PositionOf(reinterpret_cast<CActor*>(m_arena));
        place.y = m_position.y;
        SetPosition(place);
    } else {
        m_timeOverTarget += time;
        if (m_timeOverTarget > 0.1f) SetMode(22);
    }
}

extern "C" const CActorModeInfoList m_ModeHierarchy__Q26Bosses10CMummyBall = {m_ModeTable__Q26Bosses10CMummyBall, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__Q26Bosses10CMummyBall[] = {
    {19, "Bounce", CMummyBall::EnterBounce, CMummyBall::AdvanceBounce, CMummyBall::ExitBounce, 0, 0, 0},
    {20, "LockedOn", CMummyBall::EnterLockedOn, CMummyBall::AdvanceLockedOn, CMummyBall::ExitLockedOn, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// Three values each: with full health, after the first hit, after the second hit
extern "C" const CProperty MemberProperties__Q26Bosses10CMummyBall[] = {
    {"is", 13, 1456, 0},
    {"sah1", 13, 1452, 0},
    {"sah2", 13, 1448, 0},
    {"its", 13, 1468, &lbl_80281648},
    {"tsah1", 13, 1464, &lbl_80281648},
    {"tsah2", 13, 1460, &lbl_80281648},
    {"ibat", 13, 1480, 0},
    {"irat", 13, 1492, 0},
    {"batfh", 13, 1476, 0},
    {"ratfh", 13, 1488, 0},
    {"batsh", 13, 1472, 0},
    {"ratsh", 13, 1484, 0},
    {0, 0, 0, 0},
};

inline CMummyBall::CMummyBall(const char* name, const char* className, const char* geometryFileName)
    : CBaseMummy(name, className, geometryFileName), m_mummy(0), m_shadow(0), m_ballTime(-1.0f), m_ballElapsed(0.0f), m_rollAngle(0.0f),
      m_hasHitPlayer(0), m_keepsDirection(0), m_bounces(0), m_movingSpeeds(7.5f), m_turningSpeeds(3.1415927f), m_ballTimes(8.0f),
      m_ballTimeVariations(2.0f) {}

inline int CMummyBall::HealthLevel() const {
    int level = static_cast<int>(HealthOf(m_mummy));
    level -= 1;
    level %= 3;
    return level;
}

// 0x801AE968 (288 bytes)
CActor* CMummyBall::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CMummyBall(name, className, geometryFileName);
}

// 0x801AEA88 (676 bytes)
void CMummyBall::Update(float time) {
    if (!Player(this)) return;
    if (ModeId() == 0) ResetTargets();
    UpdateInArena(time);
    if (ModeId() == 19) return;
    if (m_ballTime > 0.0f) {
        m_ballElapsed += time;
        if (m_ballElapsed > m_ballTime) {
            m_hasHitPlayer = 0;
            TransformBackIntoMummy();
        }
    }
    if (ModeId() == 0) return;
    float distance = Motion()->m_wallHeight;
    float radius = Motion()->m_stepHeight;
    vector3 direction = m_position;
    SubtractFlat(direction, m_lastPosition);
    NormalizeOnly(direction);
    if (CliffCheckSphereCast(direction, distance, 0.0f, radius, 0.1f)) {
        const float margin = -1.2f;
        if (SignedDistanceToBoundary__7CRegionCFRC7vector3(m_arena, m_position) > margin) SetMode(19);
    }
}

// INFERRED: the name
inline void RotateX(matrix4& matrix, float angle) {
    if (angle != 0.0f) {
        float sine, cosine;
        x_sincos__FfRfRf(angle, sine, cosine);
        matrix4 turn;
        turn.M[0][1] = turn.M[0][2] = turn.M[0][3] = turn.M[1][0] = turn.M[1][3] = turn.M[2][0] = turn.M[2][3] = turn.M[3][0] = turn.M[3][1] =
            turn.M[3][2] = 0.0f;
        turn.M[0][0] = turn.M[3][3] = 1.0f;
        turn.M[2][1] = -sine;
        turn.M[1][2] = sine;
        turn.M[1][1] = cosine;
        turn.M[2][2] = cosine;
        fn_80244798(&matrix, &turn);
    }
}

// 0x801AED2C (564 bytes): the ball rolls
const matrix4& CMummyBall::RenderMatrix(matrix4& matrix) const {
    if (fn_801555B4(_g_JinxedGame) == 0) {
        if (ModeId() != 0)
            m_rollAngle -= Motion() ? Motion()->m_turnSpeeds.x : 0.17453292f;
        else
            m_rollAngle = 0.0f;
        if (m_rollAngle < -6.2831855f) m_rollAngle += 6.2831855f;
        matrix4 rolled = CCreature::RenderMatrix(matrix);
        RotateX(rolled, m_rollAngle);
        matrix = rolled;
        return matrix;
    }
    return CCreature::RenderMatrix(matrix);
}

// 0x801AEF60 (404 bytes)
void CMummyBall::TransformBackIntoMummy() {
    static const char* FADE_IN = "FadeIn";
    static const char* FADE_OUT = "FadeOut";
    m_mummy->SetActive(1);
    m_mummy->SetPosition(m_position);
    m_mummy->SetMode(20);
    m_mummy->AddPublicSetting(static_cast<PublicSettingType>(0x200000));
    ChangeAngles(m_mummy).y = m_rotation.Angles().y;
    m_mummy->HandleCause(6, m_mummy, FADE_IN);
    HandleCause(6, this, FADE_OUT);
    SetMode(0);
    TurnOffCollisionWithPlayer(0.0f);
    ResetTargets();
}

// 0x801AF0F4 (236 bytes)
void CMummyBall::EnterAttackMode() {
    if (m_ballTime < 0.0f) {
        int level = HealthLevel();
        float variation = m_ballTimeVariations.m_values[level];
        m_ballTime = m_ballTimes.m_values[level] + x_frand__Fff(-variation, variation);
        m_rollAngle = 0.0f;
        TurnOnCollisionWithPlayer();
    }
    SetTargets(Player(this));
}

// 0x801AF1E0 (556 bytes)
void CMummyBall::AdvanceAttackMode(float) {
    static float nearSquared = Square(3.0f);
    if (FlatDistanceSquared(this, Player(this)) < nearSquared) {
        static float minimumCosine = x_cos__Ff(0.3926991f);
        vector3 forward = ForwardInWorld();
        vector3 way = Player(this)->m_position;
        way -= Position();
        NormalizeFlat(forward);
        NormalizeFlat(way);
        if (Dot(forward, way) > minimumCosine) SetMode(20);
    }
}

// 0x801AF40C (496 bytes)
void CMummyBall::EnterLockedOnMode() {
    vector3 target;
    if (!m_keepsDirection) {
        const vector3& player = Player(this)->Position();
        vector3 way = Player(this)->m_position;
        way -= Position();
        target.Set(way.x * 1.5f + player.x, player.y, way.z * 1.5f + player.z);
    } else {
        target = m_position;
        SubtractFlat(target, m_lastPosition);
        NormalizeOnly(target);
        target *= 100.0f;
        target += Position();
        m_keepsDirection = 0;
    }
    AimAt(this, target);
}

// 0x801AF5FC (268 bytes): near the edge of the arena it goes on
void CMummyBall::AdvanceLockedOnMode(float) {
    if (HasReachedMoveTarget(lbl_802831A4)) {
        float center = DistanceSquared(PositionOf(this), PositionOf(reinterpret_cast<CActor*>(m_arena)));
        float edge = SignedDistanceToBoundary__7CRegionCFRC7vector3(m_arena, m_position);
        if (center / (edge * edge + center) > 0.3f) {
            m_keepsDirection = 1;
            SetMode(0);
            SetMode(20);
        } else {
            SetMode(5);
        }
    }
}

// 0x801AF708 (940 bytes): jumps to where the player will be, or back into the arena
void CMummyBall::EnterBounceMode() {
    int missesPlayer = 1;
    vector3 target;
    if (m_playerIsInArena) {
        CCreature* player = Player(this);
        vector3 ahead = Velocity(player);
        ahead.x *= 0.75f;
        ahead.y = 0.0f;
        const float margin = -1.0f;
        ahead.z *= 0.75f;
        vector3 place = player->m_position;
        place.y = m_position.y;
        place += ahead;
        if (SignedDistanceToBoundary__7CRegionCFRC7vector3(m_arena, place) < margin) {
            target = place;
            missesPlayer = 0;
        } else if (SignedDistanceToBoundary__7CRegionCFRC7vector3(m_arena, player->m_position) < margin) {
            missesPlayer = 0;
            target = player->m_position;
        }
    }
    if (missesPlayer) {
        target = PositionOf(reinterpret_cast<CActor*>(m_arena));
        target += Position();
        target *= 0.5f;
    }
    target.y = PositionOf(reinterpret_cast<CActor*>(m_arena)).y;
    m_shadow->SetActive(1);
    vector3 shadow = target;
    shadow.y += 0.75f;
    m_shadow->SetPosition(shadow);
    m_turnTarget.Set(target);
    target -= Position();
    float gravity = -Gravity(this);
    gravity = gravity * GravityOf(m_level);
    vector3 launch;
    int found = FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff(&launch, target, 0.5f, 9.0f, gravity);
    float upward = launch.y;
    FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(&launch, target, 1.0f, gravity);
    if (found) launch.y = upward;
    SetVelocity(this, launch);
    const float weight = 2.6f;
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
    m_moveTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
    UseGroundInfo__6CActorFi(this, 1);
    Clear(unknown1168);
    SetGravityEffect(weight);
}

// 0x801AFAB4 (356 bytes): after three bounces it rolls again
void CMummyBall::AdvanceBounceMode(float) {
    static const char* HIT_GROUND = "hitg";
    const float delay = 0.4f;
    if (ModeTime() > delay) {
        if (!Touched(this)->m_isValid) return;
        if (Touched(this)->m_actor.Get() == Player(this)) return;
        HandleCause(6, this, HIT_GROUND);
        m_bounces++;
        if (m_hasHitPlayer) {
            m_bounces = 0;
            TransformBackIntoMummy();
        } else if (m_bounces > 2) {
            m_bounces = 0;
            SetMode(5);
        } else {
            SetMode(0);
            SetMode(19);
        }
    }
}

// String of the inline functions that wait for a resource; not used in this build.
extern "C" const char lbl_802815A8[] = "Blocking on an async load for CRC=%x.\n";

// 0x801AFC18 (40 bytes): the compiler made it in the original, for a static variable of a header
extern "C" void fn_801AFC18(int initialize, int priority) {
    if (priority != 0xFFFF)
        return;
    if (initialize == 0)
        return;
    staticObject.m_value = 0;
}

// 0x801AFC40 (88 bytes)
void CBaseMummy::Setup() {
    SetupBase();
}

// 0x801AFC98 (236 bytes)
void CBaseMummy::Update(float time) {
    UpdateInArena(time);
}

// 0x801AFD84 (4 bytes)
void CBaseMummy::DetectAndTargetPlayer() {}

// 0x801AFD88 (184 bytes)
void CBaseMummy::HandleHey(CActor& caller, CActor* other, const char* message, float range) {
    NoticePlayer(other, message);
    CActor::HandleHey(caller, other, message, range);
}

// 0x801AFE40 (4 bytes)
void CBaseMummy::EnterModeAfterCollisionWithPlayer(CActor&) {}

// 0x801AFE44 (4 bytes)
void CBaseMummy::HandleBeingHurt() {}

// 0x801AFE48 (32 bytes)
void CMummy::EnterRollUp(CActor& actor) {
    static_cast<CMummy&>(actor).EnterRollUpMode();
}

// 0x801AFE68 (32 bytes)
void CMummy::AdvanceRollUp(CActor& actor, float time) {
    static_cast<CMummy&>(actor).AdvanceRollUpMode(time);
}

// 0x801AFE88 (32 bytes)
void CMummy::ExitRollUp(CActor& actor) {
    static_cast<CMummy&>(actor).ExitRollUpMode();
}

// 0x801AFEA8 (32 bytes)
void CMummy::EnterUnroll(CActor& actor) {
    static_cast<CMummy&>(actor).EnterUnrollMode();
}

// 0x801AFEC8 (32 bytes)
void CMummy::AdvanceUnroll(CActor& actor, float time) {
    static_cast<CMummy&>(actor).AdvanceUnrollMode(time);
}

// 0x801AFEE8 (32 bytes)
void CMummy::ExitUnroll(CActor& actor) {
    static_cast<CMummy&>(actor).ExitUnrollMode();
}

// 0x801AFF08 (32 bytes)
void CMummy::EnterSlamAttackJump(CActor& actor) {
    static_cast<CMummy&>(actor).EnterSlamAttackJumpMode();
}

// 0x801AFF28 (32 bytes)
void CMummy::AdvanceSlamAttackJump(CActor& actor, float time) {
    static_cast<CMummy&>(actor).AdvanceSlamAttackJumpMode(time);
}

// 0x801AFF48 (32 bytes)
void CMummy::ExitSlamAttackJump(CActor& actor) {
    static_cast<CMummy&>(actor).ExitSlamAttackJumpMode();
}

// 0x801AFF68 (32 bytes)
void CMummy::EnterSlamAttackLand(CActor& actor) {
    static_cast<CMummy&>(actor).EnterSlamAttackLandMode();
}

// 0x801AFF88 (32 bytes)
void CMummy::AdvanceSlamAttackLand(CActor& actor, float time) {
    static_cast<CMummy&>(actor).AdvanceSlamAttackLandMode(time);
}

// 0x801AFFA8 (32 bytes)
void CMummy::ExitSlamAttackLand(CActor& actor) {
    static_cast<CMummy&>(actor).ExitSlamAttackLandMode();
}

// 0x801AFFC8 (48 bytes): the destructor
extern "C" void __dt__Q26Bosses6CMummyFv(CMummy* self) {
    SetMethodTable(self, __vt__Q26Bosses10CBaseMummy);
    __dt__13CBossCreatureFv(self);
}

// 0x801AFFF8 (104 bytes)
int CMummy::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__Q26Bosses6CMummy) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801B0060 (12 bytes)
const CActorModeInfo* CMummy::ModeTable() const {
    return m_ModeTable__Q26Bosses6CMummy;
}

// 0x801B006C (12 bytes)
const CActorModeInfoList* CMummy::ModeHierarchy() const {
    return &m_ModeHierarchy__Q26Bosses6CMummy;
}

inline CMummy::CMummy(const char* name, const char* className, const char* geometryFileName)
    : CBaseMummy(name, className, geometryFileName), m_ball(0), m_stunCountInRow(0), m_timeOverTarget(-1.0f), m_ignoresNextHit(0) {
    m_startsFadeIn = 0;
}

extern "C" const float lbl_802815D4 = -1.0f;  // of the constructor, whose separate copy the original linker removed

// 0x801B0078 (144 bytes)
CActor* CMummy::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CMummy(name, className, geometryFileName);
}

// 0x801B0108 (200 bytes): makes the ball
void CMummy::Setup() {
    SetupBase();
    m_ball = SpawnBall();
    m_ball->m_mummy = this;
    m_ball->SetMode(0);
    m_ball->SetActive(0);
    m_collidesWithPlayer = 0;
    m_alsoIgnores |= 0x60;
    ResetTargets();
}

// The actor that does the damage when it is a player, or 0. INFERRED: the name
inline CActor* PlayerThatHurts(const CDamageInfo& damage) {
    CActor* actor = damage.m_actor;
    if (actor) {
        int isPlayer = 1;
        if (!(actor->m_kinds & 8)) isPlayer = 0;
        if (isPlayer) return actor;
        return 0;
    }
    return 0;
}

// 0x801B01D0 (108 bytes): only the player can hurt it
// Name INFERRED (not recovered): describes what the code does.
void CMummy::HandleDamage(CDamageInfo& damage, int option) {
    if (!PlayerThatHurts(damage)) damage.m_amount = 0.0f;
    CCreature::HandleDamage(damage, option);
}

// 0x801B023C (8 bytes)
int CMummy::BounceAndDamagePlayerOnCollision() const {
    return 0;
}

// 0x801B0244 (140 bytes)
void CMummy::HandleDeath() {
    CCreature::HandleDeath();
    m_ball->SetActive(1);
    m_ball->SetAlpha(0.0f);
    m_ball->DoDie();
    m_ball->TurnOffCollisionWithPlayer(0.0f);
    m_ball = 0;
}

// 0x801B02D0 (188 bytes)
void CMummy::AdvanceIdleMode(float) {
    if (!IsDead(Player(this)) && m_playerIsInArena && ModeAge(this) > 2.5f) SetMode(13);
}

// 0x801B038C (108 bytes)
void CMummy::AdvanceRecoverMode(float) {
    if (m_countdown.m_hasExpired) {
        SetModeLocked(this, 0);
        SetMode(21);
    }
}

// 0x801B03F8 (68 bytes)
void CMummy::EnterTauntMode() {
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
}

// 0x801B043C (184 bytes)
void CMummy::AdvanceTauntMode(float) {
    if (m_animationHasEnded) {
        if (IsDead(Player(this))) {
            SetMode(1);
        } else {
            m_ball->m_hasHitPlayer = 0;
            SetMode(19);
        }
    }
}

// 0x801B04F4 (4 bytes)
void CMummy::ExitTauntMode() {}

// 0x801B04F8 (72 bytes)
void CMummy::EnterStunnedMode() {
    m_stunCountInRow++;
    Clear(unknown1168);
    ResetTargets();
}

// 0x801B0540 (80 bytes)
void CMummy::AdvanceStunnedMode(float) {
    if (m_animationHasEnded) {
        m_stunCountInRow = 0;
        SetMode(21);
    }
}

// 0x801B0590 (4 bytes)
void CMummy::ExitStunnedMode() {}

// 0x801B0594 (4 bytes)
void CMummy::EnterRollUpMode() {}

// 0x801B0598 (4 bytes)
void CMummy::ExitRollUpMode() {}

// 0x801B059C (4 bytes)
void CMummy::EnterUnrollMode() {}

// 0x801B05A0 (216 bytes)
void CMummy::AdvanceUnrollMode(float) {
    const float invisible = 0.025f;
    m_ball->SetMode(0);
    if (m_ball->Alpha() < invisible) {
        m_ball->SetActive(0);
        m_ball->m_ballTime = -1.0f;
        m_ball->m_ballElapsed = 0.0f;
    } else {
        m_ball->SetPosition(m_position);
    }
    if (m_animationHasEnded) {
        int mode = 12;
        if (m_ball->m_hasHitPlayer) mode = 13;
        SetMode(mode);
    }
}

// 0x801B0678 (4 bytes)
void CMummy::ExitUnrollMode() {}

// 0x801B067C (72 bytes)
void CMummy::EnterSlamAttackJumpMode() {
    ResetTargets();
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
}

// 0x801B06C4 (24 bytes)
void CMummy::ExitSlamAttackJumpMode() {
    m_drawsShadow = 1;
    m_timeOverTarget = -1.0f;
}

// 0x801B06DC (68 bytes)
void CMummy::EnterSlamAttackLandMode() {
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
}

// 0x801B0720 (156 bytes)
void CMummy::AdvanceSlamAttackLandMode(float) {
    const float delay = 0.2f;
    if (ModeTime() > delay) {
        TurnOnCollisionWithPlayer();
        ResetTargets();
    }
    if (m_animationHasEnded) SetMode(13);
}

// 0x801B07BC (4 bytes)
void CMummy::ExitSlamAttackLandMode() {}

// 0x801B07C0 (32 bytes)
void CMummyBall::EnterBounce(CActor& actor) {
    static_cast<CMummyBall&>(actor).EnterBounceMode();
}

// 0x801B07E0 (32 bytes)
void CMummyBall::AdvanceBounce(CActor& actor, float time) {
    static_cast<CMummyBall&>(actor).AdvanceBounceMode(time);
}

// 0x801B0800 (32 bytes)
void CMummyBall::ExitBounce(CActor& actor) {
    static_cast<CMummyBall&>(actor).ExitBounceMode();
}

// 0x801B0820 (32 bytes)
void CMummyBall::EnterLockedOn(CActor& actor) {
    static_cast<CMummyBall&>(actor).EnterLockedOnMode();
}

// 0x801B0840 (32 bytes)
void CMummyBall::AdvanceLockedOn(CActor& actor, float time) {
    static_cast<CMummyBall&>(actor).AdvanceLockedOnMode(time);
}

// 0x801B0860 (32 bytes)
void CMummyBall::ExitLockedOn(CActor& actor) {
    static_cast<CMummyBall&>(actor).ExitLockedOnMode();
}

// 0x801B0880 (48 bytes): the destructor
extern "C" void __dt__Q26Bosses10CMummyBallFv(CMummyBall* self) {
    SetMethodTable(self, __vt__Q26Bosses10CBaseMummy);
    __dt__13CBossCreatureFv(self);
}

// 0x801B08B0 (104 bytes)
int CMummyBall::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__Q26Bosses10CMummyBall) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801B0918 (12 bytes)
const CActorModeInfo* CMummyBall::ModeTable() const {
    return m_ModeTable__Q26Bosses10CMummyBall;
}

// 0x801B0924 (12 bytes)
const CActorModeInfoList* CMummyBall::ModeHierarchy() const {
    return &m_ModeHierarchy__Q26Bosses10CMummyBall;
}

// The constants of the constructor. The original linker removed its separate copy, but not these.
extern "C" const float lbl_80281610[] = {-1.0f, 0.0f, 7.5f, 3.1415927f, 8.0f, 2.0f};

// 0x801B0930 (144 bytes)
void CMummyBall::Begin() {
    CCreature::Begin();
    TurnOffCollisionWithPlayer(0.0f);
    m_collidesWithPlayer = 0;
    m_shadow = m_associates.Get() ? m_associates->m_fingered.Get() : 0;
    m_shadow->SetActive(0);
    m_alsoIgnores |= 0x60;
}

// 0x801B09C0 (48 bytes): nothing hurts the ball
void CMummyBall::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    damage = 0.0f;
    CCreature::HandleAttackFromPlayer(player, attack, damage);
}

// 0x801B09F0 (168 bytes)
void CMummyBall::HandleCollisionWithPlayer(CActor& player, const CCollision&) {
    if (ModeId() != 0 && !m_hasHitPlayer) {
        BounceAndDamage(player);
        m_hasHitPlayer = 1;
        if (ModeId() != 19)
            TransformBackIntoMummy();
        else
            TurnOffCollisionWithPlayer(0.0f);
    }
}

// 0x801B0A98 (16 bytes)
void CMummyBall::TurnOnCollisionWithPlayer() {
    m_alsoIgnores &= ~8;
}

// 0x801B0AA8 (16 bytes)
void CMummyBall::TurnOffCollisionWithPlayer(float) {
    m_alsoIgnores |= 8;
}

// 0x801B0AB8 (104 bytes)
float CMummyBall::TurningSpeed() const {
    return m_turningSpeeds.m_values[HealthLevel()];
}

// 0x801B0B20 (104 bytes)
float CMummyBall::MovingSpeed() const {
    return m_movingSpeeds.m_values[HealthLevel()];
}

extern "C" const float lbl_8028163C = 0.0f;  // of a function that the original linker removed

// 0x801B0B88 (4 bytes)
void CMummyBall::ExitAttackMode() {}

// 0x801B0B8C (4 bytes)
void CMummyBall::ExitLockedOnMode() {}

// 0x801B0B90 (124 bytes)
void CMummyBall::ExitBounceMode() {
    UseGroundInfo__6CActorFi(this, 0);
    SetGravityEffect(1.0f);
    if (!m_physics) AddPhysics();
    Clear(m_physics->m_velocity);
    m_shadow->SetActive(0);
}

// 0x801B0C0C (52 bytes)
void CMummyBall::AdvanceDieMode(float) {
    End();
}

extern "C" const float lbl_80281648 = 0.017453292f;  // from degrees to radians

}

// 0x801B0C40 (44 bytes)
extern "C" void fn_801B0C40() {
    Bosses::fn_801AFC18(1, 0xFFFF);
}
