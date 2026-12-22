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

int fn_80032A14();
int fn_80032A28();
int fn_80032A3C(int);
Context* fn_800320F0();
void fn_80032094(Context*);
unsigned fn_800320FC(Context*);
void fn_8003217C(Context*);
void fn_8003225C(Context*);
void fn_80035624(Thread*);

ThreadQueue lbl_80302AB8[LOWEST_PRIORITY + 1];
Thread idleThread;
Thread defaultThread;
Context idleContext;
volatile unsigned lbl_80320560;     // one bit for each priority with a ready thread
volatile int lbl_80320564;          // a switch may be needed
int lbl_80320568;                   // switching is off while positive

void fn_80034838(ThreadQueue* queue);
void fn_80035408(ThreadQueue* queue);

void fn_80034710() {
    Thread* thread = &defaultThread;
    int priority;
    thread->state = THREAD_RUNNING;
    thread->attributes = DETACHED;
    thread->priority = thread->basePriority = 16;
    thread->suspendCount = 0;
    thread->result = (void*)-1;
    thread->mutex = 0;
    fn_80034838(&thread->join);
    thread->owned.head = thread->owned.tail = 0;
    floatingPointOwner = &thread->context;
    fn_8003225C(&thread->context);
    fn_80032094(&thread->context);
    thread->stackBase = (unsigned char*)0x80331580;
    thread->stackEnd = (unsigned*)0x80321580;
    *thread->stackEnd = 0xDEADBABE;
    currentThread = thread;
    lbl_80320560 = 0;
    lbl_80320564 = 0;
    for (priority = 0; priority <= LOWEST_PRIORITY; priority++)
        fn_80034838(&lbl_80302AB8[priority]);
    fn_80034838(&activeThreads);
    APPEND(&activeThreads, thread, activeLink)
    fn_8003225C(&idleContext);
    lbl_80320568 = 0;
}

void fn_80034838(ThreadQueue* queue) { queue->head = queue->tail = 0; }

Thread* fn_80034848() { return currentThread; }

int fn_80034854() {
    int enabled = fn_80032A14();
    int previous = lbl_80320568++;
    fn_80032A3C(enabled);
    return previous;
}

int fn_80034894() {
    int enabled = fn_80032A14();
    int previous = lbl_80320568--;
    fn_80032A3C(enabled);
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
static void fn_800348D4(Thread* thread) {
    ThreadQueue* queue = thread->queue;
    REMOVE(queue, thread, link)
    if (queue->head == 0)
        lbl_80320560 &= ~(1u << (LOWEST_PRIORITY - thread->priority));
    thread->queue = 0;
}
#pragma dont_inline reset

// A thread that owns a mutex runs at the priority of the most urgent waiter.
int fn_8003493C(Thread* thread) {
    int priority = thread->basePriority;
    for (Mutex* mutex = thread->owned.head; mutex; mutex = mutex->next) {
        Thread* waiter = mutex->waiters.head;
        if (waiter && waiter->priority < priority)
            priority = waiter->priority;
    }
    return priority;
}

static Thread* fn_80034978(Thread* thread, int priority) {
    switch (thread->state) {
    case THREAD_READY:
        fn_800348D4(thread);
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
        int priority = fn_8003493C(thread);
        if (thread->priority == priority)
            break;
        thread = fn_80034978(thread, priority);
    } while (thread);
}

static Thread* fn_80034B38(int yield) {
    if (lbl_80320568 > 0)
        return 0;
    Context* context = fn_800320F0();
    Thread* thread = fn_80034848();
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
        if (!(thread->context.state & 2) && fn_800320FC(&thread->context))
            return 0;
    }

    currentThread = 0;
    if (lbl_80320560 == 0) {
        fn_80032094(&idleContext);
        do {
            fn_80032A28();
            while (lbl_80320560 == 0)
                ;
            fn_80032A14();
        } while (lbl_80320560 == 0);
        fn_8003225C(&idleContext);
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
    fn_80032094(&next->context);
    fn_8003217C(&next->context);
    return next;
}

void fn_80034D38() {
    if (lbl_80320564)
        fn_80034B38(0);
}

void fn_80034D68(Thread* thread) {
    int enabled = fn_80032A14();
    switch (thread->state) {
    case THREAD_READY:
        if (thread->suspendCount <= 0)
            fn_800348D4(thread);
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
        fn_80032A3C(enabled);
        return;
    }
    fn_8003225C(&thread->context);
    if (thread->attributes & DETACHED) {
        REMOVE(&activeThreads, thread, activeLink)
        thread->state = 0;
    } else {
        thread->state = THREAD_FINISHED;
    }
    fn_80035624(thread);
    fn_80035408(&thread->join);
    fn_80034D38();
    fn_80032A3C(enabled);
}

int fn_80034F24(Thread* thread) {
    int enabled = fn_80032A14();
    int previous = thread->suspendCount--;
    if (thread->suspendCount < 0) {
        thread->suspendCount = 0;
    } else if (thread->suspendCount == 0) {
        switch (thread->state) {
        case THREAD_READY:
            thread->priority = fn_8003493C(thread);
            makeReady(thread);
            break;
        case THREAD_WAITING:
            REMOVE(thread->queue, thread, link)
            thread->priority = fn_8003493C(thread);
            INSERT(thread->queue, thread, link)
            if (thread->mutex)
                updatePriority(thread->mutex->owner);
            break;
        }
        fn_80034D38();
    }
    fn_80032A3C(enabled);
    return previous;
}

int fn_800351AC(Thread* thread) {
    int enabled = fn_80032A14();
    int previous = thread->suspendCount++;
    if (previous == 0) {
        switch (thread->state) {
        case THREAD_RUNNING:
            lbl_80320564 = 1;
            thread->state = THREAD_READY;
            break;
        case THREAD_READY:
            fn_800348D4(thread);
            break;
        case THREAD_WAITING:
            REMOVE(thread->queue, thread, link)
            thread->priority = LOWEST_PRIORITY + 1;
            APPEND(thread->queue, thread, link)
            if (thread->mutex)
                updatePriority(thread->mutex->owner);
            break;
        }
        fn_80034D38();
    }
    fn_80032A3C(enabled);
    return previous;
}

void fn_8003531C(ThreadQueue* queue) {
    int enabled = fn_80032A14();
    Thread* thread = fn_80034848();
    thread->state = THREAD_WAITING;
    thread->queue = queue;
    INSERT(queue, thread, link)
    lbl_80320564 = 1;
    fn_80034D38();
    fn_80032A3C(enabled);
}

void fn_80035408(ThreadQueue* queue) {
    int enabled = fn_80032A14();
    while (queue->head) {
        Thread* thread;
        TAKE_FIRST(queue, thread, link)
        thread->state = THREAD_READY;
        if (thread->suspendCount <= 0)
            makeReady(thread);
    }
    fn_80034D38();
    fn_80032A3C(enabled);
}
}
