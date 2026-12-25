// Vexx (GJXP51) - Dolphin OS: reboot
// Range: 0x80035694 - 0x800358A0
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off

struct CommandBlock {
    CommandBlock* next;
    CommandBlock* previous;
    u32 command;
    s32 state;
    u32 offset;
    u32 length;
    void* address;
    u32 currentTransfer;
    u32 transferred;
    void* diskId;
    void (*callback)(s32, CommandBlock*);
    void* userData;
};
struct Header {
    char date[16];
    void* entry;
    u32 size;
    u32 rebootSize;
    u32 reserved;
};
Header lbl_803034A0;
extern void* lbl_80320570;
extern void* lbl_80320574;
extern volatile int lbl_80320578;
extern u32 resetCode : 0x817FFFFC;
extern u32 bootMenu : 0x817FFFF8;
extern void* regionStart : 0x812FDFF0;
extern void* regionEnd : 0x812FDFEC;
void DVDInit(); int DVDSetAutoInvalidation(int); void __DVDPrepareResetAsync(void (*)()); int DVDCheckDisk();
int DVDReadAbsAsyncForBS(CommandBlock*, void*, s32, s32, void (*)(s32, CommandBlock*));

// 0x80035694: jumps to the loaded program
// Name from the official library, identified by use; not in the PS2 symbols.
void Run_80035694(register void* start) {
    OSDisableInterrupts();
    ICFlashInvalidate();
    // ASM EXCEPTION (docs/asm-exceptions.md): synchronizes, then returns into the program
    asm {
        sync
        isync
        mtlr start
        blr
    }
}

// 0x800356D4: disc callback
// Name from the official library, identified by use; not in the PS2 symbols.
void Callback_800356D4() { lbl_80320578 = 1; }

// 0x800356E0: loads the reboot program from the disc and starts it
// Name from the official library, identified by use; not in the PS2 symbols.
void __OSReboot(u32, int) {
    Context context;
    CommandBlock header;
    CommandBlock code;
    u32 size;
    s32 offset;
    OSDisableInterrupts();
    resetCode = 0;
    bootMenu = 0;
    rebootFlag = 1;
    regionStart = lbl_80320570;
    regionEnd = lbl_80320574;
    OSClearContext(&context);
    OSSetCurrentContext(&context);
    DVDInit();
    DVDSetAutoInvalidation(1);
    __DVDPrepareResetAsync(Callback_800356D4);
    if (!DVDCheckDisk())
        __OSDoHotReset(resetCode);
    __OSMaskInterrupts(0xFFFFFFE0);
    __OSUnmaskInterrupts(0x400);
    OSEnableInterrupts();
    while (!lbl_80320578)
        ;
    DVDReadAbsAsyncForBS(&header, &lbl_803034A0, 32, 0x2440, 0);
    for (;;) {
        s32 state = ((volatile CommandBlock*)&header)->state;
        switch (state) {
        case 0: goto headerRead;
        case 1: break;
        case -1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
            __OSDoHotReset(resetCode);
        }
    }
headerRead:
    offset = lbl_803034A0.size + 32;
    size = (lbl_803034A0.rebootSize + 31) & ~31;
    while (!lbl_80320578)
        ;
    DVDReadAbsAsyncForBS(&code, (void*)0x81300000, size, offset + 0x2440, 0);
    for (;;) {
        s32 state = ((volatile CommandBlock*)&code)->state;
        switch (state) {
        case 0: goto codeRead;
        case 1: break;
        case -1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
            __OSDoHotReset(resetCode);
        }
    }
codeRead:
    ICInvalidateRange((void*)0x81300000, size);
    Run_80035694((void*)0x81300000);
}
}
