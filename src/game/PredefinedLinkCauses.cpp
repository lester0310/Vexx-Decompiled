// Vexx (GJXP51) - the causes of link events that the engine knows
// Range: 0x8005B6F0 - 0x8005F2A0 (15280 bytes, 116 functions). INFERRED: the file name, from the classes.
// Built with -mps-float. Owns .rodata 0x8025C6C8-0x8025CEF0.
// The order of the functions, the property tables and their texts must stay: the compiler writes the texts in the order of the file.
#pragma implementation "predefined_link_causes.hpp"
#include "game/predefined_link_events_parts.hpp"

// INFERRED: nothing reads them. Retail has them here, perhaps of a source file that is otherwise gone.
static int lbl_802A4A88[10] __attribute__((aligned(8))) = {0};

extern "C" {
// Strings of the shared headers
extern const char lbl_8025C6C8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025C6F4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8025C710[] = "Filename not saved in release builds.";
extern const char lbl_8025C738[] = "";

extern char DebugGameLinks[];
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
}
extern CStreamingVideoManager* g_pStreamingVideoManager;

// The buttons of a controller. engine_runtime_tail_types.hpp has the whole state.
struct CPadButtons {
    unsigned int m_held;
    unsigned int m_up;
    unsigned int m_pressed;
    unsigned int m_released;
};
struct CPadState {
    char unknown0[24];
    CPadButtons m_buttons;  // 24
    char unknown40[44];
};
extern "C" CPadState m_joystick__13CInputManager[];

static inline bool HasAny(unsigned int bits, unsigned int mask) { return (bits & mask) != 0; }
static inline bool HasAll(unsigned int bits, unsigned int mask) { return (bits & mask) == mask; }


// Compares two numbers in the way that a designer chose. An unknown type leaves the result alone.
#define COMPARE(result, type, left, right) \
    switch (type) { \
    case CValueTest::kEqual: \
        result = left == right; \
        break; \
    case CValueTest::kNotEqual: \
        result = left != right; \
        break; \
    case CValueTest::kLess: \
        result = left < right; \
        break; \
    case CValueTest::kLessOrEqual: \
        result = left <= right; \
        break; \
    case CValueTest::kGreater: \
        result = left > right; \
        break; \
    case CValueTest::kGreaterOrEqual: \
        result = left >= right; \
        break; \
    }


// Tests an actor against a filter.
#define MATCH_FILTER(result, filter, target, typeKnown) \
    bool result = true; \
    if (filter.m_kinds) \
        result = target && HasAny(target->m_kinds, filter.m_kinds); \
    if (result && !filter.m_file.empty()) \
        result = target && typeKnown && x_stricmp(target->m_typeInfo->m_fileName, filter.m_file.c_str()) == 0; \
    if (result && !filter.m_name.empty()) \
        result = target && x_stricmp(target->m_name, filter.m_name.c_str()) == 0;

// Reads the property table and then changes the file name to a full path.
#define PARSE_CAUSE_WITH_FILE(parser) \
    int result = 0; \
    if (parser.GetProperty(this, m_MemberProperties)) { \
        result = 1; \
        if (parser == "S" && !m_actor.m_file.empty()) \
            m_actor.m_file = _g_Game->MakeDataFileName(m_actor.m_file.c_str()); \
    } else if (CLinkCause::ParseProperty(parser)) { \
        result = 1; \
    } \
    return result;

// What the causes get as data
struct CCounterChange {
    int m_counter;
    int m_previous;
    int m_current;
};
struct CHistoryItemChange {
    int m_item;
    int m_value;
    int m_isRepeated;
};
struct CDamage {
    int unknown0;
    int m_kind;
};
struct CPlayedSound {
    int m_action;
    int m_count;
    int m_group;
};
struct CMemoryUnitChange {
    int m_action;
    int m_state;
};
// The path that an actor follows
struct CFollowedPath {
    int unknown0[2];
    VectorOf<void*> m_nodes;  // 8
    int unknown24[7];
    const char* m_name;       // 52
};
class CPerformanceGroup {
public:
    char unknown0[36];
    const char* m_file;  // 36
};

static inline int Minutes(const CGeneralClock* clock, const CGeneralClockTime& at) {
    return at.m_minutes + clock->m_minutesPerHour * (at.m_hours + clock->m_hoursPerDay * at.m_days);
}
static inline int DayMinutes(const CGeneralClock* clock, const CGeneralClockTime& at) {
    return at.m_minutes + clock->m_minutesPerHour * at.m_hours;
}


const CProperty CCounterValueLinkCause::m_MemberProperties[] = {
    {"N", 1, 20, 0},
    {"V", 1, 28, 0},
    {"C", 14, 24, 0},
    {"OV", 1, 36, 0},
    {"OC", 14, 32, 0},
    {0, 0, 0, 0},
};

