// Vexx (GJXP51) - Dolphin OS: reset
// Range: 0x80033578 - 0x8003395C
// Built with CodeWarrior GC/1.2.5n.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
// 0x80033578 (132 bytes): fn_80033578
struct ResetQueue {
    ResetCallback* head;
    ResetCallback* tail;
};
extern ResetQueue lbl_80320538;

void fn_80033578(ResetCallback* entry) {
    ResetCallback* next = lbl_80320538.head;
    while (next && next->priority <= entry->priority)
        next = next->next;

    if (!next) {
        ResetCallback* tail = lbl_80320538.tail;
        if (!tail)
            lbl_80320538.head = entry;
        else
            tail->next = entry;
        entry->previous = tail;
        entry->next = 0;
        lbl_80320538.tail = entry;
    } else {
        entry->next = next;
        ResetCallback* previous = next->previous;
        next->previous = entry;
        entry->previous = previous;
        if (!previous)
            lbl_80320538.head = entry;
        else
            previous->next = entry;
    }
}
}

// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off
extern "C" {
// 0x800335FC (112 bytes): thunk_FUN_80033600
void thunk_FUN_80033600(unsigned code) {
    fn_8001A278(fn_8001A270() | 8);
    unsigned start = fn_80035524();
    while (fn_80035524() - start < 4388)
        continue;
    processorInterface[9] = 3;
    processorInterface[9] = code;
    // Once reset is asserted, the processor must not return to the caller.
    for (;;)
        continue;
}
}

extern "C" {
// 0x8003366C (72 bytes): fn_8003366C
void fn_8003366C(unsigned code) {
    fn_80032A14();
    *(volatile unsigned short*)0xcc002002 = 0;
    fn_80031914();
    thunk_FUN_80033600(code << 3);
}
}

extern "C" {


void fn_80034D68(SchedulerThread*);
void fn_800356E0(unsigned, int);
int fn_80037418(int);
unsigned char* fn_80033FB4();
int fn_80034374(int);
int fn_800343BC();

inline void cancelResetThreads() {
    SchedulerThread* thread = schedulerMemory()->active.head;
    while (thread) {
        SchedulerThread* next = thread->nextActive;
        if (thread->state == 1 || thread->state == 4)
            fn_80034D68(thread);
        thread = next;
    }
}

inline int callResetCallbacks(int final) {
    int failed = 0;
    for (ResetCallback* entry = lbl_80320538.head; entry; entry = entry->next)
        failed |= !entry->callback(final);
    failed |= !fn_800343BC();
    return !failed;
}

// 0x800336B4 (632 bytes): fn_800336B4
void fn_800336B4(int mode, unsigned code, int menu) {
    fn_80034854();
    fn_800316F8();
    int previous = 0;
    if (mode == 2)
        previous = fn_80037418(1);
    while (!callResetCallbacks(0))
        continue;
    if (mode == 1 && menu) {
        unsigned char* data = fn_80033FB4();
        data[19] |= 0x40;
        fn_80034374(1);
        while (!fn_800343BC())
            continue;
    }
    fn_80032A14();
    callResetCallbacks(1);
    fn_80031A3C();
    if (mode == 1) {
        fn_8003366C(code);
    } else if (mode == 0) {
        cancelResetThreads();
        fn_80034894();
        fn_800356E0(code, menu);
    }
    cancelResetThreads();
    fn_8003C3E8((void*)0x80000040, 0, 140);
    fn_8003C3E8((void*)0x800000d4, 0, 20);
    fn_8003C3E8((void*)0x800000f4, 0, 4);
    fn_8003C3E8((void*)0x80003000, 0, 192);
    fn_8003C3E8((void*)0x800030c8, 0, 12);
    fn_8003C3E8((void*)0x800030e2, 0, 1);
    fn_80037418(previous);
}
}

extern "C" {
// 0x8003392C (48 bytes): fn_8003392C

unsigned fn_8003392C() {
    if (*(unsigned char*)0x800030e2)
        return 0x80000000u;
    return (processorInterface[9] & 0xfffffff8u) >> 3;
}
}
