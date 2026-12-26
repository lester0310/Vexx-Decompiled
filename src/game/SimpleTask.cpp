// Vexx (GJXP51) - base class of the timed collision tests
// INFERRED: the file name, from the class.
// Range: 0x8021914C - 0x8021922C
#include "game/effect_timer.hpp"

extern "C" {
void set_print_function__13x_std_privateFPFPCc_v();
void print_function__13x_std_privateFv();
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8028AF48[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028AF74[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8028AF90 = 0.0f;
extern const float lbl_8028AF94 = 0.0f;
}

// 0x8021914C
Timer::Timer(int owner_) : owner(owner_) {
    value = 0.0f;
    rate = 0.0f;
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
    value = 0.0f;
    rate = 0.0f;
}

// 0x802191DC
void Timer::Advance(float elapsed) { value += elapsed; }

extern "C" {
// 0x802191EC
void fn_802191EC() { set_print_function__13x_std_privateFPFPCc_v(); }

// 0x8021920C
void fn_8021920C() { print_function__13x_std_privateFv(); }
}

// No code of the game reads these
extern "C" {
extern const char lbl_8028AFA0[] = "../x_files/x_debug.hpp";
extern const char lbl_8028AFB8[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028AFD4[] = "-- x_std::allocator<> --";
extern const char lbl_8028AFF0[] = "calls: %lia(),%lid(),%lix_a(),%lix_d() c";
extern const char lbl_8028B01C[] = "sizes: %lia(),%lid(),%lix_a(),%lix_d() b";
extern const char lbl_8028B048[] = "net calls: %lia-%lid=%li c";
extern const char lbl_8028B064[] = "net size: %lia-%lid=%li b";
extern const char lbl_8028B080[] = "-- all allocators --";
extern const char lbl_8028B098[] = "fast: %lic in reserve: %li b";
extern const char lbl_8028B0B8[] = "string all/deall: %lic/%lic %lib/%lib";
extern const char lbl_8028B0E0[] = "string net : %lic %lib";
}
