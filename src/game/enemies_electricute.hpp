#ifndef GAME_ENEMIES_ELECTRICUTE_HPP
#define GAME_ENEMIES_ELECTRICUTE_HPP
// Shared by the units of an enemy that hides in the ground, the Electricute and a jumping enemy (0x801C0B5C - 0x801C3378).
//
// INFERRED: the names of the types and fields come from what the code does with them. "Electricute" is the name of the particles that the
// second enemy starts.
#include "game/enemies_flymbee.hpp"

struct PointerRange { int words[3]; };      // unused, begin, end
struct WordList { int words[6]; };

// Hides in the ground and comes out again.
struct Burrower : Creature {
    char pad1400[88];
    float hiddenTime;               // 1488
    WordList followers;             // 1492
    char pad1516[32];
    int lowered;                    // 1548
    PointerRange places;            // 1552
    char pad1564[4];
    int placesEnd;                  // 1568
    char pad1572[4];
    ActorPtr actor1576;             // 1576
    int word1588;                   // 1588
    int word1592;                   // 1592
    int word1596;                   // 1596
    int word1600;                   // 1600
    int word1604;                   // 1604
};

struct Lightning;

// Joins another one of its kind; the two attack the player together.
struct Electricute : Creature {
    PlayerAngle view;               // 1400
    ActorPtr partner;               // 1416
    ActorPtr lightning;             // 1428: between the two
    int chargeAnimation;            // 1440
    float chargeTime;               // 1444: negative when it does not count
    int leads;                      // 1448: this one started the pair
};

// The table pointer as a plain field, for the functions that set it.
struct ElectricuteTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[788];
    PlayerAngle view;
    ActorPtr partner, lightning;
    int chargeAnimation;
    float chargeTime;
    int leads;
    int word1452;
};
struct JumperTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[788];
};

struct ActorNode {
    ActorNode* next;
    ActorNode* previous;
    ActorPtr actor;                 // 8
};
struct ActorIterator {
    ActorNode* node;
    ActorPtr& operator*() const { return node->actor; }
    ActorIterator& operator++() { node = node->next; return *this; }
    bool operator!=(const ActorIterator& other) const { return node != other.node; }
};
struct AssociatedActors { int words[9]; ActorPtr last; };
struct Collision { int words[26]; };
struct PlayerTimes {
    char pad0[1288];
    float time1288;                 // 1288
};

