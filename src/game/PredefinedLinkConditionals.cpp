// Vexx (GJXP51) - link conditionals: the tests that decide whether a link does its work
// Range: 0x8005F2A0 - 0x800614B8. Owns .rodata 0x8025CEF0-0x8025D470, so the constants must stay literals.
// A source file of its own in the original: its constants begin with the strings of the shared headers. The file name is INFERRED.
#include "game/link_event_parameters_types.hpp"

extern "C" {
// Strings of the inline functions in the shared headers. The code that used them is gone, but retail keeps one copy for each source file.
extern const char lbl_8025CEF0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025CF1C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8025CF38[] = "Filename not saved in release builds.";
extern const char lbl_8025CF60[] = "";

// The parameters of each conditional: name in the level file, kind, offset, factor. They stand in the order of retail.
extern const CProperty MemberProperties__25CActorModeLinkConditional[] = {{"C", 14, 28, 0}, {"M", 15, 32, 0}, {0, 0, 0, 0}};
extern const CProperty MemberProperties__27CActorGroundLinkConditional[] = {{"An", 14, 28, 0}, {"Al", 14, 32, 0}, {"Ne", 14, 36, 0}, {0, 0, 0, 0}};
extern const CProperty MemberProperties__28CActorChannelLinkConditional[] = {{"C", 14, 28, 0}, {"V1", 13, 32, 0}, {"V2", 13, 36, 0}, {"Ch", 14, 40, 0}, {0, 0, 0, 0}};
extern const CProperty lbl_8025D048[] = {{"C", 14, 28, 0}, {"V1", 4, 32, 0}, {"V2", 4, 36, 0}, {"N", 4, 40, 0}, {0, 0, 0, 0}};
}

extern "C" {
// 0x8005F2A0 (368 bytes): IsTrue__28CActorChannelLinkConditionalCFR6CActorP6CActorP6CActor
struct ChannelConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    float low;                      // 0x20
    float high;                     // 0x24
    int channel;                    // 0x28
};

int IsTrue__28CActorChannelLinkConditionalCFR6CActorP6CActorP6CActor(const ChannelConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        float value = ChannelValue__19CMachinePartFormulaFRC6CActorQ219CMachinePartFormula16InputChannelType(target, self->channel);
        TEST_FLOAT(result, self->test, value, self->low, self->high)
    }
    return result;
}
}

extern "C" {
// 0x8005F410 (612 bytes): IsTrue__28CActorCounterLinkConditionalCFR6CActorP6CActorP6CActor
struct CounterConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    int low;                        // 0x20
    int high;                       // 0x24
    int counter;                    // 0x28
};

int IsTrue__28CActorCounterLinkConditionalCFR6CActorP6CActorP6CActor(const CounterConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        const LinkTimerCounters* counters = target->Counters();
        bool found = counters && counters->Has(self->counter);
        if (found) {
            int value = counters->Value(self->counter);
            TEST_INTEGER(result, self->test, value, self->low, self->high)
        } else {
            result = 0;
            LogWarning__5CGameFPCce(_g_Game, "Target actor %s does not have counter %i used in conditional.",
                                    CActor_IdText(target), self->counter);
        }
    }
    return result;
}
}

extern "C" {
extern const CProperty MemberProperties__23CHistoryLinkConditional[] = {{"C", 14, 28, 0}, {"V1", 4, 32, 0}, {"V2", 4, 36, 0}, {"F", 5, 40, 0}, {0, 0, 0, 0}};
extern const char lbl_8025D12C[] = "H";     // the history of the conditional below
}

extern "C" {
// 0x8005F674 (964 bytes): IsTrue__23CHistoryLinkConditionalCFR6CActorP6CActorP6CActor
struct HistoryConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    int low;                        // 0x20
    int high;                       // 0x24
    unsigned char counters;         // 0x28: 1 and 2 say that `low` and `high` are numbers of counters
    unsigned int history;           // 0x2C
};

static inline int ReadCounter(CActor* target, int& value) {
    const LinkTimerCounters* counters = target->Counters();
    unsigned char found = counters && value > 0 && counters->Has(value);
    if (found)
        value = counters->Value(value);
    else
        LogWarning__5CGameFPCce(_g_Game, "Conditional: History - target actor %s does not have counter %i", CActor_IdText(target),
                                value);
    return found;
}

