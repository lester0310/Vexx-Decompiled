// Vexx (GJXP51) - Dolphin OS startup and alarms
// Range: 0x80030B14 - 0x8003120C (1784 bytes, 9 functions)
// Dolphin SDK code, built with CodeWarrior GC/1.2.5n.
#include "game/platform_game_varargs.hpp"
extern "C" int x_vsprintf_pointer(char*, const char*, void*);
extern "C" { extern const unsigned char platform_ctype_offset[]; }
extern "C" { extern void (*lbl_80256F40[])(); }
union RecoveryWordPair { unsigned long long value; struct { unsigned int high, low; } words; };
struct RecoveryFormatBuffer { char* cursor; int unused1; int limit1; unsigned short flags; short descriptor; char* begin; int limit2; char unused3[68]; char** state; };
extern "C" { extern int lbl_8031FF80; }
extern "C" { extern int lbl_8032061C; }
extern "C" { extern char** lbl_8031FFEC; }
extern "C" { extern int lbl_80320508; extern int lbl_8031FF88; extern unsigned lbl_803205C8; extern volatile int lbl_80320578; }
extern "C" { extern const char lbl_802A46E4[]; }
extern "C" { int x_vsprintf__FPcPCcPc(char*, void*, const char*, void*); }
extern "C" { extern char lbl_80258EA0[]; }
extern "C" { void* __nw__FUi(unsigned int); }
// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off
extern "C" {
// Register accessors in the platform support unit.
unsigned fn_8001A260();
void fn_8001A268(unsigned);
unsigned fn_8001A270();
void fn_8001A278(unsigned);
unsigned fn_8001A280();
void fn_8001A288(unsigned);
void fn_8001A298();
unsigned Clear__17CRealTimeProfilerFv();
void PPCMthid2(unsigned);
void fn_80031914();
extern volatile unsigned discInterface[16] : 0xCC006000;

// 0x80030B14 (56 bytes): fn_80030B14
void fn_80030B14() {
    PPCMthid2(Clear__17CRealTimeProfilerFv() | 0xa0000000u);
    fn_80031914();
    __sync();
    // ASM EXCEPTION (docs/asm-exceptions.md): clears GQR0
    asm {
        li r3, 0
        mtspr GQR0, r3
    }
}
}

extern "C" {
// 0x80030B4C (20 bytes): fn_80030B4C
unsigned fn_80030B4C() {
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
int fn_80032A14();
int fn_80032A3C(int);
long long fn_8003552C();

struct AlarmQueue {
    SystemAlarm* head;
    SystemAlarm* tail;
};
extern AlarmQueue lbl_803204F0;
typedef void (*ExternalExceptionHandler)(unsigned char, SchedulerContext*);
ExternalExceptionHandler fn_800309F0(unsigned char, ExternalExceptionHandler);
ExternalExceptionHandler fn_80030A0C(unsigned char);
void fn_800311BC(unsigned char, SchedulerContext*);

// 0x80030B60 (76 bytes): fn_80030B60
void fn_80030B60() {
    if (fn_80030A0C(8) != fn_800311BC) {
        lbl_803204F0.tail = 0;
        lbl_803204F0.head = 0;
        fn_800309F0(8, fn_800311BC);
    }
}
}

extern "C" {
// 0x80030BAC (12 bytes): fn_80030BAC
void fn_80030BAC(SystemAlarm* alarm) {
    alarm->handler = 0;
}
}

extern "C" {
// 0x80030BB8 (592 bytes): fn_80030BB8
void fn_8001A290(unsigned);

inline void programAlarm(SystemAlarm* alarm) {
    long long remaining = alarm->fire - fn_8003552C();
    if (remaining < 0)
        fn_8001A290(0);
    else if (remaining < 0x80000000LL)
        fn_8001A290((unsigned)remaining);
    else
        fn_8001A290(0x7fffffff);
}

void fn_80030BB8(SystemAlarm* alarm, long long fire, AlarmHandler handler) {
    if (alarm->period > 0) {
        long long now = fn_8003552C();
        fire = alarm->start;
        if (fire < now)
            fire += alarm->period * ((now - fire) / alarm->period + 1);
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
// 0x80030E08 (104 bytes): fn_80030E08
void fn_80030E08(SystemAlarm* alarm, long long delay, AlarmHandler handler) {
    int enabled = fn_80032A14();
    alarm->period = 0;
    fn_80030BB8(alarm, fn_8003552C() + delay, handler);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80030E70 (284 bytes): fn_80030E70
void fn_80030E70(SystemAlarm* alarm) {
    int enabled = fn_80032A14();
    if (alarm->handler == 0) {
        fn_80032A3C(enabled);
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
    fn_80032A3C(enabled);
}
}

extern "C" {
void fn_8003217C(SchedulerContext*);
void fn_8003225C(SchedulerContext*);
void fn_80032094(SchedulerContext*);
int fn_80034854();
int fn_80034894();
void fn_80034D38();

// 0x80030F8C (560 bytes): fn_80030F8C
void fn_80030F8C(unsigned char, SchedulerContext* interrupted) {
    long long now = fn_8003552C();
    SystemAlarm* alarm = lbl_803204F0.head;
    if (!alarm) {
        fn_8003217C(interrupted);
        return;
    }
    if (now < alarm->fire) {
        programAlarm(alarm);
        fn_8003217C(interrupted);
        return;
    }
    lbl_803204F0.head = alarm->next;
    if (alarm->next)
        alarm->next->previous = 0;
    else
        lbl_803204F0.tail = 0;
    AlarmHandler handler = alarm->handler;
    alarm->handler = 0;
    if (alarm->period > 0)
        fn_80030BB8(alarm, 0, handler);
    if (lbl_803204F0.head)
        programAlarm(lbl_803204F0.head);

    fn_80034854();
    SchedulerContext temporary;
    fn_8003225C(&temporary);
    fn_80032094(&temporary);
    handler(alarm, interrupted);
    fn_8003225C(&temporary);
    fn_80032094(interrupted);
    fn_80034894();
    fn_80034D38();
    fn_8003217C(interrupted);
}
}

extern "C" {
// 0x800311BC (80 bytes): fn_800311BC
// ASM EXCEPTION (docs/asm-exceptions.md): exception entry, saves all registers and GQRs
asm void fn_800311BC(unsigned char exception, SchedulerContext* context) {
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
    b fn_80030F8C
}
}
