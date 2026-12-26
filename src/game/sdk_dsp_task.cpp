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
    if ((lbl_80320388->flags & 2) && mail == 0xDCD10002)
        mail = 0xDCD10003;
    switch (mail) {
    case 0xDCD10000: // started
        lbl_80320388->state = 1;
        if (lbl_80320388->onInit)
            lbl_80320388->onInit(lbl_80320388);
        break;
    case 0xDCD10001: // resumed
        lbl_80320388->state = 1;
        if (lbl_80320388->onResume)
            lbl_80320388->onResume(lbl_80320388);
        break;
    case 0xDCD10002: // gives up the DSP
        if (lbl_80320374) {
            if (lbl_80320388 == lbl_80320378) {
                DSPSendMailToDSP(0xCDD10003);
                while (DSPCheckMailToDSP())
                    ;
                lbl_80320378 = 0;
                lbl_80320374 = 0;
                if (lbl_80320388->onResume)
                    lbl_80320388->onResume(lbl_80320388);
            } else {
                DSPSendMailToDSP(0xCDD10001);
                while (DSPCheckMailToDSP())
                    ;
                __DSP_exec_task(lbl_80320388, lbl_80320378);
                lbl_80320388->state = 2;
                lbl_80320388 = lbl_80320378;
                lbl_80320374 = 0;
                lbl_80320378 = 0;
            }
        } else if (lbl_80320388->next == 0) {
            if (lbl_80320388 == lbl_80320384) {
                DSPSendMailToDSP(0xCDD10003);
                while (DSPCheckMailToDSP())
                    ;
                if (lbl_80320388->onResume)
                    lbl_80320388->onResume(lbl_80320388);
            } else {
                DSPSendMailToDSP(0xCDD10001);
                while (DSPCheckMailToDSP())
                    ;
                __DSP_exec_task(lbl_80320388, lbl_80320384);
                lbl_80320388->state = 2;
                lbl_80320388 = lbl_80320384;
            }
        } else {
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP())
                ;
            __DSP_exec_task(lbl_80320388, lbl_80320388->next);
            lbl_80320388->state = 2;
            lbl_80320388 = lbl_80320388->next;
        }
        break;
    case 0xDCD10003: // ended
        if (lbl_80320374) {
            if (lbl_80320388->onDone)
                lbl_80320388->onDone(lbl_80320388);
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP())
                ;
            __DSP_exec_task(0, lbl_80320378);
            __DSP_remove_task(lbl_80320388);
            lbl_80320388 = lbl_80320378;
            lbl_80320374 = 0;
            lbl_80320378 = 0;
        } else if (lbl_80320388->next == 0) {
            if (lbl_80320388 == lbl_80320384) {
                if (lbl_80320388->onDone)
                    lbl_80320388->onDone(lbl_80320388);
                DSPSendMailToDSP(0xCDD10002);
                while (DSPCheckMailToDSP())
                    ;
                lbl_80320388->state = 3;
                __DSP_remove_task(lbl_80320388);
            } else {
                if (lbl_80320388->onDone)
                    lbl_80320388->onDone(lbl_80320388);
                DSPSendMailToDSP(0xCDD10001);
                while (DSPCheckMailToDSP())
                    ;
                lbl_80320388->state = 3;
                __DSP_exec_task(0, lbl_80320384);
                lbl_80320388 = lbl_80320384;
                __DSP_remove_task(lbl_80320380);
            }
        } else {
            if (lbl_80320388->onDone)
                lbl_80320388->onDone(lbl_80320388);
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP())
                ;
            lbl_80320388->state = 3;
            __DSP_exec_task(0, lbl_80320388->next);
            lbl_80320388 = lbl_80320388->next;
            __DSP_remove_task(lbl_80320388->previous);
        }
        break;
    case 0xDCD10004: // asks for something
        if (lbl_80320388->onRequest)
            lbl_80320388->onRequest(lbl_80320388);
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
    if (lbl_80320384 == 0) {
        lbl_80320384 = lbl_80320380 = lbl_80320388 = task;
        task->next = task->previous = 0;
    } else {
        other = lbl_80320384;
        while (other) {
            if (task->priority < other->priority) {
                task->previous = other->previous;
                other->previous = task;
                task->next = other;
                if (task->previous == 0)
                    lbl_80320384 = task;
                else
                    task->previous->next = task;
                break;
            }
            other = other->next;
        }
        if (other == 0) {
            lbl_80320380->next = task;
            task->next = 0;
            task->previous = lbl_80320380;
            lbl_80320380 = task;
        }
    }
}

// 0x80021534
// Name from the official library, identified by use; not in the PS2 symbols.
void __DSP_remove_task(DspTask* task) {
    task->flags = 0;
    task->state = 3;
    if (lbl_80320384 == task) {
        if (task->next) {
            lbl_80320384 = task->next;
            task->next->previous = 0;
        } else {
            lbl_80320384 = lbl_80320380 = lbl_80320388 = 0;
        }
    } else if (lbl_80320380 == task) {
        lbl_80320380 = task->previous;
        task->previous->next = 0;
        lbl_80320388 = lbl_80320384;
    } else {
        lbl_80320388 = task->next;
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
int lbl_80320374;
DspTask* lbl_80320378;
DspTask* lbl_8032037C;
DspTask* lbl_80320380;
DspTask* lbl_80320384;
DspTask* lbl_80320388;
}
