// Vexx (GJXP51) - link conditionals: the tests that decide whether a link does its work
// Range: 0x8005F2A0 - 0x800614B8. Owns .rodata 0x8025CEF0-0x8025D470. INFERRED: the file name, from the classes.
// The order of the functions, the property tables and their texts must stay: the compiler writes the texts in the order of the file.
#pragma implementation "predefined_link_conditionals.hpp"
#include "game/predefined_link_events_parts.hpp"
#include "game/predefined_link_conditionals.hpp"

extern "C" {
// Strings of the inline functions in the shared headers. The code that used them is gone, but retail keeps one copy for each source file.
extern const char lbl_8025CEF0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025CF1C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8025CF38[] = "Filename not saved in release builds.";
extern const char lbl_8025CF60[] = "";
}

static const char kFingeredLevel[] = "<finger>";  // the level name that stands for the one that was chosen before

// The ways to compare a value that a designer can choose
enum ValueTest {
    kEqual,
    kNotEqual,
    kLess,
    kLessOrEqual,
    kGreater,
    kGreaterOrEqual,
    // Numbers with a fraction
    kInRange = 6,
    kOutOfRange,
    // Whole numbers
    kIsEither = 6,
    kIsNeither,
    kIsInRange,
    kIsOutOfRange
};

template <class T>
inline bool InRange(T value, T low, T high) {
    return value >= low && value <= high;
}

// Compares a number in the way that a designer chose. An unknown test leaves the result alone.
#define TEST_FLOAT(result, test, value, low, high) \
    switch (test) { \
    case kEqual: \
        result = value == low; \
        break; \
    case kNotEqual: \
        result = value != low; \
        break; \
    case kLess: \
        result = value < low; \
        break; \
    case kLessOrEqual: \
        result = value <= low; \
        break; \
    case kGreater: \
        result = value > low; \
        break; \
    case kGreaterOrEqual: \
        result = value >= low; \
        break; \
    case kInRange: \
        result = InRange(value, low, high); \
        break; \
    case kOutOfRange: \
        result = !InRange(value, low, high); \
        break; \
    }

#define TEST_INTEGER(result, test, value, low, high) \
    switch (test) { \
    case kEqual: \
        result = value == low; \
        break; \
    case kNotEqual: \
        result = value != low; \
        break; \
    case kLess: \
        result = value < low; \
        break; \
    case kLessOrEqual: \
        result = value <= low; \
        break; \
    case kGreater: \
        result = value > low; \
        break; \
    case kGreaterOrEqual: \
        result = value >= low; \
        break; \
    case kIsEither: \
        result = value == low || value == high; \
        break; \
    case kIsNeither: \
        result = value != low && value != high; \
        break; \
    case kIsInRange: \
        result = InRange(value, low, high); \
        break; \
    case kIsOutOfRange: \
        result = !InRange(value, low, high); \
        break; \
    }

static inline bool HasAny(unsigned int bits, unsigned int mask) { return (bits & mask) != 0; }

static inline const CCounters* CountersOf(const CActor& actor) { return actor.m_specialties.IsNull() ? 0 : actor.m_specialties->m_counters; }
static inline bool HasCounter(const CCounters* counters, int counter) { return counter <= counters->m_counters.Size(); }
static inline int HistoryOf(const CActor& actor) { return actor.m_specialties.IsNull() ? 0 : actor.m_specialties->m_defaultHistory[0]; }

const CProperty CActorModeLinkConditional::MemberProperties[] = {
    {"C", 14, 28, 0},
    {"M", 15, 32, 0},
    {0, 0, 0, 0},
};
inline CActorModeLinkConditional::CActorModeLinkConditional() {
    m_test = 0;
}
inline int CActorModeLinkConditional::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties))
        result = 1;
    else if (CLinkConditional::ParseProperty(parser))
        result = 1;
    return result;
}
static inline bool SameText(const char* a, const char* b) { return x_stricmp(a, b) == 0; }
inline int CActorModeLinkConditional::IsTrue(CActor& target, CActor* first, CActor* second) const {
    int result = CLinkConditional::IsTrue(target, first, second);
    if (result) {
        switch (m_test) {
        case 0: {
            const char* name = m_mode.c_str();
            result = SameText(target.ModeName(), name);
            break;
        }
        case 1: {
            const char* name = m_mode.c_str();
            result = !SameText(target.ModeName(), name);
            break;
        }
        }
    }
    return result;
}

