#ifndef GAME_PATH_FOLLOWERS_HPP
#define GAME_PATH_FOLLOWERS_HPP
// The helper types come first. Their small functions are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "path_followers_helpers"

// Paths and the objects that move an actor along a path. Class names and most function names come from the PS2 build.
// Include camera_behaviors.hpp or camera.hpp first: the files have different forms of CActor.

inline void SetAllParts(vector3& v, float value) { v.x = v.y = v.z = value; }

class CPathNode {
public:
    const vector3& Position() const __asm__("Position__9CPathNodeCFv");

    char pad0[88];
    float m_arriveTime;       // 88
    float m_leaveTime;        // 92
    float m_returnArriveTime; // 96: on the way back
    float m_returnLeaveTime;  // 100
};

class CBasePath {
public:
    enum Type { kOnce = 1, kLoop, kThereAndBack };

    struct Nodes {
        int size() const { return m_last - m_first; }

        int m_allocator;
        CPathNode** m_first; // 4
        CPathNode** m_last;  // 8
    };

    int GetCount() const __asm__("GetCount__9CBasePathCFv");
    int GetType() const __asm__("GetType__9CBasePathCFv");
    CPathNode* GetPoint(int number) const __asm__("GetPoint__9CBasePathCFi");
    int IsReturning(float time) const __asm__("IsReturning__9CBasePathCFf");
    int ClosestNodeIndex(const vector3& position) const __asm__("ClosestNodeIndex__9CBasePathCFRC7vector3");
    void NormalizeByDistance() __asm__("NormalizeByDistance__9CBasePathFv");
    void Unitize() __asm__("Unitize__9CBasePathFv");
    vector3 UnitTangent(float time) const __asm__("UnitTangent__9CBasePathCFf");
    // Returns the last node before the time.
    int GetPosition(float time, vector3* position, quaternion* rotation, vector3* scale) const
        __asm__("GetSplinePosition__9CBasePathCFfP7vector3P10quaternionP7vector3");
    void GetNextPosition(float time, vector3* position, quaternion* rotation, vector3* scale) const
        __asm__("GetNextPosition__13CPathFollowerCFfP7vector3P10quaternionP7vector3");
    int LastIndex() const { return m_nodes.size() - 1; }

    char pad0[8];
    Nodes m_nodes;     // 8
    char pad20[4];
    float m_length;    // 24: in seconds
    int m_scales;      // 28
    int m_turns;       // 32
    char pad36[24];
    int m_isAbsolute;  // 60: the positions are in the level, not relative to the start
};

// PathFollower.cpp writes the method tables of the followers.
#pragma interface
class CPathFollower {
public:
    CPathFollower();
    virtual ~CPathFollower();                                                  // 1
    virtual void DoActions(int actions, int node);                             // 2
    virtual void Stop();                                                       // 3
    virtual void Pause();                                                      // 4
    virtual void ToggleStop();                                                 // 5
    virtual void ClearPath();                                                  // 6
    virtual void Resume();                                                     // 7
    virtual void Reverse();                                                    // 8
    virtual void SetDirection(int isForward);                                  // 9
    virtual void GoToNode(int node);                                           // 10
    virtual void SetDirectionTowardsNode(int node);                            // 11
    virtual int ParseProperty(CTextFileParser& parser);                        // 12
    virtual int ResetSoon() const;                                               // 13
    virtual void SetPath(CBasePath* path);                                     // 14
    virtual int SetPathByName(const char* name, const CLevel& level);          // 15
    virtual void SetTime(float time);                                          // 16
    virtual void SetStopNode(int node);                                        // 17
    virtual void SetResetSoon(int value);                                        // 18
    virtual void Reset();                                                      // 19
    virtual void Start(CActor& actor) = 0;                                     // 20
    virtual void Advance(float dt) = 0;                                        // 21
    virtual void AdvanceActor(CActor& actor, float dt, const vector3* offset) = 0; // 22
    virtual float CheckAdvanceTime(float dt);                                  // 23

    inline int ParseBaseProperty(CTextFileParser& parser);
    int NextNode() const;
    void GetSurroundingNodes(int& before, int& after) const;
    void AdvanceTime(float dt);
    float TimeUntilStoppedByTarget(float dt) const;