int IsTrue__23CHistoryLinkConditionalCFR6CActorP6CActorP6CActor(const HistoryConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        unsigned int history = self->history;
        if (history == 0)
            history = target->HistoryId();
        if (history == 0) {
            result = 0;
            LogWarning__5CGameFPCce(_g_Game, "History conditional on actor %s used unrecognized or missing history file",
                                    CActor_IdText(target));
        } else {
            int value = HistoryItemValue__5CGameFUi(_g_Game, history);
            int low = self->low;
            int high = self->high;
            if (self->counters & 1) {
                if (!ReadCounter(target, low))
                    result = 0;
            }
            if (self->counters & 2) {
                if (!ReadCounter(target, high))
                    result = 0;
            }
            if (result) {
                TEST_INTEGER(result, self->test, value, low, high)
            }
        }
    }
    return result;
}
}

extern "C" {
extern const CProperty lbl_8025D1BC[] = {{"C", 14, 28, 0}, {"V1", 4, 32, 0}, {"V2", 4, 36, 0}, {"N", 4, 40, 0}, {0, 0, 0, 0}};
extern const CProperty lbl_8025D210[] = {{"C", 14, 28, 0}, {"V1", 13, 32, 0}, {"V2", 13, 36, 0}, {"V", 14, 40, 0}, {0, 0, 0, 0}};
}

extern "C" {
// 0x8005FA38 (612 bytes): IsTrue__26CCalculatorLinkConditionalCFR6CActorP6CActorP6CActor
int IsTrue__26CCalculatorLinkConditionalCFR6CActorP6CActorP6CActor(const CounterConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        const LinkTimerCounters* counters = target->Counters();
        bool found = counters && counters->Has(self->counter);
        if (found) {
            int value = counters->Value(self->counter);
            TEST_INTEGER(result, self->test, value, self->low, self->high)
        } else {
            result = 0;
            LogWarning__5CGameFPCce(_g_Game, "Target actor %s does not have counter %i used in conditional.",
                                    CActor_IdText(target), self->counter);
        }
    }
    return result;
}
}

extern "C" {
// 0x8005FC9C (428 bytes): IsTrue__28CSpecialValueLinkConditionalCFR6CActorP6CActorP6CActor
struct ControllerCountConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    float low;                      // 0x20
    float high;                     // 0x24
    int what;                       // 0x28
};
int NumberOfConnectedControllers__16CGameControllersCFv(ControllerState*);

int IsTrue__28CSpecialValueLinkConditionalCFR6CActorP6CActorP6CActor(const ControllerCountConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        float value;
        if (self->what == 0)
            value = NumberOfConnectedControllers__16CGameControllersCFv(Game()->controllers);
        else
            value = 0.0f;
        TEST_FLOAT(result, self->test, value, self->low, self->high)
    }
    return result;
}
}

extern "C" {
extern const CProperty MemberProperties__26CControllerLinkConditional[] = {{"C", 5, 28, 0}, {"B", 5, 29, 0}, {0, 0, 0, 0}};
extern const CProperty lbl_8025D2A0[] = {{"C", 14, 28, 0}, {0, 0, 0, 0}};
}

extern "C" {
// 0x8005FE48 (220 bytes): IsTrue__26CControllerLinkConditionalCFR6CActorP6CActorP6CActor
struct ControllerConditional {
    char unknown00[0x1C];
    unsigned char test;             // 0x1C
    unsigned char controllers;      // 0x1D
};

int IsTrue__26CControllerLinkConditionalCFR6CActorP6CActorP6CActor(const ControllerConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        const ControllerState* state = Game()->controllers;
        unsigned int mask = self->controllers;
        switch (self->test) {
        case 0:
            result = (state->connected & mask) != 0;
            break;
        case 1:
            result = (state->connected & mask) == mask;
            break;
        case 2:
            result = (state->players & mask) != 0;
            break;
        case 3:
            result = (state->players & mask) == mask;
            break;
        case 4:
            result = (~state->disabled & mask) != 0;
            break;
        case 5:
            result = (~state->disabled & mask) == mask;
            break;
        }
    }
    return result;
}
}

