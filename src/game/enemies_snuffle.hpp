#ifndef GAME_ENEMIES_SNUFFLE_HPP
#define GAME_ENEMIES_SNUFFLE_HPP
// The base creature as src/game/enemies_csnuffle.cpp sees it: construction, setup, update and the choice of a mode.
//
// INFERRED: field names come from what the code does with them. Virtual functions are named by table slot. This view gives the results
// of the slots that this unit uses; creature.hpp declares some of them without a result.
#include "game/enemies_tiktok.hpp"

struct BaseSlots : ActorBase {
    virtual const void* V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5(); virtual void V6();
    virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(int, ActorBase*, const char*); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64(); virtual void V65();
    virtual void V66(); virtual void V67(); virtual void V68(); virtual void V69(); virtual void V70(); virtual void V71();
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75(); virtual int V76(int); virtual void V77();
    virtual void V78(); virtual void V79(); virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87(); virtual void V88(); virtual void V89();
    virtual void V90(); virtual void V91(); virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95();
    virtual void V96(); virtual void V97(); virtual void V98(); virtual void V99(); virtual int V100(); virtual int V101();
    virtual void V102(); virtual int V103(); virtual void V104(); virtual int V105(); virtual int V106(); virtual void V107();
    virtual int V108(); virtual int V109(); virtual int V110(); virtual void V111(); virtual void V112(); virtual void V113();
    virtual void V114(); virtual void V115(); virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual int V120(); virtual void V121(); virtual void V122(); virtual void V123(); virtual void V124(); virtual void V125();
    virtual int V126(); virtual int V127(); virtual int V128(); virtual void V129(); virtual int V130(); virtual int V131();
    virtual int V132(); virtual int V133(); virtual int V134(); virtual int V135(); virtual int V136(); virtual void V137();
    virtual void V138(); virtual void V139(); virtual void V140(); virtual void V141(); virtual int V142(); virtual void V143();
    virtual int V144(float); virtual void V145(); virtual void V146(); virtual void V147(); virtual void V148(); virtual void V149();
    virtual void V150(); virtual void V151(); virtual void V152(); virtual void V153(); virtual void V154(); virtual int V155(int);
    virtual void V156(); virtual void V157(); virtual void V158(); virtual void V159(); virtual void V160(); virtual void V161();
    virtual void V162(); virtual void V163(); virtual void V164(); virtual void V165(); virtual void V166(); virtual void V167();
    virtual void V168(); virtual void V169(); virtual void V170(); virtual void V171(); virtual void V172(); virtual void V173();
    virtual void V174(); virtual void V175(); virtual void V176(); virtual void V177(); virtual void V178(); virtual void V179();
    virtual void V180(); virtual void V181(); virtual void V182(); virtual void V183(); virtual void V184(); virtual void V185();
    virtual void V186(); virtual void V187(); virtual void V188(); virtual void V189(); virtual void V190(); virtual void V191();
    virtual void V192(); virtual void V193(); virtual void V194(); virtual void V195(); virtual void V196(); virtual void V197();
    virtual void V198(); virtual void V199(); virtual void V200(); virtual void V201(); virtual void V202(); virtual void V203();
    virtual void V204(); virtual void V205(); virtual void V206(); virtual void V207(); virtual void V208(); virtual void V209();
    virtual void V210(struct BaseCreature*);
};

// A test between two points that runs in the background. The table pointer is at offset 16.
struct Task {
    int words[3];
    int active;                     // 12
    virtual ~Task();
    virtual void Stop();            // INFERRED
    virtual void V3();
    virtual void Start();           // INFERRED
};
struct Obstacle {
    int words[13];
    ActorBase* actor;               // 52
};
struct BlockingTask : Task {
    char pad20[64];
    Obstacle obstacle;              // 84
    char pad140[48];
    int hit;                        // 188
    int flags;                      // 192
};

