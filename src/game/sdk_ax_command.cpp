// Vexx (GJXP51) - Dolphin SDK: audio mixer command lists
// Range: 0x80017EF0 - 0x80018620
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_ax_types.hpp"

extern "C" {
extern u16 lbl_8029CC60[];              // compressor table

static u16 commands[2][384] __attribute__((aligned(32)));
static u32 commandFrame;
static u16* volatile nextCommand;
static u32 cycles;
static u32 compresses;
u32 lbl_803202E8;

#define PUT(value)                    \
    {                                 \
        u32 command = value;          \
        *nextCommand = (u16)command;  \
        nextCommand++;                \
    }

#define PUT_ADDRESS(value)                        \
    *nextCommand = (u16)((u32)(value) >> 16); \
    nextCommand++;                                \
    *nextCommand = (u16)(u32)(value);         \
    nextCommand++

// 0x80017EF0
u32 fn_80017EF0() { return cycles; }

// 0x80017EF8: the finished list; the other one is next
u32 fn_80017EF8() {
    u32 address;
    address = (u32)commands[commandFrame];
    commandFrame++;
    commandFrame &= 1;
    nextCommand = commands[commandFrame];
    return address;
}

// 0x80017F34: write the commands of one frame
void fn_80017F34(void* surround, void* stereo) {
    u32 address;
    u16* start;
    start = nextCommand;
    cycles = 425;
    address = fn_80018CE0();
    PUT(0);
    PUT_ADDRESS(address);
    cycles += 11844;
    switch (lbl_803202E8) {
    case 0:
        PUT(7);
        PUT_ADDRESS((u32)surround);
        cycles += 1350;
        break;
    case 1:
        PUT(17);
        PUT_ADDRESS((u32)surround);
        cycles += 1510;
        break;
    case 2:
        break;
    }
    address = fn_80019B14();
    PUT(2);
    PUT_ADDRESS(address);
    PUT(3);
    if (lbl_803202E8 == 2) {
        fn_80017B50(&address);
        if (address) {
            PUT(19);
            PUT_ADDRESS(address);
            fn_80017B84(&address);
            PUT_ADDRESS(address);
            fn_80017BA4(&address);
            PUT_ADDRESS(address);
            fn_80017BC0(&address);
            PUT_ADDRESS(address);
            fn_80017BE0(&address);
            PUT_ADDRESS(address);
            fn_80017C00(&address);
            PUT_ADDRESS(address);
            cycles += 3565;
        }
        PUT(16);
        fn_80017C70(&address);
        PUT_ADDRESS(address);
        fn_80017C8C(&address);
        PUT_ADDRESS(address);
        cycles += 3565;
    } else {
        fn_80017B50(&address);
        if (address) {
            PUT(4);
            PUT_ADDRESS(address);
            fn_80017BA4(&address);
            PUT_ADDRESS(address);
            cycles += 3565;
        }
        fn_80017C20(&address);
        if (address) {
            PUT(5);
            cycles += 3565;
            PUT_ADDRESS(address);
            fn_80017C54(&address);
            PUT_ADDRESS(address);
        }
    }
    if (compresses) {
        PUT(18);
        PUT(0x8000);
        PUT(10);
        PUT_ADDRESS((u32)lbl_8029CC60);
        cycles += 3000;
    }
    PUT(14);
    PUT_ADDRESS((u32)surround);
    PUT_ADDRESS((u32)stereo);
    cycles += 10000;
    PUT(15);
    cycles += 2;
    fn_80031814(start, sizeof(commands[0]));
}

// 0x800185E4
void fn_800185E4() {
    lbl_803202E8 = 0;
    commandFrame = 0;
    nextCommand = commands[0];
    compresses = 1;
}

// 0x80018608
void fn_80018608() {}

// 0x8001860C
void fn_8001860C(u32 mode) {
    if (lbl_803202E8 == mode)
        return;
    lbl_803202E8 = mode;
}
}