inline CCounterValueLinkCause::CCounterValueLinkCause() {
    m_current.m_type = CValueTest::kGreaterOrEqual;
    m_counter = 0;
    m_current.m_value = 0;
}

inline int CCounterValueLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}

int CCounterValueLinkCause::ConditionIsTrue(const CActor*, const CActor*, const void* data) const {
    const CCounterChange* change = static_cast<const CCounterChange*>(data);
    bool result = change->m_counter == m_counter;
    if (result) {
        int current = change->m_current;
        int previous = change->m_previous;
        COMPARE(result, m_current.m_type, current, m_current.m_value)
        if (result)
            COMPARE(result, m_previous.m_type, previous, m_previous.m_value)
    }
    return result;
}

const CProperty CActorKindLinkCause::m_MemberProperties[] = {
    {"Types", 1, 20, 0},
    {0, 0, 0, 0},
};
// Name INFERRED (not recovered): describes what the code does.
inline int CActorKindLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
// Name INFERRED (not recovered): describes what the code does.
inline int CActorKindLinkCause::ConditionIsTrue(const CActor* first, const CActor*, const void*) const {
    int result = 0;
    if (first) {
        if (m_kinds == 0 || HasAny(first->m_kinds, m_kinds))
            result = 1;
    }
    return result;
}

const CProperty CTimeLinkCause::m_MemberProperties[] = {
    {"Time", 13, 20, 0},
    {0, 0, 0, 0},
};
inline CTimeLinkCause::CTimeLinkCause() { m_time = 0.0f; }
inline int CTimeLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
inline int CTimeLinkCause::ConditionIsTrue(const CActor* first, const CActor*, const void*) const {
    bool result = true;
    if (first) {
        float previous;
        float current;
        if (first->ProcessingAnimationTimeLinks()) {
            previous = first->PreviousAnimationTime();
            current = first->CurrentAnimationTime();
        } else {
            previous = first->PreviousActorTime();
            current = first->CurrentActorTime();
        }
        if (previous <= current)
            result = previous <= m_time && m_time < current;
        else
            result = previous <= m_time || m_time < current;
    }
    return result;
}

const CProperty CTimeOfDayLinkCause::m_MemberProperties[] = {
    {"D", 4, 20, 0},
    {"H", 4, 24, 0},
    {"M", 4, 28, 0},
    {0, 0, 0, 0},
};
inline CTimeOfDayLinkCause::CTimeOfDayLinkCause() {
    m_day = 0;
    m_hour = 0;
    m_minute = 0;
}
inline int CTimeOfDayLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
inline int CTimeOfDayLinkCause::ConditionIsTrue(const CActor*, const CActor* second, const void*) const {
    const CGeneralClockTime& time = second->m_level->m_clock->m_time;
    int result = 0;
    if ((m_day < 0 || m_day == time.m_days) && (m_hour < 0 || m_hour == time.m_hours) && (m_minute < 0 || m_minute == time.m_minutes))
        result = 1;
    return result;
}

const CProperty CTimeOfDayRangeLinkCause::m_MemberProperties[] = {
    {"C", 4, 20, 0},
    {"D", 4, 24, 0},
    {"H", 4, 28, 0},
    {"M", 4, 32, 0},
    {"DC", 4, 36, 0},
    {"HC", 4, 40, 0},
    {"MC", 4, 44, 0},
    {0, 0, 0, 0},
};
inline CTimeOfDayRangeLinkCause::CTimeOfDayRangeLinkCause() {
    m_day = 0;
    m_hour = 0;
    m_minute = 0;
    m_days = 0;
    m_hours = 0;
    m_transitions = 4;
    m_minutes = 0;
}
inline int CTimeOfDayRangeLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
        if (m_transitions == 0)
            m_transitions = 20;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