const CProperty CActorGroundLinkConditional::MemberProperties[] = {
    {"An", 14, 28, 0},
    {"Al", 14, 32, 0},
    {"Ne", 14, 36, 0},
    {0, 0, 0, 0},
};
inline CActorGroundLinkConditional::CActorGroundLinkConditional() {
    m_any = 0;
    m_all = 0;
    m_never = 0;
}
inline int CActorGroundLinkConditional::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties))
        result = 1;
    else if (CLinkConditional::ParseProperty(parser))
        result = 1;
    return result;
}
inline int CActorGroundLinkConditional::IsTrue(CActor& target, CActor* first, CActor* second) const {
    int result = CLinkConditional::IsTrue(target, first, second);
    if (result) {
        int state = 0;
        unsigned int b = target.unknown105;
        if ((b | target.unknown104) & 1)
            state |= 1;
        if ((b | target.unknown104) & 4)
            state |= 2;
        if (b & 0x20)
            state |= 4;
        if (b & 0x10)
            state |= 8;
        if (m_any)
            result = result && (m_any & state);
        if (m_all)
            result = result && (m_all & state) == m_all;
        if (m_never)
            result = result && (m_never & state) == 0;
    }
    return result;
}

const CProperty CActorChannelLinkConditional::MemberProperties[] = {
    {"C", 14, 28, 0},
    {"V1", 13, 32, 0},
    {"V2", 13, 36, 0},
    {"Ch", 14, 40, 0},
    {0, 0, 0, 0},
};
inline CActorChannelLinkConditional::CActorChannelLinkConditional() {
    m_test = 0;
    m_low = 0.0f;
    m_high = 0.0f;
    m_channel = 0;
}
inline int CActorChannelLinkConditional::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties))
        result = 1;
    else if (CLinkConditional::ParseProperty(parser))
        result = 1;
    return result;
}
int CActorChannelLinkConditional::IsTrue(CActor& target, CActor* first, CActor* second) const {
    int result = CLinkConditional::IsTrue(target, first, second);
    if (result) {
        float value = CMachinePartFormula::ChannelValue(target, static_cast<CMachinePartFormula::InputChannelType>(m_channel));
        TEST_FLOAT(result, m_test, value, m_low, m_high)
    }
    return result;
}

const CProperty CActorCounterLinkConditional::MemberProperties[] = {
    {"C", 14, 28, 0},
    {"V1", 4, 32, 0},
    {"V2", 4, 36, 0},
    {"N", 4, 40, 0},
    {0, 0, 0, 0},
};
inline CActorCounterLinkConditional::CActorCounterLinkConditional() {
    m_test = 0;
    m_low = 0;
    m_high = 0;
    m_counter = 1;
}
inline int CActorCounterLinkConditional::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties))
        result = 1;
    else if (CLinkConditional::ParseProperty(parser))
        result = 1;
    return result;
}
int CActorCounterLinkConditional::IsTrue(CActor& target, CActor* first, CActor* second) const {
    int result = CLinkConditional::IsTrue(target, first, second);
    if (result) {
        const CCounters* counters = CountersOf(target);
        bool found = counters && HasCounter(counters, m_counter);
        if (found) {
            int value = counters->At(m_counter).m_value;
            TEST_INTEGER(result, m_test, value, m_low, m_high)
        } else {
            result = 0;
            _g_Game->LogWarning("Target actor %s does not have counter %i used in conditional.",
                                    target.IdText(), m_counter);
        }
    }
    return result;
}

const CProperty CHistoryLinkConditional::MemberProperties[] = {
    {"C", 14, 28, 0},
    {"V1", 4, 32, 0},
    {"V2", 4, 36, 0},
    {"F", 5, 40, 0},
    {0, 0, 0, 0},
};
inline CHistoryLinkConditional::CHistoryLinkConditional() {
    m_test = 0;
    m_low = 0;
    m_high = 0;
    m_flags = 0;
}
inline int CHistoryLinkConditional::ParseProperty(CTextFileParser& parser) {
    int found = parser.GetProperty(this, MemberProperties);
    int result = 0;
    if (found || m_item.ParseProperty(parser, "H", "N") || CLinkConditional::ParseProperty(parser))
        result = 1;
    return result;
}
static inline int ReadCounter(CActor& target, int& value) {
    const CCounters* counters = CountersOf(target);
    unsigned char found = counters && value > 0 && HasCounter(counters, value);
    if (found)
        value = counters->At(value).m_value;
    else
        _g_Game->LogWarning("Conditional: History - target actor %s does not have counter %i", target.IdText(),
                                value);
    return found;
}