// An animation that is played over the one of the present mode.
struct SimpleAnimation {
    int skeleton;
    int words[24];
    bool IsSetup() const { return skeleton != 0; }
};
struct Turning { float x, y, z, w; };
struct OverlayItem {
    int animation;                  // 0 ends the list
    float speed;
    int flags;
};
// Twelve times picked at random; most belong to one mode.
struct ModeTimes { float values[24]; };
struct ModeTimeRanges {
    RandomRange wait, range688, search, range704, range712, range720, range728, stun, recover, comeBack, range760, attack;
};

struct Step {
    char pad0[8];
    float reach, height;            // 8
};
struct Ground { char pad0[20]; int kind; };
struct Tracker {
    int words[2];
    Step* step;                     // 8
    Ground* ground;                 // 12
    int words16[17];
    BaseSlots* spawner;             // 84
    Step* GetStep() const { return step; }
};
struct Tuning { char pad0[20]; float value20; };          // of the movement, INFERRED
struct Mind { char pad0[20]; const char* text; };       // 20
struct SkeletonSlots {
    char pad0[88];
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41(); virtual void V42();
    virtual void V43(); virtual void V44(); virtual void V45(); virtual void SetTexture(int);      // 46, INFERRED
};
struct Body { int word0; SkeletonSlots* model; };

// The fields of an actor that this unit uses and that ActorBase does not name.
struct ActorView {
    char pad0[92];
    float drawDistance;             // 92
    char pad96[14];
    unsigned short onGround;              // 110, INFERRED
    char pad112[32];
    Body* body;                     // 144
    char pad148[364];
};
struct LevelView {
    char pad0[260];
    NavData* nav;                   // 260
    char pad264[696];
    ActorPtr player;                // 960
};
struct JinxedGame {
    char pad0[144];
    unsigned frame;                 // 144
    char pad148[12];
    void* instanceValues;           // 160
};
struct TextureEntry { int geometry, id; };

struct BaseCreature : BaseSlots {
    char pad612[4];
    unsigned stateHigh : 12;        // 616
    unsigned mode18 : 1;            // 0x80000: has mode 18
    unsigned movesOnlyAhead : 1;    // 0x40000
    unsigned inAir : 1;             // 0x20000
    unsigned inWater : 1;           // 0x10000
    unsigned state8000 : 1;
    unsigned state4000 : 1;
    unsigned mode14 : 1;            // 0x2000
    unsigned mode13 : 1;
    unsigned mode12 : 1;
    unsigned mode10 : 1;            // 0x400
    unsigned mode9 : 1;
    unsigned mode8 : 1;
    unsigned mode5 : 1;             // 0x80
    unsigned mode3 : 1;
    unsigned mode7 : 1;
    unsigned mode6 : 1;             // 0x10
    unsigned mode4 : 1;
    unsigned mode2 : 1;
    unsigned state2 : 1;
    unsigned mode1 : 1;
    int settings620;                // 620
    float value624;                 // 624
    float turnFactor, moveFactor, liftFactor;   // 628
    float property640[2];           // 640
    HomeRange range;                // 648
    ModeTimeRanges times;           // 680
    float timer776;                 // 776
    float value780;
    int reincarnationsLeft;         // 784
    float value788, value792, value796, value800, value804, value808, value812, value816;
    int targetKinds;                // 820
    int word824;
    int word828;
    float contactDamage;            // 832
    float contactInterval;          // 836
    float contactTimer;             // 840
    float lifeTime;                 // 844: the creature ends when it runs out, INFERRED
    float lostTime;                 // 848: negative when it does not count
    float fallTime;                 // 852: negative when it does not count
    float value856, value860, reach864, value868, value872;
    float attackReach;              // 876
    float dodgeChance;              // 880
    float value884, value888, value892, value896;
    float speed;                    // 900
    float scale904, scale908;
    int seenAttack;                 // 912
    int damageKind;                 // 916
    float value920, value924;
    float timer928;                 // 928
    int lastAnimation;              // 932
    float value936;                 // 936: negative when it does not count
    unsigned char textured;         // 940
    unsigned char dying;            // 941
    unsigned char byte942, byte943, byte944, byte945, reportsFailedSteps, fixedSpeeds;
    int word948;
    unsigned char hasHome;          // 952
    char pad953[3];
    Vec3 home;                      // 956
    unsigned char frame;            // 968: the frame of 32 in which it thinks
    char pad969[3];
    float damageFactors[11];        // 972
    float moveSpeeds[11];           // 1016
    float turnSpeeds[11];           // 1060
    float speedScale, speedRate;    // 1104
    float pushScale, pushRate;      // 1112
    float value1120, savedAnimationSpeed, savedGravity, savedFriction, value1136;
    int stunCount;                  // 1140
    int copies;                     // 1144
    int originatingActorId;         // 1148
    float probeDepth;               // 1152
    float probeRadius;              // 1156
    float probeHeight;              // 1160
    float headRoom;                 // 1164
    Vec3 velocity1168;              // 1168
    Vec3 velocity1180;              // 1180
    float value1192;                // 1192
    ActorPtr actor1196;             // 1196
    BlockingTask* depthTask;        // 1208
    BlockingTask* heightTask;       // 1212
    SimpleAnimation* overlay;       // 1216
    OverlayItem* overlayListBegin;  // 1220
    OverlayItem* overlayList;       // 1224
    Vec3 point1228;                 // 1228
    int word1240, word1244;         // 1240
    Vec3 pathPoint;                 // 1248
    int node, lastNode;             // 1260
    int path[4];                    // 1268
    float timer1284, timer1288;     // 1284
    int lastAttack;                 // 1292
    float bodyScale;                // 1296
    Countdown countdown;            // 1300
    float value1308;                // 1308
    ActorTarget target1312, target, target1368;