    int FirstNode() const;
    int LastNode() const;
    int IsStopped() const;
    int IsPaused() const;
    float TimeAfter(float dt) const;
    void NextPosition(float dt, vector3* position, quaternion* rotation, vector3* scale) const;

    CBasePath* m_path;            // 0
    float m_time;                 // 4
    int m_stopNode;               // 8: stops when it gets there
    int m_startNode;              // 12
    int m_node;                   // 16
    int m_leftNode;               // 20
    int m_nodeNow;                // 24: reached or left in this update, or -1
    int m_leftNodeNow;            // 28
    unsigned char m_isForward;    // 32
    unsigned char m_isStopped;    // 33
    unsigned char m_isPaused;     // 34
    unsigned char m_isAtEnd;      // 35
    unsigned char m_isAtStopNode; // 36
    unsigned char m_isJump;       // 37: sets the position of the actor, does not move it
    unsigned char m_isTimeSet;    // 38
    vector3 m_offset;             // 40
    // 52: table of virtual functions
};

// Moves the actor to the exact position of the path, or lets it slide along the path
class CPrecisePathFollower : public CPathFollower, public CGameClassAllocator {
public:
    CPrecisePathFollower();
    virtual ~CPrecisePathFollower();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ResetSoon() const;
    virtual void SetPath(CBasePath* path);
    virtual void SetTime(float time);
    virtual void SetResetSoon(int value);
    virtual void Start(CActor& actor);
    virtual void Advance(float dt);
    virtual void AdvanceActor(CActor& actor, float dt, const vector3* offset);

    void SetDefaults();
    int IsEmpty() const;
    static bool IsProperty(const CTextFileParser& parser);
    void AdvanceMovementAlongSlidingPath(CActor& actor, float dt, const vector3* offset);
    void AdvanceMovementAlongLiteralPath(CActor& actor, float dt, const vector3* offset);

    int m_resetSoon;          // 60
    int m_useCenter;        // 64: the closest node is the one next to the center of the actor
    int m_isHeightFree;     // 68
    int m_isSliding;        // 72
    float m_bounce;         // 76
    float m_release1Speed;  // 80: leaves the path at the start with this speed
    float m_release2Speed;  // 84: at the end
    float m_friction;       // 88
    float m_push;           // 92
    int m_doesWarpBack;     // 96
};

// Only used in place here: the name keeps the compiler from writing a separate copy. The separate copy of the game is at 0x802471E0.
#pragma interface "path_followers_helpers"
// Name INFERRED (not recovered): describes what the code does.
inline CPrecisePathFollower::~CPrecisePathFollower() {}
#pragma interface

// Small functions that are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "path_followers_inlines"
inline CPathFollower::CPathFollower() {
    m_time = 0.0f;
    m_path = 0;
    m_isForward = 1;
    m_stopNode = -1;
    m_isStopped = 0;
    m_isPaused = 0;
    m_startNode = -1;
    m_node = -1;
    m_leftNode = -1;
    m_isAtEnd = 0;
    SetAllParts(m_offset, 0.0f);
    m_isTimeSet = 0;
    m_isAtStopNode = 0;
    m_isJump = 0;
}
inline int CPathFollower::FirstNode() const {
    int node = -1;
    if (m_path)
        node = 0;
    return node;
}
inline int CPathFollower::LastNode() const { return m_path ? m_path->LastIndex() : -1; }
inline int CPathFollower::IsStopped() const { return m_isStopped; }
inline int CPathFollower::IsPaused() const { return m_isPaused; }
inline float CPathFollower::TimeAfter(float dt) const {
    float time = m_time;
    return !m_isForward ? time - dt : time + dt;
}
inline void CPathFollower::NextPosition(float dt, vector3* position, quaternion* rotation, vector3* scale) const {
    if (m_path) {
        m_path->GetNextPosition(TimeAfter(dt), position, rotation, scale);
        if (position) {
            const vector3& offset = m_offset;
            *position += offset;
        }
    }
}
#pragma interface

#endif
