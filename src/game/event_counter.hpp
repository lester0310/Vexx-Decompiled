#ifndef GAME_EVENT_COUNTER_HPP
#define GAME_EVENT_COUNTER_HPP
// CEventCounter: counts how often something happens in a frame, for the debug screens. Class and method names are from the PS2 build; member names
// are descriptive.
class CEventCounter {
public:
    CEventCounter(const char* name, CEventCounter* parent);
    ~CEventCounter();
    void Reset();
    static void RemoveFromGlobalList(CEventCounter* counter);

    static CEventCounter* m_GlobalList;

    int m_isShown;            // 0. INFERRED
    const char* m_name;       // 4
    CEventCounter* m_parent;  // 8
    int unknown12;
    int unknown16;
    CEventCounter* m_next;    // 20: in m_GlobalList
    int m_count;              // 24: Reset
    int m_total;              // 28: Reset. INFERRED
    int m_lowest;             // 32: Reset; -1 before the first frame. INFERRED
    int m_highest;            // 36: Reset. INFERRED
};

#endif
