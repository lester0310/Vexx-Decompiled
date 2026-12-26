// Vexx (GJXP51) - Dolphin OS: reset
// Range: 0x80033578 - 0x8003395C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
struct ResetQueue {
    ResetFunction* head;
    ResetFunction* tail;
};
ResetQueue ResetFunctionQueue;

// 0x80033578: inserts by priority
// Name from the official library, identified by use; not in the PS2 symbols.
void OSRegisterResetFunction(ResetFunction* entry) {
    ResetFunction* next = ResetFunctionQueue.head;
    while (next && next->priority <= entry->priority)
        next = next->next;

    if (!next) {
        ResetFunction* tail = ResetFunctionQueue.tail;
        if (!tail)
            ResetFunctionQueue.head = entry;
        else
            tail->next = entry;
        entry->previous = tail;
        entry->next = 0;
        ResetFunctionQueue.tail = entry;
    } else {
        entry->next = next;
        ResetFunction* previous = next->previous;
        next->previous = entry;
        entry->previous = previous;
        if (!previous)
            ResetFunctionQueue.head = entry;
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
// Name from the official library, identified by use; not in the PS2 symbols.
void __OSDoHotReset(u32 code) {
    OSDisableInterrupts();
    videoInterface[1] = 0;
    ICFlashInvalidate();
    Reset(code << 3);
}

static inline int callReset(int final) {
    ResetQueue* queue = &ResetFunctionQueue;
    ResetFunction* entry;
    s32 failed;
    entry = queue->head;
    failed = 0;
    while (entry) {
        failed |= !entry->function(final);
        entry = entry->next;
    }
    failed |= !__OSSyncSram();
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
            OSCancelThread(thread);
            break;
        default:
            break;
        }
    }
}

// Name from the official library, identified by use; not in the PS2 symbols.
void OSResetSystem(int mode, u32 code, int menu) {
    int recalibration;
    Settings* settings;
    OSDisableScheduler();
    __OSStopAudioSystem();
    if (mode == 2)
        recalibration = __PADDisableRecalibration(1);
    while (!callReset(0))
        ;
    if (mode == 1 && menu) {
        settings = __OSLockSram();
        settings->flags |= 0x40;
        __OSUnlockSram(1);
        while (!__OSSyncSram())
            ;
    }
    OSDisableInterrupts();
    callReset(1);
    LCDisable();
    if (mode == 1) {
        __OSDoHotReset(code);
    } else if (mode == 0) {
        cancelThreads();
        OSEnableScheduler();
        __OSReboot(code, menu);
    }
    cancelThreads();
    memset((void*)0x80000040, 0, 140);
    memset((void*)0x800000D4, 0, 20);
    memset((void*)0x800000F4, 0, 4);
    memset((void*)0x80003000, 0, 192);
    memset((void*)0x800030C8, 0, 12);
    memset((void*)0x800030E2, 0, 1);
    __PADDisableRecalibration(recalibration);
}

// 0x8003392C: the code the last reset stored
// Name from the official library, identified by use; not in the PS2 symbols.
u32 OSGetResetCode() {
    if (rebootFlag)
        return 0x80000000;
    return (processorInterface[9] & ~7) >> 3;
}
}
