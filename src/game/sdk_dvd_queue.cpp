// Vexx (GJXP51) - Dolphin SDK: DVD waiting queue
// Range: 0x8002412C - 0x80024324
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dvd_types.hpp"

extern "C" {
struct QueueLink {
    DvdCommand* next;
    DvdCommand* previous;
};
QueueLink lbl_80302218[4]; // one ring for each priority

// 0x8002412C
void fn_8002412C() {
    u32 i;
    DvdCommand* queue;
    for (i = 0; i < 4; i++) {
        queue = (DvdCommand*)&lbl_80302218[i];
        queue->next = queue;
        queue->previous = queue;
    }
}

// 0x80024164
int fn_80024164(s32 priority, DvdCommand* command) {
    int enabled;
    DvdCommand* queue;
    enabled = fn_80032A14();
    queue = (DvdCommand*)&lbl_80302218[priority];
    queue->previous->next = command;
    command->previous = queue->previous;
    command->next = queue;
    queue->previous = command;
    fn_80032A3C(enabled);
    return 1;
}

static inline DvdCommand* takeFirst(s32 priority) {
    DvdCommand* first;
    int enabled;
    DvdCommand* queue;
    enabled = fn_80032A14();
    queue = (DvdCommand*)&lbl_80302218[priority];
    first = queue->next;
    queue->next = first->next;
    first->next->previous = queue;
    fn_80032A3C(enabled);
    first->next = 0;
    first->previous = 0;
    return first;
}

// 0x800241CC
DvdCommand* fn_800241CC() {
    u32 i;
    int enabled;
    DvdCommand* queue;
    enabled = fn_80032A14();
    for (i = 0; i < 4; i++) {
        queue = (DvdCommand*)&lbl_80302218[i];
        if (queue->next != queue) {
            fn_80032A3C(enabled);
            return takeFirst((s32)i);
        }
    }
    fn_80032A3C(enabled);
    return 0;
}

// 0x8002426C: tells if a command is waiting
int fn_8002426C() {
    u32 i;
    int enabled;
    DvdCommand* queue;
    enabled = fn_80032A14();
    for (i = 0; i < 4; i++) {
        queue = (DvdCommand*)&lbl_80302218[i];
        if (queue->next != queue) {
            fn_80032A3C(enabled);
            return 1;
        }
    }
    fn_80032A3C(enabled);
    return 0;
}

// 0x800242C4
int fn_800242C4(DvdCommand* command) {
    int enabled;
    DvdCommand* previous;
    DvdCommand* next;
    enabled = fn_80032A14();
    previous = command->previous;
    next = command->next;
    if (previous == 0 || next == 0) {
        fn_80032A3C(enabled);
        return 0;
    }
    previous->next = next;
    next->previous = previous;
    fn_80032A3C(enabled);
    return 1;
}
}
