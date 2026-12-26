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
u32 PPCMfmsr();
void PPCMtmsr(u32);
u32 PPCMfhid0();
void PPCMthid0(u32);
u32 PPCMfl2cr();
void PPCMtl2cr(u32);
void PPCHalt();
u32 PPCMfhid2();
void PPCMthid2(u32);

void DBPrintf(const char*, ...);
ExceptionHandler __OSSetExceptionHandler(u8, ExceptionHandler);
void __OSStopAudioSystem();

// Caches
void DCEnable();
void DCInvalidateRange(void*, u32);
void DCFlushRange(void*, u32);
void DCFlushRangeNoSync(void*, u32);
void ICInvalidateRange(void*, u32);
void ICFlashInvalidate();
void ICEnable();
void __LCEnable();
void LCDisable();
void LCStoreBlocks(void*, void*, u32);

// Contexts
void __OSLoadFPUContext(Context*, Context*);
void __OSSaveFPUContext(Context*, Context*, Context*);
void OSSetCurrentContext(Context*);
Context* OSGetCurrentContext();
void OSLoadContext(Context*);
void OSClearContext(Context*);
void OSDumpContext(Context*);
void OSSwitchFPUContext(u8, Context*);

// Errors
void OSReport(const char*, ...);
ErrorHandler OSSetErrorHandler(u16, ErrorHandler);
void __OSUnhandledException(u16, Context*, u32, u32);
extern ErrorHandler __OSErrorTable[20];

// Interrupts
int OSDisableInterrupts();
int OSEnableInterrupts();
int OSRestoreInterrupts(int);
InterruptHandler __OSSetInterruptHandler(s16, InterruptHandler);
InterruptHandler __OSGetInterruptHandler(s16);
u32 SetInterruptMask(u32, u32);
u32 __OSMaskInterrupts(u32);
u32 __OSUnmaskInterrupts(u32);
void __OSDispatchInterrupt(u8, Context*);
void ExternalInterruptHandler(u8, Context*);

// Memory and reset
void Config24MB();
void Config48MB();
void RealMode(void (*)());
void OSRegisterResetFunction(ResetFunction*);
void Reset(u32);
void __OSDoHotReset(u32);
Settings* __OSLockSram();
int __OSUnlockSram(int);
int __OSSyncSram();

// Threads, time and reboot
s32 OSDisableScheduler();
s32 OSEnableScheduler();
void __OSReschedule();
void OSCancelThread(Thread*);
s64 OSGetTime();
u32 OSGetTick();
void Run_80035694(void*);
void __OSReboot(u32, int);

int __PADDisableRecalibration(int);
void* memcpy(void*, const void*, u32);
void* memset(void*, int, u32);
}
