// Vexx (GJXP51) - CActorChannelConnections: the actors and machine parts that follow the channels of an actor
// Range: 0x800FE04C - 0x800FE158 (268 bytes, 2 functions)
#include "game/actor_parts.hpp"
#include "game/safe_ptr.hpp"

class CMachineConnection : public CGameClassAllocator {
public:
    ~CMachineConnection();
};

struct Allocator {
    Allocator() {}
};

// x_std::vector of machine connections
class ConnectionList {
public:
    ConnectionList(const Allocator& allocator = Allocator()) __asm__("fn_8024640C");
    ~ConnectionList();
    void pop_back();
    bool empty() const { return !(m_last > m_first); }
    CMachineConnection*& back() { return m_last[-1]; }

private:
    Allocator m_allocator;
    CMachineConnection** m_first;
    CMachineConnection** m_last;
    CMachineConnection** m_capacity;
};

// x_std::vector of actors
class ActorList {
public:
    ActorList(const Allocator& allocator = Allocator()) __asm__("fn_80244524");
    ~ActorList();

private:
    int words[4];
};

class CActorChannelConnections : public CGameClassAllocator {
public:
    CActorChannelConnections();
    ~CActorChannelConnections();

private:
    safe_ptr<CActor> m_source;     // 4
    ConnectionList m_connections;  // 16: owned
    ConnectionList m_others;       // 32: not owned
    ActorList m_actors;            // 48
};

CActorChannelConnections::CActorChannelConnections() {}

CActorChannelConnections::~CActorChannelConnections() {
    while (!m_connections.empty()) {
        delete m_connections.back();
        m_connections.pop_back();
    }
}