int CHistoryLinkConditional::IsTrue(CActor& target, CActor* first, CActor* second) const {
    int result = CLinkConditional::IsTrue(target, first, second);
    if (result) {
        unsigned int history = m_item.m_id;
        if (history == 0)
            history = HistoryOf(target);
        if (history == 0) {
            result = 0;
            _g_Game->LogWarning("History conditional on actor %s used unrecognized or missing history file",
                                    target.IdText());
        } else {
            int value = _g_Game->HistoryItemValue(history);
            int low = m_low;
            int high = m_high;
            if (m_flags & 1) {
                if (!ReadCounter(target, low))
                    result = 0;
            }
            if (m_flags & 2) {
                if (!ReadCounter(target, high))
                    result = 0;
            }
            if (result) {
                TEST_INTEGER(result, m_test, value, low, high)
            }
        }
    }
    return result;
}

const CProperty CCalculatorLinkConditional::MemberProperties[] = {
    {"C", 14, 28, 0},
    {"V1", 4, 32, 0},
    {"V2", 4, 36, 0},
    {"N", 4, 40, 0},
    {0, 0, 0, 0},
};
inline CCalculatorLinkConditional::CCalculatorLinkConditional() {
    m_test = 0;
    m_low = 0;
    m_high = 0;
    m_counter = 1;
}
inline int CCalculatorLinkConditional::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties))
        result = 1;
    else if (CLinkConditional::ParseProperty(parser))
        result = 1;
    return result;
}
int CCalculatorLinkConditional::IsTrue(CActor& target, CActor* first, CActor* second) const {
    int result = CLinkConditional::IsTrue(target, first, second);
    if (result) {
        const CCounters* counters = CountersOf(target);
        bool found = counters && HasCounter(counters, m_counter);
        if (found) {
            int value = counters->At(m_counter).m_value;
            TEST_INTEGER(result, m_test, value, m_low, m_high)
        } else {
            result = 0;
            _g_Game->LogWarning("Target actor %s does not have counter %i used in conditional.",
                                    target.IdText(), m_counter);
        }
    }
    return result;
}

const CProperty CSpecialValueLinkConditional::MemberProperties[] = {
    {"C", 14, 28, 0},
    {"V1", 13, 32, 0},
    {"V2", 13, 36, 0},
    {"V", 14, 40, 0},
    {0, 0, 0, 0},
};
inline CSpecialValueLinkConditional::CSpecialValueLinkConditional() {
    m_test = 0;
    m_low = 0.0f;
    m_high = 0.0f;
    m_value = 0;
}
inline int CSpecialValueLinkConditional::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties))
        result = 1;
    else if (CLinkConditional::ParseProperty(parser))
        result = 1;
    return result;
}
int CSpecialValueLinkConditional::IsTrue(CActor& target, CActor* first, CActor* second) const {
    int result = CLinkConditional::IsTrue(target, first, second);
    if (result) {
        float value;
        if (m_value == 0)
            value = _g_Game->m_controllers->NumberOfConnectedControllers();
        else
            value = 0.0f;
        TEST_FLOAT(result, m_test, value, m_low, m_high)
    }
    return result;
}

