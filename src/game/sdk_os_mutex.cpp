// Vexx (GJXP51) - Dolphin OS: mutexes
// Range: 0x80035624 - 0x80035694
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

struct Thread;
struct ThreadQueue {
    Thread* head;
    Thread* tail;
};
struct Mutex {
    ThreadQueue waiting;                // 0
    Thread* owner;                      // 8
    long count;                         // 12
    Mutex* next;                        // 16
    Mutex* previous;                    // 20
};
struct Thread {
    unsigned char unknown0[756];
    Mutex* firstMutex;                  // 756: owned by the thread
    Mutex* lastMutex;                   // 760
};

extern "C" {
void OSWakeupThread(ThreadQueue* queue);

// Releases every mutex of a thread that ends.
// Name from the official library, identified by use; not in the PS2 symbols.
void __OSUnlockAllMutex(Thread* thread) {
    Mutex* mutex;
    Mutex* next;
    while (thread->firstMutex) {
        mutex = thread->firstMutex;
        next = mutex->next;
        if (next == 0)
            thread->lastMutex = 0;
        else
            next->previous = 0;
        thread->firstMutex = next;
        mutex->count = 0;
        mutex->owner = 0;
        OSWakeupThread(&mutex->waiting);
    }
}
}
