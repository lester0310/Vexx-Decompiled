// Vexx (GJXP51) - Snuffle: blows the player away or sucks the player in
// Range: 0x801E0944 - 0x801E10D0 (1932 bytes, 21 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x802860F8-0x802862D4 and .bss 0x8031ECAC-0x8031ECBC, so the constants must stay literals.
// The compiler makes the method table here. The build compares it with retail and links the retail one (link order).
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802860F8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80286124[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80286140[] = "Filename not saved in release builds.";
extern const char lbl_80286168[] = "";

extern "C" {
extern const CActorModeInfo m_ModeTable__8CSnuffle[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
}

// The scales of the properties. The compiler writes them out at the end of the constants (0x802862CC and 0x802862D0).
static const float kHalfAngleFromDegrees = 0.008726646f;  // to radians
static const float kFromPercent = 0.01f;

extern "C" const CActorModeInfoList m_ModeHierarchy__8CSnuffle = {m_ModeTable__8CSnuffle, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__8CSnuffle[] = {
    {19, "Suck", CSnuffle::EnterSuck, CSnuffle::AdvanceSuck, CSnuffle::ExitSuck, 0, 0, 0},
    {20, "Blow", CSnuffle::EnterBlow, CSnuffle::AdvanceBlow, CSnuffle::ExitBlow, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__8CSnuffle[] = {
    {"sbrd", 13, 1404, 0},
    {"sbcs", 13, 1408, &kFromPercent},
    {"sbes", 13, 1412, &kFromPercent},
    {"sbfr", 13, 1416, &kFromPercent},
    {"sbdg", 13, 1424, &kHalfAngleFromDegrees},
    {"sbtm", 13, 1400, 0},
    {0, 0, 0, 0},
};

// The force rises over the first 60% of the time.
inline float RisingRateFor(float time) {
    if (time > 0.0f)
        return 1.0f / (time * 0.6f);
    return 1.0f;
}

struct RisingRate {
    float value;
    RisingRate(float time) : value(RisingRateFor(time)) {}
};

// 0x801E0944 (196 bytes)
void CSnuffle::Update(float time) {
    if (!fn_801CD7E8())
        return;
    if (Mode(this) != 16) {
        if (Mode(this) != 19 && Mode(this) != 20)
            MoveTowardsTarget(time);
        TurnTowardsTarget(time);
    }
    CCreature::Update(time);
}

// 0x801E0A08 (788 bytes)
void CSnuffle::ApplySuckBlowForce() {
    static float radiusSquared = m_radius * m_radius;
    CCreature* player = Player(this);
    vector3 toPlayer = player->m_position;
    toPlayer -= Position();
    float distanceSquared = toPlayer.LengthSquared();
    if (m_radius == 0.0f || distanceSquared <= radiusSquared) {
        if (Absolute(YawTo(player->m_position)) < m_coneAngle) {
            float force = m_nearForce;
            if (m_radius != 0.0f) {
                float farForce = m_farForce;
                float nearForce = force;
                if (farForce != nearForce) {
                    if (farForce < nearForce)
                        force = (nearForce - farForce) * ((radiusSquared - distanceSquared) / radiusSquared) + farForce;
                    else
                        force = (farForce - force) * (distanceSquared / radiusSquared) + force;
                }
            }
            static RisingRate rate(m_blowTime);
            force = minFloat(force * ModeTime() * rate.value, force);
            vector3 push = player->m_position;
            SubtractFlat(push, Position());
            NormalizeFlat(push);
            push *= m_activeForce * force;
            player->m_movement += push;
        }
    }
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80286294[] = "Blocking on an async load for CRC=%x.\n";
// The functions from here on are inline: the compiler writes them out in the order of their definitions.

// 0x801E0D1C (12 bytes)
inline const CActorModeInfo* CSnuffle::ModeTable() const {
    return m_ModeTable__8CSnuffle;
}

// 0x801E0D28 (12 bytes)
inline const CActorModeInfoList* CSnuffle::ModeHierarchy() const {
    return &m_ModeHierarchy__8CSnuffle;
}

// 0x801E0D34 (32 bytes)
inline void CSnuffle::EnterSuck(CActor& actor) {
    static_cast<CSnuffle&>(actor).EnterSuckMode();
}

// 0x801E0D54 (32 bytes)
inline void CSnuffle::AdvanceSuck(CActor& actor, float time) {
    static_cast<CSnuffle&>(actor).AdvanceSuckMode(time);
}

// 0x801E0D74 (32 bytes)
inline void CSnuffle::ExitSuck(CActor& actor) {
    static_cast<CSnuffle&>(actor).ExitSuckMode();
}

// 0x801E0D94 (32 bytes)
inline void CSnuffle::EnterBlow(CActor& actor) {
    static_cast<CSnuffle&>(actor).EnterBlowMode();
}

// 0x801E0DB4 (32 bytes)
inline void CSnuffle::AdvanceBlow(CActor& actor, float time) {
    static_cast<CSnuffle&>(actor).AdvanceBlowMode(time);
}

// 0x801E0DD4 (32 bytes)
inline void CSnuffle::ExitBlow(CActor& actor) {
    static_cast<CSnuffle&>(actor).ExitBlowMode();
}

// 0x801E0DF4 (48 bytes)
CSnuffle::~CSnuffle() {}

// The original linker removed the separate copy of the constructor, but kept its constants (0x802862BC). The game runs the copy that is expanded in Make.
inline STRIPPED_BY_LINKER CSnuffle::CSnuffle(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {
    m_radius = 0.0f;
    m_nearForce = 0.0f;
    m_farForce = 0.0f;
    m_force = 0.0f;
    m_coneAngle = 0.0f;
    m_blowTime = 0.0f;
    m_activeForce = 0.0f;
}

// 0x801E0E24 (128 bytes)
inline CActor* CSnuffle::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CSnuffle(name, className, geometryFileName);
}

// 0x801E0EA4 (104 bytes)
inline int CSnuffle::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__8CSnuffle) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801E0F0C (92 bytes)
inline int CSnuffle::BounceAndDamagePlayerOnCollision() const {
    return Mode(this) == 5 || Mode(this) == 20 || Mode(this) == 19;
}

// 0x801E0F68 (92 bytes)
inline int CSnuffle::DoAttack() {
    int mode = x_rand2__Fii(0, 1) == 0 ? 20 : 19;
    return SetMode(mode);
}

// 0x801E0FC4 (16 bytes)
inline void CSnuffle::EnterSuckMode() {
    m_activeForce = -m_force;
}

// 0x801E0FD4 (116 bytes)
inline void CSnuffle::AdvanceSuckMode(float) {
    ApplySuckBlowForce();
    if (ModeTime() >= m_blowTime)
        SetMode(1);
}

// 0x801E1048 (4 bytes)
inline void CSnuffle::ExitSuckMode() {}

// 0x801E104C (12 bytes)
inline void CSnuffle::EnterBlowMode() {
    m_activeForce = m_force;
}

// 0x801E1058 (116 bytes)
inline void CSnuffle::AdvanceBlowMode(float) {
    ApplySuckBlowForce();
    if (ModeTime() >= m_blowTime)
        SetMode(1);
}

// 0x801E10CC (4 bytes)
inline void CSnuffle::ExitBlowMode() {}
