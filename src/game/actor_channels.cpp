// Machine parts, outbound channels and their reverse driver links.
struct ChannelActor;
struct DriverRef { char data[12]; };
struct MachineConnection {
    char field0[208];
    DriverRef actor;
};
template<class T> struct ConnectionList {
    int allocator;
    T* begin;
    T* end;
    T* limit;
    const T& at(unsigned i) const { return begin[i]; }
    int size() const { return end - begin; }
    T* first() const { return begin; }
    T* last() const { return end; }
};
struct ActorChannels {
    char field0[16];
    ConnectionList<MachineConnection*> parts;
    ConnectionList<MachineConnection*> channels;
    ConnectionList<DriverRef> drivers;
};
struct ChannelActor {
    char field0[532];
    ActorChannels* connections;
    int hasConnections() const { return connections ? 1 : 0; }
};
extern "C" {
ChannelActor* __opP6CActor__Ct8safe_ptr1Z6CActor(DriverRef*);
ChannelActor* __cl__Ct8safe_ptr1Z6CActor(DriverRef*);
void* __nw__19CGameClassAllocatorUi(unsigned);
ActorChannels* __ct__24CActorChannelConnectionsFv(void*);
void __dt__24CActorChannelConnectionsFv(ActorChannels*, int);
void __dt__18CMachineConnectionFv(MachineConnection*, int);
void push_back__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FRCP18CMachineConnection(ConnectionList<MachineConnection*>*, MachineConnection* const&);
MachineConnection** eraseConnection(ConnectionList<MachineConnection*>*, MachineConnection**);
DriverRef* findDriver(DriverRef*, DriverRef*, const ChannelActor* const&);
DriverRef* eraseDriver(ConnectionList<DriverRef>*, DriverRef*);
int HasChannelConnectionThatDrives__6CActorCFPC6CActor(const ChannelActor*, const ChannelActor*);
void RemoveChannelDriver__6CActorFPC6CActor(ChannelActor*, const ChannelActor*);

int DrivenMachinePartCount__6CActorCFv(const ChannelActor* a) {
    int count;
    if (a->connections) count = a->connections->parts.size();
    else count = 0;
    return count;
}

ChannelActor* DrivenMachinePart__6CActorCFi(const ChannelActor* a, int index) {
    return __opP6CActor__Ct8safe_ptr1Z6CActor(&a->connections->parts.at(index)->actor);
}

void AddDrivenMachinePart__6CActorFP18CMachineConnection(ChannelActor* a, MachineConnection* part) {
    if (part) {
        if (!a->connections) {
            ActorChannels* list = __ct__24CActorChannelConnectionsFv(__nw__19CGameClassAllocatorUi(sizeof(ActorChannels)));
            if (a->connections) __dt__24CActorChannelConnectionsFv(a->connections, 3);
            a->connections = list;
        }
        push_back__Q25x_std72vector_P18CMachineConnection_Q25x_std32allocator_P18CMachineConnection__FRCP18CMachineConnection(&a->connections->parts, part);
    }
}

MachineConnection* FindMachineConnection__6CActorCFP6CActor(ChannelActor* a, const ChannelActor* target) {
    MachineConnection* result = 0;
    if (a->hasConnections()) {
        for (MachineConnection** it = a->connections->parts.first();
             !result && it != a->connections->parts.last(); ++it) {
            if (__opP6CActor__Ct8safe_ptr1Z6CActor(&(*it)->actor) == target) result = *it;
        }
    }
    return result;
}

int RemoveDrivenMachinePart__6CActorFP6CActor(ChannelActor* a, const ChannelActor* target) {
    int removed = 0;
    if (a->hasConnections()) {
        MachineConnection** it = a->connections->parts.first();
        while (it != a->connections->parts.last()) {
            if (__opP6CActor__Ct8safe_ptr1Z6CActor(&(*it)->actor) == target) {
                removed = 1;
                if (*it) __dt__18CMachineConnectionFv(*it, 3);
                it = eraseConnection(&a->connections->parts, it);
            } else {
                ++it;
            }
        }
    }
    return removed;
}

int ChannelConnectionCount__6CActorCFv(const ChannelActor* a) {
    int count;
    if (a->connections) count = a->connections->channels.size();
    else count = 0;
    return count;
}

MachineConnection* ChannelConnection__6CActorFi(ChannelActor* a, int index) {
    return a->connections->channels.at(index);
}

void RemoveChannelConnection__6CActorFi(ChannelActor* a, int index) {
    MachineConnection** it = a->connections->channels.first() + index;
    MachineConnection* connection = *it;
    ChannelActor* target = __opP6CActor__Ct8safe_ptr1Z6CActor(&connection->actor);
    eraseConnection(&a->connections->channels, it);
    if (connection) __dt__18CMachineConnectionFv(connection, 3);
    if (!HasChannelConnectionThatDrives__6CActorCFPC6CActor(a, target))
        RemoveChannelDriver__6CActorFPC6CActor(target, a);
}

int HasChannelConnectionThatDrives__6CActorCFPC6CActor(const ChannelActor* a, const ChannelActor* target) {
    int found = 0;
    if (target && a->hasConnections()) {
        for (MachineConnection** it = a->connections->channels.first();
             it != a->connections->channels.last() && !found; ++it)
            found = __opP6CActor__Ct8safe_ptr1Z6CActor(&(*it)->actor) == target;
    }
    return found;
}

int ChannelDriverCount__6CActorCFv(const ChannelActor* a) {
    int count;
    if (a->connections) count = a->connections->drivers.size();
    else count = 0;
    return count;
}

ChannelActor* ChannelDriver__6CActorCFi(ChannelActor* a, int index) {
    if (a->connections) return __cl__Ct8safe_ptr1Z6CActor(a->connections->drivers.begin + index);
    return 0;
}

void RemoveChannelDriver__6CActorFPC6CActor(ChannelActor* a, const ChannelActor* driver) {
    if (a->hasConnections() && driver) {
        DriverRef* it = findDriver(a->connections->drivers.first(), a->connections->drivers.last(), driver);
        if (it != a->connections->drivers.last()) eraseDriver(&a->connections->drivers, it);
    }
}
}
