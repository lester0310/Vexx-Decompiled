// Vexx (GJXP51) - link_cause
// Range: 0x80057438 - 0x800578E8. Owns .rodata 0x8025B304-0x8025B728.
#pragma implementation "link_cause.hpp"
#pragma implementation "simple_link_cause.hpp"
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
CLinkCause* Make__26CControllerButtonLinkCauseFv();
CLinkCause* Make__19CCollisionLinkCauseFv();
CLinkCause* Make__20CControllerLinkCauseFv();
CLinkCause* Make__22CCounterValueLinkCauseFv();
CLinkCause* Make__17CDamagedLinkCauseFv();
CLinkCause* Make__21CEmbarkationLinkCauseFv();
CLinkCause* MakeForDropping__14CDropLinkCauseFv();
CLinkCause* MakeForBeingDropped__14CDropLinkCauseFv();
CLinkCause* Make__27CRegionEntryOrExitLinkCauseFv();
CLinkCause* Make__15CFocusLinkCauseFv();
CLinkCause* Make__26CHistoryItemValueLinkCauseFv();
CLinkCause* Make__21CKeySequenceLinkCauseFv();
CLinkCause* Make__15CLevelLinkCauseFv();
CLinkCause* Make__16CMemoryUnitCauseFv();
CLinkCause* Make__20CModeChangeLinkCauseFv();
CLinkCause* Make__14CNameLinkCauseFv();
CLinkCause* Make__26CParentModeChangeLinkCauseFv();
CLinkCause* MakeWithArrival__18CPathNodeLinkCauseFv();
CLinkCause* MakeWithDeparture__18CPathNodeLinkCauseFv();
CLinkCause* Make__26CPerformanceEndedLinkCauseFv();
CLinkCause* Make__18CPlatformLinkCauseFv();
CLinkCause* Make__15CSoundLinkCauseFv();
CLinkCause* Make__22CActorSpawnedLinkCauseFv();
CLinkCause* Make__18CTestPathLinkCauseFv();
CLinkCause* Make__14CTimeLinkCauseFv();
CLinkCause* Make__19CTimeOfDayLinkCauseFv();
CLinkCause* Make__24CTimeOfDayRangeLinkCauseFv();
CLinkCause* Make__22CStatusChangeLinkCauseFv();
CLinkCause* Make__21CVideoStreamLinkCauseFv();
// The causes by name, in alphabetical order. A value without a function makes a CSimpleLinkCause.
static const PredefinedCause PredefinedCauses[45] = {
    {"AnimEnd", 16, 0},
    {"CoBu", 2, Make__26CControllerButtonLinkCauseFv},
    {"Collided", 1, Make__19CCollisionLinkCauseFv},
    {"Contr", 19, Make__20CControllerLinkCauseFv},
    {"Counter", 18, Make__22CCounterValueLinkCauseFv},
    {"Damaged", 20, Make__17CDamagedLinkCauseFv},
    {"Died", 22, 0},
    {"Disembarked by", 9, Make__21CEmbarkationLinkCauseFv},
    {"Drop", 23, MakeForDropping__14CDropLinkCauseFv},
    {"Dropped", 24, MakeForBeingDropped__14CDropLinkCauseFv},
    {"Embarked by", 10, Make__21CEmbarkationLinkCauseFv},
    {"Entered", 11, Make__27CRegionEntryOrExitLinkCauseFv},
    {"Entered by player with", 12, 0},
    {"Exited", 13, Make__27CRegionEntryOrExitLinkCauseFv},
    {"Focus", 25, Make__15CFocusLinkCauseFv},
    {"Held", 26, 0},
    {"History", 7, Make__26CHistoryItemValueLinkCauseFv},
    {"KeySeq", 27, Make__21CKeySequenceLinkCauseFv},
    {"Level.", 28, Make__15CLevelLinkCauseFv},
    {"MemU", 29, Make__16CMemoryUnitCauseFv},
    {"ModeChange", 5, Make__20CModeChangeLinkCauseFv},
    {"Name", 6, Make__14CNameLinkCauseFv},
    {"NotTaken", 30, 0},
    {"ParentModeChange", 31, Make__26CParentModeChangeLinkCauseFv},
    {"PathArrive", 17, MakeWithArrival__18CPathNodeLinkCauseFv},
    {"PathDepart", 21, MakeWithDeparture__18CPathNodeLinkCauseFv},
    {"PerfFin", 32, Make__26CPerformanceEndedLinkCauseFv},
    {"Platform", 35, Make__18CPlatformLinkCauseFv},
    {"PlUse", 36, 0},
    {"Released", 37, 0},
    {"Setup", 39, 0},
    {"Sound", 40, Make__15CSoundLinkCauseFv},
    {"Spawned", 41, Make__22CActorSpawnedLinkCauseFv},
    {"Taken", 33, 0},
    {"TestPath", 42, Make__18CTestPathLinkCauseFv},
    {"Time", 43, Make__14CTimeLinkCauseFv},
    {"Timer Expired", 14, 0},
    {"Tod", 3, Make__19CTimeOfDayLinkCauseFv},
    {"Todr", 4, Make__24CTimeOfDayRangeLinkCauseFv},
    {"Took actor", 34, 0},
    {"Turned off", 45, 0},
    {"Turned on", 44, 0},
    {"UpSt", 8, Make__22CStatusChangeLinkCauseFv},
    {"VidStr", 46, Make__21CVideoStreamLinkCauseFv},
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

// Retail has no separate copy of this function
#pragma interface "simple_link_cause_inlines"
inline CSimpleLinkCause::CSimpleLinkCause() {}
#pragma interface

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

// 0x80057564 (48 bytes): __sinit_LinkCause_cpp
void __sinit_LinkCause_cpp(int initialize, int priority) {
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
// 0x800578BC (44 bytes): _GLOBAL__I_LinkCause_cpp
inline void _GLOBAL__I_LinkCause_cpp() {
    __sinit_LinkCause_cpp(1, 0xFFFF);
}
}
