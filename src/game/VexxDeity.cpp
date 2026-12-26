// Vexx (GJXP51) - CVexxDeity: the actor that rules a level in this game
// Range: 0x80159BE0 - 0x80159E28 (584 bytes, 4 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x80274F1C-0x80274FD8.

#pragma implementation "vexx_deity.hpp"
#include "game/vexx_deity.hpp"

struct CHostInfo {
    int unknown0[4];
    int m_signal;         // 16
};
struct CGame {
    int unknown0[38];
    CHostInfo* m_host;    // 152
    int unknown156[5];
    void* m_histories;    // 176
};

extern "C" {
extern const char FrontEndHistory__13ResourceNames[];
extern CGame* _g_Game;

int x_stricmp__FPCcT0(const char*, const char*);
int FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
int VideoSignal__9CHostInfoCFv(const CHostInfo*);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(CGame*, int, int, int, int, int, int);

extern const char lbl_80274FA0[];  // "gdfi": a colour
extern const char lbl_80274FA8[];  // "version": the cause that writes the kind of the video signal into the history
}

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CActor::dynamic_cast_info_type CVexxDeity::m_dynamic_cast_info __attribute__((aligned(8))) = {&CDeity::m_dynamic_cast_info};

// 0x80159BE0 (284 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CVexxDeity::HandleCause(short cause, CActor* other, const void* data) {
    if (cause == 6) {
        const char* text = static_cast<const char*>(data);
        if (text != 0 && x_stricmp__FPCcT0(text, lbl_80274FA8) == 0) {
            int item = FindHistoryItem__10CHistoriesCFPCcUs(_g_Game->m_histories, FrontEndHistory__13ResourceNames, 9);
            if (VideoSignal__9CHostInfoCFv(_g_Game->m_host) == 0) {
                SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, item, 0, 0, 0, 1, 0);
            } else if (_g_Game->m_host->m_signal == 4) {
                SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, item, 2, 0, 0, 1, 0);
            } else {
                SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_Game, item, 1, 0, 0, 1, 0);
            }
        }
        CActor::HandleCause(cause, other, data);
    } else {
        CActor::HandleCause(cause, other, data);
    }
}

// 0x80159CFC (12 bytes)
// Name INFERRED (not recovered): describes what the code does.
const CActor::dynamic_cast_info_type* CVexxDeity::dynamic_cast_info() const { return &m_dynamic_cast_info; }

// 0x80159D08 (88 bytes)
CVexxDeity::CVexxDeity(const char* name, const char* className) : CDeity(name, className) { m_color.Set(0, 0, 0, -1); }

// 0x80159D60 (200 bytes)
int CVexxDeity::ParseProperty(CTextFileParser& parser) {
    int handled = 0;
    int raw;
    if (parser.GetProperty(this, m_MemberProperties) != 0) {
        handled = 1;
    } else if (parser.Get(lbl_80274FA0, &raw) != 0) {
        CByteColor color;
        color.SetFromU32(raw);
        m_color = color;
        handled = 1;
    } else if (CDeity::ParseProperty(parser) != 0) {
        handled = 1;
    }
    return handled;
}

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80274F1C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80274F48[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80274F64[] = "Filename not saved in release builds.";
extern const char lbl_80274F8C[] = "";

}

const CProperty CVexxDeity::m_MemberProperties[] = {{0, 0, 0, 0}};

extern "C" {
extern const char lbl_80274FA0[] = "gdfi";
extern const char lbl_80274FA8[] = "version";
// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_80274FB0[] = "Blocking on an async load for CRC=%x.\n";
}
