// Behaviour setup and passenger notifications.
struct CarrierActor;
struct CarrierSpecialties {
    char field0[68];
    void* behaviour;
    void* platform;
    void* getBehaviour() { return behaviour; }
    void* getPlatform() { return platform; }
};
struct CarrierAssociates {
    int field0;
    char carrier[12];
    char field10[16];
    CarrierActor* first;
    CarrierActor* passenger() { return first; }
};
struct PassengerMethod {
    short offset, reserved;
    void (*invoke)(void*, CarrierActor*);
};
struct CarrierMethods {
    char field0[104];
    short eventOffset, reserved;
    void (*event)(void*, int, CarrierActor*, void*);
    char field70[72];
    PassengerMethod embark, disembark;
};
struct CarrierActor {
    char field0[46];
    unsigned char active;
    char field2F[17];
    unsigned flags;
    char field44[452];
    CarrierAssociates* associates;
    CarrierSpecialties* specialties;
    char field210[80];
    CarrierMethods* methods;
    int noSpecialties() { return specialties == 0; }
    int noAssociates() { return associates == 0; }
    void* behaviour() {
        if (!noSpecialties())
            return specialties->getBehaviour();
        return 0;
    }
    void* platform() {
        if (!noSpecialties())
            return specialties->getPlatform();
        return 0;
    }
    CarrierActor* passenger() {
        if (!noAssociates())
            return associates->passenger();
        return 0;
    }
};
struct BehaviourMethods {
    char field0[16];
    short offset, reserved;
    void (*start)(void*);
};
struct ActorBehaviour {
    char field0[8];
    CarrierActor* owner;
    char fieldC[12];
    BehaviourMethods* methods;
};

extern "C" {
void Hold__9CCountersFi(void*);
void Release__9CCountersFi(void*);
void HoldCounter__6CActorFi(CarrierActor* a) {
    int missing = a->noSpecialties();
    void* component = missing ? 0 : a->specialties->getBehaviour();
    if (component) Hold__9CCountersFi(a->behaviour());
}
void ReleaseCounter__6CActorFi(CarrierActor* a) {
    int missing = a->noSpecialties();
    void* component = missing ? 0 : a->specialties->getBehaviour();
    if (component) Release__9CCountersFi(a->behaviour());
}

void* SetBehaviours__6CActorFv(CarrierActor*);
void addBehaviour(void*, ActorBehaviour*);
ActorBehaviour* AddBehaviour__6CActorFP10CBehaviouri(CarrierActor* a, ActorBehaviour* b, int start) {
    if (!b->owner) b->owner = a;
    addBehaviour(SetBehaviours__6CActorFv(a), b);
    if (start) b->methods->start(reinterpret_cast<char*>(b) + b->methods->offset);
    return b;
}

CarrierActor* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
CarrierActor* __rf__17safe_ptrCFv(void*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, CarrierActor*);
void AddAssociates__6CActor(CarrierActor*);
void AddPassenger__6CActorFP6CActor(CarrierActor*, CarrierActor*);
void RemovePassenger__6CActorFP6CActor(CarrierActor*, CarrierActor*);

void SetCarrier__6CActorFP6CActor(CarrierActor* a, CarrierActor* next) {
    CarrierActor* old = a->associates ? __opP6CActor__Ct8safe_ptr1Z6CActor(a->associates->carrier) : 0;
    if (old != next) {
        if (!a->associates) AddAssociates__6CActor(a);
        if (old) {
            link__t8safe_ptr1Z6CActorP6CActor(a->associates->carrier, 0);
            RemovePassenger__6CActorFP6CActor(old, a);
        }
        link__t8safe_ptr1Z6CActorP6CActor(a->associates->carrier, next);
        if (next) AddPassenger__6CActorFP6CActor(__rf__17safe_ptrCFv(a->associates->carrier), a);
    }
}

void RemoveAllPassengers__6CActorFv(CarrierActor* a) {
    for (;;) {
        int missing = a->noAssociates();
        CarrierActor* first = missing ? 0 : a->associates->passenger();
        if (!first) break;
        RemovePassenger__6CActorFP6CActor(a, a->passenger());
    }
}
int CheckForSpecialCarrier__6CActorCFv() { return 0; }

void HandleCarrierChange__6CActorFP6CActorP6CActor(CarrierActor* a, CarrierActor* old, CarrierActor* next) {
    if (old != next) {
        if (old) old->methods->disembark.invoke(reinterpret_cast<char*>(old) + old->methods->disembark.offset, a);
        if (next && (next->flags & 1024))
            next->methods->embark.invoke(reinterpret_cast<char*>(next) + next->methods->embark.offset, a);
    }
}

void HandlePassengerEmbarks__18CPlatformBehaviourFR6CActorP6CActor(void*, CarrierActor*, CarrierActor*);
void HandlePassengerEmbarks__6CActorFP6CActor(CarrierActor* a, CarrierActor* passenger) {
    if (a->active) {
        a->methods->event(reinterpret_cast<char*>(a) + a->methods->eventOffset, 10, passenger, 0);
        int missing = a->noSpecialties();
        void* component = missing ? 0 : a->specialties->getPlatform();
        if (component) HandlePassengerEmbarks__18CPlatformBehaviourFR6CActorP6CActor(a->platform(), a, passenger);
    }
}

void HandlePassengerDisembarks__18CPlatformBehaviourFR6CActorP6CActor(void*, CarrierActor*, CarrierActor*);
void HandlePassengerDisembarks__6CActorFP6CActor(CarrierActor* a, CarrierActor* passenger) {
    if (a->active) {
        a->methods->event(reinterpret_cast<char*>(a) + a->methods->eventOffset, 9, passenger, 0);
        int missing = a->noSpecialties();
        void* component = missing ? 0 : a->specialties->getPlatform();
        if (component) HandlePassengerDisembarks__18CPlatformBehaviourFR6CActorP6CActor(a->platform(), a, passenger);
    }
}
}
