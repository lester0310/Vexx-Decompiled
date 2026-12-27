// Vexx (GJXP51) - Dolphin SDK: DVD waiting queue
// Range: 0x8002412C - 0x80024324
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dvd_types.hpp"

extern "C" {
struct QueueLink {
    DvdCommand* next;
    DvdCommand* previous;
};
QueueLink WaitingQueue[4]; // one ring for each priority

// 0x8002412C
// Name from the official library, identified by use; not in the PS2 symbols.
void __DVDClearWaitingQueue() {
    u32 i;
    DvdCommand* queue;
    for (i = 0; i < 4; i++) {
        queue = (DvdCommand*)&WaitingQueue[i];
        queue->next = queue;
        queue->previous = queue;
    }
}

// 0x80024164
// Name from the official library, identified by use; not in the PS2 symbols.
int __DVDPushWaitingQueue(s32 priority, DvdCommand* command) {
    int enabled;
    DvdCommand* queue;
    enabled = OSDisableInterrupts();
    queue = (DvdCommand*)&WaitingQueue[priority];
    queue->previous->next = command;
    command->previous = queue->previous;
    command->next = queue;
    queue->previous = command;
    OSRestoreInterrupts(enabled);
    return 1;
}

static inline DvdCommand* takeFirst(s32 priority) {
    DvdCommand* first;
    int enabled;
    DvdCommand* queue;
    enabled = OSDisableInterrupts();
    queue = (DvdCommand*)&WaitingQueue[priority];
    first = queue->next;
    queue->next = first->next;
    first->next->previous = queue;
    OSRestoreInterrupts(enabled);
    first->next = 0;
    first->previous = 0;
    return first;
}

// 0x800241CC
// Name from the official library, identified by use; not in the PS2 symbols.
DvdCommand* __DVDPopWaitingQueue() {
    u32 i;
    int enabled;
    DvdCommand* queue;
    enabled = OSDisableInterrupts();
    for (i = 0; i < 4; i++) {
        queue = (DvdCommand*)&WaitingQueue[i];
        if (queue->next != queue) {
            OSRestoreInterrupts(enabled);
            return takeFirst((s32)i);
        }
    }
    OSRestoreInterrupts(enabled);
    return 0;
}

// 0x8002426C: tells if a command is waiting
// Name from the official library, identified by use; not in the PS2 symbols.
int __DVDCheckWaitingQueue() {
    u32 i;
    int enabled;
    DvdCommand* queue;
    enabled = OSDisableInterrupts();
    for (i = 0; i < 4; i++) {
        queue = (DvdCommand*)&WaitingQueue[i];
        if (queue->next != queue) {
            OSRestoreInterrupts(enabled);
            return 1;
        }
    }
    OSRestoreInterrupts(enabled);
    return 0;
}

// 0x800242C4
// Name from the official library, identified by use; not in the PS2 symbols.
int __DVDDequeueWaitingQueue(DvdCommand* command) {
    int enabled;
    DvdCommand* previous;
    DvdCommand* next;
    enabled = OSDisableInterrupts();
    previous = command->previous;
    next = command->next;
    if (previous == 0 || next == 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    previous->next = next;
    next->previous = previous;
    OSRestoreInterrupts(enabled);
    return 1;
}
}

// The names of the commands and three texts of a function that the original linker removed. Nothing reads them, and a port can drop them.
extern "C" {
const char* CommandNames[] = {
    "",
    "READ",
    "SEEK",
    "CHANGE_DISK",
    "BSREAD",
    "READID",
    "INITSTREAM",
    "CANCELSTREAM",
    "STOP_STREAM_AT_END",
    "REQUEST_AUDIO_ERROR",
    "REQUEST_PLAY_ADDR",
    "REQUEST_START_ADDR",
    "REQUEST_LENGTH",
    "AUDIO_BUFFER_CONFIG",
    "INQUIRY",
    "BS_CHANGE_DISK",
};
char lbl_802A0F04[36] = "==== DVD Waiting Queue Status ====\n";
char lbl_802A0F28[15] = "< Queue #%d > ";
char lbl_802A0F38[21] = "0x%08x: Command: %s ";
char lbl_802A0F50[43] = "Disk offset: %d, Length: %d, Addr: 0x%08x\n";
}

// INFERRED: nothing reads these. The original linker removed the functions that used them, but not the data.
char lbl_8031FEB4[8] = "None\n";
char lbl_8031FEBC[4] = "\n";
