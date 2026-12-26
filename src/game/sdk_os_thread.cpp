// Vexx (GJXP51) - Dolphin OS threads
// Range: 0x80034710 - 0x8003550C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

struct Thread;
struct Mutex;

struct Context {
    unsigned char registers[416];       // 0
    unsigned short mode;                // 416
    unsigned short state;               // 418
    unsigned char rest[292];            // 420
};
struct ThreadQueue {
    Thread* head;
    Thread* tail;
};
struct ThreadLink {
    Thread* next;
    Thread* previous;
};
struct MutexQueue {
    Mutex* head;
    Mutex* tail;
};
struct Mutex {
    ThreadQueue waiters;                // 0
    Thread* owner;                      // 8
    int count;                          // 12
    Mutex* next;                        // 16
    Mutex* previous;                    // 20
};

enum { THREAD_READY = 1, THREAD_RUNNING = 2, THREAD_WAITING = 4, THREAD_FINISHED = 8 };
enum { DETACHED = 1 };
enum { LOWEST_PRIORITY = 31 };

struct Thread {
    Context context;                    // 0
    unsigned short state;               // 712
    unsigned short attributes;          // 714
    int suspendCount;                   // 716
    int priority;                       // 720
    int basePriority;                   // 724
    void* result;                       // 728
    ThreadQueue* queue;                 // 732
    ThreadLink link;                    // 736
    ThreadQueue join;                   // 744
    Mutex* mutex;                       // 752: the one it waits for
    MutexQueue owned;                   // 756
    ThreadLink activeLink;              // 764
    unsigned char* stackBase;           // 772
    unsigned* stackEnd;                 // 776
    unsigned unknown780;
};

// Add a thread at the end of a list.
#define APPEND(queue, thread, link)                                                                \
    {                                                                                              \
        Thread* last = (queue)->tail;                                                              \
        if (last == 0)                                                                             \
            (queue)->head = (thread);                                                              \
        else                                                                                       \
            last->link.next = (thread);                                                            \
        (thread)->link.previous = last;                                                            \
        (thread)->link.next = 0;                                                                   \
        (queue)->tail = (thread);                                                                  \
    }
// Add a thread before the first one with a lower priority.
#define INSERT(queue, thread, link)                                                                \
    {                                                                                              \
        Thread* after = (queue)->head;                                                             \
        while (after && after->priority <= (thread)->priority)                                     \
            after = after->link.next;                                                              \
        if (after == 0) {                                                                          \
            APPEND(queue, thread, link)                                                            \
        } else {                                                                                   \
            (thread)->link.next = after;                                                           \
            Thread* before = after->link.previous;                                                 \
            after->link.previous = (thread);                                                       \
            (thread)->link.previous = before;                                                      \
            if (before == 0)                                                                       \
                (queue)->head = (thread);                                                          \
            else                                                                                   \
                before->link.next = (thread);                                                      \
        }                                                                                          \
    }
#define REMOVE(queue, thread, link)                                                                \
    {                                                                                              \
        Thread* after = (thread)->link.next;                                                       \
        Thread* before = (thread)->link.previous;                                                  \
        if (after == 0)                                                                            \
            (queue)->tail = before;                                                                \
        else                                                                                       \
            after->link.previous = before;                                                         \
        if (before == 0)                                                                           \
            (queue)->head = after;                                                                 \
        else                                                                                       \
            before->link.next = after;                                                             \
    }
#define TAKE_FIRST(queue, thread, link)                                                            \
    {                                                                                              \
        (thread) = (queue)->head;                                                                  \
        Thread* after = (thread)->link.next;                                                       \
        if (after == 0)                                                                            \
            (queue)->tail = 0;                                                                     \
        else                                                                                       \
            after->link.previous = 0;                                                              \
        (queue)->head = after;                                                                     \
    }

