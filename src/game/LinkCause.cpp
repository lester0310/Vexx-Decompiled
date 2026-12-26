// Vexx (GJXP51) - link_cause
// Range: 0x80057438 - 0x800578E8. Owns .rodata 0x8025B304-0x8025B728.
#include "game/link_types.hpp"

CTotalCount m_TotalCount__10CLinkCause;  // CLinkCause::m_TotalCount

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8025B290[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025B2BC[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8025B2D8 = 0.0f;
extern const char lbl_8025B2DC[] = "Filename not saved in release builds.";
}

extern "C" {
typedef CPredefined<CLinkCause, short> PredefinedCause;
CLinkCause* fn_8005D710();
CLinkCause* fn_8005D760();
CLinkCause* fn_8005D738();
CLinkCause* fn_8005D5C8();
CLinkCause* fn_8005D828();
CLinkCause* fn_8005D878();
CLinkCause* fn_8005D91C();
CLinkCause* fn_8005D8F0();
CLinkCause* fn_8005D850();
CLinkCause* fn_8005D8A0();
CLinkCause* fn_8005D668();
CLinkCause* fn_8005D948();
CLinkCause* fn_8005D788();
CLinkCause* fn_8005D9E8();
CLinkCause* fn_8005D7B0();
CLinkCause* fn_8005D800();
CLinkCause* fn_8005D7D8();
CLinkCause* fn_8005D690();
CLinkCause* fn_8005D6BC();
CLinkCause* fn_8005D6E8();
CLinkCause* fn_8005D970();
CLinkCause* fn_8005D998();
CLinkCause* fn_8005D8C8();
CLinkCause* fn_8005DA38();
CLinkCause* fn_8005D5F0();
CLinkCause* fn_8005D618();
CLinkCause* fn_8005D640();
CLinkCause* fn_8005DA10();
CLinkCause* fn_8005D9C0();
// The causes by name, in alphabetical order. A value without a function makes a CSimpleLinkCause.
static const PredefinedCause PredefinedCauses[45] = {
    {"AnimEnd", 16, 0},
    {"CoBu", 2, fn_8005D710},
    {"Collided", 1, fn_8005D760},
    {"Contr", 19, fn_8005D738},
    {"Counter", 18, fn_8005D5C8},
    {"Damaged", 20, fn_8005D828},
    {"Died", 22, 0},
    {"Disembarked by", 9, fn_8005D878},
    {"Drop", 23, fn_8005D91C},
    {"Dropped", 24, fn_8005D8F0},
    {"Embarked by", 10, fn_8005D878},
    {"Entered", 11, fn_8005D850},
    {"Entered by player with", 12, 0},
    {"Exited", 13, fn_8005D850},
    {"Focus", 25, fn_8005D8A0},
    {"Held", 26, 0},
    {"History", 7, fn_8005D668},
    {"KeySeq", 27, fn_8005D948},
    {"Level.", 28, fn_8005D788},
    {"MemU", 29, fn_8005D9E8},
    {"ModeChange", 5, fn_8005D7B0},
    {"Name", 6, fn_8005D800},
    {"NotTaken", 30, 0},
    {"ParentModeChange", 31, fn_8005D7D8},
    {"PathArrive", 17, fn_8005D690},
    {"PathDepart", 21, fn_8005D6BC},
    {"PerfFin", 32, fn_8005D6E8},
    {"Platform", 35, fn_8005D970},
    {"PlUse", 36, 0},
    {"Released", 37, 0},
    {"Setup", 39, 0},
    {"Sound", 40, fn_8005D998},
    {"Spawned", 41, fn_8005D8C8},
    {"Taken", 33, 0},
    {"TestPath", 42, fn_8005DA38},
    {"Time", 43, fn_8005D5F0},
    {"Timer Expired", 14, 0},
    {"Tod", 3, fn_8005D618},
    {"Todr", 4, fn_8005D640},
    {"Took actor", 34, 0},
    {"Turned off", 45, 0},
    {"Turned on", 44, 0},
    {"UpSt", 8, fn_8005DA10},
    {"VidStr", 46, fn_8005D9C0},
    {"Was reset", 38, 0},
};
const char* ModeName__6CActorCFv(const CActor* actor);
}

#pragma implementation
#pragma interface
// 0x80057594 (96 bytes): __ct__10CLinkCauseFv
inline CLinkCause::CLinkCause() {
    hosts = 0;
    type = 0;
    rechargeTime = 0.0f;
    formula = 0;
    m_TotalCount__10CLinkCause.Add();
}

// 0x800575F4 (116 bytes): __dt__10CLinkCauseFv
inline CLinkCause::~CLinkCause() {
    m_TotalCount__10CLinkCause.Remove();
}

// 0x80057668 (48 bytes): IsTriggeredOnThisHost__10CLinkCauseCFv
inline int CLinkCause::IsTriggeredOnThisHost() const {
    int mask = hosts;
    return mask == 0 || (mask & _g_Game->host->mask) != 0;
}

// 0x80057698 (272 bytes): ParseProperty__10CLinkCauseFR15CTextFileParser
inline int CLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    int value = result;
    if (parser.Get("cM", &mode) || parser.Get("cR", &rechargeTime)) {
        result = 1;
    } else if (parser.Get("cP", &value)) {
        result = 1;
        hosts = value;
    } else if (parser.Get("cC", &value)) {
        result = 1;
        formula = value;
    }
    return result;
}

