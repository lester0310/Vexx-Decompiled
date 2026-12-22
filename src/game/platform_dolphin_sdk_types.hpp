// Vexx (GJXP51) - types, low memory and functions shared by the Dolphin OS files
#pragma once

typedef signed long s32;
typedef unsigned long u32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef long long s64;

struct Context {
    u32 gpr[32];
    u32 cr, lr, ctr, xer;
    double fpr[32];
    double fpscr;
    u32 srr0, srr1;
    u16 mode, state;
    u32 gqr[8];
    u32 unknown;
    double paired[32];
};
struct Thread;
struct ThreadQueue {
    Thread* head;
    Thread* tail;
};
struct Thread {
    Context context;
    u16 state, attributes;
    s32 suspend, priority, basePriority;
    void* result;
    ThreadQueue* queue;
    Thread* next;
    Thread* previous;
    ThreadQueue join;
    void* mutex;
    void* mutexes[2];
    Thread* nextActive;
    Thread* previousActive;
};
struct ResetFunction {
    int (*function)(int final);
    u32 priority;
    ResetFunction* next;
    ResetFunction* previous;
};
struct Settings {
    u8 unknown0[19];
    u8 flags;
};
typedef void (*InterruptHandler)(s16 interrupt, Context* context);
typedef void (*ErrorHandler)(u16 error, Context* context, ...);
typedef void (*ExceptionHandler)(u8 exception, Context* context);

extern "C" {
// Low memory
extern u32 physicalMemory : 0x80000028;
extern u32 physicalContext : 0x800000C0;
extern u32 interruptMask : 0x800000C4;
extern u32 interruptUserMask : 0x800000C8;
extern Context* currentContext : 0x800000D4;
extern Context* fpuContext : 0x800000D8;
extern ThreadQueue activeThreads : 0x800000DC;
extern u32 simulatedMemory : 0x800000F0;
extern s64 systemTime : 0x800030D8;
extern u8 rebootFlag : 0x800030E2;

// Hardware registers
extern volatile u16 videoInterface[64] : 0xCC002000;
extern volatile u32 processorInterface[12] : 0xCC003000;
extern volatile u16 memoryInterface[64] : 0xCC004000;
extern volatile u16 dspInterface[32] : 0xCC005000;
extern volatile u32 externalInterface[16] : 0xCC006800;
extern volatile u32 audioInterface[8] : 0xCC006C00;

// Register accessors
u32 fn_8001A260();
void fn_8001A268(u32);
u32 fn_8001A270();
void fn_8001A278(u32);
u32 fn_8001A280();
void fn_8001A288(u32);
void fn_8001A2A0();
u32 Clear__17CRealTimeProfilerFv();
void PPCMthid2(u32);

void fn_800209C8(const char*, ...);
ExceptionHandler fn_800309F0(u8, ExceptionHandler);
void fn_800316F8();

// Caches
void fn_800317D0();
void fn_800317E4(void*, u32);
void fn_80031814(void*, u32);
void fn_8003187C(void*, u32);
void fn_800318DC(void*, u32);
void fn_80031914();
void fn_80031924();
void fn_80031938();
void fn_80031A3C();
void fn_80031A64(void*, void*, u32);

// Contexts
void fn_80031E38(Context*, Context*);
void fn_80031F5C(Context*, Context*, Context*);
void fn_80032094(Context*);
Context* fn_800320F0();
void fn_8003217C(Context*);
void fn_8003225C(Context*);
void fn_80032280(Context*);
void fn_80032528(u8, Context*);

// Errors
void fn_800325F4(const char*, ...);
ErrorHandler fn_800327A0(u16, ErrorHandler);
void fn_800327BC(u16, Context*, u32, u32);
extern ErrorHandler lbl_80302A10[20];

// Interrupts
int fn_80032A14();
int fn_80032A28();
int fn_80032A3C(int);
InterruptHandler fn_80032A60(s16, InterruptHandler);
InterruptHandler fn_80032A7C(s16);
u32 fn_80032B04(u32, u32);
u32 fn_80032DDC(u32);
u32 fn_80032E64(u32);
void fn_80032EEC(u8, Context*);
void fn_80033230(u8, Context*);

// Memory and reset
void fn_80033340();
void fn_800333C0();
void fn_80033440(void (*)());
void fn_80033578(ResetFunction*);
void thunk_FUN_80033600(u32);
void fn_8003366C(u32);
Settings* fn_80033FB4();
int fn_80034374(int);
int fn_800343BC();

// Threads, time and reboot
s32 fn_80034854();
s32 fn_80034894();
void fn_80034D38();
void fn_80034D68(Thread*);
s64 x_GetTimerTicks__Fv();
u32 fn_80035524();
void fn_80035694(void*);
void fn_800356E0(u32, int);

int fn_80037418(int);
void* fn_8003C258(void*, const void*, u32);
void* fn_8003C3E8(void*, int, u32);
}
