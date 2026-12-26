// Types and macros that the link causes, conditionals and events share.
#ifndef GAME_LINK_EVENT_PARAMETERS_TYPES_HPP
#define GAME_LINK_EVENT_PARAMETERS_TYPES_HPP
#include "game/scene_particles_link_events_decls.hpp"
#include "game/particles_tail_types.hpp"
class CShadowManager;

// A text that frees its characters when it goes away.
struct LinkText : LinkString {
    LinkText(const LinkText&);
    ~LinkText();
};

extern "C" {
void Delete__Q25x_std6stringFv(LinkString*);
void __as__Q25x_std6stringFRCQ25x_std6string(LinkString*, const LinkString&);
LinkText MakeDataFileName__5CGameCFPCc(const CGame*, const char*);
void ChangeToDataFileName__5CGameCFRQ25x_std6string(const CGame*, LinkString*);
int CLinkConditional_IsTrue(const void* self, CActor* target);
const char* CActor_IdText(const CActor*);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const void*);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
const float& min_f___5x_stdFRCfRCf(const float&, const float&);                  // x_std::min<float>
float ChannelValue__19CMachinePartFormulaFRC6CActorQ219CMachinePartFormula16InputChannelType(const CActor*, int channel);                           // CMachinePartFormula::ChannelValue
int HistoryItemValue__5CGameFUi(CGame*, unsigned int history);
void SetTimer__6CActorFf(CActor*, float seconds);                                // CActor::SetTimer
CLevel* FindLevelByFileName__5CGameCFPCc(const CGame*, const char*);
void __ct__10CSoundInfoFv(void*);
}

inline LinkText::~LinkText() {
    if (data != m_EmptyData__Q25x_std6string)
        Delete__Q25x_std6stringFv(this);
}

enum ValueTest {
    kEqual,
    kNotEqual,
    kLess,
    kLessOrEqual,
    kGreater,
    kGreaterOrEqual,
    kFirstCase,
    kSecondCase,
    kInRange,
    kOutOfRange
};

template <class T>
inline bool InRange(T value, T low, T high) {
    return value >= low && value <= high;
}

// Compares a number in the way that a designer chose. An unknown test leaves the result alone.
#define TEST_FLOAT(result, test, value, low, high) \
    switch (test) { \
    case 0: \
        result = value == low; \
        break; \
    case 1: \
        result = value != low; \
        break; \
    case 2: \
        result = value < low; \
        break; \
    case 3: \
        result = value <= low; \
        break; \
    case 4: \
        result = value > low; \
        break; \
    case 5: \
        result = value >= low; \
        break; \
    case 6: \
        result = InRange(value, low, high); \
        break; \
    case 7: \
        result = !InRange(value, low, high); \
        break; \
    }

#define TEST_INTEGER(result, test, value, low, high) \
    switch (test) { \
    case 0: \
        result = value == low; \
        break; \
    case 1: \
        result = value != low; \
        break; \
    case 2: \
        result = value < low; \
        break; \
    case 3: \
        result = value <= low; \
        break; \
    case 4: \
        result = value > low; \
        break; \
    case 5: \
        result = value >= low; \
        break; \
    case 6: \
        result = value == low || value == high; \
        break; \
    case 7: \
        result = value != low && value != high; \
        break; \
    case 8: \
        result = InRange(value, low, high); \
        break; \
    case 9: \
        result = !InRange(value, low, high); \
        break; \
    }

inline bool HasAny(unsigned int bits, unsigned int mask) { return (bits & mask) != 0; }
inline bool HasAll(unsigned int bits, unsigned int mask) { return (bits & mask) == mask; }

struct ActorTypeInfo {
    char unknown00[0x10];
    const char* name;
};

struct ActorHealth {
    int unknown00;
    float value;
};

struct ActorTimer {
    char unknown00[0xC];
    float remaining;
};

