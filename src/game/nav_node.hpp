#ifndef GAME_NAV_NODE_HPP
#define GAME_NAV_NODE_HPP
// CNavNode: one node of the navigation graph. NavNode.cpp writes the class table.
#pragma interface
#include "game/materials_paths_types.hpp"
#pragma interface

class CNavNode : public CGameClassAllocator {
public:
    vector3 m_Position;        // 4 (the empty base takes the first word)
    int m_Flags;               // 16
    int m_Connections[12];     // 20: link numbers, -1 when unused
    int m_Goal;                // 68
    float m_72;
    float m_Penalty;           // 76
    float m_Cost;              // 80: cost from the start
    float m_Estimate;          // 84: to the nearest goal
    float m_Total;             // 88: cost and estimate
    int m_State;               // 92: 1 open, 2 closed
    int m_96;
    int m_Parent;              // 100
    float m_Radius;            // 104
    // 108: virtual table

    static CNavNode* CreateByParsing(CTextFileParser& parser);
    CNavNode();
    virtual ~CNavNode();
    void Init();
    void SetPosition(float x, float y, float z);
    const vector3& Position() const;
    void ClearPathfindData();
    void SetGoal(int goal);
    int IsGoal() const;
    int GetConnection(int index) const;
    int ParseProperty(CTextFileParser& parser);

    int IsOpen() const;
    int IsClosed() const;
    void AddConnection(int link);
};

// Retail has no separate copies of these functions
#pragma interface "nav_node_inlines"
inline int CNavNode::IsOpen() const { return m_State == 1; }
inline int CNavNode::IsClosed() const { return m_State == 2; }
inline void CNavNode::AddConnection(int link) {
    int i = 0;
    while (m_Connections[i] != -1) {
        if (i++ == 11)
            return;
    }
    m_Connections[i] = link;
}
#pragma interface

#endif