int CTimeOfDayRangeLinkCause::ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const {
    // Which changes are wanted. Index: first test, the day went back, was inside before, is inside now.
    static const unsigned int ConditionsSatisfiedLookup[2][2][2][2] = {
        { { { 0, 5 }, { 10, 0 } }, { { 0, 17 }, { 34, 0 } } },
        { { { 130, 65 }, { 130, 65 } }, { { 130, 65 }, { 130, 65 } } },
    };
    const CGeneralClockTime* previous = static_cast<const CGeneralClockTime*>(data);
    const CGeneralClock* clock = second->m_level->m_clock;
    bool isFirst = previous == 0;
    int now = Minutes(clock, clock->m_time);
    int before = previous ? Minutes(clock, *previous) : -1;
    bool isInside = false;
    bool wasInside = false;
    bool everyHour = m_hour < 0;
    bool everyDay = m_day < 0;
    if (everyDay && !everyHour) {
        {
            int start = m_minute + clock->m_minutesPerHour * m_hour;
            int end = (start + m_minutes + clock->m_minutesPerHour * m_hours) %
                      (clock->m_minutesPerHour * clock->m_hoursPerDay);
            int old = previous ? DayMinutes(clock, *previous) : -1;
            int current = DayMinutes(clock, clock->m_time);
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
            int start = m_minute;
            int end = (start + m_minutes) % clock->m_minutesPerHour;
            int old = previous ? previous->m_minutes : -1;
            int current = clock->m_time.m_minutes;
            if (end < start) {
                isInside = current < end || current >= start;
                wasInside = previous && (old < end || old >= start);
            } else {
                isInside = current >= start && current < end;
                wasInside = old >= start && old < end;
            }
        }
    } else if (everyDay || !everyHour) {
        int start = m_minute + clock->m_minutesPerHour * (m_hour + clock->m_hoursPerDay * m_day);
        int end = start + m_minutes + clock->m_minutesPerHour * (m_hours + clock->m_hoursPerDay * m_days);
        isInside = now >= start && now < end;
        wasInside = before >= start && before < end;
    }
    return (m_transitions & ConditionsSatisfiedLookup[isFirst][before > now][wasInside][isInside]) != 0;
}

const CProperty CHistoryItemValueLinkCause::m_MemberProperties[] = {
    {"Val", 1, 32, 0},
    {"Comp", 14, 28, 0},
    {"IoS", 8, 36, 0},
    {0, 0, 0, 0},
};
inline CHistoryItemValueLinkCause::CHistoryItemValueLinkCause() {
    m_value.m_type = CValueTest::kEqual;
    m_value.m_value = 0;
    m_onlyChanges = 1;
}
inline int CHistoryItemValueLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties) || m_item.ParseProperty(parser, "HstF", "Itm") || CLinkCause::ParseProperty(parser))
        result = 1;
    return result;
}
// The default item of an actor, 0 for none
static inline int DefaultItem(const CActor* actor) {
    int item = 0;
    if (actor->m_specialties.Get())
        item = actor->m_specialties->m_defaultHistory[0];
    return item;
}
int CHistoryItemValueLinkCause::ConditionIsTrue(const CActor*, const CActor* second, const void* data) const {
    const CHistoryItemChange* change = static_cast<const CHistoryItemChange*>(data);
    int item = m_item.m_id;
    bool result = true;
    if (item == 0)
        item = DefaultItem(second);
    if (change->m_isRepeated && m_onlyChanges)
        result = false;
    result = result && change->m_item == item;
    if (result) {
        int value = change->m_value;
        COMPARE(result, m_value.m_type, value, m_value.m_value)
    }
    return result;
}

const CProperty CPathNodeLinkCause::m_MemberProperties[] = {
    {"Node", 4, 24, 0},
    {"PN", 15, 28, 0},
    {0, 0, 0, 0},
};
inline CPathNodeLinkCause::CPathNodeLinkCause(int isArrival) {
    m_isArrival = isArrival;
    m_node = 0;
}
inline int CPathNodeLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
int CPathNodeLinkCause::ConditionIsTrue(const CActor*, const CActor* second, const void*) const {
    bool result = false;
    const CFollowedPath* path = 0;
    if (second->m_specialties.Get())
        path = static_cast<const CFollowedPath*>(second->m_specialties->m_path);
    if (path) {
        int node = m_node;
        if (node == 0) {
            result = true;
        } else {
            int index = (node < 0 ? path->m_nodes.Count() : node) - 1;
            int current;
            if (m_isArrival)
                current = second->RecentArrivalNode();
            else
                current = second->RecentDepartureNode();
            result = index == current;
        }
        if (result && !m_path.empty())
            result = x_stricmp(m_path.c_str(), path->m_name) == 0;
    }
    return result;
}

CPerformanceGroup* CPerformanceEndedLinkCause::m_PerformanceGroupToCheck = 0;
const CProperty CPerformanceEndedLinkCause::m_MemberProperties[] = {
    {"Name", 15, 20, 0},
    {0, 0, 0, 0},
};
inline CPerformanceEndedLinkCause::CPerformanceEndedLinkCause() {}
inline int CPerformanceEndedLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
        if (parser == "Name" && !m_file.empty()) {
            m_file = _g_Game->DataFileName(m_file.c_str());
            CGame::NormalizePath(m_file);
        }
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
inline int CPerformanceEndedLinkCause::ConditionIsTrue(const CActor*, const CActor*, const void*) const {
    int result = 0;
    if (m_file.empty()) {
        result = 1;
    } else if (m_PerformanceGroupToCheck) {
        const char* file = m_PerformanceGroupToCheck->m_file;
        if (x_stricmp(m_file.c_str(), *file ? file : 0) == 0)
            result = 1;
    }
    return result;
}
inline void CPerformanceEndedLinkCause::Trigger(CPerformanceGroup& group, CActor& actor) {
    m_PerformanceGroupToCheck = &group;
    actor.HandleCause(32, 0, 0);
    m_PerformanceGroupToCheck = 0;
}

