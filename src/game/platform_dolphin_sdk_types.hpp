// Vexx (GJXP51) - types and functions shared by the Dolphin OS files
#pragma once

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

void fn_8003217C(SchedulerContext*);
void fn_8003225C(SchedulerContext*);
void fn_80032094(SchedulerContext*);
int fn_80034854();
int fn_80034894();
void fn_80034D38();
int fn_8003151C();
int fn_80031524();
void fn_8003152C(int);
void fn_80031534(int);
void* fn_8003C258(void*, const void*, unsigned);
void fn_80031814(void*, unsigned);
unsigned fn_80035524();
void fn_80030BAC(SystemAlarm*);
void fn_80030E08(SystemAlarm*, long long, AlarmHandler);
void fn_80030E70(SystemAlarm*);
void fn_800316F8();
extern volatile unsigned discInterface[16] : 0xCC006000;
extern volatile unsigned short dspInterface[32] : 0xCC005000;
extern volatile unsigned dspDma[3] : 0xCC005020;

struct SchedulerThread;
struct SchedulerQueue {
    SchedulerThread* head;
    SchedulerThread* tail;
};

struct SchedulerLowMemory {
    unsigned systemWords[53];
    SchedulerContext* currentContext;
    SchedulerContext* floatingPointOwner;
    SchedulerQueue active;
    SchedulerThread* currentThread;
};

inline SchedulerLowMemory* schedulerMemory() {
    return (SchedulerLowMemory*)0x80000000;
}

struct SchedulerMutex {
    SchedulerQueue waiters;
    SchedulerThread* owner;
    int count;
    SchedulerMutex* next;
    SchedulerMutex* previous;
};
struct SchedulerThread {
    SchedulerContext context;
    unsigned short state, attributes;
    int suspendCount, priority, basePriority;
    void* result;
    SchedulerQueue* queue;
    SchedulerThread* next;
    SchedulerThread* previous;
    SchedulerQueue join;
    SchedulerMutex* waitingFor;
    SchedulerMutex* firstOwned;
    SchedulerMutex* lastOwned;
    SchedulerThread* nextActive;
    SchedulerThread* previousActive;
    unsigned* stackTop;
    unsigned* stackBottom;
    int error;
};
struct ResetCallback {
    int (*callback)(int);
    unsigned priority;
    ResetCallback* next;
    ResetCallback* previous;
};

typedef void (*SystemErrorHandler)(unsigned short, SchedulerContext*, ...);
typedef void (*SystemInterruptHandler)(short, SchedulerContext*);
extern SystemErrorHandler lbl_80302A10[20];
extern unsigned lbl_80320524;
extern short lbl_80320528;
extern unsigned lbl_80320530;
extern unsigned lbl_80320534;
extern volatile unsigned processorInterface[16] : 0xCC003000;
extern volatile unsigned short memoryInterface[64] : 0xCC004000;

void fn_800209C8(const char*, ...);
void fn_800325F4(const char*, ...);
void fn_80032280(SchedulerContext*);
void fn_8001A2A0();
SystemErrorHandler fn_800327A0(unsigned, SystemErrorHandler);
void fn_800327BC(unsigned char, SchedulerContext*, unsigned, unsigned);
int fn_80032A28();
SystemInterruptHandler fn_80032A60(int, SystemInterruptHandler);
unsigned fn_80032DDC(unsigned);
unsigned fn_80032E64(unsigned);
void fn_80033578(ResetCallback*);
void fn_8003366C(unsigned);
void fn_800318DC(void*, unsigned);
void fn_80031A3C();
extern volatile int lbl_80320578;
void fn_80034838(SchedulerQueue*);
void fn_80035408(SchedulerQueue*);
unsigned long long x_GetTimerTicks__Fv();
void* fn_8003C3E8(void*, int, unsigned);
}
