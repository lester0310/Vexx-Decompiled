// Vexx (GJXP51) - link_cause
// Range: 0x80057438 - 0x800578E8
#include "game/link_types.hpp"

extern "C" {
typedef CPredefined<CLinkCause, short> PredefinedCause;
extern const PredefinedCause lbl_8025B50C[45];
extern const char lbl_8025B304[];
extern const char lbl_8025B308[];
extern const char lbl_8025B30C[];
extern const char lbl_8025B310[];
const char* fn_800D4518(const CActor* actor);
}

#pragma implementation
#pragma interface
// 0x80057594 (96 bytes): fn_80057594
inline CLinkCause::CLinkCause() {
    hosts = 0;
    type = 0;
    rechargeTime = 0.0f;
    formula = 0;
    lbl_803078DC.Add();
}


extern "C" {
// 0x80057438 (300 bytes): CreatePredefinedCause__10CLinkCauseFPCc
CLinkCause* fn_80057438(const char* name) {
    const PredefinedCause* found = 0;
    int low = 0;
    int high = 44;
    while (low <= high) {
        int middle = (low + high) / 2;
        int order = x_stricmp(name, lbl_8025B50C[middle].name);
        if (order < 0)
            high = middle - 1;
        else if (order > 0)
            low = middle + 1;
        else {
            found = &lbl_8025B50C[middle];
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
        lbl_803078DC.active = 0;
        lbl_803078DC.highest = 0;
    }
}
}

// 0x800575F4 (116 bytes): fn_800575F4
inline CLinkCause::~CLinkCause() {
    lbl_803078DC.Remove();
}

// 0x80057668 (48 bytes): fn_80057668
inline int CLinkCause::IsTriggeredOnThisHost() const {
    int mask = hosts;
    return mask == 0 || (mask & _g_Game->host->mask) != 0;
}

// 0x80057698 (272 bytes): fn_80057698
inline int CLinkCause::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    int value = result;
    if (parser.Get(lbl_8025B304, &mode) || parser.Get(lbl_8025B308, &rechargeTime)) {
        result = 1;
    } else if (parser.Get(lbl_8025B30C, &value)) {
        result = 1;
        hosts = value;
    } else if (parser.Get(lbl_8025B310, &value)) {
        result = 1;
        formula = value;
    }
    return result;
}

// 0x800577A8 (64 bytes): fn_800577A8
inline int CLinkCause::ModeMatches(const CActor& actor) const {
    return x_stricmp(fn_800D4518(&actor), mode.data) == 0;
}

// 0x800577E8 (8 bytes): fn_800577E8
inline int CLinkCause::ConditionIsTrue(const CParticle*, const void*) const {
    return 1;
}

// 0x800577F0 (148 bytes): fn_800577F0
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

// 0x80057884 (56 bytes): fn_80057884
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
