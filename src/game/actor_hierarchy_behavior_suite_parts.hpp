// Vexx (GJXP51): the optional parts of an actor, as actor_hierarchy_behavior_suite uses them in CActor::ParseProperty. Class and function
// names come from the PS2 build (INFERRED: a name with a number is only the offset of a field or the address of a function).
#ifndef GAME_ACTOR_HIERARCHY_BEHAVIOR_SUITE_PARTS_HPP
#define GAME_ACTOR_HIERARCHY_BEHAVIOR_SUITE_PARTS_HPP

struct CProperty {
    const char* name;
    int kind;
    int offset;
    const float* scale;
};
struct CTextFileParser {
    SLOT4(a) SLOT4(b) SLOT(1)
    virtual const char* Value();                             // 10
    virtual int Is(const char* name);                        // 11
    SLOT4(c) SLOT4(d) SLOT4(e) SLOT4(f) SLOT4(g) SLOT4(h) SLOT4(i) SLOT(2) SLOT(3)
    virtual int Get(const char* name, vector3& value);       // 42
    SLOT(4) SLOT(5)
    virtual int GetFloat(const char* name, float& value);    // 45
    virtual int GetInt(const char* name, int& value);        // 46
    SLOT4(j) SLOT(6)
    virtual int GetBool(const char* name, int& value);       // 52
    int GetProperty(void* object, const CProperty*) __asm__("GetProperty__15CTextFileParserFPvPC9CProperty");
};

namespace x_std {
struct string {
    char* data;
    string(const string&) __asm__("__ct__Q25x_std6stringFRCQ25x_std6string");
    ~string() {
        if (data != emptyData) Delete();
    }
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    static char* emptyData __asm__("m_EmptyData__Q25x_std6string");
};
}

struct CPlatformBehaviour {
    int words[62];
    CPlatformBehaviour() __asm__("__ct__18CPlatformBehaviourFv");
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__18CPlatformBehaviourFR15CTextFileParser");
    int DoesSomething() const __asm__("DoesSomething__18CPlatformBehaviourCFv");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__18CPlatformBehaviourFRC15CTextFileParser");
};
struct CActorMotion : CGameClassAllocator {
    int words[9];     // 4: the base takes the first word
    float wallHeight;  // 40
    int words44[3];
    CActorMotion() __asm__("__ct__12CActorMotionFv");
    void Construct() __asm__("__ct__12CActorMotionFv");  // the constructor, for an object that has its place
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__12CActorMotionFR15CTextFileParser");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__12CActorMotionFRC15CTextFileParser");
};
struct CAutoSpin : CGameClassAllocator {
    int words[12];
    CAutoSpin() __asm__("__ct__9CAutoSpinFv");
    void Construct() __asm__("__ct__9CAutoSpinFv");  // the constructor, for an object that has its place
    ~CAutoSpin();
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__9CAutoSpinFR15CTextFileParser");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__9CAutoSpinFRC15CTextFileParser");
};
struct CActorHealth : CGameClassAllocator {
    float health;  // 4
    int words[5];
    CActorHealth() __asm__("__ct__12CActorHealthFv");
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__12CActorHealthFR15CTextFileParser");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__12CActorHealthFRC15CTextFileParser");
};
struct CPathFollower {
    int path;
    float time;
    int stopNode;           // 8
    int startNode, node, leftNode, nodeNow, leftNodeNow;
    unsigned char isForward;  // 32
    unsigned char isStopped, isPaused, isAtEnd, isAtStopNode, isJump, isTimeSet;
    vector3 offset;         // 40
    virtual ~CPathFollower();  // 1; the table of virtual functions is at 52
    SLOT4(a) SLOT4(b) SLOT(1) SLOT(2)
    virtual int ParseProperty(CTextFileParser&);  // 12
};
struct CPrecisePathFollower : CPathFollower, CGameClassAllocator {
    int value60;
    int useCenter;          // 64
    int isHeightFree;
    int isSliding;
    float bounce;           // 76
    float release1Speed, release2Speed, friction, push;
    int doesWarpBack;       // 96
    CPrecisePathFollower() __asm__("__ct__20CPrecisePathFollowerFv");
    ~CPrecisePathFollower() {}
    virtual int ParseProperty(CTextFileParser&) __asm__("ParseProperty__20CPrecisePathFollowerFR15CTextFileParser");
    int IsEmpty() const __asm__("IsEmpty__20CPrecisePathFollowerCFv");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__20CPrecisePathFollowerFRC15CTextFileParser");
};
struct CBounceBehaviour {
    int words[29];
    CBounceBehaviour() __asm__("__ct__16CBounceBehaviourFv");
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__16CBounceBehaviourFR15CTextFileParser");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__16CBounceBehaviourFRC15CTextFileParser");
};
struct CDamageBehaviour : CGameClassAllocator {
    int words[7];
    CDamageBehaviour() __asm__("__ct__16CDamageBehaviourFv");
    ~CDamageBehaviour();
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__16CDamageBehaviourFR15CTextFileParser");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__16CDamageBehaviourFRC15CTextFileParser");
};
struct CActorKeySequence : CGameClassAllocator {
    int kind;                // 4: the base takes the first word
    int flags;
    x_std::string trigger;   // 12
    x_std::string sequence;  // 16
    int triggerKeys;
    int sequenceKeys;
    int wasMatched;
    CActorKeySequence() __asm__("__ct__17CActorKeySequenceFv");
    ~CActorKeySequence() {}
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__17CActorKeySequenceFR15CTextFileParser");
    int IsEmpty() const __asm__("IsEmpty__17CActorKeySequenceCFv");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__17CActorKeySequenceFRC15CTextFileParser");
};
struct CInterest : CGameClassAllocator {
    float interest;  // 4
    CInterest() __asm__("__ct__9CInterestFv");
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__9CInterestFR15CTextFileParser");
    int IsEmpty() const __asm__("IsEmpty__9CInterestCFv");
    static int IsProperty(const CTextFileParser&) __asm__("IsProperty__9CInterestFRC15CTextFileParser");
};
struct CHistoryItem {
    int words[2];
    int ParseProperty(CTextFileParser&, const char* first, const char* second) __asm__("ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc");
};
struct CActorUpdateInfo {
    int words[3];
    int ParseProperty(CTextFileParser&) __asm__("ParseProperty__16CActorUpdateInfoFR15CTextFileParser");
};
extern "C" int x_memcmp__FPCvT0i(const void*, const void*, int);
#endif