    bool InWater() const { return inWater; }
    bool InAir() const { return inAir; }
    bool HasMode5() const { return mode5; }
    bool HasMode7() const { return mode7; }
    bool Setting(int mask) const {
        bool set = true;
        if (!(settings620 & mask))
            set = false;
        return set;
    }
};
// The table pointer as a plain field, for the functions that set it.
struct BaseCreatureTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[28];
    float property640[2];           // 640
    HomeRange range;                // 648
    ModeTimeRanges times;           // 680
    char pad776[420];
    ActorPtr actor1196;             // 1196
    BlockingTask* depthTask;        // 1208
    BlockingTask* heightTask;       // 1212
    SimpleAnimation* overlay;       // 1216
    char pad1220[92];
    ActorTarget target1312, target, target1368;
};

template <class T> struct QuickVector {
    T* first;
    T* last;
    T* limit;
    QuickVector(T* buffer, int count) : first(buffer), last(buffer), limit(buffer + count) {}
    T& operator[](int index) const { return first[index]; }
};

class CGame;
struct CreatureAnimations;

extern "C" {
extern const int __vt__9CCreature[];    // virtual table
extern CreatureAnimations* CreatureAnimationOverlays__22_unnamed_Creature_cpp_;    // shared by all creatures
extern int NumberOfCreaturesConstructed__22_unnamed_Creature_cpp_;            // number of creatures
extern TextureEntry s_FlashMaterials[3];
extern JinxedGame* _g_JinxedGame;
extern CGame* _g_Game;

void* __nw__FUi(unsigned);
void __ct__6CActorFPCcPCcPCc_800BA2D4(void*, int, int, int);
void __dt__6CActorFv(void*, int);
void __t8safe_ptr1Z6CActor(ActorPtr*);
void destroyPointer(ActorPtr*, int) __asm__("_._t8safe_ptr1Z6CActor");
ActorPtr* linkPointer(ActorPtr*, ActorBase*) __asm__("link__t8safe_ptr1Z6CActorP6CActor");
BaseSlots* __opP6CActor__Ct8safe_ptr1Z6CActor(const ActorPtr*);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(ActorBase*, int);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(ActorBase*, int);
void UseGroundInfo__6CActorFi(ActorBase*, int);
void Setup__6CActorFv(ActorBase*);
void Update__6CActorFf(ActorBase*, float);
Vec3 WorldDirection__6CActorCFRC7vector3(const ActorBase*, const Vec3&);
Associates* AddAssociatesIntermediate(ActorBase*);
void sym_CActor_SetAnimationMultiplier(ActorBase*, int, float);
const char* actorIdText(ActorBase*);
int updateAnimation(SimpleAnimation*, Vec3&, Turning&, float) __asm__("sym_CSimpleAnimation_Update");
CreatureAnimations* constructAnimations(void*) __asm__("sym_CTestPathFollower_Stop");
BlockingTask* constructTask(void*) __asm__("__ct__18CCollisionTestTaskFv");

int FindRegions__6CLevelCFR23CQuickVector_P7CRegion_RC7vector3PC18CCollisionSubspacePC6CActor(const Level*, QuickVector<Region*>&, const Vec3&, const void*, const ActorBase*);
void AddExpensiveTask__6CLevelFP11CSimpleTaskiP6CActor(Level*, Task*, int, ActorBase*);
void Begin__6CActorFv(ActorBase*);
void UseStep__6CActorFi(ActorBase*, int);
void Render__6CActorFv(ActorBase*);
Tuning* AddHealthInfoIntermediate__6CActorFv(ActorBase*);
int SetMode__6CActorFi(ActorBase*, int);
void* ModeInfo__6CActorCFi(ActorBase*, int mode);
int PlayAnyModeAnimationFrom__6CActorFi(ActorBase*, int);
float AnimationMultiplier__6CActorCFv(const ActorBase*);
void SetNormalDrawDistance__6CActorFf(ActorBase*, float);
void SetMaxDrawDistance__6CActorFf(ActorBase*, float);
void SetUpdateDistance__6CActorFf(ActorBase*, float);
int FindValue__20CActorInstanceValuesCFRC6CActor(void*, ActorBase*);
int PauseScreenActive__11CJinxedGameFv(JinxedGame*);
int IsPlayerInFuryAttackMode__13CPlayerObjectCFv(ActorBase*);
void touchObstacle(ActorBase*, ActorBase*, const Obstacle&) __asm__("HandleObstacle__9CCreatureFR6CActorRC10CCollision");
void HandleTooCloseToGround__9CCreatureFR6CActorRC10CCollision(ActorBase*, ActorBase*, const Obstacle&);
void StopAnimationOverlay__9CCreatureFv(ActorBase*);
void setOverlayList(ActorBase*, OverlayItem*) __asm__("CCreature_SetAnimationOverlayPlayListBegin");
void PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(ActorBase*, int animation, float speed, int flags);
unsigned char MakeNextInfrequentUpdateMask__9CCreatureFv();
void __dt__26CCreatureAnimationOverlaysFv(CreatureAnimations*, int);
ActorTarget* __ct__Q210CGeneralAi7CTargetFv(ActorTarget*);
void __dt__16CSimpleAnimationFv(SimpleAnimation*, int);
void Set__18CCollisionTestTaskFP6CLevelP6CActorRC7vector3P6CActorRC7vector3fi(BlockingTask*, Level*, ActorBase* from, const Vec3&, ActorBase* to, const Vec3&, float radius, int flags);
void fill_Pf_f___5x_stdFPfPfRCf(float* first, float* last, const float& value);
void fill_Pi_Q28CNavData21_enum_577Creature_cpp___5x_stdFPiPiRCQ28CNavData21_enum_577Creature_cpp(int* first, int* last, const int& value);
ModeTimeRanges* __ct__Q29CCreature8CTimingsFv(ModeTimeRanges*);
void Initialize__9CCreatureFv(BaseCreature*);
void UpdateOutsideOfLeashBehavior__9CCreatureFf(BaseCreature*, float);
}