extern "C" {
// 0x8005FF24 (252 bytes): MinutesInHHMM__FPCc
static inline bool IsDigit(int c) { return InRange(c, int('0'), int('9')); }

// Reads a time of day such as "T7:30" and returns its minutes, or -1.
int MinutesInHHMM__FPCc(const char* text) {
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
}

extern "C" {
// 0x80060020 (440 bytes): ParseProperty__25CTimeOfDayLinkConditionalFR15CTextFileParser
struct TimeOfDayConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    int first;                      // 0x20
    int second;                     // 0x24
};

int ParseProperty__25CTimeOfDayLinkConditionalFR15CTextFileParser(TimeOfDayConditional* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8025D2A0)) {
        result = 1;
    } else if (parser->IsProperty("T1")) {
        result = 1;
        self->first = MinutesInHHMM__FPCc(parser->Value());
        if (self->first < 0) {
            LogWarning__5CGameFPCce(_g_Game, "Conditional: time of day - invalid first time: '%s'", parser->Value());
            self->first = 0;
        }
    } else if (parser->IsProperty("T2")) {
        result = 1;
        if (*parser->Value() == 0) {
            self->second = self->first;
        } else {
            self->second = MinutesInHHMM__FPCc(parser->Value());
            if (self->second < 0) {
                LogWarning__5CGameFPCce(_g_Game, "Conditional: time of day - invalid second time: '%s'", parser->Value());
                self->second = self->first;
            }
        }
    } else if (ParseProperty__16CLinkConditionalFR15CTextFileParser(self, parser)) {
        result = 1;
    }
    return result;
}
}

extern "C" {
extern const CProperty MemberProperties__24CLanguageLinkConditional[] = {{"C", 14, 28, 0}, {"L", 4, 32, 0}, {"V", 2, 36, 0}, {0, 0, 0, 0}};
extern const CProperty MemberProperties__29CInstanceValueLinkConditional[] = {{"C", 14, 28, 0}, {"V1", 4, 32, 0}, {"V2", 4, 36, 0}, {0, 0, 0, 0}};
extern const CProperty MemberProperties__21CLevelLinkConditional[] = {{"C", 4, 28, 0}, {"LN", 15, 32, 0}, {0, 0, 0, 0}};
}

extern "C" {
// 0x800601D8 (492 bytes): IsTrue__25CTimeOfDayLinkConditionalCFR6CActorP6CActorP6CActor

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

int IsTrue__25CTimeOfDayLinkConditionalCFR6CActorP6CActorP6CActor(const TimeOfDayConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        const DayClock* clock = reinterpret_cast<const DayClock*>(target->level->m_clock);
        int now = clock->DayMinutes(clock->time);
        switch (self->test) {
        case 0:
            result = IsBetween(now, self->first, self->second);
            break;
        case 1:
            result = !IsBetween(now, self->first, self->second);
            break;
        case 2:
            result = now < self->first;
            break;
        case 3:
            result = now < self->first || IsBetween(now, self->first, self->second);
            break;
        case 4:
            result = now > self->second;
            break;
        case 5:
            result = now > self->second || IsBetweenLate(now, self->first, self->second);
            break;
        default:
            result = 0;
            break;
        }
    }
    return result;
}
}

extern "C" {
// 0x800603C4 (476 bytes): IsTrue__29CInstanceValueLinkConditionalCFR6CActorP6CActorP6CActor
struct InstanceValueConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    int low;                        // 0x20
    int high;                       // 0x24
};
int FindValue__20CActorInstanceValuesCFRC6CActor(void* values, const CActor*);

int IsTrue__29CInstanceValueLinkConditionalCFR6CActorP6CActorP6CActor(const InstanceValueConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        int value = FindValue__20CActorInstanceValuesCFRC6CActor(Game()->instanceValues, target);
        TEST_INTEGER(result, self->test, value, self->low, self->high)
    }
    return result;
}
}

