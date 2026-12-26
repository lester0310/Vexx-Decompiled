// Vexx (GJXP51) - base class of the timed collision tests
// INFERRED: the file name, from the class.
// Range: 0x8021914C - 0x8021922C
#include "game/effect_timer.hpp"

extern "C" {
void set_print_function__13x_std_privateFPFPCc_v();
void print_function__13x_std_privateFv();
extern const float lbl_8028AF98, lbl_8028AF9C;
}

// 0x8021914C
Timer::Timer(int owner_) : owner(owner_) {
    value = lbl_8028AF98;
    rate = lbl_8028AF98;
    stopped = 0;
}

// 0x8021917C
Timer::~Timer() {}

// 0x802191B0
void Timer::Unknown2() {}

// 0x802191B4
void Timer::Stop() { stopped = 1; }

// 0x802191C0
void Timer::Reset() {
    stopped = 0;
    value = lbl_8028AF9C;
    rate = lbl_8028AF9C;
}

// 0x802191DC
void Timer::Advance(float elapsed) { value += elapsed; }

extern "C" {
// 0x802191EC
void fn_802191EC() { set_print_function__13x_std_privateFPFPCc_v(); }

// 0x8021920C
void fn_8021920C() { print_function__13x_std_privateFv(); }
}
