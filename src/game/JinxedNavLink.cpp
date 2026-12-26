// Vexx (GJXP51) - CGameNavLink: a connection between two places of the navigation graph, with the rules of this game
// INFERRED: the file name, from the class.
// Range: 0x80164050 - 0x80164074 (36 bytes, 2 functions). Owns .rodata 0x80276C80-0x80276D28.
#pragma implementation "jinxed_nav_link.hpp"
#include "game/jinxed_nav_link.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80276C80[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80276CAC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80276CC8[] = "Filename not saved in release builds.";
extern const char lbl_80276CF0[] = "Blocking on an async load for CRC=%x.\n";
}

// 0x80164050 (8 bytes)
int CGameNavLink::LastType() const { return 1; }

// One line for each type of a link. INFERRED: the names; only the second value is read
struct CLinkTypeInfo {
    int m_type;
    int m_value;
};
extern "C" const CLinkTypeInfo lbl_80276D18[2] = {{0, 1}, {1, 0}};

// 0x80164058 (28 bytes)
int CGameNavLink::IsTwoWay() const { return lbl_80276D18[static_cast<unsigned int>(m_Type)].m_value; }
