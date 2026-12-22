// Vexx (GJXP51) - Dolphin SDK: debugger interface
// Range: 0x8002092C - 0x80020A18
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

struct DebugInterface {
    u32 present;                        // 0
    u32 exceptionMask;                  // 4
    void* destination;                  // 8
    void* returnAddress;                // 12
};

extern "C" {
extern DebugInterface* lbl_80320358;
extern int lbl_8032035C;
void fn_8002099C();

// 0x8002092C
void fn_8002092C() {
    lbl_80320358 = (DebugInterface*)0x80000040;
    lbl_80320358->destination = (void*)((u32)fn_8002099C - 0x80000000);
    lbl_8032035C = 1;
}

// 0x80020954: shows the context of an exception
void fn_80020954() {
    u32* address = (u32*)0x000000C0; // address translation is off here
    Context* context;
    context = (Context*)(*address + 0x80000000);
    fn_800325F4("DBExceptionDestination\n");
    fn_80032280(context);
    fn_8001A2A0();
}

// ASM EXCEPTION (docs/asm-exceptions.md): turns address translation on in MSR
asm void fn_8002099C() {
    nofralloc
    mfmsr r3
    ori r3, r3, 0x30
    mtmsr r3
    b fn_80020954
}

// 0x800209AC
int fn_800209AC(u8 exception) { return (int)(lbl_80320358->exceptionMask & (1 << exception)); }

// 0x800209C8: debug output, empty in the released library
void fn_800209C8(const char*, ...) {}
}
