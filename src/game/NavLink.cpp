// Vexx (GJXP51) - CNavLink: a connection between two navigation nodes
// INFERRED: the file name, from the class.
// Address: 0x800769AC - 0x80076C80, 12 functions.
#pragma implementation "nav_link.hpp"
#include "game/materials_paths_types.hpp"
#include "game/nav_types.hpp"

extern "C" {
extern const char emptyText80260E28[] __asm__("lbl_80260E28");
}

extern "C" {
extern const char lbl_80260DB8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80260DE4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80260E00[] = "Filename not saved in release builds.";
extern const char lbl_80260E28[] = "";
}

CNavLink* CNavLink::CreateByParsing(CTextFileParser& parser) {
    CNavLink* link = _g_Game->CreateNavigationLink();
    lbl_80309C16.Print(0, "Loading NavLink...\n");
    int depth = parser.Depth();
    parser.GetNext();
    while (!parser.AtEnd() && parser.Depth() >= depth + 1) {
        if (link->ParseProperty(parser)) {
            parser.PropertyUsed(emptyText80260E28);
            parser.GetNext();
        } else {
            parser.UnknownProperty("NavLink property");
            parser.GetNext();
        }
    }
    return link;
}

int CNavLink::IsTwoWay() const { return 0; }
int CNavLink::IsNavigable() const { return 1; }
int CNavLink::IsObstructedType() const { return 0; }
int CNavLink::IsNegotiated() const { return 0; }
int CNavLink::LastType() const { return 0; }

CNavLink::CNavLink() { Initialize(); }

CNavLink::~CNavLink() {}

void CNavLink::Initialize() {
    SetType(0);
    SetNodes(-1, -1);
}

void CNavLink::SetType(int type) { m_Type = type; }

void CNavLink::SetNodes(int from, int to) {
    m_FromNode = from;
    m_ToNode = to;
}

extern "C" const CProperty MemberProperties__8CNavLink[] = {
    {"StartNode", 4, 8, 0}, // m_FromNode
    {"EndNode", 4, 12, 0},  // m_ToNode
    {"Type", 4, 4, 0},      // m_Type
    {0, 0, 0, 0},
};

int CNavLink::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__8CNavLink))
        parsed = 1;
    return parsed;
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80260EB0[] = "Blocking on an async load for CRC=%x.\n";
}
