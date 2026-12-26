// Vexx (GJXP51) - the constructor of CCreatureRespawner. The other functions of the class are in Attachment.cpp
// Range: 0x801E4414 - 0x801E4518.
#include "game/creature_helper_types.hpp"

extern "C" {
void __ct__6CActorFv_800BA1C4(CActor*);

// The method tables
extern const void* const lbl_802CE608[];  // CCreatureRespawner

extern const float lbl_80286938;
extern const float lbl_8028693C;
}

// 0x801E4414: CCreatureRespawner::CCreatureRespawner
extern "C" CCreatureRespawner* __18CCreatureRespawnerPvf(CCreatureRespawner* self, CActor* subject, float delay) {
    __ct__6CActorFv_800BA1C4(self);
    SetMethodTable(self, lbl_802CE608);
    self->m_subject = subject;
    if (delay <= lbl_80286938) {
        self->m_delay = lbl_8028693C;
    } else {
        self->m_delay = delay;
    }
    self->AddPublicSetting(kAlwaysUpdates);
    self->SetPosition(PositionOf(subject));
    return self;
}

// 0x801E44A4: the destructor
extern "C" void fn_801E44A4(CCreatureRespawner* self, int flags) {
    SetMethodTable(self, lbl_802CE608);
    delete self->m_subject;
    self->m_subject = 0;
    __dt__6CActorFv(self, flags);
}
