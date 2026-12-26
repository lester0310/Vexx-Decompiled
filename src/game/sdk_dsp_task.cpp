// Vexx (GJXP51) - Dolphin SDK: DSP tasks
// Range: 0x80020D44 - 0x800215C8
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dsp_types.hpp"

extern "C" {
// 0x80020D44: the DSP sent a mail about the current task
// Name from the official library, identified by use; not in the PS2 symbols.
void __DSPHandler(s16, Context* context) {
    u32 mail;
    u16 control;
    u16 acknowledged;
    Context exceptionContext;
    control = dspInterface[5];
    acknowledged = (u16)((control & ~0x28) | 0x80);
    dspInterface[5] = acknowledged;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    while (!DSPCheckMailFromDSP())
        ;
    mail = DSPReadMailFromDSP();
    if ((__DSP_curr_task->flags & 2) && mail == 0xDCD10002)
        mail = 0xDCD10003;
    switch (mail) {
    case 0xDCD10000: // started
        __DSP_curr_task->state = 1;
        if (__DSP_curr_task->onInit)
            __DSP_curr_task->onInit(__DSP_curr_task);
        break;
    case 0xDCD10001: // resumed
        __DSP_curr_task->state = 1;
        if (__DSP_curr_task->onResume)
            __DSP_curr_task->onResume(__DSP_curr_task);
        break;
    case 0xDCD10002: // gives up the DSP
        if (__DSP_rude_task_pending) {
            if (__DSP_curr_task == __DSP_rude_task) {
                DSPSendMailToDSP(0xCDD10003);
                while (DSPCheckMailToDSP())
                    ;
                __DSP_rude_task = 0;
                __DSP_rude_task_pending = 0;
                if (__DSP_curr_task->onResume)
                    __DSP_curr_task->onResume(__DSP_curr_task);
            } else {
                DSPSendMailToDSP(0xCDD10001);
                while (DSPCheckMailToDSP())
                    ;
                __DSP_exec_task(__DSP_curr_task, __DSP_rude_task);
                __DSP_curr_task->state = 2;
                __DSP_curr_task = __DSP_rude_task;
                __DSP_rude_task_pending = 0;
                __DSP_rude_task = 0;
            }
        } else if (__DSP_curr_task->next == 0) {
            if (__DSP_curr_task == __DSP_first_task) {
                DSPSendMailToDSP(0xCDD10003);
                while (DSPCheckMailToDSP())
                    ;
                if (__DSP_curr_task->onResume)
                    __DSP_curr_task->onResume(__DSP_curr_task);
            } else {
                DSPSendMailToDSP(0xCDD10001);
                while (DSPCheckMailToDSP())
                    ;
                __DSP_exec_task(__DSP_curr_task, __DSP_first_task);
                __DSP_curr_task->state = 2;
                __DSP_curr_task = __DSP_first_task;
            }
        } else {
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP())
                ;
            __DSP_exec_task(__DSP_curr_task, __DSP_curr_task->next);
            __DSP_curr_task->state = 2;
            __DSP_curr_task = __DSP_curr_task->next;
        }
        break;
    case 0xDCD10003: // ended
        if (__DSP_rude_task_pending) {
            if (__DSP_curr_task->onDone)
                __DSP_curr_task->onDone(__DSP_curr_task);
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP())
                ;
            __DSP_exec_task(0, __DSP_rude_task);
            __DSP_remove_task(__DSP_curr_task);
            __DSP_curr_task = __DSP_rude_task;
            __DSP_rude_task_pending = 0;
            __DSP_rude_task = 0;
        } else if (__DSP_curr_task->next == 0) {
            if (__DSP_curr_task == __DSP_first_task) {
                if (__DSP_curr_task->onDone)
                    __DSP_curr_task->onDone(__DSP_curr_task);
                DSPSendMailToDSP(0xCDD10002);
                while (DSPCheckMailToDSP())
                    ;
                __DSP_curr_task->state = 3;
                __DSP_remove_task(__DSP_curr_task);
            } else {
                if (__DSP_curr_task->onDone)
                    __DSP_curr_task->onDone(__DSP_curr_task);
                DSPSendMailToDSP(0xCDD10001);
                while (DSPCheckMailToDSP())
                    ;
                __DSP_curr_task->state = 3;
                __DSP_exec_task(0, __DSP_first_task);
                __DSP_curr_task = __DSP_first_task;
                __DSP_remove_task(__DSP_last_task);
            }
        } else {
            if (__DSP_curr_task->onDone)
                __DSP_curr_task->onDone(__DSP_curr_task);
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP())
                ;
            __DSP_curr_task->state = 3;
            __DSP_exec_task(0, __DSP_curr_task->next);
            __DSP_curr_task = __DSP_curr_task->next;
            __DSP_remove_task(__DSP_curr_task->previous);
        }
        break;
    case 0xDCD10004: // asks for something
        if (__DSP_curr_task->onRequest)
            __DSP_curr_task->onRequest(__DSP_curr_task);
        break;
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

