// Vexx (GJXP51) - Dolphin SDK: audio mixer voice allocation
// Range: 0x80017594 - 0x80017A5C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_ax_types.hpp"

extern "C" {
static Voice* firstVoices[PRIORITY_COUNT]; // first and last voice of each priority; 0 is free
static Voice* lastVoices[PRIORITY_COUNT];
static Voice* stolenVoices;

// 0x80017594
// Name from the official library, identified by use; not in the PS2 symbols.
Voice* __AXGetStackHead(u32 priority) { return firstVoices[priority]; }

// 0x800175AC: tell the owners of the voices that ran out of time
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXServiceCallbackStack() {
    Voice* voice;
    for (voice = __AXPopCallbackStack(); voice; voice = __AXPopCallbackStack()) {
        if (voice->priority) {
            if (voice->callback)
                voice->callback(voice);
            __AXRemoveFromStack(voice);
            __AXPushFreeStack(voice);
        }
    }
}

// 0x80017620
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXAllocInit() {
    u32 i;
    stolenVoices = 0;
    for (i = 0; i < PRIORITY_COUNT; i++)
        firstVoices[i] = lastVoices[i] = 0;
}

// 0x800176D4
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXAllocQuit() {
    u32 i;
    stolenVoices = 0;
    for (i = 0; i < PRIORITY_COUNT; i++)
        firstVoices[i] = lastVoices[i] = 0;
}

// 0x80017788: add to the free voices
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXPushFreeStack(Voice* voice) {
    voice->next = firstVoices[0];
    firstVoices[0] = voice;
    voice->priority = 0;
}

static inline Voice* takeFree() {
    Voice* voice;
    voice = firstVoices[0];
    if (voice)
        firstVoices[0] = voice->next;
    return voice;
}

// 0x800177A8
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXPushCallbackStack(Voice* voice) {
    voice->nextStolen = stolenVoices;
    stolenVoices = voice;
}

// 0x800177B8
// Name from the official library, identified by use; not in the PS2 symbols.
Voice* __AXPopCallbackStack() {
    Voice* voice;
    voice = stolenVoices;
    if (voice)
        stolenVoices = voice->nextStolen;
    return voice;
}

// 0x800177D4: take a voice out of its list
// Name from the official library, identified by use; not in the PS2 symbols.
void __AXRemoveFromStack(Voice* voice) {
    u32 priority;
    Voice* first;
    Voice* last;
    priority = voice->priority;
    first = firstVoices[priority];
    last = lastVoices[priority];
    if (first == last) {
        firstVoices[priority] = lastVoices[priority] = 0;
        return;
    }
    if (voice == first) {
        firstVoices[priority] = voice->next;
        firstVoices[priority]->previous = 0;
        return;
    }
    if (voice == last) {
        lastVoices[priority] = voice->previous;
        lastVoices[priority]->next = 0;
        return;
    }
    first = voice->previous;
    last = voice->next;
    first->next = last;
    last->previous = first;
}

static inline void addFirst(Voice* voice, u32 priority) {
    voice->next = firstVoices[priority];
    voice->previous = 0;
    if (voice->next) {
        firstVoices[priority]->previous = voice;
        firstVoices[priority] = voice;
    } else {
        firstVoices[priority] = lastVoices[priority] = voice;
    }
    voice->priority = priority;
}

static inline Voice* takeLast(u32 priority) {
    Voice* voice;
    voice = 0;
    if (firstVoices[priority]) {
        if (firstVoices[priority] == lastVoices[priority]) {
            voice = firstVoices[priority];
            firstVoices[priority] = lastVoices[priority] = 0;
        } else if (lastVoices[priority]) {
            voice = lastVoices[priority];
            lastVoices[priority] = voice->previous;
            lastVoices[priority]->next = 0;
        }
    }
    return voice;
}

// 0x80017868: free a voice
// Name from the official library, identified by use; not in the PS2 symbols.
void AXFreeVoice(Voice* voice) {
    int enabled;
    enabled = OSDisableInterrupts();
    __AXRemoveFromStack(voice);
    if (voice->block.state == 1)
        voice->leavesResidue = 1;
    __AXSetPBDefault(voice);
    __AXPushFreeStack(voice);
    OSRestoreInterrupts(enabled);
}

// 0x800178E8: get a free voice, or steal one of a lower priority
// Name from the official library, identified by use; not in the PS2 symbols.
Voice* AXAcquireVoice(u32 priority, VoiceCallback callback, u32 userData) {
    int enabled;
    Voice* voice;
    u32 i;
    enabled = OSDisableInterrupts();
    voice = takeFree();
    if (voice == 0) {
        for (i = 1; i < priority; i++) {
            voice = takeLast(i);
            if (voice) {
                if (voice->block.state == 1)
                    voice->leavesResidue = 1;
                if (voice->callback)
                    voice->callback(voice);
                break;
            }
        }
    }
    if (voice) {
        addFirst(voice, priority);
        voice->callback = callback;
        voice->userData = userData;
        __AXSetPBDefault(voice);
    }
    OSRestoreInterrupts(enabled);
    return voice;
}
}
