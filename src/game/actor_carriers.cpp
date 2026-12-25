// CActor: counters, behaviours, and the passengers that an actor carries.
#include "game/actor.hpp"

class CBehaviour {
public:
    char unknown0[8];
    CActor* m_owner;  // 8
    char unknown12[12];
    // 24: table of virtual functions
    virtual void Slot1();
    virtual void Start();  // 2. INFERRED: the name
};

extern "C" void addBehaviour(CBehaviours*, CBehaviour*);

static inline CCounters* CountersOf(CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->Counters();
    return 0;
}
static inline CPlatformBehaviour* PlatformOf(CActor* actor) {
    if (!actor->m_specialties.IsNull()) return actor->m_specialties->Platform();
    return 0;
}
static inline CActor* FirstPassengerOf(CActor* actor) {
    if (!actor->m_associates.IsNull()) return actor->m_associates->FirstPassenger();
    return 0;
}

void CActor::HoldCounter(int counter) {
    int isMissing = m_specialties.IsNull();
    CCounters* counters = isMissing ? 0 : m_specialties->Counters();
    if (counters) CountersOf(this)->Hold(counter);
}

void CActor::ReleaseCounter(int counter) {
    int isMissing = m_specialties.IsNull();
    CCounters* counters = isMissing ? 0 : m_specialties->Counters();
    if (counters) CountersOf(this)->Release(counter);
}

CBehaviour* CActor::AddBehaviour(CBehaviour* behaviour, int starts) {
    if (!behaviour->m_owner) behaviour->m_owner = this;
    addBehaviour(SetBehaviours(), behaviour);
    if (starts) behaviour->Start();
    return behaviour;
}

void CActor::SetCarrier(CActor* carrier) {
    CActor* old = m_associates.Get() ? m_associates->m_carrier.Get() : 0;
    if (old != carrier) {
        if (!m_associates.Get()) AddAssociates();
        if (old) {
            m_associates->m_carrier.Link(0);
            old->RemovePassenger(this);
        }
        m_associates->m_carrier.Link(carrier);
        if (carrier) m_associates->m_carrier->AddPassenger(this);
    }
}

void CActor::RemoveAllPassengers() {
    for (;;) {
        int isMissing = m_associates.IsNull();
        CActor* first = isMissing ? 0 : m_associates->FirstPassenger();
        if (!first) break;
        RemovePassenger(FirstPassengerOf(this));
    }
}

CActor* CActor::CheckForSpecialCarrier() const { return 0; }

void CActor::HandleCarrierChange(CActor* from, CActor* to) {
    if (from != to) {
        if (from) from->HandlePassengerDisembarks(this);
        if (to && (to->m_settings & kCarriesPassengers)) to->HandlePassengerEmbarks(this);
    }
}

void CActor::HandlePassengerEmbarks(CActor* passenger) {
    if (m_isActive) {
        HandleCause(10, passenger, 0);
        int isMissing = m_specialties.IsNull();
        CPlatformBehaviour* platform = isMissing ? 0 : m_specialties->Platform();
        if (platform) PlatformOf(this)->HandlePassengerEmbarks(*this, passenger);
    }
}

void CActor::HandlePassengerDisembarks(CActor* passenger) {
    if (m_isActive) {
        HandleCause(9, passenger, 0);
        int isMissing = m_specialties.IsNull();
        CPlatformBehaviour* platform = isMissing ? 0 : m_specialties->Platform();
        if (platform) PlatformOf(this)->HandlePassengerDisembarks(*this, passenger);
    }
}