const CProperty CControllerLinkConditional::MemberProperties[] = {
    {"C", 5, 28, 0},
    {"B", 5, 29, 0},
    {0, 0, 0, 0},
};
inline CControllerLinkConditional::CControllerLinkConditional() {
    m_test = 0;
    m_controllers = 0;
}
inline int CControllerLinkConditional::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties))
        result = 1;
    else if (CLinkConditional::ParseProperty(parser))
        result = 1;
    return result;
}
int CControllerLinkConditional::IsTrue(CActor& target, CActor* first, CActor* second) const {
    int result = CLinkConditional::IsTrue(target, first, second);
    if (result) {
        const CGameControllers* controllers = _g_Game->m_controllers;
        unsigned int mask = m_controllers;
        switch (m_test) {
        case 0:
            result = (controllers->m_connected & mask) != 0;
            break;
        case 1:
            result = (controllers->m_connected & mask) == mask;
            break;
        case 2:
            result = (controllers->m_used & mask) != 0;
            break;
        case 3:
            result = (controllers->m_used & mask) == mask;
            break;
        case 4:
            result = (~controllers->m_disabled & mask) != 0;
            break;
        case 5:
            result = (~controllers->m_disabled & mask) == mask;
            break;
        }
    }
    return result;
}

const CProperty CTimeOfDayLinkConditional::MemberProperties[] = {
    {"C", 14, 28, 0},
    {0, 0, 0, 0},
};
inline CTimeOfDayLinkConditional::CTimeOfDayLinkConditional() {
    m_test = 0;
    m_first = 0;
    m_second = 0;
}
static inline bool IsDigit(int c) { return InRange(c, int('0'), int('9')); }

// Reads a time of day such as "T7:30" and returns its minutes, or -1.
int MinutesInHHMM(const char* text) {
    bool valid = true;
    int hours = 0;
    int minutes = 0;
    if (*text == 'T' || *text == 't')
        text++;
    while (IsDigit(*text)) {
        hours = hours * 10 + (*text - '0');
        text++;
    }
    valid = valid && *text == ':';
    if (valid) {
        text++;
        while (IsDigit(*text)) {
            minutes = minutes * 10 + (*text - '0');
            text++;
        }
        valid = valid && *text == 0;
        return valid ? hours * 60 + minutes : -1;
    }
    return -1;
}
int CTimeOfDayLinkConditional::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties)) {
        result = 1;
    } else if (parser == "T1") {
        result = 1;
        m_first = MinutesInHHMM(parser.Value());
        if (m_first < 0) {
            _g_Game->LogWarning("Conditional: time of day - invalid first time: '%s'", parser.Value());
            m_first = 0;
        }
    } else if (parser == "T2") {
        result = 1;
        if (*parser.Value() == 0) {
            m_second = m_first;
        } else {
            m_second = MinutesInHHMM(parser.Value());
            if (m_second < 0) {
                _g_Game->LogWarning("Conditional: time of day - invalid second time: '%s'", parser.Value());
                m_second = m_first;
            }
        }
    } else if (CLinkConditional::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
static inline int DayMinutes(const CGeneralClock* clock, const CGeneralClockTime& at) { return at.m_minutes + clock->m_minutesPerHour * at.m_hours; }

// A range whose first time is after its second time goes past midnight.
static inline int IsBetween(int now, int first, int second) {
    int result;
    if (first <= second)
        result = InRange(now, first, second);
    else
        result = now >= first || now <= second;
    return result;
}

// The same test, with the second time first.
static inline int IsBetweenLate(int now, int first, int second) {
    if (first <= second)
        return InRange(now, first, second);
    return now <= second || now >= first;
}

int CTimeOfDayLinkConditional::IsTrue(CActor& target, CActor* first, CActor* second) const {
    int result = CLinkConditional::IsTrue(target, first, second);
    if (result) {
        const CGeneralClock* clock = target.m_level->m_clock;
        int now = DayMinutes(clock, clock->m_time);
        switch (m_test) {
        case 0:
            result = IsBetween(now, m_first, m_second);
            break;
        case 1:
            result = !IsBetween(now, m_first, m_second);
            break;
        case 2:
            result = now < m_first;
            break;
        case 3:
            result = now < m_first || IsBetween(now, m_first, m_second);
            break;
        case 4:
            result = now > m_second;
            break;
        case 5:
            result = now > m_second || IsBetweenLate(now, m_first, m_second);
            break;
        default:
            result = 0;
            break;
        }
    }
    return result;
}

const CProperty CLanguageLinkConditional::MemberProperties[] = {
    {"C", 14, 28, 0},
    {"L", 4, 32, 0},
    {"V", 2, 36, 0},
    {0, 0, 0, 0},
};
inline CLanguageLinkConditional::CLanguageLinkConditional() {
    m_test = 0;
    m_languages = 0;
    m_videoSignals = 1;
}
inline int CLanguageLinkConditional::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties))
        result = 1;
    else if (CLinkConditional::ParseProperty(parser))
        result = 1;
    return result;
}
// No language counts as the first one. (INFERRED name)
static inline int CurrentLanguage() {
    int language = _g_Game->m_language;
    if (language != 0)
        return language;
    language = 1;
    return language;
}
inline int CLanguageLinkConditional::IsTrue(CActor& target, CActor* first, CActor* second) const {
    int result = CLinkConditional::IsTrue(target, first, second);
    if (result) {
        unsigned int languages = m_languages;
        if (languages) {
            unsigned int bit = 1 << (CurrentLanguage() - 1);
            switch (m_test) {
            case 0:
                result = HasAny(bit, m_languages);
                break;
            case 1:
                result = (bit & languages) == 0;
                break;
            }
        }
        if (result && m_videoSignals) {
            unsigned char bit = 1 << _g_Game->m_host->VideoSignal();
            result = HasAny(m_videoSignals, bit);
        }
    }
    return result;
}

