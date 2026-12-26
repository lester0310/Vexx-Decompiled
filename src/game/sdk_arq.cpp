// Vexx (GJXP51) - Dolphin SDK: audio RAM transfer queue (ARQ)
// Range: 0x8014F8D4 - 0x8014FC68
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

struct Request {
    Request* next;                      // 0
    u32 owner;                          // 4
    u32 type;                           // 8
    u32 priority;                       // 12
    u32 source;                         // 16
    u32 destination;                    // 20
    u32 length;                         // 24
    void (*callback)(u32 request);      // 28
};
typedef void (*RequestCallback)(u32 request);

extern "C" {
Request* __ARQRequestQueueHi;           // first urgent request
Request* __ARQRequestTailHi;           // last urgent request
Request* __ARQRequestQueueLo;           // first normal request
Request* __ARQRequestTailLo;           // last normal request
int lbl_803206A0; // INFERRED: nothing reads it; retail leaves room for it here
int lbl_803206A4; // INFERRED: nothing reads it; retail leaves room for it here
Request* __ARQRequestPendingHi;           // urgent request in progress
Request* __ARQRequestPendingLo;           // normal request in progress
RequestCallback __ARQCallbackHi;    // callback of the urgent request
RequestCallback __ARQCallbackLo;    // callback of the normal request
u32 __ARQChunkSize;                // bytes sent at a time for a normal request
int __ARQ_init_flag;                // initialized

void* ARRegisterDMACallback(void (*callback)());
void ARStartDMA(u32 type, u32 mainAddress, u32 audioAddress, u32 length);

// 0x8014F8D4: send the next part of the normal queue
// Name from the official library, identified by use; not in the PS2 symbols.
void __ARQServiceQueueLo() {
    if (__ARQRequestPendingLo == 0 && __ARQRequestQueueLo) {
        __ARQRequestPendingLo = __ARQRequestQueueLo;
        __ARQRequestQueueLo = __ARQRequestQueueLo->next;
    }
    if (__ARQRequestPendingLo) {
        if (__ARQRequestPendingLo->length <= __ARQChunkSize) {
            if (__ARQRequestPendingLo->type == 0)
                ARStartDMA(__ARQRequestPendingLo->type, __ARQRequestPendingLo->source, __ARQRequestPendingLo->destination, __ARQRequestPendingLo->length);
            else
                ARStartDMA(__ARQRequestPendingLo->type, __ARQRequestPendingLo->destination, __ARQRequestPendingLo->source, __ARQRequestPendingLo->length);
            __ARQCallbackLo = __ARQRequestPendingLo->callback;
        } else if (__ARQRequestPendingLo->type == 0) {
            ARStartDMA(__ARQRequestPendingLo->type, __ARQRequestPendingLo->source, __ARQRequestPendingLo->destination, __ARQChunkSize);
        } else {
            ARStartDMA(__ARQRequestPendingLo->type, __ARQRequestPendingLo->destination, __ARQRequestPendingLo->source, __ARQChunkSize);
        }
        __ARQRequestPendingLo->length -= __ARQChunkSize;
        __ARQRequestPendingLo->source += __ARQChunkSize;
        __ARQRequestPendingLo->destination += __ARQChunkSize;
    }
}

// 0x8014F9D4: used for requests without a callback
// Name from the official library, identified by use; not in the PS2 symbols.
void __ARQCallbackHack(u32) {}

static inline void SendUrgent() {
    if (__ARQRequestQueueHi) {
        if (__ARQRequestQueueHi->type == 0)
            ARStartDMA(__ARQRequestQueueHi->type, __ARQRequestQueueHi->source, __ARQRequestQueueHi->destination, __ARQRequestQueueHi->length);
        else
            ARStartDMA(__ARQRequestQueueHi->type, __ARQRequestQueueHi->destination, __ARQRequestQueueHi->source, __ARQRequestQueueHi->length);
        __ARQCallbackHi = __ARQRequestQueueHi->callback;
        __ARQRequestPendingHi = __ARQRequestQueueHi;
        __ARQRequestQueueHi = __ARQRequestQueueHi->next;
    }
}

// 0x8014F9D8: a transfer ended
// Name from the official library, identified by use; not in the PS2 symbols.
void __ARQInterruptServiceRoutine() {
    if (__ARQCallbackHi) {
        __ARQCallbackHi((u32)__ARQRequestPendingHi);
        __ARQRequestPendingHi = 0;
        __ARQCallbackHi = 0;
    } else if (__ARQCallbackLo) {
        __ARQCallbackLo((u32)__ARQRequestPendingLo);
        __ARQRequestPendingLo = 0;
        __ARQCallbackLo = 0;
    }
    SendUrgent();
    if (__ARQRequestPendingHi == 0)
        __ARQServiceQueueLo();
}

// 0x8014FAA4: start the queue
// Name from the official library, identified by use; not in the PS2 symbols.
void ARQInit() {
    if (__ARQ_init_flag == 1)
        return;
    __ARQRequestQueueHi = __ARQRequestQueueLo = 0;
    __ARQChunkSize = 0x1000;
    ARRegisterDMACallback(__ARQInterruptServiceRoutine);
    __ARQRequestPendingHi = 0;
    __ARQRequestPendingLo = 0;
    __ARQCallbackHi = 0;
    __ARQCallbackLo = 0;
    __ARQ_init_flag = 1;
}

// 0x8014FB0C: add a request
// Name from the official library, identified by use; not in the PS2 symbols.
void ARQPostRequest(Request* request, u32 owner, u32 type, u32 priority, u32 source, u32 destination, u32 length,
                 RequestCallback callback) {
    request->next = 0;
    request->owner = owner;
    request->type = type;
    request->source = source;
    request->destination = destination;
    request->length = length;
    if (callback)
        request->callback = callback;
    else
        request->callback = __ARQCallbackHack;
    int enabled = OSDisableInterrupts();
    switch (priority) {
    case 0:
        if (__ARQRequestQueueLo)
            __ARQRequestTailLo->next = request;
        else
            __ARQRequestQueueLo = request;
        __ARQRequestTailLo = request;
        break;
    case 1:
        if (__ARQRequestQueueHi)
            __ARQRequestTailHi->next = request;
        else
            __ARQRequestQueueHi = request;
        __ARQRequestTailHi = request;
        break;
    }
    if (__ARQRequestPendingHi == 0 && __ARQRequestPendingLo == 0) {
        SendUrgent();
        if (__ARQRequestPendingHi == 0)
            __ARQServiceQueueLo();
    }
    OSRestoreInterrupts(enabled);
}
}
