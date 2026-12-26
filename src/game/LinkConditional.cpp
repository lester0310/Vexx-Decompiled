// Vexx (GJXP51) - link_conditional
// Range: 0x800578E8 - 0x80058134. Owns .rodata 0x8025B728-0x8025B964.
#pragma implementation "link_conditional.hpp"
#include "game/link_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8025B728[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025B754[] = "OS HALTED in DebugHalt()\n";
// Has a name of its own here (the symbol is the same): where the compiler sees the text, it writes a second copy.
extern const char s_emptyText[] __asm__("lbl_8025B770") = "";
extern const char lbl_8025B774[] = "Filename not saved in release builds.";

CTotalCount m_TotalCount__16CLinkConditional;  // CLinkConditional::m_TotalCount

#pragma implementation
#pragma interface
// 0x80057E68 (84 bytes): __ct__16CLinkConditionalFv
inline CLinkConditional::CLinkConditional() {
    type = 0;
    target = 0;
    source = 0;
    targetNumber = 0;
    m_TotalCount__16CLinkConditional.Add();
}
// 0x80057EBC (116 bytes): __dt__16CLinkConditionalFv
inline CLinkConditional::~CLinkConditional() {
    m_TotalCount__16CLinkConditional.Remove();
}

extern "C" {
extern const CProperty MemberProperties__16CLinkConditional[4] = {
    {"lcG", 4, 16, 0},
    {"lcT", 14, 12, 0},
    {"TargetId", 4, 20, 0},
    {0, 0, 0, 0}
};
}

// 0x80057F30 (80 bytes): ParseProperty__16CLinkConditionalFR15CTextFileParser
inline int CLinkConditional::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties__16CLinkConditional))
        result = 1;
    return result;
}
#pragma interface

extern "C" {
typedef CPredefined<CLinkConditional, int> PredefinedConditional;
CLinkConditional* Make__26CCalculatorLinkConditionalFv();
CLinkConditional* Make__28CActorChannelLinkConditionalFv();
CLinkConditional* Make__26CControllerLinkConditionalFv();
CLinkConditional* Make__28CActorCounterLinkConditionalFv();
CLinkConditional* Make__27CActorGroundLinkConditionalFv();
CLinkConditional* Make__23CHistoryLinkConditionalFv();
CLinkConditional* Make__29CInstanceValueLinkConditionalFv();
CLinkConditional* Make__24CLanguageLinkConditionalFv();
CLinkConditional* Make__21CLevelLinkConditionalFv();
CLinkConditional* Make__25CActorModeLinkConditionalFv();
CLinkConditional* Make__28CSpecialValueLinkConditionalFv();
CLinkConditional* Make__25CTimeOfDayLinkConditionalFv();
// The conditionals by name, in alphabetical order
static const PredefinedConditional PredefinedConditionals[12] = {
    {"lc_calc", 1, Make__26CCalculatorLinkConditionalFv},
    {"lc_ch", 2, Make__28CActorChannelLinkConditionalFv},
    {"lc_cont", 3, Make__26CControllerLinkConditionalFv},
    {"lc_count", 4, Make__28CActorCounterLinkConditionalFv},
    {"lc_grnd", 5, Make__27CActorGroundLinkConditionalFv},
    {"lc_hist", 6, Make__23CHistoryLinkConditionalFv},
    {"lc_iv", 7, Make__29CInstanceValueLinkConditionalFv},
    {"lc_lang", 8, Make__24CLanguageLinkConditionalFv},
    {"lc_level", 9, Make__21CLevelLinkConditionalFv},
    {"lc_mode", 10, Make__25CActorModeLinkConditionalFv},
    {"lc_sv", 11, Make__28CSpecialValueLinkConditionalFv},
    {"lc_tod", 12, Make__25CTimeOfDayLinkConditionalFv},
};
extern const char lbl_8025B770[];   // "", from a header

// 0x800578E8 (272 bytes): CreatePredefinedConditional__16CLinkConditionalFPCc
CLinkConditional* CreatePredefinedConditional__16CLinkConditionalFPCc(const char* name) {
    const PredefinedConditional* found = 0;
    int low = 0;
    int high = 11;
    while (low <= high) {
        int middle = (low + high) / 2;
        int order = x_stricmp(name, PredefinedConditionals[middle].name);
        if (order < 0)
            high = middle - 1;
        else if (order > 0)
            low = middle + 1;
        else {
            found = &PredefinedConditionals[middle];
            low = high + 1;
        }
    }
    CLinkConditional* result = 0;
    if (found) {
        if (found->create == 0)
            result = new CLinkConditional;
        else
            result = found->create();
        result->type = found->value;
    }
    return result;
}
}

