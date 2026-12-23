// Vexx (GJXP51) - CBehaviours: the behaviours of an actor
// Range: 0x801006BC - 0x801008C4 (520 bytes, 5 functions)
#include "game/behaviour.hpp"

struct Allocator {
    Allocator() {}
};

// x_std::vector of behaviours
class BehaviourList {
public:
    BehaviourList(const Allocator& allocator = Allocator()) __asm__("fn_80246730");
    ~BehaviourList();
    void push_back(CBehaviour* const& behaviour) __asm__("fn_80246758");
    CBehaviour** erase(CBehaviour** position) __asm__("fn_802467C8");
    void pop_back() __asm__("fn_8024685C");
    bool empty() const { return !(m_last > m_first); }
    CBehaviour*& back() { return m_last[-1]; }
    struct iterator {
        CBehaviour** m_position;
        iterator() {}
        iterator(const iterator& other) : m_position(other.m_position) {}
    };
    CBehaviour** begin() { return m_first; }
    CBehaviour** end() { return m_last; }

private:
    Allocator m_allocator;
    CBehaviour** m_first;
    CBehaviour** m_last;
    CBehaviour** m_capacity;
};

class CBehaviours : public CGameClassAllocator {
public:
    CBehaviours();
    ~CBehaviours();
    void Add(CBehaviour* behaviour);
    void Clear();
    void Update(float dt);

private:
    BehaviourList m_behaviours; // 4
};

CBehaviours::CBehaviours() {}

CBehaviours::~CBehaviours() { Clear(); }

void CBehaviours::Add(CBehaviour* behaviour) {
    if (behaviour)
        m_behaviours.push_back(behaviour);
}

void CBehaviours::Clear() {
    while (!m_behaviours.empty()) {
        delete m_behaviours.back();
        m_behaviours.pop_back();
    }
}

void CBehaviours::Update(float dt) {
    // Retail keeps room on the stack for one more object that nothing uses; an iterator is a guess.
    BehaviourList::iterator unused;
    CBehaviour** position = m_behaviours.begin();
    while (position != m_behaviours.end()) {
        CBehaviour* behaviour = *position;
        if (behaviour->m_hasEnded) {
            position = m_behaviours.erase(position);
            delete behaviour;
        } else {
            if (behaviour->m_isActive)
                behaviour->Update(dt);
            ++position;
        }
    }
}
