#ifndef GAME_CREATURE_HPP
#define GAME_CREATURE_HPP
// Layout shared by the enemy units: the actor fields they use and the creature
// virtual table. Virtual functions are named by table slot (byte offset / 8);
// most real names are unknown.

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float a, float b, float c) : x(a), y(b), z(c) {}
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    void Zero() { x = y = z = 0.0f; }
    float SquaredLength() const { return x * x + y * y + z * z; }
    Vec3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
    void SubtractFlat(const Vec3& v) { x -= v.x; z -= v.z; y = 0.0f; }
    Vec3& operator-=(const Vec3& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
    void RotateY(float angle);
    Vec3& operator+=(const Vec3& v) { x += v.x; y += v.y; z += v.z; return *this; }
};

extern "C" void x_sincos__FfRfRf(float angle, float& sine, float& cosine);

inline void Vec3::RotateY(float angle) {
    float sine, cosine;
    x_sincos__FfRfRf(angle, sine, cosine);
    float turned = cosine * x + sine * z;
    z = cosine * z - sine * x;
    x = turned;
}

inline Vec3 operator-(const Vec3& a, const Vec3& b) {
    return Vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline float distanceSquared(const Vec3& a, const Vec3& b) {
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    Vec3 d;
    d.x = x;
    d.y = y;
    d.z = z;
    return x * x + y * y + z * z;
}

inline float flatDistanceSquared(const Vec3& a, const Vec3& b) {
    float x = a.x - b.x, z = a.z - b.z;
    return x * x + z * z;
}

struct Creature;

struct ActorPtr { void* words[3]; };
struct ActorTarget {
    int kind;                       // 1: follows an actor
    ActorPtr actor;
    Vec3 point;
};
struct ActorList { int words[5]; };

struct Level {
    char pad0[56];
    float gravity;                  // 56
    char pad60[840];
    ActorList chasers;              // 900
    ActorList targets;              // 920
};

struct CreatureMode {
    int id;
    int words[3];
    float time;                     // 16
    int words20[4];
    int finished;                   // 36
};
struct Health {
    int kind;
    float points;
    int words[4];
    float invulnerable;             // 24
};
struct Visibility { int words[10]; int visible; };
struct Physics {
    int words[3];
    float gravity;                  // 12
    int words16[2];
    float friction;                 // 24
    Vec3 velocity;                  // 28
};
struct Floating { int words[6]; float depth; };
struct Associates { int words[9]; ActorPtr actor; };
struct Region;
struct Overlay;
struct Collision;
struct DamageInfo;
struct Animation {
    int word0;
    int flags;
    float turn;                     // 8
    int words12[2];
    float value20;                  // 20
    float weight;                   // 24
    float speed;
    int word32;
    float value36, value40;         // 36
    int word44;
    float attackHeight;             // 48
    float attackReach;              // 52
};

extern "C" {
Vec3 BuildAngles__15CSchizoRotationFRC10quaternion(const float* quaternion);
float x_frand__Fff(float low, float high);
const float& maxFloat(const float& a, const float& b) __asm__("max__H1Zf_5x_stdRCX01T1_RCX01");
const float& minFloat(const float& a, const float& b) __asm__("min_f___5x_stdFRCfRCf");
}

// Holds a quaternion or angles; reading the angles converts it.
struct Rotation {
    int isQuaternion;
    float quaternion[4];
    Vec3 angles;
    Vec3& Angles() {
        if (isQuaternion) {
            isQuaternion = 0;
            angles = BuildAngles__15CSchizoRotationFRC10quaternion(quaternion);
        }
        return angles;
    }
};

// A time picked at random around a base value; negative means no limit.
struct RandomRange {
    float base, spread;
    float Pick() const {
        float value = base;
        if (value > 0.0f && spread > 0.0f) {
            value += x_frand__Fff(-spread, spread);
            value = maxFloat(value, 0.01f);
        }
        return value;
    }
    bool IsUnlimited() const { return base < 0.0f; }
};

struct Countdown {
    float left;
    int expired;
};

struct HomeRange {
    float reach, reachScale;
    float reach656, scale660;       // 8
    float height, heightScale;      // 16
    int word24;
    Region* region;                 // 28
};

struct ActorBase {
    char pad0[50];
    unsigned char flags50;      // 50
    char pad51[1];
    int kinds;                  // 52
    char pad56[8];
    unsigned flags;             // 64
    int flags68;                // 68
    Vec3 position;              // 72
    float radius84;             // 84
    Level* level;               // 88
    char pad92[4];
    float fadeIn;               // 96
    float fadeOut;              // 100
    unsigned char byte104, byte105; // 104
    char pad106[2];
    unsigned char animationDone;// 108
    unsigned char byte109;      // 109
    unsigned char byte110;      // 110
    char pad111[5];
    const char* name;           // 116
    char pad120[4];
    ActorBase* parent;          // 124
    char pad128[20];
    float value148;             // 148
    char pad152[16];
    Vec3 origin;                // 168
    char pad180[4];
    float value184;             // 184
    char pad188[8];
    Vec3 point196;              // 196
    char pad208[36];
    Rotation rotation;          // 244
    Physics* physics;           // 276
    Floating* floating;         // 280
    Vec3 push;                  // 284
    char pad296[28];
    CreatureMode* mode;         // 324
    char pad328[136];
    float age;                  // 464
    int actorId;                // 468
    char pad472[16];
    Vec3 point488;              // 488
    Animation* animation;       // 500
    char pad504[8];
    Health* health;             // 512
    char pad516[4];
    Associates* associates;     // 520
    Visibility* visibility;     // 524
    char pad528[12];
    int collisionKinds;         // 540
    int collisionMask;          // 544
    int settings548;            // 548
    void* hold;                 // 552
    char pad556[52];

    const Vec3& Position() const { return position; }
    float FloatingDepth() const { return floating ? floating->depth : 0.0f; }
};

// The table pointer follows the actor fields, at offset 608.
struct CreatureModes : ActorBase {
    virtual int V1();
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
    virtual void V13(int, ActorBase*, void*);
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
    virtual int V30(ActorBase*);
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
    virtual void V54(ActorBase*, int, int, int);
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59(struct DamageInfo*, int);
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
    virtual int V76(int);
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
    virtual void V97(void*);
    virtual void V98();
    virtual int V99();
    virtual int V100();
    virtual int V101();
    virtual int V102();
    virtual int V103();
    virtual void V104();
    virtual void V105();
    virtual int V106();
    virtual void V107();
    virtual int V108();
    virtual int V109();
    virtual void V110();
    virtual int V111();
    virtual void V112(ActorBase*, int, float*);
    virtual void V113();
    virtual void V114(ActorBase*, Collision*);
    virtual void V115(ActorBase*);
    virtual void V116();
    virtual void V117(float);
    virtual void V118();
    virtual void V119();
    virtual int V120();
    virtual void V121(int);
    virtual void V122(float);
    virtual void V123();
    virtual float V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual int V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual int V142();
    virtual int V143(const Vec3*);
    virtual int V144(float);
    virtual int V145(Creature*);
    virtual int V146();
    virtual void V147(int);
    virtual void V148(int);
    virtual void V149();
    virtual void V150();
    virtual void* V151();
    virtual void* V152();
    virtual void* V153();
    virtual int V154();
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
    virtual int V211(int);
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
    virtual void V231();
    virtual void V232();
    virtual void V233();
    virtual void V234();
    virtual void V235();
    virtual void V236();
    virtual void V237();
    virtual void V238();
};

struct Creature : CreatureModes {
    char pad612[4];
    unsigned stateHigh : 12;        // 616
    unsigned avoidsObstacles : 1;
    unsigned movesOnlyAhead : 1;    // 0x40000
    unsigned stateHigh2 : 1;
    unsigned inWater : 1;
    unsigned stateMiddle : 3;
    unsigned state4096 : 1;
    unsigned state2048 : 1;
    unsigned immuneToFire : 1;
    unsigned immuneToImpact : 1;
    unsigned stateLow : 4;
    unsigned surrendered : 1;
    unsigned state8 : 1;
    unsigned stateRest : 3;
    int settings620;            // 620
    char pad624[4];
    float turnFactor;           // 628
    float moveFactor;           // 632
    float liftFactor;           // 636
    int property640[2];         // 640
    HomeRange range;            // 648
    RandomRange waitTime;       // 680
    RandomRange range688;       // 688
    RandomRange searchTime;     // 696
    RandomRange range704;       // 704
    RandomRange range712;       // 712
    RandomRange range720;       // 720
    RandomRange range728;       // 728
    RandomRange stunTime;       // 736
    RandomRange recoverTime;    // 744
    RandomRange returnTime;     // 752
    RandomRange range760;       // 760
    RandomRange attackTime;     // 768
    float timer776;             // 776
    float value780;             // 780
    int reincarnationsLeft;     // 784
    float value788, value792;   // 788
    float value796, value800;   // 796
    float value804, value808;   // 804
    float value812, value816;   // 812
    int targetKinds;            // 820: one bit for each kind of target, 0 for all
    int word824;                // 824
    int word828;                // 828
    float contactDamage;        // 832
    float contactInterval;      // 836
    float contactTimer;         // 840
    char pad844[20];
    float reach864;             // 864
    char pad868[4];
    float value872;             // 872
    char pad876[12];
    float value888, value892;   // 888
    float value896;             // 896
    float speed;                // 900
    float scale904;             // 904
    float scale908;             // 908
    int seenAttack;             // 912: number of the last attack that this creature reacted to
    int word916;                // 916
    float value920;             // 920
    float value924;             // 924
    float value928;             // 928
    int lastAnimation;          // 932
    float value936;             // 936
    unsigned char byte940;      // 940
    unsigned char dying;        // 941
    unsigned char byte942;      // 942
    unsigned char byte943;      // 943
    unsigned char byte944;      // 944
    char pad945[1];
    unsigned char reportsFailedSteps;// 946
    unsigned char fixedSpeeds;  // 947
    char pad948[4];
    unsigned char hasHome;      // 952
    char pad953[3];
    Vec3 home;                  // 956
    char pad968[4];
    float damageFactors[11];    // 972: by kind of attack
    float moveSpeeds[11];       // 1016
    float turnSpeeds[11];       // 1060
    float speedScale;           // 1104
    float speedRate;            // 1108
    float pushScale;            // 1112
    float pushRate;             // 1116
    float value1120;            // 1120
    float savedAnimationSpeed;  // 1124
    float savedGravity;         // 1128
    float savedFriction;        // 1132
    float value1136;            // 1136
    int stunCount;              // 1140
    int copies;                 // 1144
    int originatingActorId;     // 1148
    char pad1152[16];
    Vec3 velocity1168;          // 1168
    Vec3 velocity1180;          // 1180
    float value1192;            // 1192
    ActorPtr actor1196;         // 1196
    char pad1208[8];
    Overlay* overlay;           // 1216
    int* overlayListBegin;      // 1220
    int* overlayList;           // 1224
    Vec3 point1228;             // 1228
    char pad1240[44];
    float value1284, value1288; // 1284
    int lastAttack;             // 1292: number of the attack
    float bodyScale;            // 1296
    Countdown countdown;        // 1300
    float value1308;            // 1308
    ActorTarget target1312;     // 1312
    ActorTarget target;         // 1340
    ActorTarget target1368;     // 1368
    int word1396;               // 1396

    bool ImmuneToFire() const { return immuneToFire; }
    bool ImmuneToImpact() const { return immuneToImpact; }
    void StartCountdown(float value) {
        countdown.left = maxFloat(value, 0.0f);
        countdown.expired = 0;
    }
    float InvulnerableTime() const { return health ? health->invulnerable : 0.0f; }
    int IsVisible() const { return visibility ? visibility->visible : 0; }
    bool AnimationHas(int mask) const {
        bool set = true;
        if (!(animation->flags & mask))
            set = false;
        return set;
    }
    bool MovesVertically() const {
        bool vertical = false;
        if (animation && AnimationHas(0xA0))
            vertical = true;
        return vertical;
    }
    int ModeId() const { return mode ? mode->id : 0; }
    bool HasFixedSpeeds() const {
        bool fixed = true;
        if (!(settings620 & 0x20))
            fixed = false;
        return fixed;
    }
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

struct TextFileParser;
struct Property { int words[4]; };

extern "C" {
Creature* Player__6CLevelCFi(Level*, int);
int GetProperty__15CTextFileParserFPvPC9CProperty(TextFileParser*, void*, const Property*);
int ParseProperty__6CActorFR15CTextFileParser(Creature*, TextFileParser*);
extern const Property m_MemberProperties__9CCreature, lbl_802831B8, m_MemberProperties__Q29CCreature14CCreatureLeash, m_MemberProperties__Q29CCreature8CTimings;
}

inline float distance(float value) { return value < 0.0f ? -value : value; }

// Is the player at a height this creature can reach?
inline bool canReachPlayer(Creature* self) {
    if (!Player__6CLevelCFi(self->level, 0))
        return false;
    if (!self->IsFlying()) {
        const float reach = 20.0f;
        if (distance(Player__6CLevelCFi(self->level, 0)->position.y - self->position.y) > reach)
            return false;
    }
    return true;
}

inline bool parseProperty(TextFileParser* parser, void* value, const Property* property) {
    bool parsed = false;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, value, property))
        parsed = true;
    return parsed;
}

inline bool parseCreature(Creature* self, TextFileParser* parser) {
    return GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__9CCreature)
        || parseProperty(parser, self->property640, &lbl_802831B8)
        || parseProperty(parser, &self->range, &m_MemberProperties__Q29CCreature14CCreatureLeash)
        || parseProperty(parser, &self->waitTime, &m_MemberProperties__Q29CCreature8CTimings)
        || ParseProperty__6CActorFR15CTextFileParser(self, parser);
}

#endif