const CProperty CInstanceValueLinkConditional::MemberProperties[] = {
    {"C", 14, 28, 0},
    {"V1", 4, 32, 0},
    {"V2", 4, 36, 0},
    {0, 0, 0, 0},
};
inline CInstanceValueLinkConditional::CInstanceValueLinkConditional() {
    m_test = 0;
    m_low = 0;
    m_high = 0;
}
inline int CInstanceValueLinkConditional::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties))
        result = 1;
    else if (CLinkConditional::ParseProperty(parser))
        result = 1;
    return result;
}
int CInstanceValueLinkConditional::IsTrue(CActor& target, CActor* first, CActor* second) const {
    int result = CLinkConditional::IsTrue(target, first, second);
    if (result) {
        int value = _g_Game->m_instanceValues->FindValue(target);
        TEST_INTEGER(result, m_test, value, m_low, m_high)
    }
    return result;
}

const CProperty CLevelLinkConditional::MemberProperties[] = {
    {"C", 4, 28, 0},
    {"LN", 15, 32, 0},
    {0, 0, 0, 0},
};
inline CLevelLinkConditional::CLevelLinkConditional() {
    m_tests = 0;
}
inline int CLevelLinkConditional::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties)) {
        result = 1;
        if (parser == "LN")
            _g_Game->ChangeToDataFileName(m_name);
    } else if (CLinkConditional::ParseProperty(parser)) {
        result = 1;
    }
    return result;
}
static inline const char* LevelName(const char* name) {
    if (x_stricmp(name, kFingeredLevel) == 0) {
        name = _g_Game->FingeredLevelFileName();
        if (*name == 0)
            _g_Game->LogWarning("Special level name %s was specified but there was no fingered level.", kFingeredLevel);
    }
    return name;
}
int CLevelLinkConditional::IsTrue(CActor& target, CActor* first, CActor* second) const {
    int result = 0;
    if (CLinkConditional::IsTrue(target, first, second) && m_tests) {
        CLevel* own = target.m_level;
        CGame* game = _g_Game;
        const char* name = LevelName(m_name.c_str());
        CLevel* level = *name ? game->FindLevelByFileName(name) : own;
        bool current = game->FindStandbyLevelByFileName(name) != 0;
        result = 1;
        if (m_tests & 1)
            result = level && !current;
        if (result && (m_tests & 2))
            result = current;
        if (result && (m_tests & 4)) {
            bool player = false;
            bool camera = false;
            for (int i = 0; !player && i < level->PlayerCount(); i++) {
                const CActor* actor = level->Player(i);
                if (actor)
                    player = actor->m_hasEnded == 0;
            }
            for (int i = 0; !camera && i < level->CameraCount(); i++) {
                const CActor* actor = level->Camera(i);
                if (actor)
                    camera = actor->m_hasEnded == 0;
            }
            result = player && camera;
        }
        if (result && (m_tests & 8))
            result = _g_Game->IsLevelPushScheduled();
        if (result && (m_tests & 0x10))
            result = _g_Game->IsLevelPushScheduled() == 0;
    }
    return result;
}

// A string of a shared header, like those at the start
extern "C" const char lbl_8025D434[] = "Blocking on an async load for CRC=%x.\n";
