// Vexx (GJXP51) - CGameMaterial: a material with a noise value
// Range: 0x80163ED4 - 0x80164050 (380 bytes, 5 functions). The file name is from the PS2 build.
// Owns .rodata 0x80276BB0-0x80276C80, so the constants must stay literals.

#pragma implementation "game_material.hpp"
#include "game/game_material.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80276BB0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80276BDC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80276BF8[] = "";
extern const char lbl_80276BFC[] = "Filename not saved in release builds.";
}

extern "C" {
extern const CProperty MemberProperties__13CGameMaterial[] = {
    {"Noise", 13, 48, 0},
    {0, 0, 0, 0},
};

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80276C4C[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80276C74 = 0.0f;  // of the separate copy of Initialize, which the original linker removed
}

class CPlayerObject : public CActor {
public:
    void AddNoise(float noise);
};

// INFERRED: the type and the purpose. Retail sets this word to 0 at the start of the program, as the constructor of a small object does; nothing
// else in the game uses it.
struct CEmptyOwner {
    CEmptyOwner() : m_object(0) {}
    void* m_object;
    int unknown4;
} __attribute__((aligned(8)));
CEmptyOwner lbl_8031D0C0;

// The functions of the class are inline functions that retail emits after the static initializer. The pragmas make this file their home.
#pragma implementation
#pragma interface

// 0x80163EFC (72 bytes)
inline CGameMaterial::CGameMaterial(const char* name) : CMaterial(name) { Initialize(); }

// 0x80163F44 (104 bytes)
inline int CGameMaterial::ParseProperty(CTextFileParser& parser) {
    int isKnown = 0;
    if (parser.GetProperty(this, MemberProperties__13CGameMaterial))
        isKnown = 1;
    else if (CMaterial::ParseProperty(parser))
        isKnown = 1;
    return isKnown;
}

// 0x80163FAC (120 bytes)
// The player makes a noise on this material.
inline void CGameMaterial::Apply2(const CActor& self, CActor& other) const {
    if (m_noise != 0.0f) {
        if (self.IsType(8)) static_cast<CPlayerObject&>(const_cast<CActor&>(self)).AddNoise(m_noise);
    }
    CMaterial::Apply2(self, other);
}
