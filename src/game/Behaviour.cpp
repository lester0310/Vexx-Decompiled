// Vexx (GJXP51) - CBehaviour: something that an actor does for some time, and CBehaviours: the behaviours of an actor
// Range: 0x80100604 - 0x801008C4 (704 bytes, 12 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x8026BAA8-0x8026BAAC, so the constant must stay a literal.
// The strings of x_debug.hpp at 0x8026BA60 belong to this file too, but are not in it: an unread constant of another file stands directly before them.
#pragma implementation "behaviour.hpp"
#include "game/behaviour.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026BA60[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026BA8C[] = "OS HALTED in DebugHalt()\n";
}

CBehaviour::CBehaviour(CActor* actor, int id) : m_id(id), m_actor(actor), m_isActive(0), m_hasEnded(0), m_time(0.0f) {}

CBehaviour::~CBehaviour() {}

void CBehaviour::Start() {
    if (!m_hasEnded)
        m_isActive = 1;
}

void CBehaviour::Stop() { m_isActive = 0; }

void CBehaviour::End() {
    m_isActive = 0;
    m_hasEnded = 1;
}

int CBehaviour::ParseProperty(CTextFileParser&) { return 0; }

void CBehaviour::Update(float dt) { m_time += dt; }

struct Allocator {
    Allocator() {}
};

// x_std::vector of behaviours
class BehaviourList {
public:
    BehaviourList(const Allocator& allocator = Allocator()) __asm__("__ct__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FRCQ25x_std24allocator_P10CBehaviour_");
    ~BehaviourList();
    void push_back(CBehaviour* const& behaviour) __asm__("push_back__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FRCP10CBehaviour");
    CBehaviour** erase(CBehaviour** position) __asm__("erase__Q25x_std56vector_P10CBehaviour_Q25x_std24allocator_P10CBehaviour__FPP10CBehaviour");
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
