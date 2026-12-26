// Vexx (GJXP51) - Flemblossom: flowers that shoot. The first throws in an arc, the second straight at the player
// Range: 0x801CFB68 - 0x801D0618 (2736 bytes, 24 functions). INFERRED: the file name, from the two classes.
// Built with -mps-float. Owns .rodata 0x802844A0-0x80284630, so the constants must stay literals.
// The compiler makes the method tables here. The build compares them with retail and links the retail ones (link order).
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80284430[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028445C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80284478[] = "Filename not saved in release builds.";
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802844A0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802844CC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802844E8[] = "Filename not saved in release builds.";
extern const char lbl_80284510[] = "";

extern "C" {
extern const CActorModeInfo m_ModeTable__13CFlemblossom1[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
extern const CActorModeInfo m_ModeTable__13CFlemblossom2[];
int x_strcmp__FPCcT0(const char*, const char*);
int FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff(vector3* velocity, const vector3& way, float, float, float gravity);  // did it find one?
void FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(vector3* velocity, const vector3& way, float time, float gravity);
void __dt__9CCreatureFv(CCreature* self);
}

// The scale of a property. The compiler writes it out at the end of the constants (0x8028462C).
static const float kRadiansFromDegrees = 0.017453292f;

extern "C" const CActorModeInfoList m_ModeHierarchy__13CFlemblossom1 = {m_ModeTable__13CFlemblossom1, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__13CFlemblossom1[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__13CFlemblossom1[] = {
    {0, 0, 0, 0},
};

// 0x801CFB68 (344 bytes)
void CFlemblossom1::HandleSpawnedActor(CActor& projectile) {
    CActor::HandleSpawnedActor(projectile);
    if (!x_strcmp__FPCcT0(projectile.m_name, "flemshot")) {
        float gravity = -Gravity(&projectile) * GravityOf(m_level);
        vector3 way = Player(this)->m_position;
        way -= Position();
        vector3 velocity;
        FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff(&velocity, way, 0.5f, 4.0f, gravity);
        float up = velocity.y;
        FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(&velocity, way, 0.75f, gravity);
        velocity.y = up;
        if (!projectile.m_physics)
            projectile.AddPhysics();
        projectile.m_physics->m_velocity = velocity;
    }
}

// 0x801CFCC0 (276 bytes)
int CFlemblossom1::EnterAttackOrNextBestMode() {
    if (m_enemy.Actor() && HitStunLeft(Player(this)) < 0.0001f) {
        const float height = 5.0f;
        if (Player(this)->m_position.y - m_position.y < height && TargetIsWithinAttackRange(1.0f)) {
            SetMode(5);
            return 1;
        }
    }
    return SetMode(1);
}

extern "C" const CActorModeInfoList m_ModeHierarchy__13CFlemblossom2 = {m_ModeTable__13CFlemblossom2, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__13CFlemblossom2[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// 0x801CFDD4 (244 bytes)
void CFlemblossom2::Update(float time) {
    if (fn_801CD7E8()) {
        float x = Player(this)->m_position.x;
        float z = Player(this)->m_position.z;
        if (Absolute(x_MinAngleDiff__Fff(WorldYawTo(x, z), m_startAngles.y)) < m_maximumAngle) {
            TurnTowardsTarget(time);
            m_canAttackNow = TargetIsWithinAttackRange(1.0f);
        } else {
            m_canAttackNow = 0;
        }
        CCreature::Update(time);
    }
}

extern "C" const CProperty MemberProperties__13CFlemblossom2[] = {
    {"cfb2yaw", 13, 1400, &kRadiansFromDegrees},
    {0, 0, 0, 0},
};

// 0x801CFEC8 (384 bytes)
void CFlemblossom2::HandleSpawnedActor(CActor& projectile) {
    const float speed = 15.0f;
    CActor::HandleSpawnedActor(projectile);
    projectile.SetPosition(Position());
    vector3 direction = Player(this)->m_position;
    SubtractFlat(direction, Position());
    NormalizeOnly(direction);
    projectile.SetPosition(vector3(Position().x + direction.x, Position().y + 0.75f, Position().z + direction.z));
    direction *= speed;
    SetVelocity(&projectile, direction);
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_802845E0[] = "Blocking on an async load for CRC=%x.\n";

// The functions from here on are inline: the compiler writes them out in the order of their definitions.

// 0x801D0048 (72 bytes)
inline CActor* CFlemblossom1::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CFlemblossom1(name, className, geometryFileName);
}

// 0x801D0090 (12 bytes)
inline const CActorModeInfo* CFlemblossom1::ModeTable() const {
    return m_ModeTable__13CFlemblossom1;
}

// 0x801D009C (12 bytes)
inline const CActorModeInfoList* CFlemblossom1::ModeHierarchy() const {
    return &m_ModeHierarchy__13CFlemblossom1;
}

// 0x801D00A8 (68 bytes)
inline CFlemblossom1::CFlemblossom1(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {
    m_hasFixedNudges = 1;
}

// 0x801D00EC (48 bytes)
CFlemblossom1::~CFlemblossom1() {}

// 0x801D011C (104 bytes)
inline int CFlemblossom1::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__13CFlemblossom1) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D0184 (76 bytes)
// Name INFERRED (not recovered): describes what the code does.
inline void CFlemblossom1::Update(float time) {
    if (fn_801CD7E8())
        CCreature::Update(time);
}

// 0x801D01D0 (152 bytes)
inline void CFlemblossom1::AdvanceAttackMode(float time) {
    if (HitStunLeft(Player(this)) < 0.0001f)
        CCreature::AdvanceAttackMode(time);
    else
        SetMode(1);
}

// 0x801D0268 (48 bytes)
inline void CFlemblossom1::EnterDieMode() {
    m_alsoIgnores |= 8;
    CCreature::EnterDieMode();
}

// 0x801D0298 (12 bytes)
inline const CActorModeInfo* CFlemblossom2::ModeTable() const {
    return m_ModeTable__13CFlemblossom2;
}

// 0x801D02A4 (12 bytes)
inline const CActorModeInfoList* CFlemblossom2::ModeHierarchy() const {
    return &m_ModeHierarchy__13CFlemblossom2;
}

// 0x801D02B0 (48 bytes)
CFlemblossom2::~CFlemblossom2() {}

// The original linker removed the separate copy of the constructor, but kept its constant (0x80284610). The game runs the copy that is expanded in Make.
inline STRIPPED_BY_LINKER CFlemblossom2::CFlemblossom2(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {
    m_canAttackNow = 0;
    m_maximumAngle = 0.0f;
    m_hasFixedNudges = 1;
}

// 0x801D02E0 (120 bytes)
inline CActor* CFlemblossom2::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CFlemblossom2(name, className, geometryFileName);
}

// 0x801D0358 (64 bytes)
inline void CFlemblossom2::Setup() {
    CCreature::Setup();
    m_maximumAngle *= 0.5f;
}

// 0x801D0398 (104 bytes)
inline int CFlemblossom2::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__13CFlemblossom2) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D0400 (136 bytes)
inline int CFlemblossom2::DoAttack() {
    if (HitStunLeft(Player(this)) < 0.0001f)
        return SetMode(5);
    return SetMode(1);
}

// 0x801D0488 (176 bytes)
inline void CFlemblossom2::AdvanceAttackMode(float time) {
    if (HitStunLeft(Player(this)) > 0.0001f) {
        SetMode(1);
        return;
    }
    if (m_canAttackNow == 0 && m_animationHasEnded)
        SetMode(1);
    else
        CCreature::AdvanceAttackMode(time);
}

// 0x801D0538 (100 bytes)
inline int CFlemblossom2::EnterAlertOrNextBestMode() {
    int result = EnterAttackOrNextBestMode();
    if (!result)
        result = SetMode(1);
    return result;
}

// 0x801D059C (76 bytes)
inline int CFlemblossom2::EnterAttackOrNextBestMode() {
    int result;
    if (m_canAttackNow == 0)
        result = 0;
    else
        result = DoAttack();
    return result;
}

// 0x801D05E8 (48 bytes)
inline void CFlemblossom2::EnterDieMode() {
    m_alsoIgnores |= 8;
    CCreature::EnterDieMode();
}
