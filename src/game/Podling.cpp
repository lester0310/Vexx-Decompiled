// Vexx (GJXP51) - Podling: attacks only what it looks at, and evades
// Range: 0x801D7064 - 0x801D774C (1768 bytes, 22 functions). The file name is from the PS2 build.
// Built with -mps-float. Owns .rodata 0x80285184-0x802852A4, so the constants must stay literals.
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80285184[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802851B0[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802851CC[] = "Filename not saved in release builds.";
extern const char lbl_802851F4[] = "";

extern "C" {
extern const void* const __vt__8CPodling[];  // the method table of CPodling
extern const CActorModeInfo m_ModeTable__8CPodling[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
extern int m_AllCreaturesAreBrainDead__9CCreature;
extern int lbl_8031EC30;
int sym_CGeneralAi_CTarget_operator(const CGeneralAi::CTarget*);
void __dt__9CCreatureFv(CCreature* self);
}

// At the end of the constants, behind those of the functions
extern const int EvadeAnimationOverlays[1];
extern const int FlankAnimationOverlays[1];

extern "C" const CActorModeInfoList m_ModeHierarchy__8CPodling = {m_ModeTable__8CPodling, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__8CPodling[] = {
    {19, "StunRecover", CPodling::EnterStunRecover, CPodling::AdvanceStunRecover, CPodling::ExitStunRecover, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__8CPodling[] = {
    {0, 0, 0, 0},
};

static inline int IsSet(const ActorRef& actor) {
    int isSet = 1;
    if (actor.m_target == 0)
        isSet = 0;
    return isSet;
}
static inline bool IsPlayer(const CActor* actor) {
    bool isPlayer = true;
    if (!(actor->m_kinds & 8))
        isPlayer = false;
    return isPlayer;
}
static inline bool HasTarget(const CGeneralAi::CTarget& target) {
    int found = sym_CGeneralAi_CTarget_operator(&target);
    bool has = true;
    if (!found)
        has = false;
    return has;
}

// 0x801D7064 (268 bytes)
int CPodling::TargetIsWithinAttackRange(float factor) const {
    if (HasTarget(m_enemy)) {
        const ActorRef& actor = m_enemy.m_actor;
        bool isPlayer = false;
        if (IsSet(actor) && IsPlayer(actor.operator->()))
            isPlayer = true;
        if (isPlayer) {
            if (Absolute(fn_800D5650(*m_enemy.Actor())) >= 0.34906584f)
                return 0;
        }
    }
    return CCreature::TargetIsWithinAttackRange(factor);
}

// 0x801D7170 (244 bytes)
void CPodling::AdvanceApproachMode(float time) {
    CActor* prey = m_enemy.Actor();
    if (!prey || ModeTime() < 2.0f || IgnoreThisTarget(*prey) || FlatDistanceSquared(this, prey) > 1.0f)
        CCreature::AdvanceApproachMode(time);
    else
        EnterEvadeOrNextBestMode();
}

// 0x801D7264 (176 bytes)
int CPodling::EnterRecoverOrNextBestMode() {
    int changed = 0;
    if (ModeNumber(this) != 19) {
        if (ModeNumber(this) == 8 || ModeNumber(this) == 9 || ModeNumber(this) == 10)
            changed = SetMode(19);
        else
            changed = CCreature::EnterRecoverOrNextBestMode();
    }
    return changed;
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80285270[] = "Blocking on an async load for CRC=%x.\n";

// 0x801D7314 (40 bytes): the compiler made it in the original, for a static variable of a header
extern "C" void fn_801D7314(int initialize, int priority) {
    if (priority != 0xFFFF)
        return;
    if (initialize == 0)
        return;
    lbl_8031EC30 = 0;
}

// 0x801D733C (72 bytes)
CActor* CPodling::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CPodling(name, className, geometryFileName);
}

// 0x801D7384 (12 bytes)
const CActorModeInfo* CPodling::ModeTable() const {
    return m_ModeTable__8CPodling;
}

// 0x801D7390 (12 bytes)
const CActorModeInfoList* CPodling::ModeHierarchy() const {
    return &m_ModeHierarchy__8CPodling;
}

// 0x801D739C (32 bytes)
void CPodling::EnterStunRecover(CActor& actor) {
    static_cast<CPodling&>(actor).EnterStunRecoverMode();
}

// 0x801D73BC (32 bytes)
void CPodling::AdvanceStunRecover(CActor& actor, float time) {
    static_cast<CPodling&>(actor).AdvanceStunRecoverMode(time);
}

// 0x801D73DC (32 bytes)
void CPodling::ExitStunRecover(CActor& actor) {
    static_cast<CPodling&>(actor).ExitStunRecoverMode();
}

// 0x801D73FC (60 bytes)
CPodling::CPodling(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {}

// 0x801D7438 (48 bytes): the destructor
extern "C" void __dt__8CPodlingFv(CPodling* self) {
    SetMethodTable(self, __vt__8CPodling);
    __dt__9CCreatureFv(self);
}

// 0x801D7468 (64 bytes)
int CPodling::ChooseFlankAnimationOverlay() {
    return FlankAnimationOverlays[x_rand2__Fii(0, 0)];
}

// 0x801D74A8 (64 bytes)
int CPodling::ChooseEvadeAnimationOverlay() {
    return EvadeAnimationOverlays[x_rand2__Fii(0, 0)];
}

// A bit of the property "cf". INFERRED: the name
static inline bool MovesOnlyWhenSet(const CCreature* creature) {
    bool isSet = true;
    if (!(creature->m_creatureSettings & 0x40))
        isSet = false;
    return isSet;
}

// 0x801D74E8 (236 bytes)
void CPodling::Update(float time) {
    if (m_AllCreaturesAreBrainDead__9CCreature != 0) {
        SetMode(1);
        CActor::Update(time);
    } else if (fn_801CD7E8()) {
        if (MovesOnlyWhenSet(this))
            MoveTowardsTarget(time);
        if (ModeId() != 5)
            TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

// 0x801D75D4 (104 bytes)
int CPodling::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__8CPodling) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D763C (144 bytes)
void CPodling::EnterModeAfterCollisionWithPlayer(CActor& player) {
    if (ModeId() == 5 && HitStunLeft(&player) > 0.0f)
        SetMode(13);
    else
        CCreature::EnterModeAfterCollisionWithPlayer(player);
}

// 0x801D76CC (8 bytes)
int CPodling::BounceAndDamagePlayerOnCollision() const {
    return 0;
}

// 0x801D76D4 (4 bytes)
void CPodling::EnterStunRecoverMode() {}

// 0x801D76D8 (68 bytes)
void CPodling::AdvanceStunRecoverMode(float) {
    if (m_animationHasEnded)
        EnterIdleOrNextBestMode();
}

// 0x801D771C (4 bytes)
void CPodling::ExitStunRecoverMode() {}

// 0x801D7720 (44 bytes)
extern "C" void fn_801D7720() {
    fn_801D7314(1, 0xFFFF);
}

extern const int EvadeAnimationOverlays[1] = {5};
extern const int FlankAnimationOverlays[1] = {5};
