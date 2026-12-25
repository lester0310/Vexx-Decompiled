// CActor: picking up, sounds and mode tables.
#include "game/actor.hpp"

extern "C" {
extern int SubsystemControl__13DebugSettings[];
int LoadSound__7CSoundsFRC10CSoundInfoii(CSounds*, const CSoundInfo&, int, int);
}

void CActor::fn_800D41E4() { HandleCause(26, 0, 0); }
void CActor::HandleRelease() { HandleCause(37, 0, 0); }

int CActor::CanBePickedUp(const CActor& other) const {
    return HasKind(kCanBePickedUp) && other.HasKind(kCanPickUp);
}
int CActor::CanPickUp(const CActor& other) const {
    return HasKind(kCanPickUp) && other.HasKind(kCanBePickedUp);
}

void CActor::PickUp(CActor& other) {
    other.HandleBeingPickedUp(*this);
    HandlePickUp(other);
}
void CActor::HandlePickUp(CActor& other) { HandleCause(34, &other, 0); }
void CActor::HandleBeingPickedUp(CActor& other) { HandleCause(33, &other, 0); }
void CActor::HandleNotBeingPickedUp(CActor& other) { HandleCause(30, &other, 0); }

int CActor::LoadSound(const CSoundInfo& sound, int option) {
    int result = 0;
    if (!SubsystemControl__13DebugSettings[1]) {
        if (!m_sounds.Get()) m_sounds.Set(new CSounds);
        result = LoadSound__7CSoundsFRC10CSoundInfoii(m_sounds.Get(), sound, option, 1);
    }
    return result;
}

void CActor::HandlePlayedSound(const CSoundInfo&, int, int count, int isEnabled) {
    if (isEnabled && count > 0) m_privateSettings |= 0x200000;
}

const CActorModeInfo* CActor::ModeTable() const {
    return m_typeInfo ? m_typeInfo->m_modeTable : 0;
}
const CActorModeInfoList* CActor::ModeHierarchy() const { return 0; }
