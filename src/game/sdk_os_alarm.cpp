// Vexx (GJXP51) - Dolphin OS startup and alarms
// Range: 0x80030B14 - 0x8003120C (1784 bytes, 9 functions)
// Dolphin SDK code, built with CodeWarrior GC/1.2.5n.

// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off
extern "C" {
// Register accessors in the platform support unit.
unsigned PPCMfmsr();
void PPCMtmsr(unsigned);
unsigned PPCMfhid0();
void PPCMthid0(unsigned);
unsigned PPCMfl2cr();
void PPCMtl2cr(unsigned);
void PPCSync();
unsigned PPCMfhid2();
void PPCMthid2(unsigned);
void ICFlashInvalidate();
extern volatile unsigned discInterface[16] : 0xCC006000;

// 0x80030B14 (56 bytes): __OSPSInit
// Name from the official library, identified by use; not in the PS2 symbols.
void __OSPSInit() {
    PPCMthid2(PPCMfhid2() | 0xa0000000u);
    ICFlashInvalidate();
    __sync();
    // ASM EXCEPTION (docs/asm-exceptions.md): clears GQR0
    asm {
        li r3, 0
        mtspr GQR0, r3
    }
}
}

extern "C" {
// 0x80030B4C (20 bytes): __OSGetDIConfig
// Name from the official library, identified by use; not in the PS2 symbols.
unsigned __OSGetDIConfig() {
    return discInterface[9] & 0xff;
}
}

#pragma peephole on

extern "C" {
struct SchedulerContext {
    unsigned gpr[32], cr, lr, ctr, xer;
    double fpr[32];
    unsigned fpscrPad, fpscr, srr0, srr1;
    unsigned short mode, state;
    unsigned gqr[8], pairedPad;
    double paired[32];
};

struct SystemAlarm;
typedef void (*AlarmHandler)(SystemAlarm*, SchedulerContext*);
struct SystemAlarm {
    AlarmHandler handler;
    unsigned tag;
    long long fire;
    SystemAlarm* previous;
    SystemAlarm* next;
    long long period;
    long long start;
};
int OSDisableInterrupts();
int OSRestoreInterrupts(int);
long long __OSGetSystemTime();

struct AlarmQueue {
    SystemAlarm* head;
    SystemAlarm* tail;
};
extern AlarmQueue lbl_803204F0;
typedef void (*ExternalExceptionHandler)(unsigned char, SchedulerContext*);
ExternalExceptionHandler __OSSetExceptionHandler(unsigned char, ExternalExceptionHandler);
ExternalExceptionHandler __OSGetExceptionHandler(unsigned char);
void DecrementerExceptionHandler(unsigned char, SchedulerContext*);

// 0x80030B60 (76 bytes): OSInitAlarm
// Name from the official library, identified by use; not in the PS2 symbols.
void OSInitAlarm() {
    if (__OSGetExceptionHandler(8) != DecrementerExceptionHandler) {
        lbl_803204F0.tail = 0;
        lbl_803204F0.head = 0;
        __OSSetExceptionHandler(8, DecrementerExceptionHandler);
    }
}
}

extern "C" {
// 0x80030BAC (12 bytes): OSCreateAlarm
// Name from the official library, identified by use; not in the PS2 symbols.
void OSCreateAlarm(SystemAlarm* alarm) {
    alarm->handler = 0;
}
}

