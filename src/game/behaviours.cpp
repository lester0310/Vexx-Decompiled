// Vexx (GJXP51) - CBehaviours: the behaviours of an actor
// Range: 0x801006BC - 0x801008C4 (520 bytes, 5 functions)
#include "game/behaviour.hpp"

struct Allocator {
    Allocator() {}
};

// x_std::vector of behaviours
class BehaviourList {
public:
    BehaviourList(const Allocator& allocator = Allocator()) __asm__("__ct__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FRCQ25x_std24allocator_P10CBehaviour_");
    ~BehaviourList();
    void push_back(CBehaviour* const& behaviour) __asm__("push_back__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FRCP10CBehaviour");
    CBehaviour** erase(CBehaviour** position) __asm__("fn_802467C8");
    void pop_back() __asm__("pop_back__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__Fv");
    bool empty() const { return !(m_last > m_first); }
    CBehaviour*& back() { return m_last[-1]; }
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