extern "C" {
extern Context* floatingPointOwner : 0x800000D8;
extern ThreadQueue activeThreads : 0x800000DC;
extern Thread* currentThread : 0x800000E4;

int OSDisableInterrupts();
int OSEnableInterrupts();
int OSRestoreInterrupts(int);
Context* OSGetCurrentContext();
void OSSetCurrentContext(Context*);
unsigned OSSaveContext(Context*);
void OSLoadContext(Context*);
void OSClearContext(Context*);
void __OSUnlockAllMutex(Thread*);

ThreadQueue lbl_80302AB8[LOWEST_PRIORITY + 1];
Thread idleThread;
Thread defaultThread;
Context idleContext;
volatile unsigned lbl_80320560;     // one bit for each priority with a ready thread
volatile int lbl_80320564;          // a switch may be needed
int lbl_80320568;                   // switching is off while positive

void OSInitThreadQueue(ThreadQueue* queue);
void OSWakeupThread(ThreadQueue* queue);

// Name from the official library, identified by use; not in the PS2 symbols.
void __OSThreadInit() {
    Thread* thread = &defaultThread;
    int priority;
    thread->state = THREAD_RUNNING;
    thread->attributes = DETACHED;
    thread->priority = thread->basePriority = 16;
    thread->suspendCount = 0;
    thread->result = (void*)-1;
    thread->mutex = 0;
    OSInitThreadQueue(&thread->join);
    thread->owned.head = thread->owned.tail = 0;
    floatingPointOwner = &thread->context;
    OSClearContext(&thread->context);
    OSSetCurrentContext(&thread->context);
    thread->stackBase = (unsigned char*)0x80331580;
    thread->stackEnd = (unsigned*)0x80321580;
    *thread->stackEnd = 0xDEADBABE;
    currentThread = thread;
    lbl_80320560 = 0;
    lbl_80320564 = 0;
    for (priority = 0; priority <= LOWEST_PRIORITY; priority++)
        OSInitThreadQueue(&lbl_80302AB8[priority]);
    OSInitThreadQueue(&activeThreads);
    APPEND(&activeThreads, thread, activeLink)
    OSClearContext(&idleContext);
    lbl_80320568 = 0;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void OSInitThreadQueue(ThreadQueue* queue) { queue->head = queue->tail = 0; }

// Name from the official library, identified by use; not in the PS2 symbols.
Thread* OSGetCurrentThread() { return currentThread; }

// Name from the official library, identified by use; not in the PS2 symbols.
int OSDisableScheduler() {
    int enabled = OSDisableInterrupts();
    int previous = lbl_80320568++;
    OSRestoreInterrupts(enabled);
    return previous;
}

// Name from the official library, identified by use; not in the PS2 symbols.
int OSEnableScheduler() {
    int enabled = OSDisableInterrupts();
    int previous = lbl_80320568--;
    OSRestoreInterrupts(enabled);
    return previous;
}

static inline void makeReady(Thread* thread) {
    thread->queue = &lbl_80302AB8[thread->priority];
    APPEND(thread->queue, thread, link)
    lbl_80320560 |= 1u << (LOWEST_PRIORITY - thread->priority);
    lbl_80320564 = 1;
}

// Every caller in the original calls this one, although it is no larger than makeReady.
#pragma dont_inline on
// Name from the official library, identified by use; not in the PS2 symbols.
static void UnsetRun(Thread* thread) {
    ThreadQueue* queue = thread->queue;
    REMOVE(queue, thread, link)
    if (queue->head == 0)
        lbl_80320560 &= ~(1u << (LOWEST_PRIORITY - thread->priority));
    thread->queue = 0;
}
#pragma dont_inline reset

// A thread that owns a mutex runs at the priority of the most urgent waiter.
// Name from the official library, identified by use; not in the PS2 symbols.
int __OSGetEffectivePriority(Thread* thread) {
    int priority = thread->basePriority;
    for (Mutex* mutex = thread->owned.head; mutex; mutex = mutex->next) {
        Thread* waiter = mutex->waiters.head;
        if (waiter && waiter->priority < priority)
            priority = waiter->priority;
    }
    return priority;
}

// Name from the official library, identified by use; not in the PS2 symbols.
static Thread* SetEffectivePriority(Thread* thread, int priority) {
    switch (thread->state) {
    case THREAD_READY:
        UnsetRun(thread);
        thread->priority = priority;
        makeReady(thread);
        break;
    case THREAD_WAITING:
        REMOVE(thread->queue, thread, link)
        thread->priority = priority;
        INSERT(thread->queue, thread, link)
        if (thread->mutex)
            return thread->mutex->owner;
        break;
    case THREAD_RUNNING:
        lbl_80320564 = 1;
        thread->priority = priority;
        break;
    }
    return 0;
}

static inline void updatePriority(Thread* thread) {
    do {
        if (thread->suspendCount > 0)
            break;
        int priority = __OSGetEffectivePriority(thread);
        if (thread->priority == priority)
            break;
        thread = SetEffectivePriority(thread, priority);
    } while (thread);
}

// Name from the official library, identified by use; not in the PS2 symbols.
static Thread* SelectThread(int yield) {
    if (lbl_80320568 > 0)
        return 0;
    Context* context = OSGetCurrentContext();
    Thread* thread = OSGetCurrentThread();
    if (context != &thread->context)
        return 0;
    if (thread) {
        if (thread->state == THREAD_RUNNING) {
            if (!yield) {
                int ready = __cntlzw(lbl_80320560);
                if (thread->priority <= ready)
                    return 0;
            }
            thread->state = THREAD_READY;
            makeReady(thread);
        }
        if (!(thread->context.state & 2) && OSSaveContext(&thread->context))
            return 0;
    }

    currentThread = 0;
    if (lbl_80320560 == 0) {
        OSSetCurrentContext(&idleContext);
        do {
            OSEnableInterrupts();
            while (lbl_80320560 == 0)
                ;
            OSDisableInterrupts();
        } while (lbl_80320560 == 0);
        OSClearContext(&idleContext);
    }
    lbl_80320564 = 0;
    int priority = __cntlzw(lbl_80320560);
    ThreadQueue* queue = &lbl_80302AB8[priority];
    Thread* next;
    TAKE_FIRST(queue, next, link)
    if (queue->head == 0)
        lbl_80320560 &= ~(1u << (LOWEST_PRIORITY - priority));
    next->queue = 0;
    next->state = THREAD_RUNNING;
    currentThread = next;
    OSSetCurrentContext(&next->context);
    OSLoadContext(&next->context);
    return next;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void __OSReschedule() {
    if (lbl_80320564)
        SelectThread(0);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void OSCancelThread(Thread* thread) {
    int enabled = OSDisableInterrupts();
    switch (thread->state) {
    case THREAD_READY:
        if (thread->suspendCount <= 0)
            UnsetRun(thread);
        break;
    case THREAD_RUNNING:
        lbl_80320564 = 1;
        break;
    case THREAD_WAITING:
        REMOVE(thread->queue, thread, link)
        thread->queue = 0;
        if (thread->suspendCount <= 0 && thread->mutex)
            updatePriority(thread->mutex->owner);
        break;
    default:
        OSRestoreInterrupts(enabled);
        return;
    }
    OSClearContext(&thread->context);
    if (thread->attributes & DETACHED) {
        REMOVE(&activeThreads, thread, activeLink)
        thread->state = 0;
    } else {
        thread->state = THREAD_FINISHED;
    }
    __OSUnlockAllMutex(thread);
    OSWakeupThread(&thread->join);
    __OSReschedule();
    OSRestoreInterrupts(enabled);
}

// Name from the official library, identified by use; not in the PS2 symbols.
int OSResumeThread(Thread* thread) {
    int enabled = OSDisableInterrupts();
    int previous = thread->suspendCount--;
    if (thread->suspendCount < 0) {
        thread->suspendCount = 0;
    } else if (thread->suspendCount == 0) {
        switch (thread->state) {
        case THREAD_READY:
            thread->priority = __OSGetEffectivePriority(thread);
            makeReady(thread);
            break;
        case THREAD_WAITING:
            REMOVE(thread->queue, thread, link)
            thread->priority = __OSGetEffectivePriority(thread);
            INSERT(thread->queue, thread, link)
            if (thread->mutex)
                updatePriority(thread->mutex->owner);
            break;
        }
        __OSReschedule();
    }
    OSRestoreInterrupts(enabled);
    return previous;
}

// Name from the official library, identified by use; not in the PS2 symbols.
int OSSuspendThread(Thread* thread) {
    int enabled = OSDisableInterrupts();
    int previous = thread->suspendCount++;
    if (previous == 0) {
        switch (thread->state) {
        case THREAD_RUNNING:
            lbl_80320564 = 1;
            thread->state = THREAD_READY;
            break;
        case THREAD_READY:
            UnsetRun(thread);
            break;
        case THREAD_WAITING:
            REMOVE(thread->queue, thread, link)
            thread->priority = LOWEST_PRIORITY + 1;
            APPEND(thread->queue, thread, link)
            if (thread->mutex)
                updatePriority(thread->mutex->owner);
            break;
        }
        __OSReschedule();
    }
    OSRestoreInterrupts(enabled);
    return previous;
}

// Name from the official library, identified by use; not in the PS2 symbols.
void OSSleepThread(ThreadQueue* queue) {
    int enabled = OSDisableInterrupts();
    Thread* thread = OSGetCurrentThread();
    thread->state = THREAD_WAITING;
    thread->queue = queue;
    INSERT(queue, thread, link)
    lbl_80320564 = 1;
    __OSReschedule();
    OSRestoreInterrupts(enabled);
}

// Name from the official library, identified by use; not in the PS2 symbols.
void OSWakeupThread(ThreadQueue* queue) {
    int enabled = OSDisableInterrupts();
    while (queue->head) {
        Thread* thread;
        TAKE_FIRST(queue, thread, link)
        thread->state = THREAD_READY;
        if (thread->suspendCount <= 0)
            makeReady(thread);
    }
    __OSReschedule();
    OSRestoreInterrupts(enabled);
}
}

// Texts of a function that the original linker removed. Nothing reads them, and a port can drop them.
extern "C" {
char lbl_802A3A38[] = "OSCheckActiveThreads: Failed RunQueue[prio].head != NULL && RunQueue[prio].tail != NULL in %d\n";
char lbl_802A3A98[] = "OSThread.c";
char lbl_802A3AA4[] = "OSCheckActiveThreads: Failed RunQueue[prio].head == NULL && RunQueue[prio].tail == NULL in %d\n";
char lbl_802A3B04[] = "OSCheckActiveThreads: Failed CheckThreadQueue(&RunQueue[prio]) in %d\n";
char lbl_802A3B4C[] = "OSCheckActiveThreads: Failed __OSActiveThreadQueue.head == NULL || __OSActiveThreadQueue.head->linkActive.prev == NULL in %d\n";
char lbl_802A3BCC[] = "OSCheckActiveThreads: Failed __OSActiveThreadQueue.tail == NULL || __OSActiveThreadQueue.tail->linkActive.next == NULL in %d\n";
char lbl_802A3C4C[] = "OSCheckActiveThreads: Failed thread->linkActive.next == NULL || thread == thread->linkActive.next->linkActive.prev in %d\n";
char lbl_802A3CC8[] = "OSCheckActiveThreads: Failed thread->linkActive.prev == NULL || thread == thread->linkActive.prev->linkActive.next in %d\n";
char lbl_802A3D44[] = "OSCheckActiveThreads: Failed *(thread->stackEnd) == OS_THREAD_STACK_MAGIC in %d\n";
char lbl_802A3D98[] = "OSCheckActiveThreads: Failed OS_PRIORITY_MIN <= thread->priority && thread->priority <= OS_PRIORITY_MAX+1 in %d\n";
char lbl_802A3E0C[] = "OSCheckActiveThreads: Failed 0 <= thread->suspend in %d\n";
char lbl_802A3E48[] = "OSCheckActiveThreads: Failed CheckThreadQueue(&thread->queueJoin) in %d\n";
char lbl_802A3E94[] = "OSCheckActiveThreads: Failed thread->queue == &RunQueue[thread->priority] in %d\n";
char lbl_802A3EE8[] = "OSCheckActiveThreads: Failed IsMember(&RunQueue[thread->priority], thread) in %d\n";
char lbl_802A3F3C[] = "OSCheckActiveThreads: Failed thread->priority == __OSGetEffectivePriority(thread) in %d\n";
char lbl_802A3F98[] = "OSCheckActiveThreads: Failed !IsSuspended(thread->suspend) in %d\n";
char lbl_802A3FDC[] = "OSCheckActiveThreads: Failed thread->queue == NULL in %d\n";
char lbl_802A4018[] = "OSCheckActiveThreads: Failed thread->queue != NULL in %d\n";
char lbl_802A4054[] = "OSCheckActiveThreads: Failed CheckThreadQueue(thread->queue) in %d\n";
char lbl_802A4098[] = "OSCheckActiveThreads: Failed IsMember(thread->queue, thread) in %d\n";
char lbl_802A40DC[] = "OSCheckActiveThreads: Failed thread->priority == 32 in %d\n";
char lbl_802A4118[] = "OSCheckActiveThreads: Failed !__OSCheckDeadLock(thread) in %d\n";
char lbl_802A4158[] = "OSCheckActiveThreads: Failed thread->queueMutex.head == NULL && thread->queueMutex.tail == NULL in %d\n";
char lbl_802A41C0[] = "OSCheckActiveThreads: Failed. unkown thread state (%d) of thread %p\n";
char lbl_802A4208[] = "OSCheckActiveThreads: Failed __OSCheckMutexes(thread) in %d\n";
}
