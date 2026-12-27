// Vexx (GJXP51) - Dolphin SDK: DSP control
// Range: 0x80020A18 - 0x80020CF4
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dsp_types.hpp"

extern "C" {
int __DSP_init_flag; // the library is set up

// 0x80020A18: tells if the DSP has not read the last mail
// Name from the official library, identified by use; not in the PS2 symbols.
u32 DSPCheckMailToDSP() { return (u32)(dspInterface[0] & (1 << 15)) >> 15; }

// 0x80020A28: tells if the DSP sent a mail
// Name from the official library, identified by use; not in the PS2 symbols.
u32 DSPCheckMailFromDSP() { return (u32)(dspInterface[2] & (1 << 15)) >> 15; }

// 0x80020A38
// Name from the official library, identified by use; not in the PS2 symbols.
u32 DSPReadMailFromDSP() { return (dspInterface[2] << 16) | dspInterface[3]; }

// 0x80020A50
// Name from the official library, identified by use; not in the PS2 symbols.
void DSPSendMailToDSP(u32 mail) {
    dspInterface[0] = (u16)(mail >> 16);
    dspInterface[1] = (u16)(mail & 0xFFFF);
}

// 0x80020A64
// Name from the official library, identified by use; not in the PS2 symbols.
void DSPInit() {
    int enabled;
    u16 control;
    __DSP_debug_printf("DSPInit(): Build Date: %s %s\n", "Dec 17 2001", "18:25:00");
    if (__DSP_init_flag == 1)
        return;
    enabled = OSDisableInterrupts();
    __OSSetInterruptHandler(7, __DSPHandler);
    __OSUnmaskInterrupts(0x1000000);
    control = dspInterface[5];
    control = (u16)((control & ~0xA8) | 0x800);
    dspInterface[5] = control;
    control = dspInterface[5];
    control = (u16)(control & ~0xAC);
    dspInterface[5] = control;
    __DSP_tmp_task = 0;
    __DSP_curr_task = 0;
    __DSP_last_task = 0;
    __DSP_first_task = 0;
    __DSP_init_flag = 1;
    OSRestoreInterrupts(enabled);
}

// 0x80020B1C
// Name from the official library, identified by use; not in the PS2 symbols.
int DSPCheckInit() { return __DSP_init_flag; }

// 0x80020B24
// Name from the official library, identified by use; not in the PS2 symbols.
void DSPReset() {
    int enabled;
    u16 control;
    enabled = OSDisableInterrupts();
    control = dspInterface[5];
    control = (u16)((control & ~0xA8) | 0x801);
    dspInterface[5] = control;
    __DSP_init_flag = 0;
    OSRestoreInterrupts(enabled);
}

// 0x80020B6C
// Name from the official library, identified by use; not in the PS2 symbols.
void DSPHalt() {
    int enabled;
    u16 control;
    enabled = OSDisableInterrupts();
    control = dspInterface[5];
    control = (u16)((control & ~0xA8) | 4);
    dspInterface[5] = control;
    OSRestoreInterrupts(enabled);
}

// 0x80020BAC
// Name from the official library, identified by use; not in the PS2 symbols.
u32 DSPGetDMAStatus() { return (u32)(dspInterface[5] & 0x200); }

// 0x80020BBC
// Name from the official library, identified by use; not in the PS2 symbols.
DspTask* DSPAddTask(DspTask* task) {
    int enabled;
    enabled = OSDisableInterrupts();
    __DSP_insert_task(task);
    task->state = 0;
    task->flags = 1;
    OSRestoreInterrupts(enabled);
    if (task == __DSP_first_task)
        __DSP_boot_task(task);
    return task;
}

static inline void interruptDsp() {
    int enabled;
    u16 control;
    enabled = OSDisableInterrupts();
    control = dspInterface[5];
    control = (u16)((control & ~0xA8) | 2);
    dspInterface[5] = control;
    OSRestoreInterrupts(enabled);
}

// 0x80020C2C: runs a task before the others
// Name from the official library, identified by use; not in the PS2 symbols.
DspTask* DSPAssertTask(DspTask* task) {
    int enabled;
    enabled = OSDisableInterrupts();
    if (__DSP_curr_task == task) {
        __DSP_rude_task = task;
        __DSP_rude_task_pending = 1;
        OSRestoreInterrupts(enabled);
        return task;
    }
    if (task->priority < __DSP_curr_task->priority) {
        __DSP_rude_task = task;
        __DSP_rude_task_pending = 1;
        if (__DSP_curr_task->state == 1)
            interruptDsp();
        OSRestoreInterrupts(enabled);
        return task;
    }
    OSRestoreInterrupts(enabled);
    return 0;
}
}

// INFERRED: nothing reads them; retail leaves room for them here
int lbl_80320368;
int lbl_8032036C;
