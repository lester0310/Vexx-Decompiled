// Vexx (GJXP51) - CNavNode: one node of the navigation graph
// Address: 0x80076C80 - 0x8007709C, 11 functions.

#include "game/materials_paths_types.hpp"
#include "game/nav_types.hpp"

extern "C" {
extern const char lbl_80260F20[];
extern const CProperty lbl_80260F6C[];
}

CNavNode* CNavNode::CreateByParsing(CTextFileParser& parser) {
    CNavNode* node = _g_Game->CreateNavigationNode();
    lbl_80309C16.Print(0, "Reading NavNode\n");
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
            parser.PropertyUsed(lbl_80260F20);
            parser.GetNext();
        } else {
            parser.UnknownProperty("Unknown CNavNode Property");
            parser.GetNext();
        }
    }
    return node;
}

CNavNode::CNavNode() { Init(); }

CNavNode::~CNavNode() {}

void CNavNode::Init() {
    SetPosition(0.0f, 0.0f, 0.0f);
    m_Flags = 0;
    m_Radius = 2.0f;
    for (int i = 0; i < 12; ++i)
        m_Connections[i] = -1;
    ClearPathfindData();
}

void CNavNode::SetPosition(float x, float y, float z) { m_Position.Set(x, y, z); }

const vector3& CNavNode::Position() const { return m_Position; }

void CNavNode::ClearPathfindData() {
    m_72 = -1.0f;
    m_96 = -1;
    m_Penalty = 0.0f;
    m_Cost = 0.0f;
    m_84 = 0.0f;
    m_Estimate = 0.0f;
    m_State = 0;
    m_Goal = 0;
    m_Parent = -1;
}

void CNavNode::SetGoal(int goal) { m_Goal = goal; }

int CNavNode::IsGoal() const { return m_Goal; }

int CNavNode::GetConnection(int index) const { return m_Connections[index]; }

int CNavNode::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, lbl_80260F6C)) {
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
