// Vexx (GJXP51) - link causes: counter value, time of day range, history item value, path node
// Range: 0x8005B6F0 - 0x8005BD80
#include "game/x_vector.hpp"
#include "game/particles_front_types.hpp"

enum ComparisonType {
    kEqual,
    kNotEqual,
    kLess,
    kLessOrEqual,
    kGreater,
    kGreaterOrEqual
};

// Compares two numbers in the way that a designer chose. An unknown type leaves the result alone.
#define COMPARE(result, type, left, right) \
    switch (type) { \
    case kEqual: \
        result = left == right; \
        break; \
    case kNotEqual: \
        result = left != right; \
        break; \
    case kLess: \
        result = left < right; \
        break; \
    case kLessOrEqual: \
        result = left <= right; \
        break; \
    case kGreater: \
        result = left > right; \
        break; \
    case kGreaterOrEqual: \
        result = left >= right; \
        break; \
    }

struct Comparison {
    int type;
    int value;
};

struct CounterChange {
    int counter;
    int previous;
    int current;
};
struct CCounterValueLinkCause {
    int words00[5];
    int counter;                    // 0x14
    Comparison current;             // 0x18
    Comparison previous;            // 0x20
};

struct GameTime {
    int second;
    int minute;
    int hour;
    int day;
};
struct GameClock {
    int hoursPerDay;
    int minutesPerHour;
    int words08[2];
    GameTime time;                  // 0x10
    int DayMinutes(const GameTime& at) const { return at.minute + minutesPerHour * at.hour; }
    int Minutes(const GameTime& at) const { return at.minute + minutesPerHour * (at.hour + hoursPerDay * at.day); }
};
struct CauseLevel {
    int words000[105];
    GameClock* clock;               // 0x1A4
};
struct CauseHistory {
    int words00[6];
    int item;                       // 0x18
    int words1C[7];
    struct CausePath* path;         // 0x38
};
struct CausePath {
    int words00[2];
    x_std::vector<void*> nodes;     // 0x08
    int words18[7];
    const char* name;               // 0x34
};
class CauseActor {
public:
    int words000[22];
    CauseLevel* level;              // 0x58
    int words05C[108];
    CauseHistory* history;          // 0x20C
    int words210[20];
    int HistoryItem() const {
        int item = 0;
        if (history)
            item = history->item;
        return item;
    }
    virtual void Slot01();          // 0x260: table of virtual functions
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual int CurrentPathNode();
    virtual int NextPathNode();
};

struct CTimeOfDayRangeLinkCause {
    int words00[5];
    unsigned int transitions;       // 0x14
    int day;                        // 0x18
    int hour;                       // 0x1C
    int minute;                     // 0x20
    int days;                       // 0x24
    int hours;                      // 0x28
    int minutes;                    // 0x2C
};

struct HistoryChange {
    int item;
    int value;
    int repeated;
};
struct CHistoryItemValueLinkCause {
    int words00[5];
    int item;                       // 0x14
    int word18;
    Comparison value;               // 0x1C
    int onlyChanges;                // 0x24
};
struct CPathNodeLinkCause {
    int words00[5];
    int arriving;                   // 0x14
    int node;                       // 0x18
    const char* path;               // 0x1C
    int PathLength() const { return reinterpret_cast<const int*>(path)[-2]; }
};

// A field that the text file can set: its name there, its kind and its place in the object.
class CProperty {
public:
    const char* name;
    int kind;
    int offset;
    const float* scale;
};

