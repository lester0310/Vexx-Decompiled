// Vexx (GJXP51) - Dolphin OS reset button
// Range: 0x8003395C - 0x80033D08
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

typedef void (*ResetCallback)();
struct Context;

#define TICKS_PER_SECOND (BUS_CLOCK / 4)
#define TICKS_PER_MILLISECOND (TICKS_PER_SECOND / 1000)
#define MICROSECONDS_TO_TICKS(n) ((n) * (TICKS_PER_SECOND / 125000) / 8)
#define processorInterface ((volatile unsigned*)0xCC003000)
enum { RESET_RELEASED = 0x10000 };

extern "C" {
extern unsigned BUS_CLOCK : 0x800000F8;
extern unsigned char resetSetting : 0x800030E3;  // minutes before the button state alternates
int OSDisableInterrupts();
int OSRestoreInterrupts(int);
int __OSMaskInterrupts(unsigned);
long long __OSGetSystemTime();
extern long long __OSStartTime;  // time the console started

ResetCallback lbl_80320540;     // called once when the button goes down
int Down;               // button is down
int lbl_80320548;               // last reported state
long long HoldUp;         // time the button came up
long long HoldDown;         // time the button went down

// Name from the official library, identified by use; not in the PS2 symbols.
void __OSResetSWInterruptHandler(short, Context*) {
    HoldDown = __OSGetSystemTime();
    unsigned delay = MICROSECONDS_TO_TICKS(100);
    while (__OSGetSystemTime() - HoldDown < delay && !(processorInterface[0] & RESET_RELEASED))
        ;
    if (!(processorInterface[0] & RESET_RELEASED)) {
        Down = 1;
        lbl_80320548 = 1;
        __OSMaskInterrupts(0x200);
        if (lbl_80320540) {
            ResetCallback callback = lbl_80320540;
            lbl_80320540 = 0;
            callback();
        }
    }
    processorInterface[0] = 2;
}

// Name from the official library, identified by use; not in the PS2 symbols.
int OSGetResetButtonState() {
    int enabled = OSDisableInterrupts();
    int state;
    long long now = __OSGetSystemTime();
    unsigned status = processorInterface[0];
    if (!(status & RESET_RELEASED)) {
        if (!Down) {
            Down = 1;
            state = HoldUp ? 1 : 0;
            HoldDown = now;
        } else {
            state = HoldUp || MICROSECONDS_TO_TICKS(100) < now - HoldDown ? 1 : 0;
        }
    } else if (Down) {
        Down = 0;
        state = lbl_80320548;
        if (state)
            HoldUp = now;
        else
            HoldUp = 0;
    } else if (HoldUp && now - HoldUp < 40 * TICKS_PER_MILLISECOND) {
        state = 1;
    } else {
        state = 0;
        HoldUp = 0;
    }
    lbl_80320548 = state;

    // After the configured delay, alternate two seconds on and two off.
    if (resetSetting & 63) {
        int seconds = (resetSetting & 63) * 60;
        long long deadline = __OSStartTime + (long long)seconds * (long long)TICKS_PER_SECOND;
        if (deadline < now) {
            now -= deadline;
            now /= TICKS_PER_SECOND;
            now /= 2;
            if ((now & 1) == 0)
                state = 1;
            else
                state = 0;
        }
    }
    OSRestoreInterrupts(enabled);
    return state;
}

// Name from the official library, identified by use; not in the PS2 symbols.
int OSGetResetSwitchState() { return OSGetResetButtonState(); }
}
