// Vexx (GJXP51) - Span Area 1: fn_80195d9c
// Address: 0x80195D9C - 0x80195E14 (size 0x78)
// Symbol: BeginDangling__13CPlayerObjectFP6CActori (BeginDangling__13CPlayerObjectFP6CActori)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CDD8;
extern const float lbl_8027CDDC;

// In GCC 2.95.3 ARM/MIPS/PPC mangling, member functions of templates do not encode
// return types. A non-void return type (`short`, as documented in fn_80197484.cpp)
// informs dataflow/scheduler analysis that r3 is clobbered/set by the call,
// preventing an artificial output-dependence between earlier r3 parameter prep
// and later r3 uses, which reproduces the retail instruction schedule.
short link__t8safe_ptr1Z6CActorP6CActor(void*, void*);

}

void CPlayerObject::BeginDangling(CActor* linkedActor, int storedActor) {
    m_inhibitorBreakValue = lbl_8027CDD8;
    m_inhibitorDecayTime = lbl_8027CDD8;
    link__t8safe_ptr1Z6CActorP6CActor(&unknown2788, linkedActor);
    unknown2800 = storedActor;
    reinterpret_cast<int&>(m_pole) = 0;
    unknown2708 = lbl_8027CDDC;

    SetMode(0x36);
}