int CControllerButtonLinkCause::m_LastControllerNumberThatTriggeredCause = 0;
// The button of each number that a designer can write
static const unsigned int ControllerButtonCauseButtonToJoystickButtonMappings[26] = {
    0, 0x8, 0x2, 0x1, 0x4, 0x400, 0x800, 0x1000, 0x2000, 0x10, 0x20, 0x40, 0x80, 0x4000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x8000, 0x100000, 0x200000, 0x400000, 0x800000, 0x100, 0x200, 0,
};
const CProperty CControllerButtonLinkCause::m_MemberProperties[] = {
    {"C", 14, 20, 0},
    {0, 0, 0, 0},
};
inline CControllerButtonLinkCause::CControllerButtonLinkCause() {
    m_action = kPressed;
    m_buttons = 0;
    m_anyButtons = 0;
    m_heldButtons = 0;
    m_upButtons = 0;
}
static inline unsigned int ButtonBit(int number) { return number ? 1 << (number - 1) : 0; }
static inline unsigned int ButtonMask(unsigned int numbers) {
    unsigned int mask = 0;
    for (int i = 1; numbers != 0 && i <= 24; i++) {
        unsigned int bit = ButtonBit(i);
        if (numbers & bit) {
            mask |= ControllerButtonCauseButtonToJoystickButtonMappings[i];
            numbers &= ~bit;
        }
    }
    return mask;
}
int CControllerButtonLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    int value = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (parser.Get("B", &value)) {
        result = 1;
        m_buttons = ControllerButtonCauseButtonToJoystickButtonMappings[value + 1];
    } else if (parser.Get("Any", &value)) {
        result = 1;
        m_anyButtons = ButtonMask(value);
    } else if (parser.Get("APs", &value)) {
        result = 1;
    } else if (parser.Get("AGc", &value)) {
        result = 1;
        if (value)
            m_anyButtons = ButtonMask(value);
    } else if (parser.Get("Up", &value)) {
        result = 1;
        m_upButtons = ButtonMask(value);
    } else if (parser.Get("Down", &value)) {
        result = 1;
        m_heldButtons = ButtonMask(value);
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
int CControllerButtonLinkCause::ConditionIsTrue(const CJoystick& joystick) const {
    int index = joystick.m_number;
    int result = 0;
    bool ready = HasAll(m_joystick__13CInputManager[index].m_buttons.m_held, m_heldButtons) && HasAll(m_joystick__13CInputManager[index].m_buttons.m_up, m_upButtons);
    if (ready) {
        if (m_anyButtons == 0) {
            switch (m_action) {
            case kPressed:
                result = HasAny(m_joystick__13CInputManager[index].m_buttons.m_pressed, m_buttons);
                break;
            case kReleased:
                result = HasAny(m_joystick__13CInputManager[index].m_buttons.m_released, m_buttons);
                break;
            case kHeld:
                result = HasAny(m_joystick__13CInputManager[index].m_buttons.m_held, m_buttons);
                break;
            case kUp:
                result = HasAny(m_joystick__13CInputManager[index].m_buttons.m_up, m_buttons);
                break;
            }
        } else {
            switch (m_action) {
            case kPressed:
                result = HasAny(m_joystick__13CInputManager[index].m_buttons.m_pressed, m_anyButtons);
                break;
            case kReleased:
                result = HasAny(m_joystick__13CInputManager[index].m_buttons.m_released, m_anyButtons);
                break;
            case kHeld:
                result = HasAny(m_joystick__13CInputManager[index].m_buttons.m_held, m_anyButtons);
                break;
            case kUp:
                result = HasAny(m_joystick__13CInputManager[index].m_buttons.m_up, m_anyButtons);
                break;
            }
        }
    }
    return result;
}

static inline bool UsesOneController(const CActor* actor) { return actor->m_joystick && actor->JoystickIsActive(); }
static inline bool UsesAnyController(const CActor* actor) { return actor->m_joystick && actor->JoysticksAreActive(); }
static inline bool UsesPlayerControllers(const CActor* actor) { return actor->m_joystick && actor->InUseJoysticksAreActive(); }
int CControllerButtonLinkCause::ConditionIsTrue(const CActor*, const CActor* second, const void*) const {
    int result = 0;
    if (UsesOneController(second)) {
        const CJoystick& joystick = second->Joystick();
        result = ConditionIsTrue(joystick);
        if (result)
            m_LastControllerNumberThatTriggeredCause = joystick.m_number + 1;
    } else if (UsesAnyController(second)) {
        const CGameControllers* controllers = _g_Game->m_controllers;
        for (int i = 0; !result && i < 8; i++) {
            if (!(controllers->m_disabled & (1 << i))) {
                CJoystick joystick;
                joystick.m_number = i;
                result = ConditionIsTrue(joystick);
                if (result)
                    m_LastControllerNumberThatTriggeredCause = i + 1;
            }
        }
    } else if (UsesPlayerControllers(second)) {
        const CGameControllers* controllers = _g_Game->m_controllers;
        for (int i = 0; !result && i < 8; i++) {
            if (HasAny(controllers->m_used, 1 << i)) {
                CJoystick joystick;
                joystick.m_number = i;
                result = ConditionIsTrue(joystick);
                if (result)
                    m_LastControllerNumberThatTriggeredCause = i + 1;
            }
        }
    }
    if (result)
        Print__7CDebugIFiPCce(DebugGameLinks, 0, "Link cause: controller button %s\n", second->IdText());
    return result;
}

const CProperty CControllerLinkCause::m_MemberProperties[] = {
    {"C", 4, 20, 0},
    {"Co", 4, 24, 0},
    {0, 0, 0, 0},
};
inline CControllerLinkCause::CControllerLinkCause() {
    m_changes = 0;
    m_options = 0;
}
inline int CControllerLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
int CControllerLinkCause::ConditionIsTrue(const CActor*, const CActor*, const void* data) const {
    const CDetails* change = static_cast<const CDetails*>(data);
    int result = 0;
    switch (change->m_kind) {
    case 0: {
        const CGameControllers* controllers = _g_Game->m_controllers;
        unsigned int previous = change->m_previous;
        unsigned int connected = controllers->m_connected;
        unsigned int players = controllers->m_used;
        unsigned int added = connected & ~previous;
        unsigned int removed = previous & ~connected;
        unsigned int plugged = added;
        unsigned int unplugged = removed;
        unsigned int ports = players;
        if (added && (m_changes & 1)) {
            if (HasAny(m_options, 1) || (HasAny(m_options, 4) && (added & players)) ||
                (HasAny(m_options, 8) && (added & players) && (connected & players) == players) ||
                (HasAny(m_options, 0x10) && (plugged & ~players)) || (HasAny(m_options, 0x100) && HasAny(plugged, 1)) ||
                (HasAny(m_options, 0x200) && HasAny(plugged, 2)) || (HasAny(m_options, 0x400) && HasAny(plugged, 4)) ||
                (HasAny(m_options, 0x800) && HasAny(plugged, 8)) || (HasAny(m_options, 0x1000) && HasAny(plugged, 0x10)) ||
                (HasAny(m_options, 0x2000) && HasAny(plugged, 0x20)) || (HasAny(m_options, 0x4000) && HasAny(plugged, 0x40)) ||
                (HasAny(m_options, 0x8000) && HasAny(plugged, 0x80)))
                result = 1;
        }
        if (removed && (m_changes & 2)) {
            if (result || HasAny(m_options, 1) || (HasAny(m_options, 2) && previous && !added) ||
                (HasAny(m_options, 4) && (unplugged & ports)) ||
                (HasAny(m_options, 8) && (unplugged & ports) && (connected & ports) == 0) ||
                (HasAny(m_options, 0x10) && (unplugged & ~players)) || (HasAny(m_options, 0x100) && HasAny(unplugged, 1)) ||
                (HasAny(m_options, 0x200) && HasAny(unplugged, 2)) || (HasAny(m_options, 0x400) && HasAny(unplugged, 4)) ||
                (HasAny(m_options, 0x800) && HasAny(unplugged, 8)) || (HasAny(m_options, 0x1000) && HasAny(unplugged, 0x10)) ||
                (HasAny(m_options, 0x2000) && HasAny(unplugged, 0x20)) || (HasAny(m_options, 0x4000) && HasAny(unplugged, 0x40)) ||
                (HasAny(m_options, 0x8000) && HasAny(unplugged, 0x80)))
                result = 1;
        }
        break;
    }
    case 1:
        result = (m_changes & 4) != 0;
        break;
    case 2:
        result = (m_changes & 8) != 0;
        break;
    }
    return result;
}
inline void CControllerLinkCause::CDetails::MakeAssignmentDetails(int isAssigned) {
    if (isAssigned)
        m_kind = 1;
    else
        m_kind = 2;
}
inline void CControllerLinkCause::CDetails::MakeConnectionDetails(unsigned int previous) {
    m_previous = previous;
    m_kind = 0;
}

const CProperty CCollisionLinkCause::m_MemberProperties[] = {
    {"Types", 4, 20, 0},
    {"S", 15, 24, 0},
    {"N", 15, 28, 0},
    {"MAny", 4, 32, 0},
    {"MOnly", 4, 36, 0},
    {"MNever", 4, 40, 0},
    {0, 0, 0, 0},
};
inline CCollisionLinkCause::CCollisionLinkCause() {
    m_actor.m_kinds = 0;
    m_materials.m_any = 0;
    m_materials.m_only = 0;
    m_materials.m_never = 0;
}
int CCollisionLinkCause::ParseProperty(CTextFileParser& parser) {
    PARSE_CAUSE_WITH_FILE(parser)
}
int CCollisionLinkCause::ConditionIsTrue(const CActor* first, const CActor*, const void* data) const {
    const CCollision* collision = static_cast<const CCollision*>(data);
    MATCH_FILTER(result, m_actor, first, first->m_typeInfo)
    if (result) {
        bool matches = true;
        unsigned int bits = _g_Game->MaterialBits(collision->m_materialTypes);
        if (m_materials.m_any)
            matches = HasAny(bits, m_materials.m_any);
        if (matches && m_materials.m_only)
            matches = (bits & m_materials.m_only) == m_materials.m_only;
        if (matches && m_materials.m_never)
            matches = (bits & m_materials.m_never) == 0;
        result = matches;
    }
    return result;
}
int CCollisionLinkCause::ConditionIsTrue(const CParticle* particle, const void* data) const {
    const CCollision* collision = static_cast<const CCollision*>(data);
    MATCH_FILTER(result, m_actor, collision->m_target, collision->m_target->m_typeInfo)
    if (result) {
        bool matches = true;
        unsigned int bits = _g_Game->MaterialBits(collision->m_materialTypes);
        if (m_materials.m_any)
            matches = HasAny(bits, m_materials.m_any);
        if (matches && m_materials.m_only)
            matches = (bits & m_materials.m_only) == m_materials.m_only;
        if (matches && m_materials.m_never)
            matches = (bits & m_materials.m_never) == 0;
        result = matches;
    }
    return result;
}

const CProperty CLevelLinkCause::m_MemberProperties[] = {
    {"An", 4, 20, 0},
    {"On", 4, 24, 0},
    {0, 0, 0, 0},
};
inline CLevelLinkCause::CLevelLinkCause() {
    m_any = 0;
    m_all = 0;
}
inline int CLevelLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
inline int CLevelLinkCause::ConditionIsTrue(const CActor*, const CActor*, const void* data) const {
    int happened = *static_cast<const int*>(data);
    int result = 1;
    if (m_any) {
        int isAny = 0;
        if (happened & m_any)
            isAny = 1;
        result = isAny;
    }
    if (m_all)
        result = result && (happened & m_all) == m_all;
    return result;
}

const CProperty CModeChangeLinkCause::m_MemberProperties[] = {
    {"Old", 15, 20, 0},
    {"New", 15, 24, 0},
    {0, 0, 0, 0},
};
inline CModeChangeLinkCause::CModeChangeLinkCause() {}
inline int CModeChangeLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
inline int CModeChangeLinkCause::ConditionIsTrue(const CActor*, const CActor* second, const void* data) const {
    const char* old = static_cast<const char*>(data);
    if (!old)
        old = lbl_8025C738;
    const char* mode = second->ModeName();
    int result = 0;
    if ((m_old.empty() || x_stricmp(m_old.c_str(), old) == 0) && (m_new.empty() || x_stricmp(m_new.c_str(), mode) == 0))
        result = 1;
    return result;
}

inline CParentModeChangeLinkCause::CParentModeChangeLinkCause() {}
inline int CParentModeChangeLinkCause::ConditionIsTrue(const CActor* first, const CActor*, const void* data) const {
    int result = 0;
    if (first) {
        const char* old = static_cast<const char*>(data);
        if (!old)
            old = lbl_8025C738;
        const char* mode = first->ModeName();
        if ((m_old.empty() || x_stricmp(m_old.c_str(), old) == 0) && (m_new.empty() || x_stricmp(m_new.c_str(), mode) == 0))
            result = 1;
    }
    return result;
}

const CProperty CNameLinkCause::m_MemberProperties[] = {
    {"Name", 15, 20, 0},
    {0, 0, 0, 0},
};
inline CNameLinkCause::CNameLinkCause() {}
inline int CNameLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
inline int CNameLinkCause::ConditionIsTrue(const CActor*, const CActor*, const void* data) const {
    return x_stricmp(static_cast<const char*>(data), m_name.c_str()) == 0;
}

const CProperty CDamagedLinkCause::m_MemberProperties[] = {
    {"Types", 1, 28, 0},
    {"HealthValue", 13, 24, 0},
    {"HealthCondition", 14, 20, 0},
    {"K", 4, 32, 0},
    {"nK", 4, 36, 0},
    {0, 0, 0, 0},
};
inline CDamagedLinkCause::CDamagedLinkCause() {
    m_actorKinds = 0;
    m_condition = 0;
    m_health = 0.0f;
    m_kinds = 0;
    m_notKinds = 0;
}
inline int CDamagedLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
int CDamagedLinkCause::ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const {
    const CDamage* damage = static_cast<const CDamage*>(data);
    int result = 0;
    bool accepted = m_actorKinds == 0 || (first && HasAny(first->m_kinds, m_actorKinds));
    if (accepted && m_kinds)
        accepted = HasAny(m_kinds, 1 << damage->m_kind);
    if (accepted && m_notKinds)
        accepted = (m_notKinds & (1 << damage->m_kind)) == 0;
    if (accepted) {
        float health = second->m_health.Get() ? second->m_health->m_health : 0.0f;
        switch (m_condition) {
        case 0:
            result = 1;
            break;
        case 1:
            result = health == m_health;
            break;
        case 2:
            result = health != m_health;
            break;
        case 3:
            result = health < m_health;
            break;
        case 4:
            result = health <= m_health;
            break;
        case 5:
            result = health > m_health;
            break;
        case 6:
            result = health >= m_health;
            break;
        }
    }
    return result;
}

const CProperty CRegionEntryOrExitLinkCause::m_MemberProperties[] = {
    {"Types", 1, 20, 0},
    {"S", 15, 24, 0},
    {"N", 15, 28, 0},
    {0, 0, 0, 0},
};
inline CRegionEntryOrExitLinkCause::CRegionEntryOrExitLinkCause() {
    m_actor.m_kinds = 0;
}
int CRegionEntryOrExitLinkCause::ParseProperty(CTextFileParser& parser) {
    PARSE_CAUSE_WITH_FILE(parser)
}
int CRegionEntryOrExitLinkCause::ConditionIsTrue(const CActor* first, const CActor*, const void*) const {
    MATCH_FILTER(result, m_actor, first, first->m_typeInfo)
    return result;
}

const CProperty CEmbarkationLinkCause::m_MemberProperties[] = {
    {"Types", 1, 20, 0},
    {"S", 15, 24, 0},
    {"N", 15, 28, 0},
    {0, 0, 0, 0},
};
inline CEmbarkationLinkCause::CEmbarkationLinkCause() {
    m_actor.m_kinds = 0;
}
int CEmbarkationLinkCause::ParseProperty(CTextFileParser& parser) {
    PARSE_CAUSE_WITH_FILE(parser)
}
int CEmbarkationLinkCause::ConditionIsTrue(const CActor* first, const CActor*, const void*) const {
    MATCH_FILTER(result, m_actor, first, first->m_typeInfo)
    return result;
}

const CProperty CFocusLinkCause::m_MemberProperties[] = {
    {"C", 4, 20, 0},
    {0, 0, 0, 0},
};
inline CFocusLinkCause::CFocusLinkCause() { m_changes = 0; }
inline int CFocusLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
inline int CFocusLinkCause::ConditionIsTrue(const CActor*, const CActor*, const void* data) const {
    int result = 1;
    if (m_changes) {
        int hasFocus = *static_cast<const int*>(data);
        result = 0;
        if ((m_changes & 1) && hasFocus)
            result = 1;
        if (m_changes & 2)
            result = result || hasFocus == 0;
    }
    return result;
}

const CProperty CActorSpawnedLinkCause::m_MemberProperties[] = {
    {"Types", 1, 20, 0},
    {"S", 15, 24, 0},
    {"N", 15, 28, 0},
    {0, 0, 0, 0},
};
inline CActorSpawnedLinkCause::CActorSpawnedLinkCause() {
    m_actor.m_kinds = 0;
}
int CActorSpawnedLinkCause::ParseProperty(CTextFileParser& parser) {
    PARSE_CAUSE_WITH_FILE(parser)
}
int CActorSpawnedLinkCause::ConditionIsTrue(const CActor* first, const CActor*, const void*) const {
    const CActor* spawned = first->m_associates.Get() ? first->m_associates->m_spawned.Get() : 0;
    MATCH_FILTER(result, m_actor, spawned, true)
    return result;
}

const CProperty CDropLinkCause::m_MemberProperties[] = {
    {"T", 1, 24, 0},
    {"S", 15, 28, 0},
    {"N", 15, 32, 0},
    {0, 0, 0, 0},
};
inline CDropLinkCause::CDropLinkCause(int isDropped) {
    m_actor.m_kinds = 0;
    m_isDropped = isDropped;
}
int CDropLinkCause::ParseProperty(CTextFileParser& parser) {
    PARSE_CAUSE_WITH_FILE(parser)
}
int CDropLinkCause::ConditionIsTrue(const CActor*, const CActor*, const void* data) const {
    const CActor* other = static_cast<const CActor*>(data);
    MATCH_FILTER(result, m_actor, other, true)
    return result;
}

const CProperty CKeySequenceLinkCause::m_MemberProperties[] = {
    {"C", 4, 20, 0},
    {0, 0, 0, 0},
};
inline CKeySequenceLinkCause::CKeySequenceLinkCause() { m_count = 0; }
inline int CKeySequenceLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
        if (m_count == 0)
            m_count = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
inline int CKeySequenceLinkCause::ConditionIsTrue(const CActor*, const CActor*, const void*) const {
    return 1;
}

const CProperty CPlatformLinkCause::m_MemberProperties[] = {
    {"C", 4, 20, 0},
    {0, 0, 0, 0},
};
inline CPlatformLinkCause::CPlatformLinkCause() { m_changes = 0; }
inline int CPlatformLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
inline int CPlatformLinkCause::ConditionIsTrue(const CActor*, const CActor*, const void* data) const {
    unsigned int changes = *static_cast<const unsigned int*>(data);
    int result = 1;
    if ((m_changes & changes) == 0)
        result = 0;
    return result;
}

const CProperty CSoundLinkCause::m_MemberProperties[] = {
    {"A", 4, 20, 0},
    {"SC", 4, 24, 0},
    {"LG", 4, 28, 0},
    {0, 0, 0, 0},
};
inline CSoundLinkCause::CSoundLinkCause() {
    m_action = 0;
    m_count = 1;
    m_group = 0;
}
inline int CSoundLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
        if (parser == "SC")
            ++m_count;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
inline int CSoundLinkCause::ConditionIsTrue(const CActor*, const CActor*, const void* data) const {
    const CPlayedSound* sound = static_cast<const CPlayedSound*>(data);
    bool result = false;
    if (sound && sound->m_count == m_count && sound->m_action == m_action)
        result = sound->m_group == m_group;
    return result;
}

const CProperty CVideoStreamLinkCause::m_MemberProperties[] = {
    {"VN", 15, 20, 0},
    {0, 0, 0, 0},
};
inline CVideoStreamLinkCause::CVideoStreamLinkCause() {}
inline int CVideoStreamLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
        if (parser == "VN" && !m_file.empty()) {
            m_file = _g_Game->DataFileName(m_file.c_str());
            CGame::NormalizePath(m_file);
        }
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
inline int CVideoStreamLinkCause::ConditionIsTrue(const CActor*, const CActor*, const void*) const {
    bool result = false;
    int length = m_file.length();
    if (length == 0)
        result = true;
    else if (g_pStreamingVideoManager)
        result = x_strnicmp(m_file.c_str(), g_pStreamingVideoManager->m_name, length - 4) == 0;
    return result;
}

const CProperty CMemoryUnitCause::m_MemberProperties[] = {
    {"C", 4, 20, 0},
    {"S", 4, 24, 0},
    {0, 0, 0, 0},
};
inline CMemoryUnitCause::CMemoryUnitCause() {
    m_action = 1;
    m_state = 1;
}
inline int CMemoryUnitCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
inline int CMemoryUnitCause::ConditionIsTrue(const CActor*, const CActor*, const void* data) const {
    const CMemoryUnitChange* change = static_cast<const CMemoryUnitChange*>(data);
    int result = 0;
    if (change && change->m_action == m_action) {
        int state = change->m_state;
        if (m_state == 1 && state > 4)
            result = 1;
        else if (m_state == 2 && state > 3)
            result = 1;
        else if (state & m_state)
            result = 1;
    }
    return result;
}

const CProperty CStatusChangeLinkCause::m_MemberProperties[] = {
    {"C", 4, 20, 0},
    {0, 0, 0, 0},
};
inline CStatusChangeLinkCause::CStatusChangeLinkCause() { m_changes = 0; }
inline int CStatusChangeLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
inline int CStatusChangeLinkCause::ConditionIsTrue(const CActor*, const CActor*, const void* data) const {
    unsigned int changes = *static_cast<const unsigned int*>(data);
    int result = 1;
    if ((changes & m_changes) == 0)
        result = 0;
    return result;
}

const CProperty CTestPathLinkCause::m_MemberProperties[] = {
    {"P", 15, 20, 0},
    {0, 0, 0, 0},
};
inline CTestPathLinkCause::CTestPathLinkCause() {}
inline int CTestPathLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        result = 1;
    } else if (CLinkCause::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
inline int CTestPathLinkCause::ConditionIsTrue(const CActor*, const CActor*, const void* data) const {
    const char* path = static_cast<const char*>(data);
    if (!path)
        path = lbl_8025C738;
    int result = 0;
    if (m_path.empty() || x_stricmp(m_path.c_str(), path) == 0)
        result = 1;
    return result;
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_8025CE58[] = "Blocking on an async load for CRC=%x.\n";