extern "C" {
// 0x80030BB8 (592 bytes): InsertAlarm
void PPCMtdec(unsigned);

inline void programAlarm(SystemAlarm* alarm) {
    long long remaining = alarm->fire - __OSGetSystemTime();
    if (remaining < 0)
        PPCMtdec(0);
    else if (remaining < 0x80000000LL)
        PPCMtdec((unsigned)remaining);
    else
        PPCMtdec(0x7fffffff);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void InsertAlarm(SystemAlarm* alarm, long long fire, AlarmHandler handler) {
    if (alarm->period > 0) {
        long long now = __OSGetSystemTime();
        fire = alarm->start;
        if (alarm->start < now)
            fire += alarm->period * ((now - alarm->start) / alarm->period + 1);
    }
    alarm->handler = handler;
    alarm->fire = fire;
    // Keep the queue in firing order.
    for (SystemAlarm* next = lbl_803204F0.head; next; next = next->next) {
        if (next->fire <= fire)
            continue;
        alarm->previous = next->previous;
        next->previous = alarm;
        alarm->next = next;
        if (alarm->previous)
            alarm->previous->next = alarm;
        else {
            lbl_803204F0.head = alarm;
            programAlarm(alarm);
        }
        return;
    }
    alarm->next = 0;
    SystemAlarm* last = lbl_803204F0.tail;
    lbl_803204F0.tail = alarm;
    alarm->previous = last;
    if (last)
        last->next = alarm;
    else {
        lbl_803204F0.head = lbl_803204F0.tail = alarm;
        programAlarm(alarm);
    }
}
}

extern "C" {
// 0x80030E08 (104 bytes): OSSetAlarm
// Name from the official library, identified by use; not in the PS2 symbols.
void OSSetAlarm(SystemAlarm* alarm, long long delay, AlarmHandler handler) {
    int enabled = OSDisableInterrupts();
    alarm->period = 0;
    InsertAlarm(alarm, __OSGetSystemTime() + delay, handler);
    OSRestoreInterrupts(enabled);
}
}

extern "C" {
// 0x80030E70 (284 bytes): OSCancelAlarm
// Name from the official library, identified by use; not in the PS2 symbols.
void OSCancelAlarm(SystemAlarm* alarm) {
    int enabled = OSDisableInterrupts();
    if (alarm->handler == 0) {
        OSRestoreInterrupts(enabled);
        return;
    }
    SystemAlarm* next = alarm->next;
    if (next == 0)
        lbl_803204F0.tail = alarm->previous;
    else
        next->previous = alarm->previous;
    if (alarm->previous)
        alarm->previous->next = next;
    else {
        lbl_803204F0.head = next;
        if (next)
            programAlarm(next);
    }
    alarm->handler = 0;
    OSRestoreInterrupts(enabled);
}
}

extern "C" {
void OSLoadContext(SchedulerContext*);
void OSClearContext(SchedulerContext*);
void OSSetCurrentContext(SchedulerContext*);
int OSDisableScheduler();
int OSEnableScheduler();
void __OSReschedule();

// 0x80030F8C (560 bytes): DecrementerExceptionCallback
// Name from the official library, identified by use; not in the PS2 symbols.
void DecrementerExceptionCallback(unsigned char, SchedulerContext* interrupted) {
    long long now = __OSGetSystemTime();
    SystemAlarm* alarm = lbl_803204F0.head;
    // OSLoadContext does not return: it resumes the interrupted program.
    if (!alarm)
        OSLoadContext(interrupted);
    if (now < alarm->fire) {
        programAlarm(alarm);
        OSLoadContext(interrupted);
    }
    SystemAlarm* next = alarm->next;
    lbl_803204F0.head = next;
    if (next == 0)
        lbl_803204F0.tail = 0;
    else
        next->previous = 0;
    AlarmHandler handler = alarm->handler;
    alarm->handler = 0;
    if (alarm->period > 0)
        InsertAlarm(alarm, 0, handler);
    if (lbl_803204F0.head)
        programAlarm(lbl_803204F0.head);

    OSDisableScheduler();
    SchedulerContext temporary;
    OSClearContext(&temporary);
    OSSetCurrentContext(&temporary);
    handler(alarm, interrupted);
    OSClearContext(&temporary);
    OSSetCurrentContext(interrupted);
    OSEnableScheduler();
    __OSReschedule();
    OSLoadContext(interrupted);
}
}

extern "C" {
// 0x800311BC (80 bytes): DecrementerExceptionHandler
// ASM EXCEPTION (docs/asm-exceptions.md): exception entry, saves all registers and GQRs
// Name from the official library, identified by use; not in the PS2 symbols.
asm void DecrementerExceptionHandler(unsigned char exception, SchedulerContext* context) {
    nofralloc
    stw r0, 0x0(r4)
    stw r1, 0x4(r4)
    stw r2, 0x8(r4)
    stmw r6, 0x18(r4)
    mfspr r0, GQR1
    stw r0, 0x1a8(r4)
    mfspr r0, GQR2
    stw r0, 0x1ac(r4)
    mfspr r0, GQR3
    stw r0, 0x1b0(r4)
    mfspr r0, GQR4
    stw r0, 0x1b4(r4)
    mfspr r0, GQR5
    stw r0, 0x1b8(r4)
    mfspr r0, GQR6
    stw r0, 0x1bc(r4)
    mfspr r0, GQR7
    stw r0, 0x1c0(r4)
    stwu r1, -0x8(r1)
    b DecrementerExceptionCallback
}
}

// Texts of a function that the original linker removed. Nothing reads them, and a port can drop them.
extern "C" {
char lbl_802A2170[] = "OSCheckAlarmQueue: Failed AlarmQueue.head == NULL && AlarmQueue.tail == NULL || AlarmQueue.head != NULL && AlarmQueue.tail != NULL in %d";
char lbl_802A21FC[] = "OSCheckAlarmQueue: Failed AlarmQueue.head == NULL || AlarmQueue.head->prev == NULL in %d";
char lbl_802A2258[] = "OSCheckAlarmQueue: Failed AlarmQueue.tail == NULL || AlarmQueue.tail->next == NULL in %d";
char lbl_802A22B4[] = "OSCheckAlarmQueue: Failed alarm->next == NULL || alarm->next->prev == alarm in %d";
char lbl_802A2308[] = "OSCheckAlarmQueue: Failed alarm->next != NULL || AlarmQueue.tail == alarm in %d";
}
