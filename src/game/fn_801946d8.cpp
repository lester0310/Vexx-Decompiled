// Vexx (GJXP51)
#include "game/view.hpp"

extern "C" {
extern const vector3 m_ZeroVector__6CActor;
extern const float lbl_8027CD48;

void CalculateAirborneMovement__13CPlayerObjectFfi(void*, int);

void WaterBurstLeapAdvance__13CPlayerObjectFR6CActorf(char* self) {
    CalculateAirborneMovement__13CPlayerObjectFfi(self, 0);
    char* phys = *(char**)(self + 276);
    const vector3* vel = (phys != 0) ? (const vector3*)(phys + 28) : &m_ZeroVector__6CActor;
    if (vel->Y <= lbl_8027CD48) {
        char* vt = *(char**)(self + 0x260);
        short offset = *(short*)(vt + 0x260);
        void (*fn)(char*, int) = *(void (**)(char*, int))(vt + 0x264);
        fn(self + offset, 92);
    }
}
}