// 0x80021168: saves one task and loads another
// Name from the official library, identified by use; not in the PS2 symbols.
void __DSP_exec_task(DspTask* current, DspTask* next) {
    if (current) {
        DSPSendMailToDSP((u32)current->dataAddress);
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP(current->dataLength);
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP(current->dataTarget);
        while (DSPCheckMailToDSP())
            ;
    } else {
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP())
            ;
    }
    DSPSendMailToDSP((u32)next->programAddress);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP(next->programLength);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP(next->programTarget);
    while (DSPCheckMailToDSP())
        ;
    if (next->state == 0) {
        DSPSendMailToDSP((u32)next->initVector);
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP())
            ;
    } else {
        DSPSendMailToDSP((u32)next->resumeVector);
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP((u32)next->dataAddress);
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP(next->dataLength);
        while (DSPCheckMailToDSP())
            ;
        DSPSendMailToDSP(next->dataTarget);
        while (DSPCheckMailToDSP())
            ;
    }
}

// 0x80021308: loads the first task
// Name from the official library, identified by use; not in the PS2 symbols.
void __DSP_boot_task(DspTask* task) {
    volatile u32 mail;
    while (!DSPCheckMailFromDSP())
        ;
    mail = DSPReadMailFromDSP();
    DSPSendMailToDSP(0x80F3A001);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP((u32)task->programAddress);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP(0x80F3C002);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP((u32)(task->programTarget & 0xFFFF));
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP(0x80F3A002);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP(task->programLength);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP(0x80F3B002);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP(0);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP(0x80F3D001);
    while (DSPCheckMailToDSP())
        ;
    DSPSendMailToDSP((u32)(0xFFFF & task->initVector));
    while (DSPCheckMailToDSP())
        ;
    __DSP_debug_printf("DSP is booting task: 0x%08X\n", task);
    __DSP_debug_printf("__DSP_boot_task()  : IRAM MMEM ADDR: 0x%08X\n", (u32)task->programAddress);
    __DSP_debug_printf("__DSP_boot_task()  : IRAM DSP ADDR : 0x%08X\n", task->programTarget);
    __DSP_debug_printf("__DSP_boot_task()  : IRAM LENGTH   : 0x%08X\n", task->programLength);
    __DSP_debug_printf("__DSP_boot_task()  : DRAM MMEM ADDR: 0x%08X\n", task->dataLength);
    __DSP_debug_printf("__DSP_boot_task()  : Start Vector  : 0x%08X\n", task->initVector);
}

// 0x80021494: adds a task in order of priority
// Name from the official library, identified by use; not in the PS2 symbols.
void __DSP_insert_task(DspTask* task) {
    DspTask* other;
    if (__DSP_first_task == 0) {
        __DSP_first_task = __DSP_last_task = __DSP_curr_task = task;
        task->next = task->previous = 0;
    } else {
        other = __DSP_first_task;
        while (other) {
            if (task->priority < other->priority) {
                task->previous = other->previous;
                other->previous = task;
                task->next = other;
                if (task->previous == 0)
                    __DSP_first_task = task;
                else
                    task->previous->next = task;
                break;
            }
            other = other->next;
        }
        if (other == 0) {
            __DSP_last_task->next = task;
            task->next = 0;
            task->previous = __DSP_last_task;
            __DSP_last_task = task;
        }
    }
}

// 0x80021534
// Name from the official library, identified by use; not in the PS2 symbols.
void __DSP_remove_task(DspTask* task) {
    task->flags = 0;
    task->state = 3;
    if (__DSP_first_task == task) {
        if (task->next) {
            __DSP_first_task = task->next;
            task->next->previous = 0;
        } else {
            __DSP_first_task = __DSP_last_task = __DSP_curr_task = 0;
        }
    } else if (__DSP_last_task == task) {
        __DSP_last_task = task->previous;
        task->previous->next = 0;
        __DSP_curr_task = __DSP_first_task;
    } else {
        __DSP_curr_task = task->next;
        task->previous->next = task->next;
        task->next->previous = task->previous;
    }
}
}

// Texts of a function that the original linker removed. Nothing reads them, and a port can drop them.
extern "C" {
char lbl_802A08E0[] = "__DSP_add_task() : Added task    : 0x%08X\n";
}

extern "C" {
int lbl_80320370;  // INFERRED: nothing reads it; retail leaves room for it here
int __DSP_rude_task_pending;
DspTask* __DSP_rude_task;
DspTask* __DSP_tmp_task;
DspTask* __DSP_last_task;
DspTask* __DSP_first_task;
DspTask* __DSP_curr_task;
}
