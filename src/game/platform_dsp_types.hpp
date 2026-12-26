// Vexx (GJXP51) - types and functions shared by the Dolphin DSP files
#pragma once

#include "game/platform_dolphin_sdk_types.hpp"

struct DspTask {
    volatile u32 state;                 // 0
    volatile u32 priority;              // 4
    volatile u32 flags;                 // 8
    u16* programAddress;                // 12
    u32 programLength;                  // 16
    u32 programTarget;                  // 20
    u16* dataAddress;                   // 24
    u32 dataLength;                     // 28
    u32 dataTarget;                     // 32
    u16 initVector;                     // 36
    u16 resumeVector;                   // 38
    void (*onInit)(void* task);         // 40
    void (*onResume)(void* task);       // 44
    void (*onDone)(void* task);         // 48
    void (*onRequest)(void* task);      // 52
    DspTask* next;                      // 56
    DspTask* previous;                  // 60
    s64 contextTime;                    // 64
    s64 taskTime;                       // 72
};

extern "C" {
extern int __DSP_rude_task_pending;                // an urgent task is waiting
extern DspTask* __DSP_rude_task;           // the urgent task
extern DspTask* __DSP_tmp_task;           // unused
extern DspTask* __DSP_last_task;           // last task
extern DspTask* __DSP_first_task;           // first task
extern DspTask* __DSP_curr_task;           // current task

u32 DSPCheckMailToDSP();
u32 DSPCheckMailFromDSP();
u32 DSPReadMailFromDSP();
void DSPSendMailToDSP(u32 mail);
void __DSP_debug_printf(const char* format, ...);
void __DSPHandler(s16 interrupt, Context* context);
void __DSP_exec_task(DspTask* current, DspTask* next);
void __DSP_boot_task(DspTask* task);
void __DSP_insert_task(DspTask* task);
void __DSP_remove_task(DspTask* task);
}