inline const ActorView* View(const ActorBase* self) { return reinterpret_cast<const ActorView*>(self); }
inline const LevelView* LevelOf(const ActorBase* self) { return reinterpret_cast<const LevelView*>(self->level); }
inline const Animation* AnimationOf(const ActorBase* self) { return self->animation; }
inline const Tracker* TrackerOf(const ActorBase* self) { return reinterpret_cast<const Tracker*>(self->visibility); }
inline bool HasNoTracker(const ActorBase* self) { return TrackerOf(self) == 0; }
inline Step* StepOf(const ActorBase* self) { return HasNoTracker(self) ? 0 : TrackerOf(self)->step; }
inline Ground* GroundOf(const ActorBase* self) { return HasNoTracker(self) ? 0 : TrackerOf(self)->ground; }
inline BaseSlots* SpawnerOf(const ActorBase* self) { return HasNoTracker(self) ? 0 : TrackerOf(self)->spawner; }
inline Step* StepNow(const ActorBase* self) { return TrackerOf(self) ? TrackerOf(self)->GetStep() : 0; }
inline bool IsOnGround(const ActorBase* self) {
    bool on = true;
    if (!View(self)->onGround)
        on = false;
    return on;
}

inline bool HasMode(ActorBase* self, int mode) {
    void* entry = ModeInfo__6CActorCFi(self, mode);
    bool has = true;
    if (!entry)
        has = false;
    return has;
}
inline bool IsInAnyMode(const ActorBase* self) {
    bool is = true;
    if (!self->mode)
        is = false;
    return is;
}
inline void SetModeFinished(ActorBase* self, int finished) {
    if (IsInAnyMode(self))
        self->mode->finished = finished;
}
template <class T> inline bool Exists(T* pointer) {
    bool exists = true;
    if (!pointer)
        exists = false;
    return exists;
}
inline BaseCreature* AsBaseCreature(BaseSlots* actor) {
    return actor && IsA(actor->V1(), &m_dynamic_cast_info__9CCreature) ? static_cast<BaseCreature*>(actor) : 0;
}
inline unsigned TextLength(const char* text) { return reinterpret_cast<const unsigned*>(text)[-2]; }
// Goes one step to the wanted value.
inline float Approach(float value, const float& wanted, float step) {
    float way = wanted - value;
    return way < -step ? value - step : way > step ? value + step : wanted;
}
inline void SetOverlay(BaseCreature* self, SimpleAnimation* overlay) {
    if (self->overlay)
        __dt__16CSimpleAnimationFv(self->overlay, 3);
    self->overlay = overlay;
}
inline void SetTask(BlockingTask*& place, BlockingTask* task) {
    delete place;
    place = task;
}
inline float InvulnerableTime(const ActorBase* actor) { return actor->health ? actor->health->invulnerable : 0.0f; }

