// Vexx (GJXP51) - CFloatingPhysics: how an actor floats in water
// INFERRED: the file name, from the class.
// Range: 0x8012A600 - 0x8012A6E8 (232 bytes, 3 functions). Owns .rodata 0x8026F5B8-0x8026F698.
#include "game/actor_components.hpp"
#include "game/property_parser.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026F5B8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026F5E4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026F600[] = "";
}

extern "C" const CProperty m_MemberProperties__16CFloatingPhysics[] = {
    {"DragE", 13, 4, 0}, {"FlExF", 13, 12, 0}, {"a_fenm", 13, 8, 0}, {"a_fexs", 13, 16, 0}, {"Density", 13, 24, 0}, {0, 0, 0, 0},
};

// 0x8012A600 (40 bytes)
CFloatingPhysics::CFloatingPhysics() {
    m_area = 0.0f;
    m_buoyancy = 0.0f;
    m_splash = 0.0f;
    m_jumpSpeed = 0.0f;
    m_depth = 0.0f;
    m_density = 0.0f;
}

// 0x8012A628 (136 bytes)
int CFloatingPhysics::ParseProperty(CTextFileParser& parser) {
    int isKnown = 0;
    if (parser.GetProperty(this, m_MemberProperties__16CFloatingPhysics) != 0) {
        float none = 0.0f;
        isKnown = 1;
        if (m_splash == none) m_splash = 1.0f;
        if (m_buoyancy == none) m_buoyancy = 1.0f;
    }
    return isKnown;
}

// 0x8012A6B0 (56 bytes)
bool CFloatingPhysics::IsProperty(const CTextFileParser& parser) {
    return const_cast<CTextFileParser&>(parser).FindProperty(m_MemberProperties__16CFloatingPhysics) != 0;
}
