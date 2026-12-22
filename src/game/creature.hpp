#ifndef GAME_CREATURE_HPP
#define GAME_CREATURE_HPP
// Layout shared by the enemy units: the actor fields they use and the creature
// virtual table. Virtual functions are named by table slot (byte offset / 8);
// most real names are unknown.

struct Vec3 {
    float x, y, z;
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    Vec3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
    Vec3& operator+=(const Vec3& v) { x += v.x; y += v.y; z += v.z; return *this; }
};

struct Creature;

struct ActorList { int words[5]; };

struct Level {
    char head[900];
    ActorList chasers;      // 900
    ActorList targets;      // 920
};

struct CreatureMode {
    int id;
    int words[3];
    float time;             // 16
};
struct Health { int kind; float points; };

struct ActorBase {
    int word0[16];
    unsigned flags;             // 64
    int word68;
    Vec3 position;              // 72
    int word84;
    Level* level;               // 88
    int word92[4];
    unsigned char animationDone;        // 108
    char byte109[215];
    CreatureMode* mode;         // 324
    int word328[43];
    void* word500;
    int word504[2];
    Health* health;             // 512
    int word516[6];
    int collisionKinds;         // 540
    int word544;
    int settings548;            // 548
    int word552[14];
};

// The table pointer follows the actor fields, at offset 608.
struct CreatureModes : ActorBase {
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76(int);
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122(float);
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147(int);
    virtual void V148(int);
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual void V192();
    virtual void V193();
    virtual void V194();
    virtual void V195();
    virtual void V196();
    virtual void V197();
    virtual void V198();
    virtual void V199();
    virtual void V200();
    virtual void V201();
    virtual void V202();
    virtual void V203();
    virtual void V204();
    virtual void V205();
    virtual void V206();
    virtual void V207();
    virtual void V208();
    virtual void V209();
    virtual void V210();
    virtual void V211();
    virtual void V212();
    virtual void V213();
    virtual void V214();
    virtual void V215();
    virtual void V216();
    virtual void V217();
    virtual void V218();
    virtual void V219();
    virtual void V220();
    virtual void V221();
    virtual void V222();
    virtual void V223();
    virtual void V224();
    virtual void V225();
    virtual void V226();
    virtual void V227();
    virtual void V228();
    virtual void V229();
    virtual void V230();
};

struct ActorTarget { int words[7]; };

struct Creature : CreatureModes {
    unsigned word612;
    unsigned stateHigh : 15;    // 616
    unsigned inWater : 1;
    unsigned stateLow : 11;
    unsigned surrendered : 1;
    unsigned stateRest : 4;
    int word620[70];
    float speed;                // 900
    int word904[7];
    int lastAnimation;          // 932
    int word936[101];
    ActorTarget target;         // 1340

    int ModeId() const { return mode ? mode->id : 0; }
    float ModeTime() const { return mode ? mode->time : 0.0f; }
    float HealthPoints() const { return health ? health->points : 0.0f; }
    bool IsDead() const {
        bool dead = false;
        if (!health || health->points <= 0.0f)
            dead = true;
        return dead;
    }
    bool IsFlying() const {
        bool flying = true;
        if (!(flags & 0x80000))
            flying = false;
        return flying;
    }
    bool InWater() const { return inWater; }
};

extern "C" {
Creature* Player__6CLevelCFi(Level*, int);
}

#endif