inline void SetFlag(unsigned char& flag, int on) { flag = on; }
// All the bits of the word before settings620.
inline void ClearState(BaseCreature* self) { reinterpret_cast<int*>(&self->settings620)[-1] = 0; }
inline void ClearPair(float* pair) {
    pair[0] = 0.0f;
    pair[1] = 0.0f;
}
inline void ClearRange(HomeRange& range) {
    range.reach = 0.0f;
    range.reachScale = 0.0f;
    range.reach656 = 0.0f;
    range.scale660 = 0.0f;
    range.height = 0.0f;
    range.heightScale = 0.0f;
    range.word24 = 0;
    range.region = 0;
}
// Is the mode the given one, or 11?
inline bool IsStunned(const ActorBase* self, int other) {
    bool is = false;
    if (Mode(self) == other || Mode(self) == 11)
        is = true;
    return is;
}
inline bool StunsAgain(int mode) {
    bool is = false;
    if (mode == 8 || mode == 11)
        is = true;
    return is;
}
inline float FirstOf(float first, float second, float fallback) { return first != 0.0f ? first : second != 0.0f ? second : fallback; }
inline float FlatActorDistance(const ActorBase* a, const ActorBase* b) {
    float x = a->position.x - b->position.x, z = a->position.z - b->position.z;
    return x * x + z * z;
}
inline const Mind* MindOf(const ActorBase* self) { return *reinterpret_cast<const Mind* const*>(self->pad504 + 4); }

#endif
