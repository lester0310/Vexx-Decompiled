// Vexx (GJXP51) - Blast Bug: joins another one of its kind; the lightning between the two hurts the player
// Range: 0x801C11B0 - 0x801C27F4 (5700 bytes, 27 functions). The file name is from the PS2 build (names of static variables).
// Built with -mps-float. Owns .rodata 0x80282E28-0x80282F7C, .data 0x802A7CF0-0x802A7CF4 and .bss 0x8031EB78-0x8031EB94, so the constants must
// stay literals.
// The compiler makes the method table here. The build compares it with retail and links the retail one (link order).
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80282E28[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80282E54[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80282E70[] = "Filename not saved in release builds.";
extern const char lbl_80282E98[] = "";

extern "C" {
extern const CActorModeInfo m_ModeTable__9CBlastBug[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
extern int m_bPlayerIsInvincible__13CPlayerObject, m_AllCreaturesAreBrainDead__9CCreature;
int sym_CGeneralAi_CTarget_operator(const CGeneralAi::CTarget*);
void sym_CActor_SetAnimationMultiplier(CActor*, int, float);  // the shared class does not have the first number
bool PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(CCreature*, int animation, float blend, int flags);
void __dt__16CSimpleAnimationFv(CSimpleAnimation*, int);
CActor* FindFirstInstance__10CLightningFPC6CActor(CActor*);
void removeActor(ActorList*, CActor*) __asm__("Erase__22CActorList_9CBlastBug_FPC9CBlastBug");
void addActor(ActorList*, CActor*) __asm__("Add__22CActorList_9CBlastBug_FP9CBlastBug");
void destroyPointer(ActorRef*, int) __asm__("_._t8safe_ptr1Z6CActor");
void destroyCreature(CCreature*, int) __asm__("__dt__9CCreatureFv");
void __dt__9CCreatureFv(CCreature* self);
}

// The list of actors
struct ActorNode {
    ActorNode* next;
    ActorNode* previous;
    ActorRef actor;  // 8
};
struct ActorIterator {
    ActorNode* node;
    ActorRef& operator*() const { return node->actor; }
    ActorIterator& operator++() {
        node = node->next;
        return *this;
    }
    bool operator!=(const ActorIterator& other) const { return node != other.node; }
};
extern "C" {
int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const ActorList*);
ActorIterator begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(ActorList*, ...);
ActorIterator SetThickness__4CFogPc(ActorList*, ...);  // end
}
static inline ActorList* BlastBugs(CLevel* level) { return &static_cast<CJinxedLevel*>(level)->m_blastBugs; }

static inline int IsSet(const ActorRef& actor) {
    int isSet = 1;
    if (actor.m_target == 0)
        isSet = 0;
    return isSet;
}
static inline bool IsEmpty(const ActorRef& actor) { return actor.m_target == 0; }
static inline CCreature* CreatureOf(const ActorRef& actor) { return static_cast<CCreature*>(actor.operator->()); }
static inline CBlastBug* PartnerOf(const CBlastBug* self) { return static_cast<CBlastBug*>(self->m_partner()); }

extern "C" const CActorModeInfoList m_ModeHierarchy__9CBlastBug = {m_ModeTable__9CBlastBug, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__9CBlastBug[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031EB84).
struct StaticObject {
    StaticObject() : m_value(0) {}

    int unknown0;
    int m_value;
};
static StaticObject staticObject;

namespace {
// Squares of distances. The compiler makes the two functions that set them: 0x801C204C and 0x801C27C8. INFERRED: the names with a k.
const float LIGHTNING_DAMAGE_RADIUS_SQRD = Square(5.0f);
const float kDistanceSquared8C = Square(9.0f);  // 0x8031EB8C
const float kDistanceSquared90 = kDistanceSquared8C;  // 0x8031EB90
const float kDistanceSquared94 = Square(7.0f);  // 0x8031EB94
const float MAX_ELECTRICAL_ATTACK_RANGE_DISTANCE_SQUARED = Square(1.5f);
}  // namespace

// 0x801C11B0 (1392 bytes)
void CBlastBug::Update(float time) {
    if (fn_801CD7E8()) {
        if (m_AllCreaturesAreBrainDead__9CCreature) {
            CActor::Update(time);
            SetMode(1);
            return;
        }
        m_view.m_angle = -1.0f;
        if (IsSet(m_partner)) {
            CCreature* player = Player(this);
            bool joining = ModeNumber(this) == 8 || ModeNumber(this) == 10;
            bool partnerJoining = CreatureOf(m_partner)->ModeId() == 8 || CreatureOf(m_partner)->ModeId() == 10;
            if (joining || partnerJoining || DistanceSquared(this, &*m_partner) > kDistanceSquared90) {
                if (!joining)
                    SetMode(2);
                if (!partnerJoining)
                    CreatureOf(m_partner)->SetMode(2);
                BreakFromBuddy();
            } else {
                if (m_leads && HitStunLeft(player) == 0.0f && !m_bPlayerIsInvincible__13CPlayerObject && !IsDead(player) && ModeId() != 5
                    && CreatureOf(m_partner)->ModeId() != 5 && player->ModeId() != 130 && LightningCollidedWithPlayer()) {
                    SetMode(5);
                    CreatureOf(m_partner)->SetMode(5);
                    player->SetMode(130);
                }
                if (reinterpret_cast<CCreature*>(sym_CGeneralAi_CTarget_operator(&m_enemy)) == player && HitStunLeft(player) < 0.0001f) {
                    if (ModeNumber(this) != 7 && ModeNumber(this) != 5 && ModeNumber(this) != 15) {
                        static float nearest = Square(3.0f);
                        if (FlatDistanceSquared(this, &*m_partner) < nearest)
                            SetMode(7);
                    }
                    if (CreatureOf(m_partner)->ModeId() != 7 && CreatureOf(m_partner)->ModeId() != 5 && CreatureOf(m_partner)->ModeId() != 4
                        && CreatureOf(m_partner)->ModeId() != 15)
                        CreatureOf(m_partner)->SetMode(4);
                }
            }
        } else {
            AttemptToFormCircuit();
        }
        if (ModeId() != 5)
            MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

extern "C" const CProperty MemberProperties__9CBlastBug[] = {
    {0, 0, 0, 0},
};

static const char* ELECTRICUTE_CAUSE_NAME = "Electricute";  // INFERRED: the name

static inline bool IsPlayer(const CActor* actor) {
    bool isPlayer = true;
    if (!(actor->m_kinds & 8))
        isPlayer = false;
    return isPlayer;
}

// 0x801C1720 (324 bytes)
void CBlastBug::DetectAndTargetPlayer() {
    if (!m_AllCreaturesAreBrainDead__9CCreature) {
        if (DetectPlayer()) {
            TargetPlayer(0);
        } else {
            bool done = false;
            if (IsSet(m_partner) && PartnerOf(this)->DetectPlayer()) {
                done = true;
                TargetPlayer(0);
            }
            if (!done) {
                bool hadPlayer = false;
                if (IsSet(m_enemy.m_actor) && IsPlayer(m_enemy.m_actor.operator->()))
                    hadPlayer = true;
                if (hadPlayer)
                    m_enemy.Set(0);
            }
        }
    }
}

// 0x801C1864 (644 bytes)
void CBlastBug::AttemptToFormCircuit() {
    if (ModeNumber(this) != 8 && ModeNumber(this) != 10) {
        ActorList* others = BlastBugs(m_level);
        if (static_cast<unsigned int>(size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(others)) > 1) {
            for (ActorIterator it = begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(others),
                               end = SetThickness__4CFogPc(others); it != end; ++it) {
                CBlastBug* other = static_cast<CBlastBug*>((*it)());
                if (other && !IsDead(other) && this != other && IsEmpty(other->m_partner) && ModeNumber(other) != 8 && ModeNumber(other) != 10
                    && DistanceSquared(this, other) < kDistanceSquared94) {
                    AddAssociatesIntermediate()->m_fingered.Link(other);
                    HandleCause(6, this, ELECTRICUTE_CAUSE_NAME);
                    m_partner.Link(other);
                    other->m_partner.Link(this);
                    m_lightning.Link(FindFirstInstance__10CLightningFPC6CActor(this));
                    __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(&other->m_lightning, &m_lightning);
                    m_leads = 1;
                    other->m_leads = 0;
                    other->SetMode(4);
                    SetMode(4);
                    break;
                }
            }
        }
    }
}

// INFERRED: that every difference is written twice; retail's order of the subtractions needs that.
static inline float PlainDistanceSquared(const vector3& a, const vector3& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
}

// 0x801C1AE8 (400 bytes): is the player between the two?
int CBlastBug::LightningCollidedWithPlayer() const {
    vector3 middle = Position();
    middle += PositionOf(m_partner.operator->());
    middle *= 0.5f;
    if (PlainDistanceSquared(middle, Player(this)->Position()) > LIGHTNING_DAMAGE_RADIUS_SQRD)
        return 0;
    vector3 way = PositionOf(m_partner.operator->());
    way -= Position();
    CCollision collision;
    return FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(m_level, collision, 0, 8, Position(), way, 0.5f);
}

// 0x801C1C78 (336 bytes)
void CBlastBug::AdvanceApproachMode(float) {
    CCreature* player = Player(this);
    SetTargets(player);
    if (IgnoreThisTarget(*player) || (IsEmpty(m_partner) && (player->ModeId() == 130 || HitStunLeft(player) > 0.0f))) {
        EnterReturnOrNextBestMode();
    } else {
        m_increaseScale = 1.0f;
        if (m_countdown.m_hasExpired || (IsSet(m_partner) && FlatDistanceSquared(this, player) < MAX_ELECTRICAL_ATTACK_RANGE_DISTANCE_SQUARED))
            SetMode(7);
    }
}

// 0x801C1DC8 (280 bytes)
void CBlastBug::EnterFlankMode() {
    if (m_chargeTime < 0.0f) {
        m_chargeTime = 0.0f;
        m_chargeAnimation = 12;
        PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(this, 12, 1.0f, 1);
        if (IsSet(m_partner) && CreatureOf(m_partner)->ModeId() != 7) {
            CBlastBug* partner = PartnerOf(this);
            partner->m_chargeTime = 0.0f;
            partner->m_chargeAnimation = 13;
            PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(partner, 13, 1.0f, 1);
            partner->SetMode(7);
        }
    }
    sym_CActor_SetAnimationMultiplier(this, 1, 0.35f);
    m_increaseScale = 1.0f;
    m_moveTarget.Set(0);
}

// 0x801C1EE0 (364 bytes)
void CBlastBug::AdvanceAttackMode(float) {
    CCreature* player = Player(this);
    m_increaseScale = 1.0f;
    m_turnTarget.Set(Player(this));
    if (ModeTime() > player->unknown1288) {
        float wait = m_times.m_ignorePlayer.Pick();
        m_ignorePlayerTimeLeft = wait;
        if (IsSet(m_partner)) {
            CBlastBug* partner = PartnerOf(this);
            partner->m_ignorePlayerTimeLeft = wait;
            partner->ResetTargets();
            partner->SetMode(2);
        }
        BounceAndDamage(*player);
        SetMode(2);
    }
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80282F18[] = "Blocking on an async load for CRC=%x.\n";

// The functions from here on are inline: the compiler writes them out behind the initializer, in the order of their definitions.

// 0x801C20CC (104 bytes)
CBlastBug::~CBlastBug() {}

// The original linker removed the separate copy of the constructor, but kept its constants (0x80282F50). The game runs the copy that is expanded in Make.
inline STRIPPED_BY_LINKER CBlastBug::CBlastBug(const char* name, const char* className, const char* geometryFileName)
    : CCreature(name, className, geometryFileName), m_partner(0), m_lightning(0), m_chargeAnimation(-1), m_chargeTime(-1.0f), m_leads(0) {}

// 0x801C2134 (172 bytes)
inline CActor* CBlastBug::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CBlastBug(name, className, geometryFileName);
}

// 0x801C21E0 (72 bytes)
inline void CBlastBug::Setup() {
    CCreature::Setup();
    CAngleBetween& view = m_view;
    view.m_actor.Link(this);
    view.m_angle = -1.0f;
}

// 0x801C2228 (124 bytes)
inline void CBlastBug::HandleChangeInUpdateStatus(int isUpdated) {
    CCreature::HandleChangeInUpdateStatus(isUpdated);
    CLevel* level = m_level;
    if (!isUpdated) {
        removeActor(BlastBugs(level), this);
        if (IsSet(m_partner))
            BreakFromBuddy();
    } else {
        addActor(BlastBugs(level), this);
    }
}

// 0x801C22A4 (100 bytes)
inline void CBlastBug::End() {
    if (IsSet(m_partner))
        BreakFromBuddy();
    removeActor(BlastBugs(m_level), this);
    CActor::End();
}

// 0x801C2308 (104 bytes)
inline int CBlastBug::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__9CBlastBug) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801C2370 (12 bytes)
inline const CActorModeInfo* CBlastBug::ModeTable() const {
    return m_ModeTable__9CBlastBug;
}

// 0x801C237C (12 bytes)
inline const CActorModeInfoList* CBlastBug::ModeHierarchy() const {
    return &m_ModeHierarchy__9CBlastBug;
}

// 0x801C2388 (156 bytes)
inline int CBlastBug::IsOutsideLeashRange() const {
    if (CCreature::IsOutsideLeashRange()) {
        const ActorRef& partner = m_partner;
        if (IsSet(partner))
            return static_cast<CCreature*>(partner())->IsOutsideLeashRange(PositionOf(partner.operator->()));
        return 1;
    }
    return 0;
}

static inline void StopOverlay(CCreature* creature) {
    creature->m_overlay.Set(0);
}

// 0x801C2424 (176 bytes)
// Name INFERRED (not recovered): describes what the code does.
inline void CBlastBug::HandleEndOfAnimationOverlay() {
    if (ModeId() == 7) {
        if (m_chargeTime > 0.5f) {
            StopOverlay(this);
        } else {
            SetMode(0);
            SetMode(7);
        }
    }
}

// 0x801C24D4 (136 bytes)
inline void CBlastBug::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    if (attack != 8 && m_view.Angle() < 1.5707964f)
        damage = 0.0f;
    CCreature::HandleAttackFromPlayer(player, attack, damage);
}

// 0x801C255C (148 bytes)
inline int CBlastBug::BounceAndDamagePlayerOnCollision() const {
    int isAhead = 0;
    if (ModeNumber(this) != 8 && ModeNumber(this) != 10 && m_view.Angle() < 1.5707964f)
        isAhead = 1;
    return isAhead;
}

// 0x801C25F0 (72 bytes)
inline int CBlastBug::ShouldIgnoreObstacleHandling() const {
    int isCharging = 0;
    if (ModeId() == 7 && IsSet(m_partner))
        isCharging = 1;
    return isCharging;
}

// 0x801C2638 (140 bytes)
inline void CBlastBug::BreakFromBuddy() {
    m_lightning->End();
    CBlastBug* partner = PartnerOf(this);
    partner->m_lightning.Link(0);
    partner->m_partner.Link(0);
    m_lightning.Link(0);
    m_partner.Link(0);
}

// 0x801C26C4 (8 bytes)
inline int CBlastBug::EnterFlankOrNextBestMode() {
    return 0;
}

// 0x801C26CC (72 bytes)
inline int CBlastBug::EnterAttackOrNextBestMode() {
    int isPaired = IsSet(m_partner);
    int result = 0;
    if (!isPaired)
        result = CCreature::EnterAttackOrNextBestMode();
    return result;
}

// 0x801C2714 (120 bytes)
inline void CBlastBug::AdvanceFlankMode(float time) {
    m_increaseScale = 1.0f;
    m_chargeTime += time;
    if (m_chargeTime > 0.5f) {
        m_chargeAnimation = -1;
        m_chargeTime = -1.0f;
        SetMode(4);
    }
}

// 0x801C278C (60 bytes)
inline void CBlastBug::EnterDieMode() {
    CCreature::EnterDieMode();
    removeActor(BlastBugs(m_level), this);
}
