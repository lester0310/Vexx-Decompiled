// Vexx (GJXP51) - Dolphin OS: reset
// Range: 0x80033578 - 0x8003395C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
struct ResetQueue {
    ResetFunction* head;
    ResetFunction* tail;
};
extern ResetQueue lbl_80320538;

// 0x80033578: inserts by priority
void fn_80033578(ResetFunction* entry) {
    ResetFunction* next = lbl_80320538.head;
    while (next && next->priority <= entry->priority)
        next = next->next;

    if (!next) {
        ResetFunction* tail = lbl_80320538.tail;
        if (!tail)
            lbl_80320538.head = entry;
        else
            tail->next = entry;
        entry->previous = tail;
        entry->next = 0;
        lbl_80320538.tail = entry;
    } else {
        entry->next = next;
        ResetFunction* previous = next->previous;
        next->previous = entry;
        entry->previous = previous;
        if (!previous)
            lbl_80320538.head = entry;
        else
            previous->next = entry;
    }
}

// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off

// 0x800335FC: resets the console from the instruction cache. ASM EXCEPTION (docs/asm-exceptions.md)
// Name from the official library, identified by use; not in the PS2 symbols.
asm void Reset(u32 code) {
    nofralloc
    b at_8003361C
at_80033600:
    mfspr r8, HID0
    ori r8, r8, 0x8
    mtspr HID0, r8
    isync
    sync
    nop
    b at_80033620
at_8003361C:
    b at_8003363C
at_80033620:
    mftb r5, 268
at_80033624:
    mftb r6, 268
    subf r7, r5, r6
    cmplwi r7, 0x1124
    blt at_80033624
    nop
    b at_80033640
at_8003363C:
    b at_8003365C
at_80033640:
    lis r8, 0xcc00
    ori r8, r8, 0x3000
    li r4, 0x3
    stw r4, 0x24(r8)
    stw r3, 0x24(r8)
    nop
    b at_80033660
at_8003365C:
    b at_80033668
at_80033660:
    nop
    b at_80033660
at_80033668:
    b at_80033600
}

// 0x8003366C
void fn_8003366C(u32 code) {
    fn_80032A14();
    videoInterface[1] = 0;
    fn_80031914();
    Reset(code << 3);
}

static inline int callReset(int final) {
    ResetQueue* queue = &lbl_80320538;
    ResetFunction* entry;
    s32 failed;
    entry = queue->head;
    failed = 0;
    while (entry) {
        failed |= !entry->function(final);
        entry = entry->next;
    }
    failed |= !fn_800343BC();
    if (failed)
        return 0;
    return 1;
}

static inline void cancelThreads() {
    ThreadQueue* queue = &activeThreads;
    Thread* thread;
    Thread* next;
    for (thread = queue->head; thread; thread = next) {
        next = thread->nextActive;
        switch (thread->state) {
        case 1:
        case 4:
            fn_80034D68(thread);
            break;
        default:
            break;
        }
    }
}

void fn_800336B4(int mode, u32 code, int menu) {
    int recalibration;
    Settings* settings;
    fn_80034854();
    fn_800316F8();
    if (mode == 2)
        recalibration = fn_80037418(1);
    while (!callReset(0))
        ;
    if (mode == 1 && menu) {
        settings = fn_80033FB4();
        settings->flags |= 0x40;
        fn_80034374(1);
        while (!fn_800343BC())
            ;
    }
    fn_80032A14();
    callReset(1);
    fn_80031A3C();
    if (mode == 1) {
        fn_8003366C(code);
    } else if (mode == 0) {
        cancelThreads();
        fn_80034894();
        fn_800356E0(code, menu);
    }
    cancelThreads();
    fn_8003C3E8((void*)0x80000040, 0, 140);
    fn_8003C3E8((void*)0x800000D4, 0, 20);
    fn_8003C3E8((void*)0x800000F4, 0, 4);
    fn_8003C3E8((void*)0x80003000, 0, 192);
    fn_8003C3E8((void*)0x800030C8, 0, 12);
    fn_8003C3E8((void*)0x800030E2, 0, 1);
    fn_80037418(recalibration);
}

// 0x8003392C: the code the last reset stored
u32 fn_8003392C() {
    if (rebootFlag)
        return 0x80000000;
    return (processorInterface[9] & ~7) >> 3;
}
}
