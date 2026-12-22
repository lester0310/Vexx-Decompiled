// Vexx (GJXP51) - Dolphin SDK: DSP control
// Range: 0x80020A18 - 0x80020CF4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dsp_types.hpp"

extern "C" {
extern int lbl_80320360; // the library is set up

// 0x80020A18: tells if the DSP has not read the last mail
u32 fn_80020A18() { return (u32)(dspInterface[0] & (1 << 15)) >> 15; }

// 0x80020A28: tells if the DSP sent a mail
u32 fn_80020A28() { return (u32)(dspInterface[2] & (1 << 15)) >> 15; }

// 0x80020A38
u32 fn_80020A38() { return (dspInterface[2] << 16) | dspInterface[3]; }

// 0x80020A50
void fn_80020A50(u32 mail) {
    dspInterface[0] = (u16)(mail >> 16);
    dspInterface[1] = (u16)(mail & 0xFFFF);
}

// 0x80020A64
void fn_80020A64() {
    int enabled;
    u16 control;
    fn_80020CF4("DSPInit(): Build Date: %s %s\n", "Dec 17 2001", "18:25:00");
    if (lbl_80320360 == 1)
        return;
    enabled = fn_80032A14();
    fn_80032A60(7, fn_80020D44);
    fn_80032E64(0x1000000);
    control = dspInterface[5];
    control = (u16)((control & ~0xA8) | 0x800);
    dspInterface[5] = control;
    control = dspInterface[5];
    control = (u16)(control & ~0xAC);
    dspInterface[5] = control;
    lbl_8032037C = 0;
    lbl_80320388 = 0;
    lbl_80320380 = 0;
    lbl_80320384 = 0;
    lbl_80320360 = 1;
    fn_80032A3C(enabled);
}

// 0x80020B1C
int fn_80020B1C() { return lbl_80320360; }

// 0x80020B24
void fn_80020B24() {
    int enabled;
    u16 control;
    enabled = fn_80032A14();
    control = dspInterface[5];
    control = (u16)((control & ~0xA8) | 0x801);
    dspInterface[5] = control;
    lbl_80320360 = 0;
    fn_80032A3C(enabled);
}

// 0x80020B6C
void fn_80020B6C() {
    int enabled;
    u16 control;
    enabled = fn_80032A14();
    control = dspInterface[5];
    control = (u16)((control & ~0xA8) | 4);
    dspInterface[5] = control;
    fn_80032A3C(enabled);
}

// 0x80020BAC
u32 fn_80020BAC() { return (u32)(dspInterface[5] & 0x200); }

// 0x80020BBC
DspTask* fn_80020BBC(DspTask* task) {
    int enabled;
    enabled = fn_80032A14();
    fn_80021494(task);
    task->state = 0;
    task->flags = 1;
    fn_80032A3C(enabled);
    if (task == lbl_80320384)
        fn_80021308(task);
    return task;
}

static inline void interruptDsp() {
    int enabled;
    u16 control;
    enabled = fn_80032A14();
    control = dspInterface[5];
    control = (u16)((control & ~0xA8) | 2);
    dspInterface[5] = control;
    fn_80032A3C(enabled);
}

// 0x80020C2C: runs a task before the others
DspTask* fn_80020C2C(DspTask* task) {
    int enabled;
    enabled = fn_80032A14();
    if (lbl_80320388 == task) {
        lbl_80320378 = task;
        lbl_80320374 = 1;
        fn_80032A3C(enabled);
        return task;
    }
    if (task->priority < lbl_80320388->priority) {
        lbl_80320378 = task;
        lbl_80320374 = 1;
        if (lbl_80320388->state == 1)
            interruptDsp();
        fn_80032A3C(enabled);
        return task;
    }
    fn_80032A3C(enabled);
    return 0;
}
}
