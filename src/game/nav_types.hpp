#ifndef GAME_NAV_TYPES_HPP
#define GAME_NAV_TYPES_HPP

// The class tables are linked from the retail data section, not emitted here.
#pragma interface

// The navigation graph: CNavNode, CNavLink and CNavData.
#include "game/materials_paths_types.hpp"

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

    int IsOpen() const { return m_State == 1; }
    int IsClosed() const { return m_State == 2; }
    void AddConnection(int link) {
        int i = 0;
        while (m_Connections[i] != -1) {
            if (i++ == 11)
                return;
        }
        m_Connections[i] = link;
    }
};

class CNavLink : public CGameClassAllocator {
public:
    int m_Type;                // 4 (the empty base takes the first word)
    int m_FromNode;            // 8
    int m_ToNode;              // 12
    safe_ptr<CActor> m_Actor;  // 16
    int m_Blocked;             // 28
    // 32: virtual table

    static CNavLink* CreateByParsing(CTextFileParser& parser);
    CNavLink();
    virtual ~CNavLink();
    virtual int IsTwoWay();
    virtual int IsNavigable();
    virtual int IsObstructedType();
    virtual int IsNegotiated();
    virtual int LastType();
    virtual int ParseProperty(CTextFileParser& parser);
    void Initialize();
    void SetType(int type);
    void SetNodes(int from, int to);
};

struct NodeList : List<CNavNode*> {
    NodeList(const ListAllocator& a = ListAllocator()) __asm__("__ct__Q25x_std50vector_P8CNavNode_Q25x_std21allocator_P8CNavNode__FRCQ25x_std21allocator_P8CNavNode_");
    ~NodeList();
    void push_back(CNavNode* const& node) __asm__("fn_8022F6F8");
};

struct LinkList : List<CNavLink*> {
    LinkList(const ListAllocator& a = ListAllocator()) __asm__("__ct__Q25x_std50vector_P8CNavLink_Q25x_std21allocator_P8CNavLink__FRCQ25x_std21allocator_P8CNavLink_");
    ~LinkList();
    void push_back(CNavLink* const& link) __asm__("AddLink__8CNavDataFP8CNavLink");
};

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
    CNavNode* NodeAt(int index) const { return m_Nodes[index]; }
    CNavLink* LinkAt(int index) const { return m_Links[index]; }
    int NodeTotal() const { return m_Nodes.size(); }
    int GoalTotal() const { return m_Goals.size(); }
    int GoalAt(int index) const { return m_Goals[index]; }
    int GetConnectedNodes(int index, int* nodes, int* links) const {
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
    void AddNode(CNavNode* node) { m_Nodes.push_back(node); }
    void AddLink(CNavLink* link) { m_Links.push_back(link); }
};

#endif
