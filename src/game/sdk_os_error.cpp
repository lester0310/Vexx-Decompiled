// Vexx (GJXP51) - Dolphin OS messages and unhandled exceptions
// Range: 0x800325F4 - 0x800329BC
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
#include "game/platform_game_varargs.hpp"

struct Context {
    unsigned registers[32];             // 0
    unsigned cr, lr, ctr, xer;          // 128
    unsigned char floats[264];          // 144
    unsigned srr0;                      // 408
    unsigned srr1;                      // 412
};
struct StackFrame {
    StackFrame* back;
    unsigned lr;
};
typedef void (*ErrorHandler)(unsigned short error, Context* context, ...);

enum { ERROR_COUNT = 20 };
enum { SRR1_RECOVERABLE = 2 };

extern "C" {
extern volatile unsigned short dspInterface[32] : 0xCC005000;
extern volatile unsigned discInterface[16] : 0xCC006000;

int vprintf(const char* format, PlatformVaList arguments);
int OSDisableInterrupts();
unsigned OSGetStackPointer();
void PPCHalt();
int OSDisableScheduler();
int OSEnableScheduler();
void __OSReschedule();
void OSLoadContext(Context*);
void OSDumpContext(Context*);
long long OSGetTime();

extern volatile unsigned __OSLastInterruptSrr0;           // where the last interrupt came
extern volatile short __OSLastInterrupt;              // its number
extern volatile long long __OSLastInterruptTime;          // its time

ErrorHandler __OSErrorTable[ERROR_COUNT];

// Name from the official library, identified by use; not in the PS2 symbols.
void OSReport(const char* format, ...) {
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    vprintf(format, arguments);
    platform_va_end(arguments);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void OSPanic(const char* file, int line, const char* format, ...) {
    PlatformVaList arguments;
    unsigned depth;
    StackFrame* frame;
    OSDisableInterrupts();
    platform_va_start(arguments, format);
    vprintf(format, arguments);
    platform_va_end(arguments);
    OSReport(" in \"%s\" on line %d.\n", file, line);
    OSReport("\nAddress:      Back Chain    LR Save\n");
    for (depth = 0, frame = (StackFrame*)OSGetStackPointer(); frame && (unsigned)frame != 0xFFFFFFFF && depth++ < 16;
         frame = frame->back)
        OSReport("0x%08x:   0x%08x    0x%08x\n", frame, frame->back, frame->lr);
    PPCHalt();
}

// Name from the official library, identified by use; not in the PS2 symbols.
ErrorHandler OSSetErrorHandler(unsigned short error, ErrorHandler handler) {
    ErrorHandler previous = __OSErrorTable[error];
    __OSErrorTable[error] = handler;
    return previous;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void __OSUnhandledException(unsigned char error, Context* context, unsigned dsisr, unsigned dar) {
    if (!(context->srr1 & SRR1_RECOVERABLE)) {
        OSReport("Non-recoverable Exception %d", error);
    } else {
        if (__OSErrorTable[error]) {
            OSDisableScheduler();
            __OSErrorTable[error](error, context, dsisr, dar);
            OSEnableScheduler();
            __OSReschedule();
            OSLoadContext(context);
        }
        if (error == 8)
            OSLoadContext(context);
        OSReport("Unhandled Exception %d", error);
    }
    OSReport("\n");
    OSDumpContext(context);
    OSReport("\nDSISR = 0x%08x                   DAR  = 0x%08x\n", dsisr, dar);
    OSReport("TB = 0x%016llx\n", OSGetTime());
    switch (error) {
    case 2:
        OSReport("\nInstruction at 0x%x (read from SRR0) attempted to access invalid address 0x%x (read from DAR)\n",
                    context->srr0, dar);
        break;
    case 3:
        OSReport("\nAttempted to fetch instruction from invalid address 0x%x (read from SRR0)\n", context->srr0);
        break;
    case 5:
        OSReport("\nInstruction at 0x%x (read from SRR0) attempted to access unaligned address 0x%x (read from DAR)\n",
                    context->srr0, dar);
        break;
    case 6:
        OSReport("\nProgram exception : Possible illegal instruction/operation at or around 0x%x (read from SRR0)\n",
                    context->srr0, dar);
        break;
    case 15:
        OSReport("\n");
        OSReport("AI DMA Address =   0x%04x%04x\n", dspInterface[24], dspInterface[25]);
        OSReport("ARAM DMA Address = 0x%04x%04x\n", dspInterface[16], dspInterface[17]);
        OSReport("DI DMA Address =   0x%08x\n", discInterface[5]);
        break;
    }
    OSReport("\nLast interrupt (%d): SRR0 = 0x%08x  TB = 0x%016llx\n", __OSLastInterrupt, __OSLastInterruptSrr0, __OSLastInterruptTime);
    PPCHalt();
}
}
