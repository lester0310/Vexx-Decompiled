// CActor: machine parts, outbound channels and their reverse driver links.
#include "game/actor.hpp"

extern "C" {
void push_back__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FRCP18CMachineConnection(
    MachineConnections*, CMachineConnection* const&);
CMachineConnection** eraseConnection(MachineConnections*, CMachineConnection**);
ActorRef* findDriver(ActorRef*, ActorRef*, const CActor* const&);
ActorRef* eraseDriver(VectorOf<ActorRef>*, ActorRef*);
}

int CActor::DrivenMachinePartCount() const {
    int count;
    if (m_connections.Get()) count = m_connections->m_drivenParts.Size();
    else count = 0;
    return count;
}

CActor* CActor::DrivenMachinePart(int index) const {
    return m_connections->m_drivenParts.At(index)->m_actor.Get();
}

void CActor::AddDrivenMachinePart(CMachineConnection* part) {
    if (part) {
        if (!m_connections.Get()) m_connections.Set(new CActorChannelConnections);
        push_back__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FRCP18CMachineConnection(
            &m_connections->m_drivenParts, part);
    }
}

CMachineConnection* CActor::FindMachineConnection(CActor* actor) const {
    CMachineConnection* result = 0;
    if (m_connections.IsSet()) {
        for (CMachineConnection** it = m_connections->m_drivenParts.First();
             !result && it != m_connections->m_drivenParts.Last(); ++it) {
            if ((*it)->m_actor.Get() == actor) result = *it;
        }
    }
    return result;
}

int CActor::RemoveDrivenMachinePart(CActor* actor) {
    int isRemoved = 0;
    if (m_connections.IsSet()) {
        CMachineConnection** it = m_connections->m_drivenParts.First();
        while (it != m_connections->m_drivenParts.Last()) {
            if ((*it)->m_actor.Get() == actor) {
                isRemoved = 1;
                delete *it;
                it = eraseConnection(&m_connections->m_drivenParts, it);
            } else {
                ++it;
            }
        }
    }
    return isRemoved;
}

int CActor::ChannelConnectionCount() const {
    int count;
    if (m_connections.Get()) count = m_connections->m_channels.Size();
    else count = 0;
    return count;
}

CMachineConnection* CActor::ChannelConnection(int index) {
    return m_connections->m_channels.At(index);
}

void CActor::RemoveChannelConnection(int index) {
    CMachineConnection** it = m_connections->m_channels.First() + index;
    CMachineConnection* connection = *it;
    CActor* target = connection->m_actor.Get();
    eraseConnection(&m_connections->m_channels, it);
    delete connection;
    if (!HasChannelConnectionThatDrives(target)) target->RemoveChannelDriver(this);
}

int CActor::HasChannelConnectionThatDrives(const CActor* actor) const {
    int isFound = 0;
    if (actor && m_connections.IsSet()) {
        for (CMachineConnection** it = m_connections->m_channels.First();
             it != m_connections->m_channels.Last() && !isFound; ++it)
            isFound = (*it)->m_actor.Get() == actor;
    }
    return isFound;
}

int CActor::ChannelDriverCount() const {
    int count;
    if (m_connections.Get()) count = m_connections->m_channelDrivers.Size();
    else count = 0;
    return count;
}

CActor* CActor::ChannelDriver(int index) const {
    if (m_connections.Get()) return m_connections->m_channelDrivers.m_first[index]();
    return 0;
}

void CActor::RemoveChannelDriver(const CActor* driver) {
    if (m_connections.IsSet() && driver) {
        ActorRef* it = findDriver(m_connections->m_channelDrivers.First(), m_connections->m_channelDrivers.Last(), driver);
        if (it != m_connections->m_channelDrivers.Last()) eraseDriver(&m_connections->m_channelDrivers, it);
    }
}
