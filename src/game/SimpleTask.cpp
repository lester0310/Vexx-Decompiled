// Vexx (GJXP51) - CSimpleTask: something that a level does over some time
// INFERRED: the file name, from the class.
// Range: 0x8021914C - 0x8021922C
#include "game/collision_test_task.hpp"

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
CSimpleTask::CSimpleTask(const void* identifier) : m_identifier(identifier) {
    m_time = 0.0f;
    unknown8 = 0.0f;
    m_hasEnded = 0;
}

// 0x8021917C
CSimpleTask::~CSimpleTask() {}

// 0x802191B0
void CSimpleTask::Begin() {}

// 0x802191B4
void CSimpleTask::End() { m_hasEnded = 1; }

// 0x802191C0
void CSimpleTask::Restart() {
    m_hasEnded = 0;
    m_time = 0.0f;
    unknown8 = 0.0f;
}

// 0x802191DC
void CSimpleTask::Update(float elapsed) { m_time += elapsed; }

extern "C" {
// 0x802191EC
void set_print_function__16x_std_statisticsFPFPCc_v() { set_print_function__13x_std_privateFPFPCc_v(); }

// 0x8021920C
void print_function__16x_std_statisticsFv() { print_function__13x_std_privateFv(); }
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
