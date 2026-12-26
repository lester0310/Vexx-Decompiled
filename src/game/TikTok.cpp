// Vexx (GJXP51) - TikTok: runs to the player, ignites and attacks
// Range: 0x801E10D0 - 0x801E17C4 (1780 bytes, 23 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x802862D4-0x802863F4, so the constants must stay literals.
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802862D4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80286300[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028631C[] = "Filename not saved in release builds.";
extern const char lbl_80286344[] = "";

extern "C" {
extern const void* const __vt__7CTikTok[];  // the method table of CTikTok
extern const CActorModeInfo m_ModeTable__7CTikTok[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
void __dt__9CCreatureFv(CCreature* self);
}

extern "C" const CActorModeInfoList m_ModeHierarchy__7CTikTok = {m_ModeTable__7CTikTok, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__7CTikTok[] = {
    {19, "Ignite", CTikTok::EnterIgnite, CTikTok::AdvanceIgnite, CTikTok::ExitIgnite, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// An object with a constructor that every file of the creatures and the mini games has. INFERRED: everything but the 0 in its second word (lbl_8031ECC0).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

// 0x801E10D0 (256 bytes)
void CTikTok::Update(float time) {
    if (!fn_801CD7E8())
        return;
    if (Mode(this) != 5) {
        float scale = Mode(this) == 12 || Mode(this) == 8 || Mode(this) == 10 ? 1.0f : 0.0f;
        m_nudgeScale = scale;
        m_nudgeScaleRate = scale;
        m_increaseScale = 0.0f;
    }
    MoveTowardsTarget(time);
    TurnTowardsTarget(time);
    CCreature::Update(time);
}

extern "C" const CProperty MemberProperties__7CTikTok[] = {
    {0, 0, 0, 0},
};

// 0x801E11D0 (312 bytes)
void CTikTok::HandleCollisionWithPlayer(CActor& player, const CCollision&) {
    if (Attacker(player).m_bounceKind == 2) {
        m_isDying = 1;
        SetHealth__6CActorFfii(this, 1, 1, 0.0f);
    } else if (ModeId() == 5 && ((player.m_settings ^ 0x2000) & 0x2000) != 0) {
        if (!IgnoreThisTarget(player)) {
            BounceThisAndPlayer(player);
            ApplyTouchDamageToPlayer(player, 7);
            m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
            SetMode(12);
        }
    }
}

// 0x801E1308 (168 bytes)
void CTikTok::HandleBeingHurt() {
    if (Mode(this) == 12)
        EnterStunnedOrNextBestMode();
    else if (Mode(this) != 5 && Mode(this) != 19)
        SetMode(19);
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_802863B8[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_802863E0[] = {-1.0f, 0.0f};  // of the constructor, whose separate copy the original linker removed

// 0x801E13B0 (40 bytes): the compiler made it in the original, for a static variable of a header
extern "C" void fn_801E13B0(int initialize, int priority) {
    if (priority != 0xFFFF)
        return;
    if (initialize == 0)
        return;
    staticObject.m_value = 0;
}

// 0x801E13D8 (12 bytes)
const CActorModeInfo* CTikTok::ModeTable() const {
    return m_ModeTable__7CTikTok;
}

// 0x801E13E4 (12 bytes)
const CActorModeInfoList* CTikTok::ModeHierarchy() const {
    return &m_ModeHierarchy__7CTikTok;
}

// 0x801E13F0 (32 bytes)
void CTikTok::EnterIgnite(CActor& actor) {
    static_cast<CTikTok&>(actor).EnterIgniteMode();
}

// 0x801E1410 (32 bytes)
void CTikTok::AdvanceIgnite(CActor& actor, float time) {
    static_cast<CTikTok&>(actor).AdvanceIgniteMode(time);
}

// 0x801E1430 (32 bytes)
void CTikTok::ExitIgnite(CActor& actor) {
    static_cast<CTikTok&>(actor).ExitIgniteMode();
}

// 0x801E1450 (48 bytes): the destructor
extern "C" void __dt__7CTikTokFv(CTikTok* self) {
    SetMethodTable(self, __vt__7CTikTok);
    __dt__9CCreatureFv(self);
}

inline CTikTok::CTikTok(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {
    unknown1192 = -1.0f;
    m_nudgeScale = 0.0f;
    unknown944 = 1;
    m_nudgeScaleRate = 0.0f;
}

// 0x801E1480 (128 bytes)
CActor* CTikTok::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CTikTok(name, className, geometryFileName);
}

// 0x801E1500 (104 bytes)
int CTikTok::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__7CTikTok) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801E1568 (116 bytes)
// A mistake of the original, in the PS2 build too: outside mode 18 the function calls itself without an end. Probably
// CCreature::EnterApproachOrNextBestMode was meant.
int CTikTok::EnterApproachOrNextBestMode() {
    if (ModeId() == 18)
        return SetMode(19);
    return EnterApproachOrNextBestMode();
}

// 0x801E15DC (72 bytes)
void CTikTok::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    if (ModeId() != 12)
        damage = 0.0f;
    CCreature::HandleAttackFromPlayer(player, attack, damage);
}

// 0x801E1624 (72 bytes)
int CTikTok::IgnoresTargetOutsideLeashRange(const CActor& target) const {
    if (ModeId() != 5)
        return CCreature::IgnoresTargetOutsideLeashRange(target);
    return 0;
}

// 0x801E166C (32 bytes)
void CTikTok::EnterIgniteMode() {
    ResetTargets();
}

// 0x801E168C (72 bytes)
void CTikTok::AdvanceIgniteMode(float) {
    if (m_animationHasEnded)
        SetMode(5);
}

// 0x801E16D4 (4 bytes)
void CTikTok::ExitIgniteMode() {}

// 0x801E16D8 (56 bytes)
int CTikTok::EnterAlertOrNextBestMode() {
    return SetMode(19);
}

// 0x801E1710 (32 bytes)
void CTikTok::ExitAttackMode() {
    EndFollowingParticles();
}

// 0x801E1730 (52 bytes)
void CTikTok::EnterRecoverMode() {
    CCreature::EnterRecoverMode();
    ResetTargets();
}

// 0x801E1764 (52 bytes)
void CTikTok::ExitRecoverMode() {
    CCreature::ExitRecoverMode();
    ResetTargets();
}

// 0x801E1798 (44 bytes)
extern "C" void fn_801E1798() {
    fn_801E13B0(1, 0xFFFF);
}
