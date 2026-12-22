// Vexx (GJXP51) - Dolphin OS: program exit and reboot
// Range: 0x80035590 - 0x800358A0
// Built with CodeWarrior GC/1.2.5n.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
void _Exit();
void fn_8001A2A0();
extern void (*lbl_8028B1D8[])();

// 0x80035590 (32 bytes): fn_80035590
void fn_80035590() {
    _Exit();
}
}

extern "C" {
// 0x800355B0 (84 bytes): Exit
void Exit() {
    for (void (**entry)() = lbl_8028B1D8; *entry; ++entry)
        (*entry)();
    _Exit();
}
}

extern "C" {
// 0x80035604 (32 bytes): _Exit
void _Exit() {
    fn_8001A2A0();
}
}

extern "C" {
// 0x80035624 (112 bytes): fn_80035624
void fn_80035624(SchedulerThread* thread) {
    while (thread->firstOwned) {
        SchedulerMutex* mutex = thread->firstOwned;
        SchedulerMutex* next = mutex->next;
        if (next)
            next->previous = 0;
        else
            thread->lastOwned = 0;
        thread->firstOwned = next;
        mutex->count = 0;
        mutex->owner = 0;
        fn_80035408(&mutex->waiters);
    }
}
}

extern "C" {
// 0x80035694 (44 bytes): fn_80035694
void fn_80035694(void (*entry)()) {
    fn_80032A14();
    fn_80031914();
    // The target synchronizes the instruction stream before the transfer.
    entry();
}
}

extern "C" {
// 0x800356C0 (20 bytes): fn_800356C0
void fn_800356C0() {
}
}

extern "C" {
// 0x800356D4 (12 bytes): fn_800356D4
void fn_800356D4() { lbl_80320578 = 1; }
}

extern "C" {
struct RebootHeader {
    char date[16];
    unsigned entry;
    unsigned loaderSize;
    unsigned rebootSize;
    unsigned reserved;
};
struct RebootCommand {
    RebootCommand* next;
    RebootCommand* previous;
    unsigned command;
    int state;
    unsigned offset, length;
    void* destination;
    unsigned currentTransfer, transferred;
    void* discId;
    void (*callback)(int, RebootCommand*);
    void* userData;
};
extern RebootHeader lbl_803034A0;
extern unsigned lbl_80320570;
extern unsigned lbl_80320574;
void fn_80021CF4();
int fn_80023BD4(int);
void fn_80024010(void (*)());
int fn_80023F2C();
int fn_80023870(RebootCommand*, void*, unsigned, unsigned, void (*)(int, RebootCommand*));

inline void waitForRebootRead(volatile RebootCommand* request) {
    for (;;) {
        int state = request->state;
        if (!state)
            return;
        if (state == -1 || (state >= 2 && state < 12))
            fn_8003366C(*(volatile unsigned*)0x817ffffc);
    }
}

// 0x800356E0 (448 bytes): fn_800356E0
void fn_800356E0(unsigned, int) {
    SchedulerContext context;
    RebootCommand headerRead, codeRead;
    fn_80032A14();
    *(unsigned*)0x817ffffc = 0;
    *(unsigned*)0x817ffff8 = 0;
    *(unsigned char*)0x800030e2 = 1;
    *(unsigned*)0x812fdff0 = lbl_80320570;
    *(unsigned*)0x812fdfec = lbl_80320574;
    fn_8003225C(&context);
    fn_80032094(&context);
    fn_80021CF4();
    fn_80023BD4(1);
    fn_80024010(fn_800356D4);
    if (!fn_80023F2C())
        fn_8003366C(*(unsigned*)0x817ffffc);
    fn_80032DDC(0xffffffe0u);
    fn_80032E64(0x400);
    fn_80032A28();
    while (!lbl_80320578)
        continue;
    fn_80023870(&headerRead, &lbl_803034A0, 32, 0x2440, 0);
    waitForRebootRead(&headerRead);

    unsigned length = (lbl_803034A0.rebootSize + 31) & ~31u;
    unsigned offset = 0x2440 + 32 + lbl_803034A0.loaderSize;
    while (!lbl_80320578)
        continue;
    void* destination = (void*)0x81300000;
    fn_80023870(&codeRead, destination, length, offset, 0);
    waitForRebootRead(&codeRead);
    fn_800318DC(destination, length);
    fn_80035694((void (*)())destination);
}
}
