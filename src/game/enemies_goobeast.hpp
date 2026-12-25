#ifndef GAME_ENEMIES_GOOBEAST_HPP
#define GAME_ENEMIES_GOOBEAST_HPP
// Shared by the units of the GooBeast, the MiniGooBeast and the enemy that clings to the player (0x801D34C0 - 0x801D58DC).
//
// INFERRED: the names of the fields and of the clinger come from what the code does with them.
#include "game/enemies_head_turn.hpp"

struct GooBeast : Creature {
    Look look;                      // 1400
    int word1436;
    Matrix4 head;                   // 1440
    int spawnId;                    // 1504: -1 and -2 for one that came out of another
    int word1508;
};
struct MiniGooBeast : GooBeast {
    float lifeTime;                 // 1512
};
// Holds on to the player until it is shaken off.
struct Clinger : Creature {
    ActorPtr joint;                 // 1400: holds the two together
    float clingTime;                // 1412: negative when it does not count
    int blocked;                    // 1416: something is behind it
    int waits;                      // 1420
};

// The table pointer as a plain field, for the functions that set it.
struct GooBeastTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[332];
    unsigned char byte944, byte945; // 944
    char pad946[246];
    float value1192;                // 1192
    char pad1196[204];
    Look look;                      // 1400
    int word1436;
    Matrix4 head;                   // 1440
    int spawnId;                    // 1504
    int word1508;
};
struct MiniGooBeastTable : GooBeastTable {
    float lifeTime;                 // 1512
    int word1516;
};
struct ClingerTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[788];
    ActorPtr joint;                 // 1400
    float clingTime;
    int blocked, waits;
};
struct Tracked { int words[21]; int trackingId; };

extern "C" {
extern const int __vt__13CMiniGooBeast[], __vt__9CGooBeast[], __vt__13CBaseGooBeast[], __vt__11CHobbleTrod[];
extern char m_ModeHierarchy__13CBaseGooBeast[], m_ModeTable__13CBaseGooBeast[], m_ModeHierarchy__9CGooBeast[], m_ModeTable__9CGooBeast[], m_ModeHierarchy__13CMiniGooBeast[], m_ModeTable__13CMiniGooBeast[], m_ModeTable__11CHobbleTrod[];
extern const Property MemberProperties__13CMiniGooBeast, MemberProperties__11CHobbleTrod;
extern char* lbl_802A7DC8;          // "SpawnMiniGooBeast"
extern char* SPAWN_GOOBEAST_CAUSE_1092;          // "SpawnGooBeast"
extern char* lbl_802A7DD0;          // "DetachFromPlayer"
extern char* lbl_802A7DD4;          // "AttachToPlayer"
extern int m_AllCreaturesAreBrainDead__9CCreature;
extern int lbl_8031EBFC;
extern float lbl_8031EC00, DISTANCE_SQRD_TO_EVADE__24_unnamed_HobbleTrod_cpp_, MIN_SAFE_DISTANCE_SQRD__24_unnamed_HobbleTrod_cpp_, DISTANCE_SQRD_TO_APPROACH__24_unnamed_HobbleTrod_cpp_, lbl_8031EC10;     // squares of 4, 3, 4, 5 and 10

void sym_CJinxedLevel_DecreaseSpawnedGooBeastCount(Level*);
void sym_CJinxedLevel_IncreaseSpawnedGooBeastCount(Level*);
int sym_CJinxedLevel_NumberOfSpawnedGooBeasts(Level*);
void sym_CCreature_CopyStateFrom(Creature*, const Creature*);
void sym_CCreature_SetNumberOfReincarnationsLeft(Creature*, int);
void SetTrackingId__6CActorFPCv(ActorBase*, int);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(Level*, Collision&, ActorBase*, int, const Vec3&, const Vec3&, float);
// Returns a value; the order of the instructions around the calls depends on it.
ActorPtr* linkPointer(ActorPtr*, ActorBase*) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
void* constructPointer(ActorPtr*, ActorBase*) __asm__("__ct__17safe_ptr_6CActor_FP6CActor");
void destroyPointer(ActorPtr*, int) __asm__("_._t8safe_ptr1Z6CActor");
void destroyCreature(void*, int) __asm__("__dt__9CCreatureFv");
ActorBase* FindFirstInstance__10CLightningFPC6CActor(ActorBase*);
int IsOnWaterSurface__13CPlayerObjectCFv(Creature*);
void HandleDeath__9CCreatureFv(Creature*);
int CliffCheckSphereCast__9CCreatureCFRC7vector3ffff(Creature*, const Vec3& direction, float, float, float, float);
const Matrix4* HeadTrackCallBack__13CBaseGooBeastFPC7matrix4PC7matrix4RC7vector3iPv(const Matrix4*, const Matrix4*, const Vec3&, int bone, void* actor);
int CheckForBackToCliff__11CHobbleTrodCFv(Creature*);
void BreakHoldOnPlayer__11CHobbleTrodFv(Clinger*);
}

inline int LacksTracking(const Creature* self) { return self->visibility == 0; }
inline int TrackingId(const Creature* self) {
    return LacksTracking(self) ? 0 : reinterpret_cast<const Tracked*>(self->visibility)->trackingId;
}

inline GooBeastTable* ConstructGooBeast(GooBeastTable* self, int type, int name, int file) {
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = __vt__13CBaseGooBeast;
    self->look.lowest.Set(-0.87266463f, -1.0471976f, 0.0f);
    self->look.highest.Set(0.87266463f, 1.0471976f, 0.0f);
    self->look.current.Set(0.0f, 0.0f, 0.0f);
    self->spawnId = -3;
    self->value1192 = -1.0f;
    self->byte944 = 1;
    self->byte945 = 0;
    return self;
}

// One that came out of another does not come back after its death.
inline void PrepareGooBeast(GooBeast* self) {
    Setup__9CCreatureFv(self);
    if (TrackingId(self) == -1) {
        self->spawnId = -1;
        sym_CCreature_SetNumberOfReincarnationsLeft(self, 0);
    } else if (TrackingId(self) == -2) {
        self->spawnId = -2;
        sym_CCreature_SetNumberOfReincarnationsLeft(self, 0);
    }
    SetTrackingId__6CActorFPCv(self, self->spawnId);
}

inline Vec3 Normalized(const Vec3& v) {
    float square = v.SquaredLength();
    if (square >= 1e-25f) {
        float scale = x_1oversqrt__Ff(square);
        return Vec3(v.x * scale, v.y * scale, v.z * scale);
    }
    return Vec3(1.0f, 0.0f, 0.0f);
}
inline bool IsEmpty(const ActorPtr& actor) { return actor.words[2] == 0; }

#endif