extern "C" {
extern const int __vt__9CBlastBug[], __vt__14CBoulderDasher[];
extern char m_ModeHierarchy__9CBlastBug[], m_ModeTable__9CBlastBug[], m_ModeHierarchy__14CBoulderDasher[], m_ModeTable__14CBoulderDasher[];
extern const Property MemberProperties__9CBlastBug, MemberProperties__14CBoulderDasher;
extern int m_bPlayerIsInvincible__13CPlayerObject, m_AllCreaturesAreBrainDead__9CCreature;
extern void* LIGHTNING_CAUSE_NAME_1274;
extern int lbl_8031EB84;
extern const float LIGHTNING_DAMAGE_RADIUS_SQRD__22_unnamed_BlastBug_cpp_, LIGHTNING_PLAYER_DAMAGE_RADIUS_SQRD__22_unnamed_BlastBug_cpp_, lbl_8031EB90, MAX_ELECTRICAL_ACTIVATION_DISTANCE_SQUARED__22_unnamed_BlastBug_cpp_, MAX_ELECTRICAL_ATTACK_RANGE_DISTANCE_SQUARED__22_unnamed_BlastBug_cpp_;    // squares of 5, 9, 9, 7 and 1.5

int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const ActorList*);
ActorIterator begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(ActorList*, ...);
ActorIterator SetThickness__4CFogPc(ActorList*, ...);      // list::end()
Creature& __ml__17safe_ptrCFv(const ActorPtr*);
// Returns a value; the order of the instructions around the calls depends on it.
ActorPtr* linkPointer(ActorPtr*, ActorBase*) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
ActorPtr* copyPointer(ActorPtr*, const ActorPtr*) __asm__("__as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor");
void* constructPointer(ActorPtr*, ActorBase*) __asm__("__ct__17safe_ptr_6CActor_FP6CActor");
void destroyPointer(ActorPtr*, int) __asm__("_._t8safe_ptr1Z6CActor");
void destroyCreature(void*, int) __asm__("__dt__9CCreatureFv");
AssociatedActors* AddAssociatesIntermediate(ActorBase*);
void End__6CActorFv(ActorBase*);
void PushPlayerFromPillar__Q26Bosses12CNormalYabu2Fv(Creature*);
void __sinit_Yabu_cpp(int, int);
ActorBase* FindFirstInstance__10CLightningFPC6CActor(ActorBase*);
int EnterAttackOrNextBestMode__9CCreatureFv(Creature*);
void CommonStunSetup__9CCreatureFv(Creature*);
void HandleChangeInUpdateStatus__9CCreatureFi(Creature*, int);
int IsOutsideLeashRange__9CCreatureCFv(Creature*);
bool PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(Creature*, int animation, float blend, int flags);
float ComputeAngleBetween__13CAngleBetweenCFv(PlayerAngle*);
void __dt__16CSimpleAnimationFv(Overlay*, int);
int empty__Q25x_std102list_Q25x_std27pair_17safe_ptr_6CActor__f__Q25x_std48allocator_Q25x_std27pair_17safe_ptr_6CActor__f___CFv(WordList*);
void erase__Q25x_std96vector_Q25x_std23pair_P6CActor_P6CActor__Q25x_std44allocator_Q25x_std23pair_P6CActor_P6CActor___FPQ25x_std23pair_P6CActor_P6CActor_(PointerRange*, int);
void removeActor(ActorList*, ActorBase*) __asm__("Erase__22CActorList_9CBlastBug_FPC9CBlastBug");
void addActor(ActorList*, ActorBase*) __asm__("Add__22CActorList_9CBlastBug_FP9CBlastBug");

void AttemptToFormCircuit__9CBlastBugFv(Electricute*);
int LightningCollidedWithPlayer__9CBlastBugCFv(Electricute*);
void __sinit_BlastBug_cpp(int, int);
void BreakFromBuddy__9CBlastBugFv(Electricute*);
void EnterPrepareToJumpMode__14CBoulderDasherFv(Creature*);
void AdvancePrepareToJumpMode__14CBoulderDasherFf(Creature*);
void ExitPrepareToJumpMode__14CBoulderDasherFv();
void EnterHitGroundMode__14CBoulderDasherFv();
void AdvanceHitGroundMode__14CBoulderDasherFf(Creature*);
void ExitHitGroundMode__14CBoulderDasherFv(Creature*);
void AdvanceUncurlMode__14CBoulderDasherFf(Creature*);
}

// The list of the Electricutes in the level.
inline ActorList* Electricutes(Level* level) { return reinterpret_cast<ActorList*>(reinterpret_cast<char*>(level) + 880); }

inline Electricute* PartnerOf(const Electricute* self) { return static_cast<Electricute*>(__cl__Ct8safe_ptr1Z6CActor(&self->partner)); }
inline bool IsEmpty(const ActorPtr& actor) { return actor.words[2] == 0; }
inline bool HasMore(const PointerRange& range) { return static_cast<unsigned>(range.words[2]) > static_cast<unsigned>(range.words[1]); }

inline Vec3 CopyOf(const Vec3& v) { return v; }

// The angle is worked out only when it is needed.
inline float AngleOf(PlayerAngle& view) { return view.angle < 0.0f ? ComputeAngleBetween__13CAngleBetweenCFv(&view) : view.angle; }

inline void StopOverlay(Creature* self) {
    if (self->overlay)
        __dt__16CSimpleAnimationFv(self->overlay, 3);
    self->overlay = 0;
}

// INFERRED: what the flag in settings620 means.
inline bool HasTurnSetting(const Creature* self) {
    bool set = true;
    if (!(self->settings620 & 0x40))
        set = false;
    return set;
}
inline bool HasSetting8(const Creature* self) {
    bool set = true;
    if (!(self->settings620 & 8))
        set = false;
    return set;
}
inline bool HasKind8(const ActorBase* actor) {
    bool has = true;
    if (!(actor->kinds & 8))
        has = false;
    return has;
}

#endif