// 0x800579F8 (520 bytes): CreateByParsing__16CLinkConditionalFR15CTextFileParser
CLinkConditional* CLinkConditional::CreateByParsing(CTextFileParser& parser) {
    CLinkConditional* result = 0;
    if (x_strnicmp__FPCcT0i("lc_", parser.Value(), 3) == 0) {
        result = _g_Game->CreateLinkConditional(parser.Value());
        if (result == 0)
            LogWarning__5CGameFPCce(_g_Game, "Unrecognized link conditional: %s", parser.Value());
    }
    if (result) {
        Print__7CDebugIFiPCce(lbl_80309C16, 0, "Parsing conditional...\n");
        int indentation = parser.Indentation();
        parser.GetNext();
        while (!parser.IsDone() && parser.Indentation() >= indentation + 1) {
            if (result->ParseProperty(parser)) {
                parser.NoteSuccess(lbl_8025B770);
                parser.GetNext();
            } else {
                parser.NoteFailure("NavNode property");
                parser.GetNext();
            }
        }
    }
    return result;
}

// 0x80057C00 (568 bytes): IsTrue for the conditions with one kind of source, or for all if it is 0
int CLinkConditionals::IsTrue(CLevel& level, int formula, int source, CActor* first, CActor* second) const {
    int result = 1;
    switch (formula) {
    case CLinkCause::kAll:
        for (x_std::vector<CLinkConditional*>::const_iterator it = items.begin(); it != items.end();) {
            const CLinkConditional* conditional = *it;
            if (source == 0 || conditional->source == source) {
                CActor* target =
                    CLinkEvent::FindTarget(conditional->target, conditional->targetNumber, level, first, second);
                if (target)
                    result = conditional->IsTrue(*target, first, second);
                else
                    result = 0;
            }
            ++it;
            if (!result)
                break;
        }
        break;
    case CLinkCause::kAny:
        result = 0;
        for (x_std::vector<CLinkConditional*>::const_iterator it = items.begin(); it != items.end();) {
            const CLinkConditional* conditional = *it;
            if (source == 0 || conditional->source == source) {
                CActor* target =
                    CLinkEvent::FindTarget(conditional->target, conditional->targetNumber, level, first, second);
                if (target)
                    result = conditional->IsTrue(*target, first, second);
            }
            ++it;
            if (result)
                break;
        }
        break;
    case CLinkCause::kNone:
        for (x_std::vector<CLinkConditional*>::const_iterator it = items.begin(); it != items.end();) {
            const CLinkConditional* conditional = *it;
            if (source == 0 || conditional->source == source) {
                CActor* target =
                    CLinkEvent::FindTarget(conditional->target, conditional->targetNumber, level, first, second);
                if (target)
                    result = !conditional->IsTrue(*target, first, second);
            }
            ++it;
            if (!result)
                break;
        }
        break;
    }
    return result;
}

extern "C" {
// 0x80057E38 (48 bytes): __sinit_LinkConditional_cpp
void __sinit_LinkConditional_cpp(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        m_TotalCount__16CLinkConditional.active = 0;
        m_TotalCount__16CLinkConditional.highest = 0;
    }
}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_8025B844[] = "Blocking on an async load for CRC=%x.\n";
}

// 0x80057F80 (8 bytes)
inline int CLinkConditional::IsTrue(CActor&, CActor*, CActor*) const {
    return 1;
}

// 0x80057F88 (56 bytes): __ct__17CLinkConditionalsFv
inline CLinkConditionals::CLinkConditionals() {}

// 0x80057FC0 (164 bytes): __dt__17CLinkConditionalsFv
inline CLinkConditionals::~CLinkConditionals() {
    while (!items.empty()) {
        delete items.back();
        items.pop_back();
    }
}

// 0x80058064 (44 bytes): Add__17CLinkConditionalsFP16CLinkConditional
inline void CLinkConditionals::Add(CLinkConditional* conditional) {
    items.push_back(conditional);
}

// 0x80058090 (120 bytes): IsTrue__17CLinkConditionalsCFR6CLevelQ210CLinkCause22ConditionalFormulaTypeP6CActorP6CActor
inline int CLinkConditionals::IsTrue(CLevel& level, int formula, CActor* first, CActor* second) const {
    int result = 1;
    switch (formula) {
    case CLinkCause::kAll:
        result = IsTrue(level, CLinkCause::kAll, 0, first, second);
        break;
    case CLinkCause::kAny:
        result = IsTrue(level, CLinkCause::kAny, 0, first, second);
        break;
    case CLinkCause::kNone:
        result = IsTrue(level, CLinkCause::kNone, 0, first, second);
        break;
    }
    return result;
}

extern "C" {
// 0x80058108 (44 bytes): _GLOBAL__I_LinkConditional_cpp
inline void _GLOBAL__I_LinkConditional_cpp() {
    __sinit_LinkConditional_cpp(1, 0xFFFF);
}
}
