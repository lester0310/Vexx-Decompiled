// Vexx (GJXP51) - CActorUpdateInfo: when an actor is updated
// INFERRED: the file name, from the class.
// Range: 0x800FF974 - 0x800FFA00 (140 bytes, 2 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const char lbl_8026B85C[];      // "au_a"
extern const CProperty MemberProperties__16CActorUpdateInfo[]; // au_f, au_a
extern const float lbl_8026B894;       // 0.0
}

CActorUpdateInfo::CActorUpdateInfo() : m_flags(0), m_activeRange(lbl_8026B894) {}

int CActorUpdateInfo::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, MemberProperties__16CActorUpdateInfo)) {
        found = 1;
        parser.IsName(lbl_8026B85C);
    }
    return found;
}
