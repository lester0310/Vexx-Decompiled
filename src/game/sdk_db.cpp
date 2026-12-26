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
// Stack for the debugger and its first free place. Nothing in the game uses them: the linker removed the function that did.
u8 lbl_80301140[4096];
u8* lbl_8031FE70 = &lbl_80301140[sizeof lbl_80301140 - 8];

DebugInterface* lbl_80320358;
int lbl_8032035C;
void __DBExceptionDestination();

// 0x8002092C
// Name from the official library, identified by use; not in the PS2 symbols.
void DBInit() {
    lbl_80320358 = (DebugInterface*)0x80000040;
    lbl_80320358->destination = (void*)((u32)__DBExceptionDestination - 0x80000000);
    lbl_8032035C = 1;
}

// 0x80020954: shows the context of an exception
// Name from the official library, identified by use; not in the PS2 symbols.
void __DBExceptionDestinationAux() {
    u32* address = (u32*)0x000000C0; // address translation is off here
    Context* context;
    context = (Context*)(*address + 0x80000000);
    OSReport("DBExceptionDestination\n");
    OSDumpContext(context);
    PPCHalt();
}

// ASM EXCEPTION (docs/asm-exceptions.md): turns address translation on in MSR
// Name from the official library, identified by use; not in the PS2 symbols.
asm void __DBExceptionDestination() {
    nofralloc
    mfmsr r3
    ori r3, r3, 0x30
    mtmsr r3
    b __DBExceptionDestinationAux
}

// 0x800209AC
// Name from the official library, identified by use; not in the PS2 symbols.
int __DBIsExceptionMarked(u8 exception) { return (int)(lbl_80320358->exceptionMask & (1 << exception)); }

// 0x800209C8: debug output, empty in the released library
// Name from the official library, identified by use; not in the PS2 symbols.
void DBPrintf(const char*, ...) {}
}
