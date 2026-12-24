#ifndef GAME_ENEMIES_TIKTOK_HPP
#define GAME_ENEMIES_TIKTOK_HPP
// The base creature as src/game/enemies_ctiktok.cpp sees it.
//
// INFERRED: field names come from what the code does with them. Virtual functions are named by table slot. This view gives the results
// of the slots that this unit uses; creature.hpp declares some of them without a result.
#include "game/creature.hpp"

struct CreatureTables : ActorBase {
    virtual const void* V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5(); virtual void V6();
    virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(int, ActorBase*, void*); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual int V30(ActorBase*); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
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
    virtual void V96(); virtual void V97(); virtual void V98(); virtual int V99(); virtual int V100(); virtual void V101();
    virtual int V102(); virtual int V103(); virtual void V104(); virtual void V105(); virtual void V106();
    virtual void V107(); virtual void V108(); virtual int V109(); virtual int V110(); virtual int V111(); virtual void V112();
    virtual void V113(); virtual void V114(ActorBase*, struct Contact*); virtual void V115(ActorBase*); virtual void V116(); virtual void V117();
    virtual void V118(); virtual void V119(); virtual int V120(); virtual void V121(int); virtual void V122();
    virtual void V123(); virtual float V124(); virtual float V125(); virtual int V126(); virtual void V127();
    virtual void V128(); virtual void V129(); virtual void V130(); virtual void V131(); virtual void V132();
    virtual void V133(); virtual void V134(); virtual void V135(); virtual void V136(); virtual int V137();
    virtual int V138(); virtual int V139(); virtual int V140(); virtual void V141(); virtual void V142();
    virtual int V143(const Vec3*); virtual void V144(); virtual int V145(ActorBase*);
};

struct CreatureCore : CreatureTables {
    char pad612[4];
    unsigned stateHigh : 13;        // 616
    unsigned movesOnlyAhead : 1;    // 0x40000
    unsigned state20000 : 1;
    unsigned inWater : 1;
    unsigned state8000 : 1;
    unsigned state4000 : 1;
    unsigned state2000 : 1;
    unsigned state1000 : 1;
    unsigned state800 : 1;
    unsigned stateLow : 11;
    int settings620;                // 620
    char pad624[16];
    float property640[2];           // 640: angle of view, base and scale
    HomeRange range;                // 648
    char pad680[88];
    RandomRange attackTime;         // 768
    char pad776[44];
    int targetKinds;                // 820
    int word824;
    int word828;                    // 828
    char pad832[24];
    float highestPitch;             // 856
    float lowestPitch;              // 860
    float reach864;                 // 864
    float height868;                // 868
    float dodgeReach;               // 872
    char pad876[8];
    float dodgeChance;              // 884
    char pad888[8];
    float retreatDistance;          // 896
    float speed;                    // 900
    float scale904;                 // 904
    float turnScale;                // 908
    int lastAttack;                 // 912
    char pad916[25];
    unsigned char dying;            // 941
    char pad942[2];
    unsigned char byte944;          // 944: moves straight ahead
    char pad945[7];
    unsigned char hasLookPoint;     // 952
    Vec3 lookPoint;                 // 956
    char pad968[144];
    float pushScale;                // 1112
    char pad1116[20];
    float bounceTimer;              // 1136
    char pad1140[52];
    float minimumCosine;            // 1192: how far to the side it can move
    char pad1196[52];
    Vec3 pathPoint;                 // 1248
    int node;                       // 1260
    int lastNode;                   // 1264
    int path[4];                    // 1268
    float timer1284;                // 1284
    float timer1288;                // 1288
    char pad1292[4];
    float bodyScale;                // 1296
    Countdown countdown;            // 1300
    float value1308;                // 1308
    ActorTarget target1312;         // 1312
    ActorTarget target;             // 1340
    ActorTarget target1368;         // 1368

    bool InWater() const { return inWater; }
    int ModeId() const { return mode ? mode->id : 0; }
    bool Setting(int mask) const {
        bool set = true;
        if (!(settings620 & mask))
            set = false;
        return set;
    }
};

struct Surface {
    char pad0[24];
    int flags;                      // 24
    float damage;                   // 28
};
struct Contact {
    char pad0[36];
    Vec3 normal;                    // 36
    char pad48[20];
    Vec3 motion;                    // 68
    Surface* surface;               // 80
    int word84;
    int part88, part92;             // 88
};
struct AttackHit { int words[25]; };

struct PlayerActor : CreatureTables {
    char pad612[1368];
    int attack;                     // 1980
    int attackNumber;               // 1984
    char pad1988[232];
    int bounceKind;                 // 2220
    char pad2224[1152];
    int held3376;                   // 3376
};

#endif