extern "C" {
// 0x80057438 (300 bytes): CreatePredefinedCause__10CLinkCauseFPCc
CLinkCause* CreatePredefinedCause__10CLinkCauseFPCc(const char* name) {
    const PredefinedCause* found = 0;
    int low = 0;
    int high = 44;
    while (low <= high) {
        int middle = (low + high) / 2;
        int order = x_stricmp(name, PredefinedCauses[middle].name);
        if (order < 0)
            high = middle - 1;
        else if (order > 0)
            low = middle + 1;
        else {
            found = &PredefinedCauses[middle];
            low = high + 1;
        }
    }
    CLinkCause* result = 0;
    if (found) {
        if (found->create == 0)
            result = new CSimpleLinkCause;
        else
            result = found->create();
        result->SetType(found->value);
    }
    return result;
}

// 0x80057564 (48 bytes): fn_80057564
void fn_80057564(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        m_TotalCount__10CLinkCause.active = 0;
        m_TotalCount__10CLinkCause.highest = 0;
    }
}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_8025B318[] = "Blocking on an async load for CRC=%x.\n";
}

// 0x800577A8 (64 bytes): ModeMatches__10CLinkCauseCFRC6CActor
inline int CLinkCause::ModeMatches(const CActor& actor) const {
    return x_stricmp(ModeName__6CActorCFv(&actor), mode.data) == 0;
}

// 0x800577E8 (8 bytes): ConditionIsTrue__10CLinkCauseCFPC9CParticlePCv
inline int CLinkCause::ConditionIsTrue(const CParticle*, const void*) const {
    return 1;
}

// 0x800577F0 (148 bytes): Update__21CRechargingLinkCausesFf
inline void CRechargingLinkCauses::Update(float time) {
    for (iterator it = begin(); it != end();) {
        if (!(it->time < 0.0f)) {
            if (time >= it->time) {
                it = erase(it);
                continue;
            }
            it->time -= time;
        }
        ++it;
    }
}

// 0x80057884 (56 bytes): HasCause__21CRechargingLinkCausesCFPC10CLinkCause
inline int CRechargingLinkCauses::HasCause(const CLinkCause* cause) const {
    int found = 0;
    const_iterator it = begin();
    while (!found && it != end()) {
        found = it->cause == cause;
        ++it;
    }
    return found;
}

extern "C" {
// 0x800578BC (44 bytes): fn_800578BC
inline void fn_800578BC() {
    fn_80057564(1, 0xFFFF);
}
}