extern "C" {
// 0x800605A0 (556 bytes): IsTrue__21CLevelLinkConditionalCFR6CActorP6CActorP6CActor
struct LevelConditional {
    char unknown00[0x1C];
    unsigned int tests;             // 0x1C
    LinkString name;                // 0x20
};
struct ViewStatus {
    char unknown00[0x30];
    unsigned char inactive;         // 0x30
};
extern const char lbl_8025D464[];   // the name that stands for the level that was fingered
const char* FingeredLevelFileName__5CGameCFv(CGame*);
int FindStandbyLevelByFileName__5CGameCFPCc(CGame*, const char*);
ViewStatus* Player__6CLevelCFi(const CLevel*, int);
int PlayerCount__6CLevelCFv(const CLevel*);
ViewStatus* Camera__6CLevelCFi(const CLevel*, int);
int CameraCount__6CLevelCFv(const CLevel*);
int IsLevelPushScheduled__5CGameFv(CGame*);

static inline const char* LevelName(const char* name) {
    if (x_stricmp__FPCcT0(name, lbl_8025D464) == 0) {
        name = FingeredLevelFileName__5CGameCFv(_g_Game);
        if (*name == 0)
            LogWarning__5CGameFPCce(_g_Game, "Special level name %s was specified but there was no fingered level.", lbl_8025D464);
    }
    return name;
}
int IsTrue__21CLevelLinkConditionalCFR6CActorP6CActorP6CActor(const LevelConditional* self, CActor* target) {
    int result = 0;
    if (CLinkConditional_IsTrue(self, target) && self->tests) {
        CLevel* own = target->level;
        CGame* game = _g_Game;
        const char* name = LevelName(self->name.data);
        CLevel* level = *name ? FindLevelByFileName__5CGameCFPCc(game, name) : own;
        bool current = FindStandbyLevelByFileName__5CGameCFPCc(game, name) != 0;
        result = 1;
        if (self->tests & 1)
            result = level && !current;
        if (result && (self->tests & 2))
            result = current;
        if (result && (self->tests & 4)) {
            bool player = false;
            bool camera = false;
            for (int i = 0; !player && i < PlayerCount__6CLevelCFv(level); i++) {
                const ViewStatus* status = Player__6CLevelCFi(level, i);
                if (status)
                    player = status->inactive == 0;
            }
            for (int i = 0; !camera && i < CameraCount__6CLevelCFv(level); i++) {
                const ViewStatus* status = Camera__6CLevelCFi(level, i);
                if (status)
                    camera = status->inactive == 0;
            }
            result = player && camera;
        }
        if (result && (self->tests & 8))
            result = IsLevelPushScheduled__5CGameFv(_g_Game);
        if (result && (self->tests & 0x10))
            result = IsLevelPushScheduled__5CGameFv(_g_Game) == 0;
    }
    return result;
}
}

// A string of a shared header, like those at the start.
extern "C" const char lbl_8025D434[] = "Blocking on an async load for CRC=%x.\n";

extern "C" {
// 0x800607CC (40 bytes): Make__25CActorModeLinkConditionalFv
void* Make__25CActorModeLinkConditionalFv() {
    return __ct__25CActorModeLinkConditionalFv(__nw__19CGameClassAllocatorUi(0x24));
}
}

