#ifndef GAME_NAV_DATA_HPP
#define GAME_NAV_DATA_HPP
// CNavData: the navigation graph of a level and the search for a path in it. NavData.cpp writes the class table.
// nav_types.hpp includes this after the lists of nodes and links.
#pragma interface

class CNavData {
public:
    NodeList m_Nodes;          // 0
    LinkList m_Links;          // 16
    IntList m_Goals;           // 32: node numbers
    int m_FoundGoal;           // 48
    int m_ClosestNode;         // 52: best estimate so far
    float m_ClosestEstimate;   // 56
    CActor* m_Actor;           // 60: actor that the path is for
    float m_TestTime;          // 64
    int m_TestLink;            // 68
    LinkList m_TestLinks;      // 72: links to test for obstructions
    // 88: virtual table

    static CNavData* CreateByParsing(CTextFileParser& parser);
    CNavData();
    virtual ~CNavData();
    virtual void Setup(CLevel* level);
    virtual void Update(float elapsed, CLevel* level);

    int DoAStarPathfind(int start, CActor* actor);
    float GoalDistEstimate(CNavNode* node);
    int CanPathfindThruLink(int link, int from, int to);
    void FillPathfindList(int* list, int count);
    void TestLinkObstruction(CNavLink* link, CLevel* level) const;
    void SetupNegotiatedLink(CNavLink* link, CLevel* level) const;
    void Init();
    void ClearNodesAndLinks();
    void ClearGoalNodes();
    int GetNodeCount() const;
    int GetLinkCount() const;
    CNavNode* GetNode(int index) const;
    CNavLink* GetLink(int index) const;
    void AddGoalNode(int node);
    void ClearPathfindData();
    void PushNodeOnOpen(CNavNode* node);
    int PopNodeFromOpen();
    void PushNodeOnClosed(CNavNode* node);
    void RemoveNodeFromClosed(CNavNode* node);
    int AnyNodesInOpen();
    int GetClosestNode(const vector3& position) const;
    int GetClosest2DNode(const vector3& position) const;

    // Inline copies of the accessors above.
    CNavNode* NodeAt(int index) const;
    CNavLink* LinkAt(int index) const;
    int NodeTotal() const;
    int GoalTotal() const;
    int GoalAt(int index) const;
    int GetConnectedNodes(int index, int* nodes, int* links) const;
    void AddNode(CNavNode* node);
    void AddLink(CNavLink* link);
};

// Retail has no separate copies of these functions
#pragma interface "nav_data_inlines"
inline CNavNode* CNavData::NodeAt(int index) const { return m_Nodes[index]; }
inline CNavLink* CNavData::LinkAt(int index) const { return m_Links[index]; }
inline int CNavData::NodeTotal() const { return m_Nodes.size(); }
inline int CNavData::GoalTotal() const { return m_Goals.size(); }
inline int CNavData::GoalAt(int index) const { return m_Goals[index]; }
inline int CNavData::GetConnectedNodes(int index, int* nodes, int* links) const {
    CNavNode* node = NodeAt(index);
    int count = 0;
    for (int i = 0; i < 12; ++i) {
        int number = node->GetConnection(i);
        if (number == -1)
            return count;
        CNavLink* link = LinkAt(number);
        if (link->m_FromNode == index) {
            nodes[count] = link->m_ToNode;
            links[count] = number;
            ++count;
        }
        if (link->m_ToNode == index) {
            nodes[count] = link->m_FromNode;
            links[count] = number;
            ++count;
        }
    }
    return count;
}
inline void CNavData::AddNode(CNavNode* node) { m_Nodes.push_back(node); }
inline void CNavData::AddLink(CNavLink* link) { m_Links.push_back(link); }
#pragma interface

#endif
