// Vexx (GJXP51) - CCounters: counters that can be held
// INFERRED: the file name, from the class.
// Range: 0x80101EA0 - 0x80102078 (472 bytes, 4 functions)
//
// Counters are numbered from 1; number 0 stands for all of them.
#include "game/actor_parts.hpp"

struct Allocator {
    Allocator() {}
};

struct CCounter {
    int m_isHeld;
    int m_count;
};

// x_std::vector of counters
class CounterList {
public:
    CounterList(const Allocator& allocator = Allocator()) __asm__("__ct__Q25x_std72vector_Q29CCounters8CCounter_Q25x_std32allocator_Q29CCounters8CCounter__FRCQ25x_std32allocator_Q29CCounters8CCounter_");
    void resize(unsigned int count, CCounter value) __asm__("resize__Q25x_std72vector_Q29CCounters8CCounter_Q25x_std32allocator_Q29CCounters8CCounter__FUiQ29CCounters8CCounter");
    int size() const { return m_last - m_first; }
    CCounter& operator[](int index) { return m_first[index]; }

private:
    Allocator m_allocator;
    CCounter* m_first;
    CCounter* m_last;
    CCounter* m_capacity;
};

class CCounters : public CGameClassAllocator {
public:
    CCounters(int count);
    void Reset(int number);
    void Hold(int number);
    void Release(int number);

private:
    CounterList m_counters; // 4
};

CCounters::CCounters(int count) {
    m_counters.resize(count, CCounter());
    Reset(0);
}

void CCounters::Reset(int number) {
    if (number == 0) {
        for (int i = 1; i <= m_counters.size(); ++i) {
            m_counters[i - 1].m_count = 0;
            m_counters[i - 1].m_isHeld = 0;
        }
    } else {
        m_counters[number - 1].m_count = 0;
        m_counters[number - 1].m_isHeld = 0;
    }
}

void CCounters::Hold(int number) {
    if (number == 0) {
        for (int i = 1; i <= m_counters.size(); ++i)
            m_counters[i - 1].m_isHeld = 1;
    } else {
        m_counters[number - 1].m_isHeld = 1;
    }
}

void CCounters::Release(int number) {
    if (number == 0) {
        for (int i = 1; i <= m_counters.size(); ++i)
            m_counters[i - 1].m_isHeld = 0;
    } else {
        m_counters[number - 1].m_isHeld = 0;
    }
}