extern "C" {
// 0x800607F4 (40 bytes): Make__27CActorGroundLinkConditionalFv
void* Make__27CActorGroundLinkConditionalFv() {
    return __ct__27CActorGroundLinkConditionalFv(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8006081C (40 bytes): Make__28CActorChannelLinkConditionalFv
void* Make__28CActorChannelLinkConditionalFv() {
    return __ct__28CActorChannelLinkConditionalFv(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x80060844 (40 bytes): Make__28CActorCounterLinkConditionalFv
void* Make__28CActorCounterLinkConditionalFv() {
    return __ct__28CActorCounterLinkConditionalFv(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x8006086C (40 bytes): Make__29CInstanceValueLinkConditionalFv
void* Make__29CInstanceValueLinkConditionalFv() {
    return __ct__29CInstanceValueLinkConditionalFv(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x80060894 (40 bytes): Make__23CHistoryLinkConditionalFv
void* Make__23CHistoryLinkConditionalFv() {
    return __ct__23CHistoryLinkConditionalFv(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x800608BC (40 bytes): Make__26CCalculatorLinkConditionalFv
void* Make__26CCalculatorLinkConditionalFv() {
    return __ct__26CCalculatorLinkConditionalFv(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x800608E4 (40 bytes): Make__28CSpecialValueLinkConditionalFv
void* Make__28CSpecialValueLinkConditionalFv() {
    return __ct__28CSpecialValueLinkConditionalFv(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x8006090C (40 bytes): Make__26CControllerLinkConditionalFv
void* Make__26CControllerLinkConditionalFv() {
    return __ct__26CControllerLinkConditionalFv(__nw__19CGameClassAllocatorUi(0x20));
}
}

extern "C" {
// 0x80060934 (40 bytes): Make__25CTimeOfDayLinkConditionalFv
void* Make__25CTimeOfDayLinkConditionalFv() {
    return __ct__25CTimeOfDayLinkConditionalFv(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8006095C (40 bytes): Make__24CLanguageLinkConditionalFv
void* Make__24CLanguageLinkConditionalFv() {
    return __ct__24CLanguageLinkConditionalFv(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x80060984 (40 bytes): Make__21CLevelLinkConditionalFv
void* Make__21CLevelLinkConditionalFv() {
    return __ct__21CLevelLinkConditionalFv(__nw__19CGameClassAllocatorUi(0x24));
}
}

extern "C" {
// 0x800609AC (80 bytes): __ct__25CActorModeLinkConditionalFv
void* __ct__25CActorModeLinkConditionalFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__16CLinkConditionalFv(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x18) = __vt__25CActorModeLinkConditional;
    *reinterpret_cast<char**>(object + 0x20) = emptyName1;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    return memory;
}
}

extern "C" {
// 0x800609FC (104 bytes): ParseProperty__25CActorModeLinkConditionalFR15CTextFileParser
int ParseProperty__25CActorModeLinkConditionalFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__25CActorModeLinkConditional) != 0) {
        result = 1;
    } else if (ParseProperty__16CLinkConditionalFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060A64 (144 bytes): IsTrue__25CActorModeLinkConditionalCFR6CActorP6CActorP6CActor
struct AnimationConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    LinkString name;                // 0x20
};

static inline bool SameText(const char* a, const char* b) { return x_stricmp__FPCcT0(a, b) == 0; }

int IsTrue__25CActorModeLinkConditionalCFR6CActorP6CActorP6CActor(const AnimationConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        switch (self->test) {
        case 0: {
            const char* name = self->name.data;
            result = SameText(ModeName__6CActorCFv(target), name);
            break;
        }
        case 1: {
            const char* name = self->name.data;
            result = !SameText(ModeName__6CActorCFv(target), name);
            break;
        }
        }
    }
    return result;
}
}

extern "C" {
// 0x80060AF4 (76 bytes): __ct__27CActorGroundLinkConditionalFv
void* __ct__27CActorGroundLinkConditionalFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__16CLinkConditionalFv(object);
    *reinterpret_cast<const void**>(object + 0x18) = __vt__27CActorGroundLinkConditional;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    return memory;
}
}

extern "C" {
// 0x80060B40 (104 bytes): ParseProperty__27CActorGroundLinkConditionalFR15CTextFileParser
int ParseProperty__27CActorGroundLinkConditionalFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__27CActorGroundLinkConditional) != 0) {
        result = 1;
    } else if (ParseProperty__16CLinkConditionalFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060BA8 (240 bytes): IsTrue__27CActorGroundLinkConditionalCFR6CActorP6CActorP6CActor
struct StateConditional {
    char unknown00[0x1C];
    MaterialFilter states;          // 0x1C
};

int IsTrue__27CActorGroundLinkConditionalCFR6CActorP6CActorP6CActor(const StateConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        const CauseTarget* actor = reinterpret_cast<const CauseTarget*>(target);
        int state = 0;
        unsigned int b = actor->contactB;
        if ((b | actor->contactA) & 1)
            state |= 1;
        if ((b | actor->contactA) & 4)
            state |= 2;
        if (b & 0x20)
            state |= 4;
        if (b & 0x10)
            state |= 8;
        if (self->states.any)
            result = result && (self->states.any & state);
        if (self->states.only)
            result = result && (self->states.only & state) == self->states.only;
        if (self->states.never)
            result = result && (self->states.never & state) == 0;
    }
    return result;
}
}

extern "C" {
// 0x80060C98 (88 bytes): __ct__28CActorChannelLinkConditionalFv
void* __ct__28CActorChannelLinkConditionalFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__16CLinkConditionalFv(object);
    float defaultValue1 = 0.0f;
    *reinterpret_cast<const void**>(object + 0x18) = __vt__28CActorChannelLinkConditional;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<float*>(object + 0x20) = defaultValue1;
    *reinterpret_cast<float*>(object + 0x24) = defaultValue1;
    *reinterpret_cast<int*>(object + 0x28) = 0;
    return memory;
}
}

extern "C" {
// 0x80060CF0 (104 bytes): ParseProperty__28CActorChannelLinkConditionalFR15CTextFileParser
int ParseProperty__28CActorChannelLinkConditionalFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__28CActorChannelLinkConditional) != 0) {
        result = 1;
    } else if (ParseProperty__16CLinkConditionalFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060D58 (84 bytes): __ct__28CActorCounterLinkConditionalFv
void* __ct__28CActorCounterLinkConditionalFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__16CLinkConditionalFv(object);
    *reinterpret_cast<const void**>(object + 0x18) = __vt__28CActorCounterLinkConditional;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    *reinterpret_cast<int*>(object + 0x28) = 1;
    return memory;
}
}

extern "C" {
// 0x80060DAC (104 bytes): ParseProperty__28CActorCounterLinkConditionalFR15CTextFileParser
int ParseProperty__28CActorCounterLinkConditionalFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8025D048) != 0) {
        result = 1;
    } else if (ParseProperty__16CLinkConditionalFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060E14 (88 bytes): __ct__23CHistoryLinkConditionalFv
void* __ct__23CHistoryLinkConditionalFv(void* memory) {
    char* self = static_cast<char*>(memory);
    __ct__16CLinkConditionalFv(self);
    *reinterpret_cast<const void**>(self + 0x18) = __vt__23CHistoryLinkConditional;
    __ct__12CHistoryItemFv(self + 0x2C);
    *reinterpret_cast<int*>(self + 0x1C) = 0;
    *reinterpret_cast<int*>(self + 0x20) = 0;
    *reinterpret_cast<int*>(self + 0x24) = 0;
    self[0x28] = 0;
    return self;
}
}

extern "C" {
// 0x80060E6C (140 bytes): ParseProperty__23CHistoryLinkConditionalFR15CTextFileParser
int ParseProperty__23CHistoryLinkConditionalFR15CTextFileParser(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__23CHistoryLinkConditional);
    int result = 0;
    if (found != 0 || ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(self + 0x2C, parser, lbl_8025D12C, "N") != 0 ||
        ParseProperty__16CLinkConditionalFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060EF8 (84 bytes): __ct__26CCalculatorLinkConditionalFv
void* __ct__26CCalculatorLinkConditionalFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__16CLinkConditionalFv(object);
    *reinterpret_cast<const void**>(object + 0x18) = __vt__26CCalculatorLinkConditional;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    *reinterpret_cast<int*>(object + 0x28) = 1;
    return memory;
}
}

extern "C" {
// 0x80060F4C (104 bytes): ParseProperty__26CCalculatorLinkConditionalFR15CTextFileParser
int ParseProperty__26CCalculatorLinkConditionalFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8025D1BC) != 0) {
        result = 1;
    } else if (ParseProperty__16CLinkConditionalFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060FB4 (88 bytes): __ct__28CSpecialValueLinkConditionalFv
void* __ct__28CSpecialValueLinkConditionalFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__16CLinkConditionalFv(object);
    float defaultValue1 = 0.0f;
    *reinterpret_cast<const void**>(object + 0x18) = __vt__28CSpecialValueLinkConditional;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<float*>(object + 0x20) = defaultValue1;
    *reinterpret_cast<float*>(object + 0x24) = defaultValue1;
    *reinterpret_cast<int*>(object + 0x28) = 0;
    return memory;
}
}

extern "C" {
// 0x8006100C (104 bytes): ParseProperty__28CSpecialValueLinkConditionalFR15CTextFileParser
int ParseProperty__28CSpecialValueLinkConditionalFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8025D210) != 0) {
        result = 1;
    } else if (ParseProperty__16CLinkConditionalFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80061074 (72 bytes): __ct__26CControllerLinkConditionalFv
void* __ct__26CControllerLinkConditionalFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__16CLinkConditionalFv(object);
    *reinterpret_cast<const void**>(object + 0x18) = __vt__26CControllerLinkConditional;
    *reinterpret_cast<unsigned char*>(object + 0x1C) = 0;
    *reinterpret_cast<unsigned char*>(object + 0x1D) = 0;
    return memory;
}
}

extern "C" {
// 0x800610BC (104 bytes): ParseProperty__26CControllerLinkConditionalFR15CTextFileParser
int ParseProperty__26CControllerLinkConditionalFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__26CControllerLinkConditional) != 0) {
        result = 1;
    } else if (ParseProperty__16CLinkConditionalFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80061124 (76 bytes): __ct__25CTimeOfDayLinkConditionalFv
void* __ct__25CTimeOfDayLinkConditionalFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__16CLinkConditionalFv(object);
    *reinterpret_cast<const void**>(object + 0x18) = __vt__25CTimeOfDayLinkConditional;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    return memory;
}
}

extern "C" {
// 0x80061170 (80 bytes): __ct__24CLanguageLinkConditionalFv
void* __ct__24CLanguageLinkConditionalFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__16CLinkConditionalFv(object);
    *reinterpret_cast<const void**>(object + 0x18) = __vt__24CLanguageLinkConditional;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<unsigned char*>(object + 0x24) = 1;
    return memory;
}
}

