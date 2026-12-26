// Vexx (GJXP51) - CNavData: the navigation graph of a level and its A* path search
// Address: 0x800756FC - 0x800769AC, 29 functions with the static initializer (0x800761D0, 0x80076980).
#pragma implementation "nav_data.hpp"
#include "game/materials_paths_types.hpp"
#include "game/nav_types.hpp"

class CCollision;

// One entry of a level's actor list; the link to the next entry is its first word.
class CActor {
public:
    CActor* next;
    char unknown4[42];
    unsigned char m_Collides;      // 46
    char unknown47[5];
    unsigned int m_PublicSettings; // 52
    char unknown56[16];
    vector3 m_Position;            // 72
    char unknown84[524];
    // 608: virtual table
    virtual ~CActor();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual int CanFacilitateNavigationLink(CActor* actor, CNavLink* link, int from) const; // +224
    virtual int CanCrossNavigationLink(CNavLink* link, int from) const;                     // +232

    int HasPublicSetting(unsigned int setting) const { return (m_PublicSettings & setting) != 0; }
};

struct ActorIterator {
    CActor* node;

    ActorIterator(CActor* first) : node(first) {}
    ActorIterator& operator++() __asm__("__pp__Q210CActorTree14CConstIteratorFv");
    bool operator!=(const ActorIterator& other) const { return node != other.node; }
    CActor* operator*() const { return node; }
};

struct CActorTree {
    CActor* first;
    CActor* last;
    int count;

    CActor* begin() const { return count != 0 ? first : 0; }
};

#include "game/level.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80260C90[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80260CBC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80260CD8[] = "Filename not saved in release builds.";
extern const char lbl_80260D00[] = "";

extern "C" {
void* x_memset__FPvii(void* block, int value, int size);
void clear__Q25x_std50vector_P8CNavNode_Q25x_std21allocator_P8CNavNode__Fv(void* list);
float lbl_802A4AD8 = 1.5f;
}

inline float Square(float value) { return value * value; }

// Weight of the distance to the goal in the A* estimate, for squared distances.
float m_PFM_SQUARED__8CNavData = Square(lbl_802A4AD8);

