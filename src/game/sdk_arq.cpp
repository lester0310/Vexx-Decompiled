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
Request* lbl_80320690;           // first urgent request
Request* lbl_80320694;           // last urgent request
Request* lbl_80320698;           // first normal request
Request* lbl_8032069C;           // last normal request
int lbl_803206A0; // INFERRED: nothing reads it; retail leaves room for it here
int lbl_803206A4; // INFERRED: nothing reads it; retail leaves room for it here
Request* lbl_803206A8;           // urgent request in progress
Request* lbl_803206AC;           // normal request in progress
RequestCallback lbl_803206B0;    // callback of the urgent request
RequestCallback lbl_803206B4;    // callback of the normal request
u32 lbl_803206B8;                // bytes sent at a time for a normal request
int lbl_803206BC;                // initialized

void* ARRegisterDMACallback(void (*callback)());
void ARStartDMA(u32 type, u32 mainAddress, u32 audioAddress, u32 length);

// 0x8014F8D4: send the next part of the normal queue
// Name from the official library, identified by use; not in the PS2 symbols.
void __ARQServiceQueueLo() {
    if (lbl_803206AC == 0 && lbl_80320698) {
        lbl_803206AC = lbl_80320698;
        lbl_80320698 = lbl_80320698->next;
    }
    if (lbl_803206AC) {
        if (lbl_803206AC->length <= lbl_803206B8) {
            if (lbl_803206AC->type == 0)
                ARStartDMA(lbl_803206AC->type, lbl_803206AC->source, lbl_803206AC->destination, lbl_803206AC->length);
            else
                ARStartDMA(lbl_803206AC->type, lbl_803206AC->destination, lbl_803206AC->source, lbl_803206AC->length);
            lbl_803206B4 = lbl_803206AC->callback;
        } else if (lbl_803206AC->type == 0) {
            ARStartDMA(lbl_803206AC->type, lbl_803206AC->source, lbl_803206AC->destination, lbl_803206B8);
        } else {
            ARStartDMA(lbl_803206AC->type, lbl_803206AC->destination, lbl_803206AC->source, lbl_803206B8);
        }
        lbl_803206AC->length -= lbl_803206B8;
        lbl_803206AC->source += lbl_803206B8;
        lbl_803206AC->destination += lbl_803206B8;
    }
}

// 0x8014F9D4: used for requests without a callback
// Name from the official library, identified by use; not in the PS2 symbols.
void __ARQCallbackHack(u32) {}

static inline void SendUrgent() {
    if (lbl_80320690) {
        if (lbl_80320690->type == 0)
            ARStartDMA(lbl_80320690->type, lbl_80320690->source, lbl_80320690->destination, lbl_80320690->length);
        else
            ARStartDMA(lbl_80320690->type, lbl_80320690->destination, lbl_80320690->source, lbl_80320690->length);
        lbl_803206B0 = lbl_80320690->callback;
        lbl_803206A8 = lbl_80320690;
        lbl_80320690 = lbl_80320690->next;
    }
}

// 0x8014F9D8: a transfer ended
// Name from the official library, identified by use; not in the PS2 symbols.
void __ARQInterruptServiceRoutine() {
    if (lbl_803206B0) {
        lbl_803206B0((u32)lbl_803206A8);
        lbl_803206A8 = 0;
        lbl_803206B0 = 0;
    } else if (lbl_803206B4) {
        lbl_803206B4((u32)lbl_803206AC);
        lbl_803206AC = 0;
        lbl_803206B4 = 0;
    }
    SendUrgent();
    if (lbl_803206A8 == 0)
        __ARQServiceQueueLo();
}

// 0x8014FAA4: start the queue
// Name from the official library, identified by use; not in the PS2 symbols.
void ARQInit() {
    if (lbl_803206BC == 1)
        return;
    lbl_80320690 = lbl_80320698 = 0;
    lbl_803206B8 = 0x1000;
    ARRegisterDMACallback(__ARQInterruptServiceRoutine);
    lbl_803206A8 = 0;
    lbl_803206AC = 0;
    lbl_803206B0 = 0;
    lbl_803206B4 = 0;
    lbl_803206BC = 1;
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
        if (lbl_80320698)
            lbl_8032069C->next = request;
        else
            lbl_80320698 = request;
        lbl_8032069C = request;
        break;
    case 1:
        if (lbl_80320690)
            lbl_80320694->next = request;
        else
            lbl_80320690 = request;
        lbl_80320694 = request;
        break;
    }
    if (lbl_803206A8 == 0 && lbl_803206AC == 0) {
        SendUrgent();
        if (lbl_803206A8 == 0)
            __ARQServiceQueueLo();
    }
    OSRestoreInterrupts(enabled);
}
}