extern "C" {
// 0x800611C0 (104 bytes): ParseProperty__24CLanguageLinkConditionalFR15CTextFileParser
int ParseProperty__24CLanguageLinkConditionalFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__24CLanguageLinkConditional) != 0) {
        result = 1;
    } else if (ParseProperty__16CLinkConditionalFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80061228 (228 bytes): IsTrue__24CLanguageLinkConditionalCFR6CActorP6CActorP6CActor
struct PlatformConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    unsigned int modes;             // 0x20
    unsigned char languages;        // 0x24
};
int VideoSignal__9CHostInfoCFv(void*);

// Mode 0 counts as mode 1. (INFERRED name)
static inline int CurrentVideoMode() {
    int mode = Game()->videoMode;
    if (mode != 0)
        return mode;
    mode = 1;
    return mode;
}

int IsTrue__24CLanguageLinkConditionalCFR6CActorP6CActorP6CActor(const PlatformConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        unsigned int modes = self->modes;
        if (modes) {
            unsigned int bit = 1 << (CurrentVideoMode() - 1);
            switch (self->test) {
            case 0:
                result = HasAny(bit, self->modes);
                break;
            case 1:
                result = (bit & modes) == 0;
                break;
            }
        }
        if (result && self->languages) {
            unsigned char bit = 1 << VideoSignal__9CHostInfoCFv(Game()->languages);
            result = HasAny(self->languages, bit);
        }
    }
    return result;
}
}

