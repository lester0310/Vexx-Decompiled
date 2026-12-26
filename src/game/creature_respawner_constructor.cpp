// Vexx (GJXP51) - the constructor of CCreatureRespawner. The other functions of the class are in Attachment.cpp
// Range: 0x801E4414 - 0x801E4518.
#include "game/creature_helper_types.hpp"

extern "C" {
void __ct__6CActorFv_800BA1C4(CActor*);

// The method tables
extern const void* const lbl_802CE608[];  // CCreatureRespawner
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80286910[] = "Blocking on an async load for CRC=%x.\n";
}

// 0x801E4414: CCreatureRespawner::CCreatureRespawner
extern "C" CCreatureRespawner* __18CCreatureRespawnerPvf(CCreatureRespawner* self, CActor* subject, float delay) {
    __ct__6CActorFv_800BA1C4(self);
    SetMethodTable(self, lbl_802CE608);
    self->m_subject = subject;
    if (delay <= 0.0f) {
        self->m_delay = 40.0f;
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

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80286940[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028696C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80286988[] = "Filename not saved in release builds.";
}