inline float DistanceSquared(const vector3& a, const vector3& b) {
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

// The cost of the step between two connected nodes.
inline float StepCost(const CNavNode* from, const CNavNode* to) {
    float cost = DistanceSquared(to->Position(), from->Position()) + Square(to->m_Penalty);
    if (cost < 0.0f)
        cost = 0.0f;
    return cost;
}

int CNavData::DoAStarPathfind(int start, CActor* actor) {
    m_Actor = actor;
    CNavNode* node = NodeAt(start);
    node->m_Cost = 0.0f;
    node->m_Estimate = GoalDistEstimate(node);
    node->m_Total = node->m_Cost + node->m_Estimate;
    node->m_Parent = -1;
    PushNodeOnOpen(node);
    while (AnyNodesInOpen()) {
        int best = PopNodeFromOpen();
        CNavNode* node = NodeAt(best);
        if (node->m_Total < m_ClosestEstimate || m_ClosestEstimate < 0.0f) {
            m_ClosestEstimate = node->m_Total;
            m_ClosestNode = best;
        }
        if (node->IsGoal()) {
            m_FoundGoal = best;
            return 1;
        }
        int nodes[12];
        int links[12];
        x_memset__FPvii(nodes, -1, sizeof(nodes));
        x_memset__FPvii(links, -1, sizeof(links));
        int count = GetConnectedNodes(best, nodes, links);
        for (int i = 0; i < count; ++i) {
            int next = nodes[i];
            int link = links[i];
            CNavNode* nextNode = NodeAt(next);
            if (CanPathfindThruLink(link, best, next)) {
                float cost = node->m_Cost + StepCost(node, nextNode);
                if (nextNode->IsClosed() || nextNode->IsOpen()) {
                    if (nextNode->m_Cost <= cost)
                        continue;
                }
                nextNode->m_Parent = best;
                nextNode->m_Cost = cost;
                nextNode->m_Estimate = GoalDistEstimate(nextNode);
                nextNode->m_Total = nextNode->m_Cost + nextNode->m_Estimate;
                if (nextNode->IsClosed())
                    RemoveNodeFromClosed(nextNode);
                if (!nextNode->IsOpen())
                    PushNodeOnOpen(nextNode);
            }
        }
        PushNodeOnClosed(node);
    }
    return 0;
}

float CNavData::GoalDistEstimate(CNavNode* node) {
    float closest = -1.0f;
    for (int i = 0; i < GoalTotal(); ++i) {
        CNavNode* goal = NodeAt(GoalAt(i));
        float distance = DistanceSquared(node->Position(), goal->Position());
        if (distance < closest || closest == -1.0f)
            closest = distance;
    }
    return closest * m_PFM_SQUARED__8CNavData;
}

int CNavData::CanPathfindThruLink(int index, int from, int to) {
    CNavLink* link = LinkAt(index);
    if (!link->IsNavigable())
        return 0;
    if (!link->IsTwoWay() && link->m_FromNode != from)
        return 0;
    if (link->IsObstructedType() && link->m_Blocked)
        return 0;
    if (link->IsNegotiated() && link->m_Actor)
        return static_cast<CActor*>(link->m_Actor)->CanFacilitateNavigationLink(m_Actor, link, from);
    return m_Actor->CanCrossNavigationLink(link, from);
}

void CNavData::FillPathfindList(int* list, int count) {
    int node = 0;
    int i;
    for (i = 0; i < count; ++i)
        list[i] = -1;
    int done = 0;
    if (m_FoundGoal != -1)
        node = m_FoundGoal;
    else if (m_ClosestNode != -1)
        node = m_ClosestNode;
    CNavNode* current = NodeAt(node);
    if (current->m_Parent == -1) {
        list[0] = node;
        return;
    }
    while (!done) {
        for (i = count - 1; i > 0; --i)
            list[i] = list[i - 1];
        list[0] = node;
        node = current->m_Parent;
        current = NodeAt(node);
        if (current->m_Parent == -1)
            done = 1;
    }
}

CNavData* CNavData::CreateByParsing(CTextFileParser& parser) {
    CNavData* data = _g_Game->CreateNavigationData();
    lbl_80309C16.Print(0, "Loading NavData...\n");
    int depth = parser.Depth();
    parser.GetNext();
    while (!parser.AtEnd() && parser.Depth() >= depth + 1) {
        if (parser.IsKey("NavNodes")) {
            parser.GetNext();
        } else if (parser.IsKey("NavNode")) {
            CNavNode* node = CNavNode::CreateByParsing(parser);
            if (node)
                data->AddNode(node);
        } else if (parser.IsKey("NavLinks")) {
            parser.GetNext();
        } else if (parser.IsKey("NavLink")) {
            CNavLink* link = CNavLink::CreateByParsing(parser);
            if (link)
                data->AddLink(link);
        } else {
            parser.UnknownProperty("NavData property");
            parser.GetNext();
        }
    }
    return data;
}

void CNavData::TestLinkObstruction(CNavLink* link, CLevel* level) const {
    int to = link->m_ToNode;
    vector3 start = NodeAt(link->m_FromNode)->Position();
    vector3 end = NodeAt(to)->Position();
    vector3 move = end - start;
    start.y += 0.75f;
    char collision[104];
    if (level->FindClosestBlockingCollisionFromSphere(*reinterpret_cast<CCollision*>(collision), 0, 4, start, move,
                                                      0.0f))
        link->m_Blocked = 1;
    else
        link->m_Blocked = 0;
}

inline vector3 operator/(const vector3& v, float divisor) { return v * (1.0f / divisor); }

inline float LengthSquared(const vector3& v) { return v.x * v.x + v.y * v.y + v.z * v.z; }

inline float OffsetSquared(const vector3& a, const vector3& b) {
    vector3 offset = a - b;
    return LengthSquared(offset);
}

void CNavData::SetupNegotiatedLink(CNavLink* link, CLevel* level) const {
    int to = link->m_ToNode;
    CActor* closestActor = 0;
    vector3 start = NodeAt(link->m_FromNode)->Position();
    vector3 end = NodeAt(to)->Position();
    vector3 center = (start + end) / 2.0f;
    float closest = -1.0f;
    for (ActorIterator it(level->m_actors->begin()); it.node; ++it) {
        CActor* actor = *it;
        if (actor->m_Collides && actor->HasPublicSetting(4)) {
            float distance = OffsetSquared(actor->m_Position, center);
            if (distance < closest || closest < 0.0f) {
                closestActor = actor;
                closest = distance;
            }
        }
    }
    if (closestActor)
        link->m_Actor.link(closestActor);
}

// This file's copy of a string from an inline function of the resource header. Nothing here uses it.
extern "C" const char lbl_80260D74[] = "Blocking on an async load for CRC=%x.\n";

// Retail emits the functions from here on after the static initializer. They are inline functions, and the pragmas make
// this file their home (normal globals in .text, not linkonce copies).
#pragma implementation
#pragma interface

inline CNavData::CNavData() { Init(); }

inline CNavData::~CNavData() {
    ClearNodesAndLinks();
    ClearGoalNodes();
}

inline void CNavData::Init() {
    ClearNodesAndLinks();
    ClearGoalNodes();
    m_FoundGoal = -1;
    m_TestTime = 0.0f;
    m_TestLink = -1;
}

inline void CNavData::Setup(CLevel* level) {
    for (int i = 0; i < GetLinkCount(); ++i) {
        CNavLink* link = GetLink(i);
        if (link->IsObstructedType())
            m_TestLinks.push_back(link);
        if (link->IsNegotiated())
            SetupNegotiatedLink(link, level);
    }
}

inline void CNavData::Update(float elapsed, CLevel* level) {
    m_TestTime += elapsed;
    if (m_TestTime > 2.0f) {
        m_TestTime = 0.0f;
        if (!m_TestLinks.empty())
            m_TestLink = 0;
    }
    if (m_TestLink != -1) {
        CNavLink* link = m_TestLinks[m_TestLink];
        if (link->m_Blocked)
            TestLinkObstruction(link, level);
        ++m_TestLink;
        if (m_TestLink == m_TestLinks.size())
            m_TestLink = -1;
    }
}

inline void CNavData::ClearNodesAndLinks() {
    int i = 0;
    int count = GetNodeCount();
    for (; i < count; ++i)
        delete GetNode(i);
    i = 0;
    count = GetLinkCount();
    for (; i < count; ++i)
        delete GetLink(i);
}

inline void CNavData::ClearGoalNodes() { clear__Q25x_std50vector_P8CNavNode_Q25x_std21allocator_P8CNavNode__Fv(&m_Goals); }

inline int CNavData::GetNodeCount() const { return NodeTotal(); }

inline int CNavData::GetLinkCount() const { return m_Links.size(); }

inline CNavNode* CNavData::GetNode(int index) const { return NodeAt(index); }

inline CNavLink* CNavData::GetLink(int index) const { return LinkAt(index); }

inline void CNavData::AddGoalNode(int node) {
    m_Goals.push_back(node);
    NodeAt(node)->SetGoal(1);
}

inline void CNavData::ClearPathfindData() {
    for (int i = 0; i < NodeTotal(); ++i)
        NodeAt(i)->ClearPathfindData();
    clear__Q25x_std50vector_P8CNavNode_Q25x_std21allocator_P8CNavNode__Fv(&m_Goals);
    m_FoundGoal = -1;
    m_ClosestEstimate = -1.0f;
    m_ClosestNode = -1;
}

inline void CNavData::PushNodeOnOpen(CNavNode* node) { node->m_State = 1; }

inline int CNavData::PopNodeFromOpen() {
    CNavNode* foundNode = 0;
    float lowest = -1.0f;
    int found = -1;
    for (int i = 0; i < NodeTotal(); ++i) {
        CNavNode* node = NodeAt(i);
        if (node->IsOpen()) {
            if (node->m_Total < lowest || lowest == -1.0f) {
                foundNode = node;
                found = i;
                lowest = node->m_Total;
            }
        }
    }
    if (foundNode)
        foundNode->m_State = 0;
    return found;
}

inline void CNavData::PushNodeOnClosed(CNavNode* node) { node->m_State = 2; }

inline void CNavData::RemoveNodeFromClosed(CNavNode* node) { node->m_State = 0; }

inline int CNavData::AnyNodesInOpen() {
    for (int i = 0; i < NodeTotal(); ++i) {
        if (NodeAt(i)->IsOpen())
            return 1;
    }
    return 0;
}

inline int CNavData::GetClosestNode(const vector3& position) const {
    float closest = 9999999.0f;
    int found = -1;
    for (int i = 0; i < NodeTotal(); ++i) {
        const vector3& other = NodeAt(i)->Position();
        float distance = DistanceSquared(position, other);
        if (distance < closest) {
            closest = distance;
            found = i;
        }
    }
    return found;
}

inline int CNavData::GetClosest2DNode(const vector3& position) const {
    float closest = 9999999.0f;
    int found = -1;
    for (int i = 0; i < NodeTotal(); ++i) {
        CNavNode* node = NodeAt(i);
        float distance = Square(position.x - node->Position().x) + Square(position.z - node->Position().z);
        if (distance < closest) {
            closest = distance;
            found = i;
        }
    }
    return found;
}