extern "C" {
// The constants stand in the order of the retail file. The parsing functions that use the property lists are in link_event_parameters.
extern const char lbl_8025C738[] = "";
// These names are shared: the property tables that follow this range in retail use them too.
extern const char lbl_8025C73C[] = "N";
extern const char lbl_8025C740[] = "V";
extern const char lbl_8025C744[] = "C";
// CCounterValueLinkCause
extern const CProperty m_MemberProperties__22CCounterValueLinkCause[6] = {
    {lbl_8025C73C, 1, 20, 0}, {lbl_8025C740, 1, 28, 0}, {lbl_8025C744, 14, 24, 0}, {"OV", 1, 36, 0}, {"OC", 14, 32, 0}, {0, 0, 0, 0},
};
extern const char lbl_8025C7B0[] = "Types";
extern const CProperty lbl_8025C7B8[2] = {
    {lbl_8025C7B0, 1, 20, 0}, {0, 0, 0, 0},
};
extern const CProperty lbl_8025C7E0[2] = {
    {"Time", 13, 20, 0}, {0, 0, 0, 0},
};
extern const CProperty m_MemberProperties__19CTimeOfDayLinkCause[4] = {
    {"D", 4, 20, 0}, {"H", 4, 24, 0}, {"M", 4, 28, 0}, {0, 0, 0, 0},
};
// CTimeOfDayRangeLinkCause
extern const CProperty m_MemberProperties__24CTimeOfDayRangeLinkCause[8] = {
    {lbl_8025C744, 4, 20, 0}, {"D", 4, 24, 0}, {"H", 4, 28, 0}, {"M", 4, 32, 0}, {"DC", 4, 36, 0}, {"HC", 4, 40, 0}, {"MC", 4, 44, 0}, {0, 0, 0, 0},
};

// Which changes of a time range are wanted. Index: first test, the day went back, was inside before, is inside now.
extern const unsigned int ConditionsSatisfiedLookup_882[2][2][2][2] = {
    { { { 0, 5 }, { 10, 0 } }, { { 0, 17 }, { 34, 0 } } },
    { { { 130, 65 }, { 130, 65 } }, { { 130, 65 }, { 130, 65 } } },
};

// 0x8005B6F0 (424 bytes): CCounterValueLinkCause::ConditionIsTrue
bool ConditionIsTrue__22CCounterValueLinkCauseCFPC6CActorPC6CActorPCv(const CCounterValueLinkCause* self, const CauseActor*, const CauseActor*, const CounterChange* change) {
    bool result = change->counter == self->counter;
    if (result) {
        int current = change->current;
        int previous = change->previous;
        COMPARE(result, self->current.type, current, self->current.value)
        if (result)
            COMPARE(result, self->previous.type, previous, self->previous.value)
    }
    return result;
}

// 0x8005B898 (712 bytes): CTimeOfDayRangeLinkCause::ConditionIsTrue
bool ConditionIsTrue__24CTimeOfDayRangeLinkCauseCFPC6CActorPC6CActorPCv(const CTimeOfDayRangeLinkCause* self, const CauseActor*, const CauseActor* actor, const GameTime* previous) {
    const GameClock* clock = actor->level->clock;
    bool first = previous == 0;
    int now = clock->Minutes(clock->time);
    int before = previous ? clock->Minutes(*previous) : -1;
    bool isInside = false;
    bool wasInside = false;
    bool everyHour = self->hour < 0;
    bool everyDay = self->day < 0;
    if (everyDay && !everyHour) {
        {
            int start = self->minute + clock->minutesPerHour * self->hour;
            int end = (start + self->minutes + clock->minutesPerHour * self->hours) %
                      (clock->minutesPerHour * clock->hoursPerDay);
            int old = previous ? clock->DayMinutes(*previous) : -1;
            int current = clock->DayMinutes(clock->time);
            if (end < start) {
                isInside = current < end || current >= start;
                wasInside = previous && (old < end || old >= start);
            } else {
                isInside = current >= start && current < end;
                wasInside = old >= start && old < end;
            }
        }
    } else if (everyDay && everyHour) {
        {
            int start = self->minute;
            int end = (start + self->minutes) % clock->minutesPerHour;
            int old = previous ? previous->minute : -1;
            int current = clock->time.minute;
            if (end < start) {
                isInside = current < end || current >= start;
                wasInside = previous && (old < end || old >= start);
            } else {
                isInside = current >= start && current < end;
                wasInside = old >= start && old < end;
            }
        }
    } else if (everyDay || !everyHour) {
        int start = self->minute + clock->minutesPerHour * (self->hour + clock->hoursPerDay * self->day);
        int end = start + self->minutes + clock->minutesPerHour * (self->hours + clock->hoursPerDay * self->days);
        isInside = now >= start && now < end;
        wasInside = before >= start && before < end;
    }
    return (self->transitions & ConditionsSatisfiedLookup_882[first][before > now][wasInside][isInside]) != 0;
}

// 0x8005BB60 (304 bytes): CHistoryItemValueLinkCause::ConditionIsTrue
bool ConditionIsTrue__26CHistoryItemValueLinkCauseCFPC6CActorPC6CActorPCv(const CHistoryItemValueLinkCause* self, const CauseActor*, const CauseActor* actor, const HistoryChange* change) {
    int item = self->item;
    bool result = true;
    if (item == 0)
        item = actor->HistoryItem();
    if (change->repeated && self->onlyChanges)
        result = false;
    result = result && change->item == item;
    if (result) {
        int value = change->value;
        COMPARE(result, self->value.type, value, self->value.value)
    }
    return result;
}

// 0x8005BC90 (240 bytes): CPathNodeLinkCause::ConditionIsTrue
bool ConditionIsTrue__18CPathNodeLinkCauseCFPC6CActorPC6CActorPCv(const CPathNodeLinkCause* self, const CauseActor*, CauseActor* actor, const void*) {
    bool result = false;
    const CausePath* path = 0;
    if (actor->history)
        path = actor->history->path;
    if (path) {
        int node = self->node;
        if (node == 0) {
            result = true;
        } else {
            int index = (node < 0 ? path->nodes.size() : node) - 1;
            int current;
            if (self->arriving)
                current = actor->CurrentPathNode();
            else
                current = actor->NextPathNode();
            result = index == current;
        }
        if (result && self->PathLength())
            result = x_stricmp__FPCcT0(self->path, path->name) == 0;
    }
    return result;
}
}