extern "C" {
// 0x8006130C (76 bytes): __ct__29CInstanceValueLinkConditionalFv
void* __ct__29CInstanceValueLinkConditionalFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__16CLinkConditionalFv(object);
    *reinterpret_cast<const void**>(object + 0x18) = __vt__29CInstanceValueLinkConditional;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    return memory;
}
}

extern "C" {
// 0x80061358 (104 bytes): ParseProperty__29CInstanceValueLinkConditionalFR15CTextFileParser
int ParseProperty__29CInstanceValueLinkConditionalFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__29CInstanceValueLinkConditional) != 0) {
        result = 1;
    } else if (ParseProperty__16CLinkConditionalFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x800613C0 (80 bytes): __ct__21CLevelLinkConditionalFv
void* __ct__21CLevelLinkConditionalFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__16CLinkConditionalFv(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x18) = __vt__21CLevelLinkConditional;
    *reinterpret_cast<char**>(object + 0x20) = emptyName1;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    return memory;
}
}

extern "C" {
// 0x80061410 (168 bytes): ParseProperty__21CLevelLinkConditionalFR15CTextFileParser
int ParseProperty__21CLevelLinkConditionalFR15CTextFileParser(LevelConditional* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__21CLevelLinkConditional)) {
        result = 1;
        if (parser->IsProperty("LN"))
            ChangeToDataFileName__5CGameCFRQ25x_std6string(_g_Game, &self->name);
    } else if (ParseProperty__16CLinkConditionalFR15CTextFileParser(self, parser)) {
        result = 1;
    }
    return result;
}
}

extern "C" const char lbl_8025D464[] = "<finger>";