// The fields of an actor that the causes read.
struct CauseTarget {
    char unknown000[0x34];
    unsigned int flags;             // 0x034
    char unknown038[0x30];
    unsigned char contactA;         // 0x068
    unsigned char contactB;         // 0x069
    char unknown06A[0xA];
    const char* name;               // 0x074
    char unknown078[0x184];
    ActorTypeInfo* type;            // 0x1FC
    ActorHealth* health;            // 0x200
    ActorTimer* timer;              // 0x204
    char* associates;               // 0x208
    char unknown20C[0x1C];
    int controlled;                 // 0x228
};

// Selects actors by their flags, their type and their name. An empty field accepts every actor.
struct ActorFilter {
    unsigned int flags;
    LinkString type;
    LinkString name;

    bool FlagsMatch(const CauseTarget* actor) const {
        bool result = true;
        if (flags)
            result = actor && HasAny(actor->flags, flags);
        return result;
    }
};

// Selects the surface materials of a contact.
struct MaterialFilter {
    unsigned int any;
    unsigned int only;
    unsigned int never;
};

struct SoundInfo {
    char unknown00[0x10];
    short id;                       // 0x10
    char unknown12[10];
};

struct CauseContact {
    char unknown00[0x34];
    CauseTarget* actor;             // 0x34
    char unknown38[0x1C];
    int material;                   // 0x54
};

// The connected controllers, one bit for each.
struct ControllerState {
    unsigned int connected;
    unsigned int players;
    unsigned int disabled;
};

struct CauseGame {
    char unknown00[0x98];
    void* languages;                // 0x98
    char unknown9C[4];
    void* instanceValues;           // 0xA0
    char unknownA4[0x30];
    ControllerState* controllers;   // 0xD4
    int videoMode;                  // 0xD8
};

inline CauseGame* Game() { return reinterpret_cast<CauseGame*>(_g_Game); }
// Tests an actor against a filter.
#define MATCH_FILTER(result, filter, target, typeKnown) \
    bool result = true; \
    if (filter.flags) \
        result = target && HasAny(target->flags, filter.flags); \
    if (result && !filter.type.IsEmpty()) \
        result = target && typeKnown && x_stricmp__FPCcT0(target->type->name, filter.type.data) == 0; \
    if (result && !filter.name.IsEmpty()) \
        result = target && x_stricmp__FPCcT0(target->name, filter.name.data) == 0;

// Reads the property table and then changes the file name to a full path.
#define PARSE_CAUSE_WITH_FILE(self, parser, properties, field) \
    int result = 0; \
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, properties)) { \
        result = 1; \
        if (parser->IsProperty(lbl_8025CA6C) && !field.IsEmpty()) \
            __as__Q25x_std6stringFRCQ25x_std6string(&field, MakeDataFileName__5CGameCFPCc(_g_Game, field.data)); \
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser)) { \
        result = 1; \
    } \
    return result;

extern "C" {
extern const CProperty m_MemberProperties__19CCollisionLinkCause[], m_MemberProperties__27CRegionEntryOrExitLinkCause[], m_MemberProperties__21CEmbarkationLinkCause[], m_MemberProperties__22CActorSpawnedLinkCause[], m_MemberProperties__14CDropLinkCause[], m_MemberProperties__26CControllerButtonLinkCause[];
extern const char lbl_8025CA6C[];  // "S"
}

// A row of a property table. The table ends with a row of zeros.
class CProperty {
public:
    const char* name;
    int kind;
    int offset;
    const float* scale;
};

struct DayTime {
    int second;
    int minute;
    int hour;
    int day;
};
struct DayClock {
    int hoursPerDay;
    int minutesPerHour;
    int unknown08[2];
    DayTime time;                   // 0x10
    int DayMinutes(const DayTime& at) const { return at.minute + minutesPerHour * at.hour; }
    int Minutes(const DayTime& at) const { return at.minute + minutesPerHour * (at.hour + hoursPerDay * at.day); }
};

#endif
