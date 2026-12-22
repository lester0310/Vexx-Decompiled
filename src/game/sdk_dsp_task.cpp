// Vexx (GJXP51) - Dolphin SDK: DSP tasks
// Range: 0x80020D44 - 0x800215C8
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dsp_types.hpp"

extern "C" {
// 0x80020D44: the DSP sent a mail about the current task
void fn_80020D44(s16, Context* context) {
    u32 mail;
    u16 control;
    u16 acknowledged;
    Context exceptionContext;
    control = dspInterface[5];
    acknowledged = (u16)((control & ~0x28) | 0x80);
    dspInterface[5] = acknowledged;
    fn_8003225C(&exceptionContext);
    fn_80032094(&exceptionContext);
    while (!fn_80020A28())
        ;
    mail = fn_80020A38();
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
                fn_80020A50(0xCDD10003);
                while (fn_80020A18())
                    ;
                lbl_80320378 = 0;
                lbl_80320374 = 0;
                if (lbl_80320388->onResume)
                    lbl_80320388->onResume(lbl_80320388);
            } else {
                fn_80020A50(0xCDD10001);
                while (fn_80020A18())
                    ;
                fn_80021168(lbl_80320388, lbl_80320378);
                lbl_80320388->state = 2;
                lbl_80320388 = lbl_80320378;
                lbl_80320374 = 0;
                lbl_80320378 = 0;
            }
        } else if (lbl_80320388->next == 0) {
            if (lbl_80320388 == lbl_80320384) {
                fn_80020A50(0xCDD10003);
                while (fn_80020A18())
                    ;
                if (lbl_80320388->onResume)
                    lbl_80320388->onResume(lbl_80320388);
            } else {
                fn_80020A50(0xCDD10001);
                while (fn_80020A18())
                    ;
                fn_80021168(lbl_80320388, lbl_80320384);
                lbl_80320388->state = 2;
                lbl_80320388 = lbl_80320384;
            }
        } else {
            fn_80020A50(0xCDD10001);
            while (fn_80020A18())
                ;
            fn_80021168(lbl_80320388, lbl_80320388->next);
            lbl_80320388->state = 2;
            lbl_80320388 = lbl_80320388->next;
        }
        break;
    case 0xDCD10003: // ended
        if (lbl_80320374) {
            if (lbl_80320388->onDone)
                lbl_80320388->onDone(lbl_80320388);
            fn_80020A50(0xCDD10001);
            while (fn_80020A18())
                ;
            fn_80021168(0, lbl_80320378);
            fn_80021534(lbl_80320388);
            lbl_80320388 = lbl_80320378;
            lbl_80320374 = 0;
            lbl_80320378 = 0;
        } else if (lbl_80320388->next == 0) {
            if (lbl_80320388 == lbl_80320384) {
                if (lbl_80320388->onDone)
                    lbl_80320388->onDone(lbl_80320388);
                fn_80020A50(0xCDD10002);
                while (fn_80020A18())
                    ;
                lbl_80320388->state = 3;
                fn_80021534(lbl_80320388);
            } else {
                if (lbl_80320388->onDone)
                    lbl_80320388->onDone(lbl_80320388);
                fn_80020A50(0xCDD10001);
                while (fn_80020A18())
                    ;
                lbl_80320388->state = 3;
                fn_80021168(0, lbl_80320384);
                lbl_80320388 = lbl_80320384;
                fn_80021534(lbl_80320380);
            }
        } else {
            if (lbl_80320388->onDone)
                lbl_80320388->onDone(lbl_80320388);
            fn_80020A50(0xCDD10001);
            while (fn_80020A18())
                ;
            lbl_80320388->state = 3;
            fn_80021168(0, lbl_80320388->next);
            lbl_80320388 = lbl_80320388->next;
            fn_80021534(lbl_80320388->previous);
        }
        break;
    case 0xDCD10004: // asks for something
        if (lbl_80320388->onRequest)
            lbl_80320388->onRequest(lbl_80320388);
        break;
    }
    fn_8003225C(&exceptionContext);
    fn_80032094(context);
}

// 0x80021168: saves one task and loads another
void fn_80021168(DspTask* current, DspTask* next) {
    if (current) {
        fn_80020A50((u32)current->dataAddress);
        while (fn_80020A18())
            ;
        fn_80020A50(current->dataLength);
        while (fn_80020A18())
            ;
        fn_80020A50(current->dataTarget);
        while (fn_80020A18())
            ;
    } else {
        fn_80020A50(0);
        while (fn_80020A18())
            ;
        fn_80020A50(0);
        while (fn_80020A18())
            ;
        fn_80020A50(0);
        while (fn_80020A18())
            ;
    }
    fn_80020A50((u32)next->programAddress);
    while (fn_80020A18())
        ;
    fn_80020A50(next->programLength);
    while (fn_80020A18())
        ;
    fn_80020A50(next->programTarget);
    while (fn_80020A18())
        ;
    if (next->state == 0) {
        fn_80020A50((u32)next->initVector);
        while (fn_80020A18())
            ;
        fn_80020A50(0);
        while (fn_80020A18())
            ;
        fn_80020A50(0);
        while (fn_80020A18())
            ;
        fn_80020A50(0);
        while (fn_80020A18())
            ;
    } else {
        fn_80020A50((u32)next->resumeVector);
        while (fn_80020A18())
            ;
        fn_80020A50((u32)next->dataAddress);
        while (fn_80020A18())
            ;
        fn_80020A50(next->dataLength);
        while (fn_80020A18())
            ;
        fn_80020A50(next->dataTarget);
        while (fn_80020A18())
            ;
    }
}

// 0x80021308: loads the first task
void fn_80021308(DspTask* task) {
    volatile u32 mail;
    while (!fn_80020A28())
        ;
    mail = fn_80020A38();
    fn_80020A50(0x80F3A001);
    while (fn_80020A18())
        ;
    fn_80020A50((u32)task->programAddress);
    while (fn_80020A18())
        ;
    fn_80020A50(0x80F3C002);
    while (fn_80020A18())
        ;
    fn_80020A50((u32)(task->programTarget & 0xFFFF));
    while (fn_80020A18())
        ;
    fn_80020A50(0x80F3A002);
    while (fn_80020A18())
        ;
    fn_80020A50(task->programLength);
    while (fn_80020A18())
        ;
    fn_80020A50(0x80F3B002);
    while (fn_80020A18())
        ;
    fn_80020A50(0);
    while (fn_80020A18())
        ;
    fn_80020A50(0x80F3D001);
    while (fn_80020A18())
        ;
    fn_80020A50((u32)(0xFFFF & task->initVector));
    while (fn_80020A18())
        ;
    fn_80020CF4("DSP is booting task: 0x%08X\n", task);
    fn_80020CF4("__DSP_boot_task()  : IRAM MMEM ADDR: 0x%08X\n", (u32)task->programAddress);
    fn_80020CF4("__DSP_boot_task()  : IRAM DSP ADDR : 0x%08X\n", task->programTarget);
    fn_80020CF4("__DSP_boot_task()  : IRAM LENGTH   : 0x%08X\n", task->programLength);
    fn_80020CF4("__DSP_boot_task()  : DRAM MMEM ADDR: 0x%08X\n", task->dataLength);
    fn_80020CF4("__DSP_boot_task()  : Start Vector  : 0x%08X\n", task->initVector);
}

// 0x80021494: adds a task in order of priority
void fn_80021494(DspTask* task) {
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
void fn_80021534(DspTask* task) {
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
