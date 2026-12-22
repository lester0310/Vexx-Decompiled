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
void fn_80021CF4(); int fn_80023BD4(int); void fn_80024010(void (*)()); int fn_80023F2C();
int fn_80023870(CommandBlock*, void*, s32, s32, void (*)(s32, CommandBlock*));

// 0x80035694: jumps to the loaded program
void fn_80035694(register void* start) {
    fn_80032A14();
    fn_80031914();
    // ASM EXCEPTION (docs/asm-exceptions.md): synchronizes, then returns into the program
    asm {
        sync
        isync
        mtlr start
        blr
    }
}

// 0x800356D4: disc callback
void fn_800356D4() { lbl_80320578 = 1; }

// 0x800356E0: loads the reboot program from the disc and starts it
void fn_800356E0(u32, int) {
    Context context;
    CommandBlock header;
    CommandBlock code;
    u32 size;
    s32 offset;
    fn_80032A14();
    resetCode = 0;
    bootMenu = 0;
    rebootFlag = 1;
    regionStart = lbl_80320570;
    regionEnd = lbl_80320574;
    fn_8003225C(&context);
    fn_80032094(&context);
    fn_80021CF4();
    fn_80023BD4(1);
    fn_80024010(fn_800356D4);
    if (!fn_80023F2C())
        fn_8003366C(resetCode);
    fn_80032DDC(0xFFFFFFE0);
    fn_80032E64(0x400);
    fn_80032A28();
    while (!lbl_80320578)
        ;
    fn_80023870(&header, &lbl_803034A0, 32, 0x2440, 0);
    for (;;) {
        s32 state = ((volatile CommandBlock*)&header)->state;
        switch (state) {
        case 0: goto headerRead;
        case 1: break;
        case -1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
            fn_8003366C(resetCode);
        }
    }
headerRead:
    offset = lbl_803034A0.size + 32;
    size = (lbl_803034A0.rebootSize + 31) & ~31;
    while (!lbl_80320578)
        ;
    fn_80023870(&code, (void*)0x81300000, size, offset + 0x2440, 0);
    for (;;) {
        s32 state = ((volatile CommandBlock*)&code)->state;
        switch (state) {
        case 0: goto codeRead;
        case 1: break;
        case -1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
            fn_8003366C(resetCode);
        }
    }
codeRead:
    fn_800318DC((void*)0x81300000, size);
    fn_80035694((void*)0x81300000);
}
}
