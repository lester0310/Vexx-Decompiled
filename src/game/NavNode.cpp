// Vexx (GJXP51) - CNavNode: one node of the navigation graph
// INFERRED: the file name, from the class.
// Address: 0x80076C80 - 0x8007709C, 11 functions.

#pragma implementation "nav_node.hpp"
#include "game/materials_paths_types.hpp"
#include "game/nav_types.hpp"

extern "C" {
extern const char emptyText80260F20[] __asm__("lbl_80260F20");
}

extern "C" {
extern const char lbl_80260ED8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80260F04[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80260F20[] = "";
}

CNavNode* CNavNode::CreateByParsing(CTextFileParser& parser) {
    CNavNode* node = _g_Game->CreateNavigationNode();
    lbl_80309C16.Print(0, "Loading NavNode...\n");
    int depth = parser.Depth();
    parser.GetNext();
    while (!parser.AtEnd() && parser.Depth() >= depth + 1) {
        if (parser.IsKey("Connections")) {
            int count = parser.ValueCount();
            for (int i = 0; i < count; ++i) {
                int link;
                parser.ReadInt(&link);
                node->AddConnection(link);
            }
            parser.GetNext();
        } else if (node->ParseProperty(parser)) {
            parser.PropertyUsed(emptyText80260F20);
            parser.GetNext();
        } else {
            parser.UnknownProperty("NavNode property");
            parser.GetNext();
        }
    }
    return node;
}

// Retail emits the functions from here on after all others are parsed: their floats follow the last string. They are
// inline functions, and the pragmas make this file their home (normal globals in .text, not linkonce copies).
#pragma implementation
#pragma interface

inline CNavNode::CNavNode() { Init(); }

inline CNavNode::~CNavNode() {}

inline void CNavNode::Init() {
    SetPosition(0.0f, 0.0f, 0.0f);
    m_Flags = 0;
    m_Radius = 2.0f;
    for (int i = 0; i < 12; ++i)
        m_Connections[i] = -1;
    ClearPathfindData();
}

inline void CNavNode::SetPosition(float x, float y, float z) { m_Position.Set(x, y, z); }

inline const vector3& CNavNode::Position() const { return m_Position; }

inline void CNavNode::ClearPathfindData() {
    m_72 = -1.0f;
    m_96 = -1;
    m_Penalty = 0.0f;
    m_Cost = 0.0f;
    m_Estimate = 0.0f;
    m_Total = 0.0f;
    m_State = 0;
    m_Goal = 0;
    m_Parent = -1;
}

inline void CNavNode::SetGoal(int goal) { m_Goal = goal; }

inline int CNavNode::IsGoal() const { return m_Goal; }

inline int CNavNode::GetConnection(int index) const { return m_Connections[index]; }

extern "C" const CProperty MemberProperties__8CNavNode[] = {
    {"Type", 1, 16, 0},        // m_Flags
    {"Tolerance", 13, 104, 0}, // m_Radius
    {0, 0, 0, 0},
};

inline int CNavNode::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__8CNavNode)) {
        parsed = 1;
    } else {
        vector3 position;
        if (parser.GetVector("Pos", &position)) {
            m_Position = position;
            parsed = 1;
        }
    }
    return parsed;
}
