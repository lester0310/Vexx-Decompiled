// Vexx (GJXP51) - CActorUpdateInfo: when an actor is updated
// INFERRED: the file name, from the class.
// Range: 0x800FF974 - 0x800FFA00 (140 bytes, 2 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty MemberProperties__16CActorUpdateInfo[]; // au_f, au_a
}

extern "C" {
extern const char lbl_8026B808[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026B834[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026B850 = 0.0f;
extern const CProperty MemberProperties__16CActorUpdateInfo[] = {
    {"au_f", 4, 4, 0},
    {"au_a", 13, 8, 0},
    {0, 0, 0, 0},
};
}

CActorUpdateInfo::CActorUpdateInfo() : m_flags(0), m_activeRange(0.0f) {}

int CActorUpdateInfo::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, MemberProperties__16CActorUpdateInfo)) {
        found = 1;
        parser.IsName("au_a");
    }
    return found;
}
