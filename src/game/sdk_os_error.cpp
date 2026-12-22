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

int fn_8003C078(const char* format, PlatformVaList arguments);
int fn_80032A14();
unsigned fn_80032254();
void fn_8001A2A0();
int fn_80034854();
int fn_80034894();
void fn_80034D38();
void fn_8003217C(Context*);
void fn_80032280(Context*);
long long x_GetTimerTicks__Fv();

extern volatile unsigned lbl_80320524;           // where the last interrupt came
extern volatile short lbl_80320528;              // its number
extern volatile long long lbl_80320530;          // its time

ErrorHandler lbl_80302A10[ERROR_COUNT];

void fn_800325F4(const char* format, ...) {
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    fn_8003C078(format, arguments);
    platform_va_end(arguments);
}

void fn_80032674(const char* file, int line, const char* format, ...) {
    PlatformVaList arguments;
    unsigned depth;
    StackFrame* frame;
    fn_80032A14();
    platform_va_start(arguments, format);
    fn_8003C078(format, arguments);
    platform_va_end(arguments);
    fn_800325F4(" in \"%s\" on line %d.\n", file, line);
    fn_800325F4("\nAddress:      Back Chain    LR Save\n");
    for (depth = 0, frame = (StackFrame*)fn_80032254(); frame && (unsigned)frame != 0xFFFFFFFF && depth++ < 16;
         frame = frame->back)
        fn_800325F4("0x%08x:   0x%08x    0x%08x\n", frame, frame->back, frame->lr);
    fn_8001A2A0();
}

ErrorHandler fn_800327A0(unsigned short error, ErrorHandler handler) {
    ErrorHandler previous = lbl_80302A10[error];
    lbl_80302A10[error] = handler;
    return previous;
}

void fn_800327BC(unsigned char error, Context* context, unsigned dsisr, unsigned dar) {
    if (!(context->srr1 & SRR1_RECOVERABLE)) {
        fn_800325F4("Non-recoverable Exception %d", error);
    } else {
        if (lbl_80302A10[error]) {
            fn_80034854();
            lbl_80302A10[error](error, context, dsisr, dar);
            fn_80034894();
            fn_80034D38();
            fn_8003217C(context);
        }
        if (error == 8)
            fn_8003217C(context);
        fn_800325F4("Unhandled Exception %d", error);
    }
    fn_800325F4("\n");
    fn_80032280(context);
    fn_800325F4("\nDSISR = 0x%08x                   DAR  = 0x%08x\n", dsisr, dar);
    fn_800325F4("TB = 0x%016llx\n", x_GetTimerTicks__Fv());
    switch (error) {
    case 2:
        fn_800325F4("\nInstruction at 0x%x (read from SRR0) attempted to access invalid address 0x%x (read from DAR)\n",
                    context->srr0, dar);
        break;
    case 3:
        fn_800325F4("\nAttempted to fetch instruction from invalid address 0x%x (read from SRR0)\n", context->srr0);
        break;
    case 5:
        fn_800325F4("\nInstruction at 0x%x (read from SRR0) attempted to access unaligned address 0x%x (read from DAR)\n",
                    context->srr0, dar);
        break;
    case 6:
        fn_800325F4("\nProgram exception : Possible illegal instruction/operation at or around 0x%x (read from SRR0)\n",
                    context->srr0, dar);
        break;
    case 15:
        fn_800325F4("\n");
        fn_800325F4("AI DMA Address =   0x%04x%04x\n", dspInterface[24], dspInterface[25]);
        fn_800325F4("ARAM DMA Address = 0x%04x%04x\n", dspInterface[16], dspInterface[17]);
        fn_800325F4("DI DMA Address =   0x%08x\n", discInterface[5]);
        break;
    }
    fn_800325F4("\nLast interrupt (%d): SRR0 = 0x%08x  TB = 0x%016llx\n", lbl_80320528, lbl_80320524, lbl_80320530);
    fn_8001A2A0();
}
}
