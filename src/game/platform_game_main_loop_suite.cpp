inline void* operator new(unsigned int, void* p) { return p; }
namespace x_std {
struct string {
    char* name;
    string(const string&);
    string& operator=(const string&);
    string& operator+=(const string&);
    ~string();
};
}
extern "C" { void fn_802229B8(void*, void*); void platform_level_set_dead(void*, int); void SetAllowsOthersToUpdate__6CLevelFi(void*, int); }
#include "game/platform_game_varargs.hpp"
extern "C" int x_vsprintf_pointer(char*, const char*, void*);
extern "C" { void fn_8005E3D4(void*); }
extern "C" { extern const unsigned char platform_ctype_offset[]; }
extern "C" { int x_strcmp__FPCcT0(const char*, const char*); void Update__13CSoundManagerFP5CGameP6CLevel(void*, void*, void*); }
extern "C" { char** fn_80222A28(void*, char**); void fn_80043048(void*, void*, int, int, int); }
extern "C" { void __as__Q25x_std6stringFRCQ25x_std6string(void*, const void*); unsigned int find_last_of__Q25x_std6stringCFPCcUi(void*, const char*, unsigned int); void erase__Q25x_std6stringFUiUi(void*, unsigned int, unsigned int); void fn_80015884(void*, const char*, ...); extern const unsigned int npos__Q25x_std6string; extern const char lbl_802596D0[], lbl_802596D4[]; }
struct RecoveryNamePair { char* first; char* second; };
struct RecoveryNameList { void* pad; RecoveryNamePair* begin; RecoveryNamePair* end; };
struct RecoveryLevelArray { void* spare; char** begin; char** end; int size() const { return end - begin; } char** slot(unsigned i) {return begin+i;} char* at(int i) const { char** p=begin+i; return *p; } };
struct RecoveryGameLevels { char pad[8]; RecoveryLevelArray active; inline RecoveryLevelArray* levels() { return &active; } };
struct RecoveryGamePending { char pad[24]; RecoveryLevelArray pending; inline RecoveryLevelArray* levels() { return &pending; } };
extern "C" { extern void (*lbl_80256F40[])(); }
extern "C" { extern char lbl_803038D8[]; int fn_800AD684(void*, int, int, int, int); int fn_800AD688(void*, int); }
union RecoveryWordPair { unsigned long long value; struct { unsigned int high, low; } words; };
extern "C" { int fn_80043CC8(char*, void*); int fn_80046314(void*, void*, int); int fn_80046600(void*, void*, int); void fn_80043E58(char*, void*, int, int); }
struct RecoveryFormatBuffer { char* cursor; int unused1; int limit1; unsigned short flags; short descriptor; char* begin; int limit2; char unused3[68]; char** state; };
extern "C" {
extern int lbl_8031FF80 __attribute__((section(".sdata")));
extern int lbl_8032061C __attribute__((section(".sbss")));
extern char** lbl_8031FFEC __attribute__((section(".sdata")));
}
extern "C" { extern int lbl_80320508 __attribute__((section(".sbss"))); extern int lbl_8031FF88 __attribute__((section(".sdata"))); extern unsigned lbl_803205C8 __attribute__((section(".sbss"))); extern volatile int lbl_80320578 __attribute__((section(".sbss"))); }
extern "C" { int x_strlen__FPCc(const char*); int compare__Q25x_std6stringCFPCc(void*, const char*); void x_to_lower__Q25x_std6stringFv(void*); extern char lbl_80259668[], lbl_80259344[]; }
extern "C" { extern char lbl_80259618[]; char* platform_initial_game_filename(void*, void*); int x_printf__FPCce(const char*, ...); }
extern "C" { extern const char lbl_802A46E4[]; }
extern "C" { extern float lbl_80259B80, lbl_8030A8B4, lbl_80259704; }
extern "C" { extern char* lbl_802A4A1C; void* fn_80046BCC(void*, char*); void fn_80046C28(void*, int); }
extern "C" { void platform_level_standby(void*, int); void fn_80051D20(void*, int, int, volatile void*); }
extern "C" {
extern char platform_full_name[];
void* platform_navlink_ctor(void*);
}
extern "C" {
int x_vsprintf__FPcPCcPc(char*, void*, const char*, void*);
void GetDataFileName__5CGameCFPCcPc(void*, const char*, char*);
void* __ct__Q25x_std6stringFPCc(void*, const char*);
int NormalizePath__5CGameFRQ25x_std6string(char**);
}
struct RecoveredSafePointer { void* p; operator bool() const { return p != 0; } };
extern "C" { void fn_80046CEC(void*); int fn_8004671C(void*, void*); int fn_80046F40(void*); }
extern "C" { char* x_data__Q25x_std6stringFv(void*); void x_resize__Q25x_std6stringFUi(void*, unsigned int); }
extern "C" { void ENG_GetResolution__FRiRi(int&, int&); void fn_800831D8(void*); void fn_8008317C(void*); }
extern "C" {
extern char lbl_80258EA0[];
extern char lbl_80259694[];
int x_TotalAllocatedBlocks__Fv();
void* fn_80046F80(void*, void*);
void fn_8005263C(void*, int);
void* fn_800DDBB0(void*, void*, void*);
}
extern "C" {
void* __as__Q25x_std6stringFPCc(void*, const char*);
void* __nw__19CGameClassAllocatorUi(unsigned int);
void* __nw__FUi(unsigned int);
void* fn_8007934C(void*);
void* fn_80079B30(void*);
void* fn_80076E98(void*);
void* fn_80076200(void*);
void* fn_80070F60(void*, void*);
void* fn_800D9314(unsigned int);
void* fn_800D92B4(void*);
void fn_8015971C();
}
extern "C" { void fn_80057438(void*); void fn_80059030(void*); void fn_800578E8(void*); void fn_80050268(void*, int); void fn_802222A4(void*); }
// Vexx (GJXP51) - Span 4: CGame Main Loop and System Runtime
// Range: 0x80030B14 - 0x8004448C (80248 bytes, 359 functions)

class CGame {
public:
    x_std::string MakeDataFileName(const char*) const;
    void MoveLevelToStandby(void*);
    void InitializeFileSystem();
    void UpdateFakeJoystickInputs();
    void* PushLevel(void*, int, int);
    void PopLevel();
    int ScreenWidth();
    int ScreenHeight();
    void ResetHistories();
    bool HasPendingLevels();
    void InitializeLoadingScreen();
    void UpdateLoadingScreen();
    void RenderLoadingScreen();
    void SetLanguage(int);
};

class CActor {
public:
    void HandleSpawnedParticle(void*);
};

class CPortalManager {
public:
    void Initialize();
};

class CShadowManager {
public:
    unsigned int IsCollectingShadows();
};

extern "C" {
// Register accessors in the platform support unit.
unsigned fn_8001A260();
void fn_8001A268(unsigned);
unsigned fn_8001A270();
void fn_8001A278(unsigned);
unsigned fn_8001A280();
void fn_8001A288(unsigned);
void fn_8001A298();
unsigned Clear__17CRealTimeProfilerFv();
void PPCMthid2(unsigned);
void fn_80031914();
static volatile unsigned* const discInterface = (volatile unsigned*)0xcc006000;

// 0x80030B14 (56 bytes): fn_80030B14
void fn_80030B14() {
    PPCMthid2(Clear__17CRealTimeProfilerFv() | 0xa0000000u);
    fn_80031914();
    // The target also synchronizes and clears GQR0.
}
}

extern "C" {
// 0x80030B4C (20 bytes): fn_80030B4C
unsigned fn_80030B4C() {
    return discInterface[9] & 0xff;
}
}

extern "C" {
struct SchedulerContext {
    unsigned gpr[32], cr, lr, ctr, xer;
    double fpr[32];
    unsigned fpscrPad, fpscr, srr0, srr1;
    unsigned short mode, state;
    unsigned gqr[8], pairedPad;
    double paired[32];
};

struct SystemAlarm;
typedef void (*AlarmHandler)(SystemAlarm*, SchedulerContext*);
struct SystemAlarm {
    AlarmHandler handler;
    unsigned tag;
    long long fire;
    SystemAlarm* previous;
    SystemAlarm* next;
    long long period;
    long long start;
};
int fn_80032A14();
int fn_80032A3C(int);
long long fn_8003552C();

struct AlarmQueue {
    SystemAlarm* head;
    SystemAlarm* tail;
};
extern AlarmQueue lbl_803204F0 __attribute__((section(".sbss")));
typedef void (*ExternalExceptionHandler)(unsigned char, SchedulerContext*);
ExternalExceptionHandler fn_800309F0(unsigned char, ExternalExceptionHandler);
ExternalExceptionHandler fn_80030A0C(unsigned char);
void fn_800311BC(unsigned char, SchedulerContext*);

// 0x80030B60 (76 bytes): fn_80030B60
void fn_80030B60() {
    if (fn_80030A0C(8) != fn_800311BC) {
        lbl_803204F0.tail = 0;
        lbl_803204F0.head = 0;
        fn_800309F0(8, fn_800311BC);
    }
}
}

extern "C" {
// 0x80030BAC (12 bytes): fn_80030BAC
void fn_80030BAC(SystemAlarm* alarm) {
    alarm->handler = 0;
}
}

extern "C" {
// 0x80030BB8 (592 bytes): fn_80030BB8
void fn_8001A290(unsigned);

inline void programAlarm(SystemAlarm* alarm) {
    long long remaining = alarm->fire - fn_8003552C();
    if (remaining < 0)
        fn_8001A290(0);
    else if (remaining < 0x80000000LL)
        fn_8001A290((unsigned)remaining);
    else
        fn_8001A290(0x7fffffff);
}

void fn_80030BB8(SystemAlarm* alarm, long long fire, AlarmHandler handler) {
    if (alarm->period > 0) {
        long long now = fn_8003552C();
        fire = alarm->start;
        if (fire < now)
            fire += alarm->period * ((now - fire) / alarm->period + 1);
    }
    alarm->handler = handler;
    alarm->fire = fire;
    SystemAlarm* next = lbl_803204F0.head;
    while (next && next->fire <= fire)
        next = next->next;
    SystemAlarm* previous = next ? next->previous : lbl_803204F0.tail;
    alarm->previous = previous;
    alarm->next = next;
    if (next)
        next->previous = alarm;
    else
        lbl_803204F0.tail = alarm;
    if (previous)
        previous->next = alarm;
    else {
        lbl_803204F0.head = alarm;
        programAlarm(alarm);
    }
}
}

extern "C" {
// 0x80030E08 (104 bytes): fn_80030E08
void fn_80030E08(SystemAlarm* alarm, long long delay, AlarmHandler handler) {
    int enabled = fn_80032A14();
    alarm->period = 0;
    fn_80030BB8(alarm, fn_8003552C() + delay, handler);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80030E70 (284 bytes): fn_80030E70
void fn_80030E70(SystemAlarm* alarm) {
    int enabled = fn_80032A14();
    if (alarm->handler) {
        SystemAlarm* next = alarm->next;
        if (next)
            next->previous = alarm->previous;
        else
            lbl_803204F0.tail = alarm->previous;
        if (alarm->previous)
            alarm->previous->next = next;
        else {
            lbl_803204F0.head = next;
            if (next)
                programAlarm(next);
        }
        alarm->handler = 0;
    }
    fn_80032A3C(enabled);
}
}

extern "C" {
void fn_8003217C(SchedulerContext*);
void fn_8003225C(SchedulerContext*);
void fn_80032094(SchedulerContext*);
int fn_80034854();
int fn_80034894();
void fn_80034D38();

// 0x80030F8C (560 bytes): fn_80030F8C
void fn_80030F8C(unsigned char, SchedulerContext* interrupted) {
    long long now = fn_8003552C();
    SystemAlarm* alarm = lbl_803204F0.head;
    if (!alarm) {
        fn_8003217C(interrupted);
        return;
    }
    if (now < alarm->fire) {
        programAlarm(alarm);
        fn_8003217C(interrupted);
        return;
    }
    lbl_803204F0.head = alarm->next;
    if (alarm->next)
        alarm->next->previous = 0;
    else
        lbl_803204F0.tail = 0;
    AlarmHandler handler = alarm->handler;
    alarm->handler = 0;
    if (alarm->period > 0)
        fn_80030BB8(alarm, 0, handler);
    if (lbl_803204F0.head)
        programAlarm(lbl_803204F0.head);

    fn_80034854();
    SchedulerContext temporary;
    fn_8003225C(&temporary);
    fn_80032094(&temporary);
    handler(alarm, interrupted);
    fn_8003225C(&temporary);
    fn_80032094(interrupted);
    fn_80034894();
    fn_80034D38();
    fn_8003217C(interrupted);
}
}

extern "C" {
// 0x800311BC (80 bytes): fn_800311BC
void fn_800311BC(unsigned char exception, SchedulerContext* context) {
    // The exception entry still needs to save GPRs and GQRs before dispatch.
    fn_80030F8C(exception, context);
}
}

extern "C" {
// 0x8003120C (172 bytes): fn_8003120C
struct __attribute__((aligned(32))) HeapCell {
    HeapCell* previous;
    HeapCell* next;
    int size;
};
struct HeapDescriptor {
    int size;
    HeapCell* freeHead;
    HeapCell* allocatedHead;
};
extern HeapDescriptor* lbl_803204F8 __attribute__((section(".sbss")));
extern int lbl_803204FC __attribute__((section(".sbss")));
extern void* lbl_80320500 __attribute__((section(".sbss")));
extern void* lbl_80320504 __attribute__((section(".sbss")));

// Keep free cells sorted by address and coalesce both adjacent neighbors.
HeapCell* fn_8003120C(HeapCell* head, HeapCell* cell) {
    HeapCell* next = head;
    HeapCell* previous = 0;
    while (next && cell > next) {
        previous = next;
        next = next->next;
    }
    cell->next = next;
    cell->previous = previous;
    if (next) {
        next->previous = cell;
        if ((unsigned)cell + cell->size == (unsigned)next) {
            cell->size += next->size;
            next = next->next;
            cell->next = next;
            if (next)
                next->previous = cell;
        }
    }
    if (!previous)
        return cell;
    previous->next = cell;
    if ((unsigned)previous + previous->size == (unsigned)cell) {
        previous->size += cell->size;
        previous->next = next;
        if (next)
            next->previous = previous;
    }
    return head;
}
}

extern "C" {
// 0x800312B8 (252 bytes): fn_800312B8
inline HeapCell* unlinkHeapCell(HeapCell* head, HeapCell* cell) {
    if (cell->next)
        cell->next->previous = cell->previous;
    if (!cell->previous)
        return cell->next;
    cell->previous->next = cell->next;
    return head;
}

void* fn_800312B8(int index, unsigned bytes) {
    HeapDescriptor* heap = &lbl_803204F8[index];
    int size = (bytes + 63) & ~31u;
    HeapCell* cell = heap->freeHead;
    while (cell && size > cell->size)
        cell = cell->next;
    if (!cell)
        return 0;

    // A split needs room for another 32-byte header and one payload line.
    unsigned excess = cell->size - size;
    if (excess < 64) {
        heap->freeHead = unlinkHeapCell(heap->freeHead, cell);
    } else {
        cell->size = size;
        HeapCell* rest = (HeapCell*)((unsigned)cell + size);
        rest->size = excess;
        rest->previous = cell->previous;
        rest->next = cell->next;
        if (rest->next)
            rest->next->previous = rest;
        if (rest->previous)
            rest->previous->next = rest;
        else
            heap->freeHead = rest;
    }
    cell->next = heap->allocatedHead;
    cell->previous = 0;
    if (heap->allocatedHead)
        heap->allocatedHead->previous = cell;
    heap->allocatedHead = cell;
    return cell + 1;
}
}

extern "C" {
// 0x800313B4 (124 bytes): fn_800313B4
void fn_800313B4(int index, void* allocation) {
    HeapCell* cell = (HeapCell*)allocation - 1;
    HeapDescriptor* heap = &lbl_803204F8[index];
    heap->allocatedHead = unlinkHeapCell(heap->allocatedHead, cell);
    heap->freeHead = fn_8003120C(heap->freeHead, cell);
}
}

extern "C" {
// 0x80031430 (16 bytes): fn_80031430
int fn_80031430(int v) {
    int old = lbl_8031FF80; lbl_8031FF80 = v; return old;
}
}

extern "C" {
// 0x80031440 (112 bytes): fn_80031440
void* fn_80031440(void* start, void* end, int count) {
    lbl_803204F8 = (HeapDescriptor*)start;
    lbl_803204FC = count;
    for (int i = 0; i < lbl_803204FC; ++i) {
        HeapDescriptor* heap = &lbl_803204F8[i];
        heap->size = -1;
        heap->allocatedHead = heap->freeHead = 0;
    }
    lbl_8031FF80 = -1;
    lbl_80320500 = (void*)(((unsigned)(lbl_803204F8 + count) + 31) & ~31u);
    lbl_80320504 = (void*)((unsigned)end & ~31u);
    return lbl_80320500;
}
}

extern "C" {
// 0x800314B0 (108 bytes): fn_800314B0
int fn_800314B0(void* start, void* end) {
    unsigned first = ((unsigned)start + 31) & ~31u;
    unsigned limit = (unsigned)end & ~31u;
    HeapDescriptor* heap = lbl_803204F8;
    for (int i = 0; i < lbl_803204FC; ++i, ++heap) {
        if (heap->size < 0) {
            heap->size = limit - first;
            HeapCell* cell = (HeapCell*)first;
            cell->previous = cell->next = 0;
            cell->size = heap->size;
            heap->freeHead = cell;
            heap->allocatedHead = 0;
            return i;
        }
    }
    return -1;
}
}

extern "C" {
// 0x8003151C (8 bytes): fn_8003151C
int fn_8003151C() { return lbl_80320508; }
}

extern "C" {
// 0x80031524 (8 bytes): fn_80031524
int fn_80031524() { return lbl_8031FF88; }
}

extern "C" {
// 0x8003152C (8 bytes): fn_8003152C
void fn_8003152C(int v) { lbl_80320508 = v; }
}

extern "C" {
// 0x80031534 (8 bytes): fn_80031534
void fn_80031534(int v) { lbl_8031FF88 = v; }
}

extern "C" {
static volatile unsigned short* const dspInterface = (volatile unsigned short*)0xcc005000;
static volatile unsigned* const dspDma = (volatile unsigned*)0xcc005020;
extern unsigned char lbl_802A26F0[128];
void* fn_8003C258(void*, const void*, unsigned);
void fn_80031814(void*, unsigned);
unsigned fn_80035524();

inline void waitDspMailbox() {
    unsigned message;
    do {
        unsigned high = dspInterface[2];
        message = (high << 16) | dspInterface[3];
    } while (message & 0x80000000u);
}

inline void resetDsp() {
    dspInterface[5] |= 1;
    while (dspInterface[5] & 1)
        continue;
}

inline void sendDspBootBlock() {
    dspDma[0] = 0x01000000;
    dspDma[1] = 0;
    dspDma[2] = 32;
    unsigned short status;
    do {
        status = dspInterface[5];
    } while (!(status & 0x20));
    dspInterface[5] = status;
}

// 0x8003153C (444 bytes): fn_8003153C
void fn_8003153C() {
    void* work = (void*)0x81000000;
    fn_8003C258((void*)(fn_8003151C() - 128), work, 128);
    fn_8003C258(work, lbl_802A26F0, 128);
    fn_80031814(work, 128);
    dspInterface[9] = 0x43;
    dspInterface[5] = 0x8ac;
    resetDsp();
    dspInterface[0] = 0;
    waitDspMailbox();
    sendDspBootBlock();
    unsigned start = fn_80035524();
    while ((int)(fn_80035524() - start) < 2194)
        continue;
    sendDspBootBlock();
    dspInterface[5] &= ~0x800;
    while (dspInterface[5] & 0x400)
        continue;
    dspInterface[5] &= ~4;
    while (!(dspInterface[2] & 0x8000))
        continue;
    unsigned short status = dspInterface[5];
    (void)dspInterface[3];
    dspInterface[5] = status | 4;
    dspInterface[5] = 0x8ac;
    resetDsp();
    fn_8003C258(work, (void*)(fn_8003151C() - 128), 128);
}
}

extern "C" {
// 0x800316F8 (216 bytes): fn_800316F8
void fn_800316F8() {
    dspInterface[5] = 0x804;
    dspInterface[27] &= ~0x8000;
    while (dspInterface[5] & 0x400)
        continue;
    while (dspInterface[5] & 0x200)
        continue;
    dspInterface[5] = 0x8ac;
    dspInterface[0] = 0;
    waitDspMailbox();
    unsigned start = fn_80035524();
    while ((int)(fn_80035524() - start) < 44)
        continue;
    resetDsp();
}
}

extern "C" {
// 0x800317D0 (20 bytes): fn_800317D0
void fn_800317D0() {
    fn_8001A278(fn_8001A270() | 0x4000);
}
}

extern "C" {
// 0x800317E4 (48 bytes): fn_800317E4
void fn_800317E4(void*, unsigned) {
}
}

extern "C" {
void fn_8003187C(void*, unsigned);

// 0x80031814 (52 bytes): fn_80031814
void fn_80031814(void* address, unsigned length) {
    if (length) {
        fn_8003187C(address, length);
        fn_8001A298();
    }
}
}

extern "C" {
// 0x80031848 (52 bytes): fn_80031848
void fn_80031848() {
}
}

extern "C" {
// 0x8003187C (48 bytes): fn_8003187C
void fn_8003187C(void*, unsigned) {
}
}

extern "C" {
// 0x800318AC (48 bytes): fn_800318AC
void fn_800318AC(void* address, unsigned length) {
    if (!length)
        return;
    // The retail cache-zero loop includes an extra line for an unaligned start.
    unsigned start = (unsigned)address;
    if (start & 31)
        length += 32;
    unsigned lines = (length + 31) / 32;
    unsigned* line = (unsigned*)(start & ~31u);
    while (lines--) {
        for (int i = 0; i < 8; ++i)
            line[i] = 0;
        line += 8;
    }
}
}

extern "C" {
// 0x800318DC (56 bytes): fn_800318DC
void fn_800318DC(void*, unsigned) {
}
}

extern "C" {
// 0x80031914 (16 bytes): fn_80031914
void fn_80031914() {
    fn_8001A278(fn_8001A270() | 0x800);
}
}

extern "C" {
// 0x80031924 (20 bytes): fn_80031924
void fn_80031924() {
    fn_8001A278(fn_8001A270() | 0x8000);
}
}

extern "C" {
// 0x80031938 (204 bytes): fn_80031938
void fn_80031938() {
}
}

extern "C" {
// 0x80031A04 (56 bytes): fn_80031A04
void fn_80031A04() {
    int enabled = fn_80032A14();
    fn_80031938();
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80031A3C (40 bytes): fn_80031A3C
void fn_80031A3C() {
    fn_800317E4((void*)0xe0000000, 512 * 32);
    PPCMthid2(Clear__17CRealTimeProfilerFv() & ~0x10000000u);
}
}

extern "C" {
// 0x80031A64 (36 bytes): fn_80031A64
void fn_80031A64(void*, const void*, unsigned) {
}
}

extern "C" {
// 0x80031A88 (172 bytes): fn_80031A88
unsigned fn_80031A88(void* destination, const void* source, unsigned length) {
    unsigned blocks = (length + 31) / 32;
    unsigned transactions = (blocks + 127) / 128;
    unsigned char* output = (unsigned char*)destination;
    const unsigned char* input = (const unsigned char*)source;
    while (blocks) {
        if (blocks < 128) {
            fn_80031A64(output, input, blocks);
            break;
        }
        // Zero encodes a full 128-line DMA transaction.
        fn_80031A64(output, input, 0);
        blocks -= 128;
        output += 4096;
        input += 4096;
    }
    return transactions;
}
}

extern "C" {
// 0x80031B34 (24 bytes): fn_80031B34
void fn_80031B34(int threshold) {
    while ((int)((Clear__17CRealTimeProfilerFv() >> 24) & 15) > threshold)
        continue;
}
}

extern "C" {
extern char lbl_802A2770[];
void fn_800209C8(const char*, ...);
void fn_800325F4(const char*, ...);
void fn_80032280(SchedulerContext*);
void fn_8001A2A0();
typedef void (*SystemErrorHandler)(unsigned short, SchedulerContext*, ...);
extern SystemErrorHandler lbl_80302A10[20];

SystemErrorHandler fn_800327A0(unsigned, SystemErrorHandler);

// 0x80031B4C (152 bytes): fn_80031B4C
void fn_80031B4C() {
    fn_8001A288(fn_8001A280() & 0x7fffffffu);
    fn_8001A288(fn_8001A280() | 0x200000);
    while (fn_8001A280() & 1)
        continue;
    fn_8001A288(fn_8001A280() & ~0x200000u);
    while (fn_8001A280() & 1)
        fn_800209C8(lbl_802A2770);
}
}

extern "C" {
// 0x80031BE4 (352 bytes): fn_80031BE4
void fn_80031BE4(unsigned short, SchedulerContext* context, ...) {
    unsigned hid2 = Clear__17CRealTimeProfilerFv();
    fn_800325F4(lbl_802A2770 + 44);
    fn_800325F4(lbl_802A2770 + 68, hid2, context->srr1);
    if (!(hid2 & 0x00f00000) || !(context->srr1 & 0x00200000)) {
        fn_800325F4(lbl_802A2770 + 96);
        fn_80032280(context);
        fn_8001A2A0();
    }
    fn_800325F4(lbl_802A2770 + 144);
    fn_800325F4(lbl_802A2770 + 204);
    if (hid2 & 0x800000)
        fn_800325F4(lbl_802A2770 + 260);
    if (hid2 & 0x400000)
        fn_800325F4(lbl_802A2770 + 324);
    if (hid2 & 0x200000)
        fn_800325F4(lbl_802A2770 + 368);
    if (hid2 & 0x100000)
        fn_800325F4(lbl_802A2770 + 400);
    PPCMthid2(hid2);
}
}

extern "C" {
// 0x80031D44 (244 bytes): fn_80031D44
void fn_80031D44() {
    if (!(fn_8001A270() & 0x8000)) {
        fn_80031924();
        fn_800209C8(lbl_802A2770 + 428);
    }
    if (!(fn_8001A270() & 0x4000)) {
        fn_800317D0();
        fn_800209C8(lbl_802A2770 + 456);
    }
    if (!(fn_8001A280() & 0x80000000u)) {
        unsigned saved = fn_8001A260();
        fn_8001A268(0x30);
        fn_8001A288(fn_8001A280() & 0x7fffffffu);
        fn_80031B4C();
        fn_8001A268(saved);
        fn_8001A288((fn_8001A280() | 0x80000000u) & ~0x200000u);
        fn_800209C8(lbl_802A2770 + 484);
    }
    fn_800327A0(1, fn_80031BE4);
    fn_800209C8(lbl_802A2770 + 508);
}
}

extern "C" {
// 0x80031E38 (292 bytes): fn_80031E38
void fn_80031E38(SchedulerContext*, SchedulerContext*) {
}
}

extern "C" {
// 0x80031F5C (296 bytes): fn_80031F5C
void fn_80031F5C(SchedulerContext*, SchedulerContext*, SchedulerContext*) {
}
}

extern "C" {
// 0x80032084 (8 bytes): fn_80032084
void fn_80032084(SchedulerContext* context) {
    fn_80031E38(context, context);
}
}

extern "C" {
// 0x8003208C (8 bytes): fn_8003208C
void fn_8003208C(SchedulerContext* context, SchedulerContext* current) {
    fn_80031F5C(context, current, context);
}
}

extern "C" {
struct SchedulerThread;
struct SchedulerQueue {
    SchedulerThread* head;
    SchedulerThread* tail;
};

struct SchedulerLowMemory {
    unsigned systemWords[53];
    SchedulerContext* currentContext;
    SchedulerContext* floatingPointOwner;
    SchedulerQueue active;
    SchedulerThread* currentThread;
};

inline SchedulerLowMemory* schedulerMemory() {
    return (SchedulerLowMemory*)0x80000000;
}

// 0x80032094 (92 bytes): fn_80032094
void fn_80032094(SchedulerContext* context) {
    SchedulerLowMemory* memory = schedulerMemory();
    memory->currentContext = context;
    memory->systemWords[48] = (unsigned)context & 0x3fffffffu;
    if (memory->floatingPointOwner == context)
        context->srr1 |= 0x2000;
    else
        context->srr1 &= ~0x2000u;
    unsigned msr = fn_8001A260() | 2;
    if (memory->floatingPointOwner != context)
        msr &= ~0x2000u;
    fn_8001A268(msr);
    // The retail non-owner path also synchronizes the instruction stream.
}
}

extern "C" {
// 0x800320F0 (12 bytes): fn_800320F0
SchedulerContext* fn_800320F0() {
    return schedulerMemory()->currentContext;
}
}

extern "C" {
// 0x800320FC (128 bytes): fn_800320FC
int fn_800320FC(SchedulerContext*) {
    // Stub for the register save and resumed return path.
    return 0;
}
}

extern "C" {
// 0x8003217C (216 bytes): fn_8003217C
void fn_8003217C(SchedulerContext* context) {
    // An interrupt inside OSDisableInterrupts restarts the exchange.
    unsigned start = (unsigned)fn_80032A14;
    if (context->srr0 >= start && context->srr0 <= start + 16)
        context->srr0 = start;
    context->state &= ~2;
    // Register restoration and the return-from-interrupt instruction are pending.
}
}

extern "C" {
// 0x80032254 (8 bytes): fn_80032254
unsigned fn_80032254() {
    // ProDG reports this leaf frame eight bytes below the current stack pointer.
    return (unsigned)__builtin_frame_address(0) + 8;
}
}

extern "C" {
// 0x8003225C (36 bytes): fn_8003225C
void fn_8003225C(SchedulerContext* context) {
    context->mode = 0;
    context->state = 0;
    if (schedulerMemory()->floatingPointOwner == context)
        schedulerMemory()->floatingPointOwner = 0;
}
}

extern "C" {
extern char lbl_802A29A0[];
unsigned fn_800048A0(double);
struct StackFrame {
    StackFrame* previous;
    unsigned returnAddress;
};

inline void dumpStackFrames(StackFrame* frame, const char* format) {
    for (unsigned i = 0; frame && frame != (StackFrame*)-1 && i < 16; ++i) {
        fn_800325F4(format, frame, frame->previous, frame->returnAddress);
        frame = frame->previous;
    }
}

// 0x80032280 (680 bytes): fn_80032280
void fn_80032280(SchedulerContext* context) {
    const char* text = lbl_802A29A0;
    fn_800325F4(text, context);
    for (unsigned i = 0; i < 16; ++i) {
        unsigned low = context->gpr[i];
        unsigned high = context->gpr[i + 16];
        fn_800325F4(text + 68, i, low, (int)low, i + 16, high, (int)high);
    }
    fn_800325F4(text + 116, context->lr, context->cr);
    fn_800325F4(text + 164, context->srr0, context->srr1);
    fn_800325F4(text + 212);
    for (unsigned i = 0; i < 4; ++i)
        fn_800325F4(text + 232, i, context->gqr[i], i + 4, context->gqr[i + 4]);
    if (context->state & 1) {
        int enabled = fn_80032A14();
        SchedulerContext* saved = schedulerMemory()->currentContext;
        SchedulerContext temporary;
        fn_8003225C(&temporary);
        fn_80032094(&temporary);
        fn_800325F4(text + 268);
        for (unsigned i = 0; i < 32; i += 2)
            fn_800325F4(text + 288, i, fn_800048A0(context->fpr[i]),
                        i + 1, fn_800048A0(context->fpr[i + 1]));
        fn_800325F4(text + 316);
        for (unsigned i = 0; i < 32; i += 2)
            fn_800325F4(text + 336, i, fn_800048A0(context->paired[i]),
                        i + 1, fn_800048A0(context->paired[i + 1]));
        fn_8003225C(&temporary);
        fn_80032094(saved);
        fn_80032A3C(enabled);
    }
    fn_800325F4(text + 368);
    dumpStackFrames((StackFrame*)context->gpr[1], text + 408);
}
}

extern "C" {
// 0x80032528 (132 bytes): fn_80032528
void fn_80032528(unsigned char, SchedulerContext* context) {
    fn_8001A268(fn_8001A260() | 0x2000);
    SchedulerContext* owner = schedulerMemory()->floatingPointOwner;
    schedulerMemory()->floatingPointOwner = context;
    if (owner != context) {
        if (owner)
            fn_80031F5C(context, context, owner);
        fn_80031E38(context, context);
    }
    context->state &= ~2;
    // The exception epilogue restores the interrupted registers with FP enabled.
}
}

extern "C" {
extern char lbl_802A2B54[];

// 0x800325AC (72 bytes): fn_800325AC
void fn_800325AC() {
    fn_800309F0(7, fn_80032528);
    schedulerMemory()->floatingPointOwner = 0;
    fn_800209C8(lbl_802A2B54);
}
}

extern "C" {
// 0x800325F4 (128 bytes): fn_800325F4
int fn_8003C078(const char*, void*);
void fn_800325F4(const char* format, ...) {
    PlatformVaList args;
    platform_va_start(args, format);
    fn_8003C078(format, args);
    platform_va_end(args);
}
}

extern "C" {
extern char lbl_802A2B78[];

// 0x80032674 (300 bytes): fn_80032674
void fn_80032674(const char* file, int line, const char* format, ...) {
    fn_80032A14();
    PlatformVaList args;
    platform_va_start(args, format);
    fn_8003C078(format, args);
    platform_va_end(args);
    fn_800325F4(lbl_802A2B78, file, line);
    fn_800325F4(lbl_802A2B78 + 24);
    dumpStackFrames((StackFrame*)fn_80032254(), lbl_802A2B78 + 64);
    fn_8001A2A0();
}
}

extern "C" {
// 0x800327A0 (28 bytes): fn_800327A0
SystemErrorHandler fn_800327A0(unsigned number, SystemErrorHandler handler) {
    unsigned short error = number;
    SystemErrorHandler previous = lbl_80302A10[error];
    lbl_80302A10[error] = handler;
    return previous;
}
}

extern "C" {
extern unsigned lbl_80320524 __attribute__((section(".sbss")));
extern short lbl_80320528 __attribute__((section(".sbss")));
extern unsigned lbl_80320530 __attribute__((section(".sbss")));
extern unsigned lbl_80320534 __attribute__((section(".sbss")));
extern char lbl_8031FF90[] __attribute__((section(".sdata")));
unsigned long long x_GetTimerTicks__Fv();



// 0x800327BC (512 bytes): fn_800327BC
void fn_800327BC(unsigned char error, SchedulerContext* context, unsigned dsisr, unsigned dar) {
    const char* text = lbl_802A2B78;
    if (!(context->srr1 & 2)) {
        fn_800325F4(text + 92, error);
    } else {
        if (lbl_80302A10[error]) {
            fn_80034854();
            lbl_80302A10[error](error, context, dsisr, dar);
            fn_80034894();
            fn_80034D38();
            fn_8003217C(context);
            return;
        }
        if (error == 8) {
            fn_8003217C(context);
            return;
        }
        fn_800325F4(text + 124, error);
    }
    fn_800325F4(lbl_8031FF90);
    fn_80032280(context);
    fn_800325F4(text + 148, dsisr, dar);
    fn_800325F4(text + 200, x_GetTimerTicks__Fv());
    switch (error) {
    case 2:
        fn_800325F4(text + 216, context->srr0, dar);
        break;
    case 3:
        fn_800325F4(text + 312, context->srr0);
        break;
    case 5:
        fn_800325F4(text + 388, context->srr0, dar);
        break;
    case 6:
        fn_800325F4(text + 488, context->srr0);
        break;
    case 15:
        fn_800325F4(lbl_8031FF90);
        fn_800325F4(text + 584, dspInterface[24], dspInterface[25]);
        fn_800325F4(text + 616, dspInterface[16], dspInterface[17]);
        fn_800325F4(text + 648, discInterface[5]);
        break;
    }
    unsigned long long ticks = ((unsigned long long)lbl_80320530 << 32) | lbl_80320534;
    fn_800325F4(text + 676, lbl_80320528, lbl_80320524, ticks);
    fn_8001A2A0();
}
}

extern "C" {
// 0x800329BC (88 bytes): fn_800329BC
extern unsigned short lbl_8031FF98 __attribute__((section(".sdata")));
unsigned fn_800329BC() {
    if (lbl_8031FF98 <= 1)
        return lbl_8031FF98;
    if (*(unsigned*)0x800000cc == 0)
        lbl_8031FF98 = (*(volatile unsigned short*)0xcc00206e & 2) != 0;
    else
        lbl_8031FF98 = 0;
    return lbl_8031FF98;
}
}

extern "C" {
// 0x80032A14 (20 bytes): fn_80032A14
int fn_80032A14() {
    unsigned msr = fn_8001A260();
    fn_8001A268(msr & ~0x8000u);
    return (msr >> 15) & 1;
}
}

extern "C" {
// 0x80032A28 (20 bytes): fn_80032A28
int fn_80032A28() {
    unsigned msr = fn_8001A260();
    fn_8001A268(msr | 0x8000);
    return (msr >> 15) & 1;
}
}

extern "C" {
// 0x80032A3C (36 bytes): fn_80032A3C
int fn_80032A3C(int enabled) {
    unsigned msr = fn_8001A260();
    fn_8001A268(enabled ? msr | 0x8000 : msr & ~0x8000u);
    return (msr >> 15) & 1;
}
}

extern "C" {
// 0x80032A60 (28 bytes): fn_80032A60
typedef void (*SystemInterruptHandler)(short, SchedulerContext*);
extern SystemInterruptHandler* lbl_80320520 __attribute__((section(".sbss")));

SystemInterruptHandler fn_80032A60(int number, SystemInterruptHandler handler) {
    short interrupt = number;
    SystemInterruptHandler previous = lbl_80320520[interrupt];
    lbl_80320520[interrupt] = handler;
    return previous;
}
}

extern "C" {
// 0x80032A7C (20 bytes): fn_80032A7C
SystemInterruptHandler fn_80032A7C(int number) {
    short interrupt = number;
    return lbl_80320520[interrupt];
}
}

extern "C" {
static volatile unsigned* const processorInterface = (volatile unsigned*)0xcc003000;
static volatile unsigned short* const memoryInterface = (volatile unsigned short*)0xcc004000;
static volatile unsigned* const externalInterface = (volatile unsigned*)0xcc006800;
static volatile unsigned* const audioInterface = (volatile unsigned*)0xcc006c00;

void fn_80033230(unsigned char, SchedulerContext*);
void* fn_8003C3E8(void*, int, unsigned);
unsigned fn_80032DDC(unsigned);

// 0x80032A90 (116 bytes): fn_80032A90
void fn_80032A90() {
    lbl_80320520 = (SystemInterruptHandler*)0x80003040;
    fn_8003C3E8(lbl_80320520, 0, 128);
    schedulerMemory()->systemWords[49] = 0;
    schedulerMemory()->systemWords[50] = 0;
    processorInterface[1] = 0xf0;
    fn_80032DDC(0xffffffe0u);
    fn_800309F0(4, fn_80033230);
}
}

extern "C" {
// 0x80032B04 (728 bytes): fn_80032B04
unsigned fn_80032B04(unsigned pending, unsigned mask) {
    // Service the highest-priority pending group and retire all its bits.
    if (pending & 0xf8000000u) {
        unsigned enables = 0x0;
        if (!(mask & (0x80000000u >> 0))) enables |= 0x1;
        if (!(mask & (0x80000000u >> 1))) enables |= 0x2;
        if (!(mask & (0x80000000u >> 2))) enables |= 0x4;
        if (!(mask & (0x80000000u >> 3))) enables |= 0x8;
        if (!(mask & (0x80000000u >> 4))) enables |= 0x10;
        memoryInterface[14] = enables;
        return pending & ~0xf8000000u;
    }
    if (pending & 0x07000000u) {
        unsigned enables = dspInterface[5] & ~0x1f8u;
        if (!(mask & (0x80000000u >> 5))) enables |= 0x10;
        if (!(mask & (0x80000000u >> 6))) enables |= 0x40;
        if (!(mask & (0x80000000u >> 7))) enables |= 0x100;
        dspInterface[5] = enables;
        return pending & ~0x07000000u;
    }
    if (pending & 0x00800000u) {
        unsigned enables = audioInterface[0] & ~0x2cu;
        if (!(mask & (0x80000000u >> 8))) enables |= 0x4;
        audioInterface[0] = enables;
        return pending & ~0x00800000u;
    }
    if (pending & 0x00700000u) {
        unsigned enables = externalInterface[0] & ~0x2c0fu;
        if (!(mask & (0x80000000u >> 9))) enables |= 0x1;
        if (!(mask & (0x80000000u >> 10))) enables |= 0x4;
        if (!(mask & (0x80000000u >> 11))) enables |= 0x400;
        externalInterface[0] = enables;
        return pending & ~0x00700000u;
    }
    if (pending & 0x000e0000u) {
        unsigned enables = externalInterface[5] & ~0xc0fu;
        if (!(mask & (0x80000000u >> 12))) enables |= 0x1;
        if (!(mask & (0x80000000u >> 13))) enables |= 0x4;
        if (!(mask & (0x80000000u >> 14))) enables |= 0x400;
        externalInterface[5] = enables;
        return pending & ~0x000e0000u;
    }
    if (pending & 0x00018000u) {
        unsigned enables = externalInterface[10] & ~0xfu;
        if (!(mask & (0x80000000u >> 15))) enables |= 0x1;
        if (!(mask & (0x80000000u >> 16))) enables |= 0x4;
        externalInterface[10] = enables;
        return pending & ~0x00018000u;
    }
    if (pending & 0x00007fe0u) {
        unsigned enables = 0xf0;
        if (!(mask & (0x80000000u >> 17))) enables |= 0x800;
        if (!(mask & (0x80000000u >> 20))) enables |= 0x8;
        if (!(mask & (0x80000000u >> 21))) enables |= 0x4;
        if (!(mask & (0x80000000u >> 22))) enables |= 0x2;
        if (!(mask & (0x80000000u >> 23))) enables |= 0x1;
        if (!(mask & (0x80000000u >> 24))) enables |= 0x100;
        if (!(mask & (0x80000000u >> 25))) enables |= 0x1000;
        if (!(mask & (0x80000000u >> 18))) enables |= 0x200;
        if (!(mask & (0x80000000u >> 19))) enables |= 0x400;
        if (!(mask & (0x80000000u >> 26))) enables |= 0x2000;
        processorInterface[1] = enables;
        return pending & ~0x00007fe0u;
    }
    return pending;
}
}

extern "C" {
// 0x80032DDC (136 bytes): fn_80032DDC
unsigned fn_80032DDC(unsigned bits) {
    int enabled = fn_80032A14();
    unsigned* masks = &schedulerMemory()->systemWords[49];
    unsigned old = masks[0];
    unsigned local = masks[1];
    unsigned pending = bits & ~(old | local);
    masks[0] = old | bits;
    unsigned effective = masks[0] | local;
    while (pending)
        pending = fn_80032B04(pending, effective);
    fn_80032A3C(enabled);
    return old;
}
}

extern "C" {
// 0x80032E64 (136 bytes): fn_80032E64
unsigned fn_80032E64(unsigned bits) {
    int enabled = fn_80032A14();
    unsigned* masks = &schedulerMemory()->systemWords[49];
    unsigned old = masks[0];
    unsigned local = masks[1];
    unsigned pending = bits & (old | local);
    masks[0] = old & ~bits;
    unsigned effective = masks[0] | local;
    while (pending)
        pending = fn_80032B04(pending, effective);
    fn_80032A3C(enabled);
    return old;
}
}

extern "C" {
extern unsigned lbl_802A39A8[32];
int fn_80034854();
int fn_80034894();
void fn_80034D38();
unsigned long long x_GetTimerTicks__Fv();

// 0x80032EEC (836 bytes): fn_80032EEC
void fn_80032EEC(unsigned char, SchedulerContext* context) {
    unsigned cause = processorInterface[0] & ~0x10000u;
    if (!cause || !(cause & processorInterface[1])) {
        fn_8003217C(context);
        return;
    }

    unsigned pending = 0;
    if (cause & 0x80) {
        unsigned status = memoryInterface[15];
        if (status & 0x1) pending |= 0x80000000u >> 0;
        if (status & 0x2) pending |= 0x80000000u >> 1;
        if (status & 0x4) pending |= 0x80000000u >> 2;
        if (status & 0x8) pending |= 0x80000000u >> 3;
        if (status & 0x10) pending |= 0x80000000u >> 4;
    }
    if (cause & 0x40) {
        unsigned status = dspInterface[5];
        if (status & 0x8) pending |= 0x80000000u >> 5;
        if (status & 0x20) pending |= 0x80000000u >> 6;
        if (status & 0x80) pending |= 0x80000000u >> 7;
    }
    if (cause & 0x20) {
        unsigned status = audioInterface[0];
        if (status & 0x8) pending |= 0x80000000u >> 8;
    }
    if (cause & 0x10) {
        unsigned status = externalInterface[0];
        if (status & 0x2) pending |= 0x80000000u >> 9;
        if (status & 0x8) pending |= 0x80000000u >> 10;
        if (status & 0x800) pending |= 0x80000000u >> 11;
        status = externalInterface[5];
        if (status & 0x2) pending |= 0x80000000u >> 12;
        if (status & 0x8) pending |= 0x80000000u >> 13;
        if (status & 0x800) pending |= 0x80000000u >> 14;
        status = externalInterface[10];
        if (status & 0x2) pending |= 0x80000000u >> 15;
        if (status & 0x8) pending |= 0x80000000u >> 16;
    }
    if (cause & 0x2000) pending |= 0x80000000u >> 26;
    if (cause & 0x1000) pending |= 0x80000000u >> 25;
    if (cause & 0x400) pending |= 0x80000000u >> 19;
    if (cause & 0x200) pending |= 0x80000000u >> 18;
    if (cause & 0x100) pending |= 0x80000000u >> 24;
    if (cause & 0x8) pending |= 0x80000000u >> 20;
    if (cause & 0x4) pending |= 0x80000000u >> 21;
    if (cause & 0x2) pending |= 0x80000000u >> 22;
    if (cause & 0x800) pending |= 0x80000000u >> 17;
    if (cause & 0x1) pending |= 0x80000000u >> 23;

    unsigned* masks = &schedulerMemory()->systemWords[49];
    pending &= ~(masks[0] | masks[1]);
    if (pending) {
        const unsigned* priority = lbl_802A39A8;
        while (!(pending & *priority))
            ++priority;
        unsigned selected = pending & *priority;
        short number = 0;
        while (!(selected & (0x80000000u >> number)))
            ++number;
        SystemInterruptHandler handler = lbl_80320520[number];
        if (handler) {
            if (number > 4) {
                lbl_80320528 = number;
                unsigned long long ticks = x_GetTimerTicks__Fv();
                lbl_80320534 = (unsigned)ticks;
                lbl_80320530 = ticks >> 32;
                lbl_80320524 = context->srr0;
            }
            fn_80034854();
            handler(number, context);
            fn_80034894();
            fn_80034D38();
            fn_8003217C(context);
            return;
        }
    }
    fn_8003217C(context);
}
}

extern "C" {
// 0x80033230 (80 bytes): fn_80033230
void fn_80033230(unsigned char exception, SchedulerContext* context) {
    // The exception entry still needs to save GPRs and GQRs before dispatch.
    fn_80032EEC(exception, context);
}
}

extern "C" {
// 0x80033280 (24 bytes): fn_80033280
void fn_80033280() {
    unsigned* base = (unsigned*)0x80000000;
    // Clear the module list tail, head and string table in low memory.
    base[0x30c8 / 4] = 0;
    base[0x30d0 / 4] = 0;
    base[0x30cc / 4] = 0;
}
}

extern "C" {
// 0x80033298 (60 bytes): fn_80033298
int fn_80033298(int final) {
    if (final) {
        memoryInterface[8] = 0xff;
        fn_80032DDC(0xf0000000u);
    }
    return 1;
}
}

extern "C" {
// 0x800332D4 (108 bytes): fn_800332D4
void fn_800332D4(short, SchedulerContext* context) {
    unsigned high = memoryInterface[18];
    unsigned address = memoryInterface[17] | ((high & 0x3ff) << 16);
    unsigned cause = memoryInterface[15];
    memoryInterface[16] = 0;
    SystemErrorHandler handler = lbl_80302A10[15];
    if (handler)
        handler(15, context, cause, address);
    else
        fn_800327BC(15, context, cause, address);
}
}

extern "C" {
// 0x80033340 (128 bytes): fn_80033340
void fn_80033340() {
}
}

extern "C" {
// 0x800333C0 (128 bytes): fn_800333C0
void fn_800333C0() {
}
}

extern "C" {
// 0x80033440 (24 bytes): fn_80033440
void fn_80033440(void (*)()) {
}
}

extern "C" {
struct ResetCallback;
extern ResetCallback lbl_802A3A28;
void fn_80033578(ResetCallback*);

// 0x80033458 (288 bytes): fn_80033458
void fn_80033458() {
    unsigned* boot = (unsigned*)0x80000000;
    unsigned size = boot[0xf0 / 4];
    int enabled = fn_80032A14();
    if (size <= 0x01800000)
        fn_80033440(fn_80033340);
    else if (size <= 0x03000000)
        fn_80033440(fn_800333C0);

    memoryInterface[16] = 0;
    memoryInterface[8] = 0xff;
    fn_80032DDC(0xf0000000u);
    fn_80032A60(0, fn_800332D4);
    fn_80032A60(1, fn_800332D4);
    fn_80032A60(2, fn_800332D4);
    fn_80032A60(3, fn_800332D4);
    fn_80032A60(4, fn_800332D4);
    fn_80033578(&lbl_802A3A28);

    unsigned simulated = boot[0xf0 / 4];
    if (simulated < boot[0x28 / 4] && simulated == 0x01800000)
        memoryInterface[20] = 2;
    fn_80032E64(0x08000000);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80033578 (132 bytes): fn_80033578
struct ResetCallback {
    int (*callback)(int);
    unsigned priority;
    ResetCallback* next;
    ResetCallback* previous;
};
struct ResetQueue {
    ResetCallback* head;
    ResetCallback* tail;
};
extern ResetQueue lbl_80320538 __attribute__((section(".sbss")));

void fn_80033578(ResetCallback* entry) {
    ResetCallback* next = lbl_80320538.head;
    while (next && next->priority <= entry->priority)
        next = next->next;

    if (!next) {
        ResetCallback* tail = lbl_80320538.tail;
        if (!tail)
            lbl_80320538.head = entry;
        else
            tail->next = entry;
        entry->previous = tail;
        entry->next = 0;
        lbl_80320538.tail = entry;
    } else {
        entry->next = next;
        ResetCallback* previous = next->previous;
        next->previous = entry;
        entry->previous = previous;
        if (!previous)
            lbl_80320538.head = entry;
        else
            previous->next = entry;
    }
}
}

extern "C" {
// 0x800335FC (112 bytes): thunk_FUN_80033600
void thunk_FUN_80033600(unsigned code) {
    fn_8001A278(fn_8001A270() | 8);
    unsigned start = fn_80035524();
    while (fn_80035524() - start < 4388)
        continue;
    processorInterface[9] = 3;
    processorInterface[9] = code;
    // Once reset is asserted, the processor must not return to the caller.
    for (;;)
        continue;
}
}

extern "C" {
// 0x8003366C (72 bytes): fn_8003366C
void fn_8003366C(unsigned code) {
    fn_80032A14();
    *(volatile unsigned short*)0xcc002002 = 0;
    fn_80031914();
    thunk_FUN_80033600(code << 3);
}
}

extern "C" {
struct SchedulerMutex {
    SchedulerQueue waiters;
    SchedulerThread* owner;
    int count;
    SchedulerMutex* next;
    SchedulerMutex* previous;
};
struct SchedulerThread {
    SchedulerContext context;
    unsigned short state, attributes;
    int suspendCount, priority, basePriority;
    void* result;
    SchedulerQueue* queue;
    SchedulerThread* next;
    SchedulerThread* previous;
    SchedulerQueue join;
    SchedulerMutex* waitingFor;
    SchedulerMutex* firstOwned;
    SchedulerMutex* lastOwned;
    SchedulerThread* nextActive;
    SchedulerThread* previousActive;
    unsigned* stackTop;
    unsigned* stackBottom;
    int error;
};


void fn_80034D68(SchedulerThread*);
void fn_800356E0(unsigned, int);
int fn_80037418(int);
unsigned char* fn_80033FB4();
int fn_80034374(int);
int fn_800343BC();

inline void cancelResetThreads() {
    SchedulerThread* thread = schedulerMemory()->active.head;
    while (thread) {
        SchedulerThread* next = thread->nextActive;
        if (thread->state == 1 || thread->state == 4)
            fn_80034D68(thread);
        thread = next;
    }
}

inline int callResetCallbacks(int final) {
    int failed = 0;
    for (ResetCallback* entry = lbl_80320538.head; entry; entry = entry->next)
        failed |= !entry->callback(final);
    failed |= !fn_800343BC();
    return !failed;
}

// 0x800336B4 (632 bytes): fn_800336B4
void fn_800336B4(int mode, unsigned code, int menu) {
    fn_80034854();
    fn_800316F8();
    int previous = 0;
    if (mode == 2)
        previous = fn_80037418(1);
    while (!callResetCallbacks(0))
        continue;
    if (mode == 1 && menu) {
        unsigned char* data = fn_80033FB4();
        data[19] |= 0x40;
        fn_80034374(1);
        while (!fn_800343BC())
            continue;
    }
    fn_80032A14();
    callResetCallbacks(1);
    fn_80031A3C();
    if (mode == 1) {
        fn_8003366C(code);
    } else if (mode == 0) {
        cancelResetThreads();
        fn_80034894();
        fn_800356E0(code, menu);
    }
    cancelResetThreads();
    fn_8003C3E8((void*)0x80000040, 0, 140);
    fn_8003C3E8((void*)0x800000d4, 0, 20);
    fn_8003C3E8((void*)0x800000f4, 0, 4);
    fn_8003C3E8((void*)0x80003000, 0, 192);
    fn_8003C3E8((void*)0x800030c8, 0, 12);
    fn_8003C3E8((void*)0x800030e2, 0, 1);
    fn_80037418(previous);
}
}

extern "C" {
// 0x8003392C (48 bytes): fn_8003392C

unsigned fn_8003392C() {
    if (*(unsigned char*)0x800030e2)
        return 0x80000000u;
    return (processorInterface[9] & 0xfffffff8u) >> 3;
}
}

extern "C" {
typedef void (*ResetSwitchCallback)();
extern ResetSwitchCallback lbl_80320540 __attribute__((section(".sbss")));
extern int lbl_80320544 __attribute__((section(".sbss")));
extern int lbl_80320548 __attribute__((section(".sbss")));
extern unsigned lbl_803204E8 __attribute__((section(".sbss")));
extern unsigned lbl_803204EC __attribute__((section(".sbss")));
extern unsigned lbl_80320550 __attribute__((section(".sbss")));
extern unsigned lbl_80320554 __attribute__((section(".sbss")));
extern unsigned lbl_80320558 __attribute__((section(".sbss")));
extern unsigned lbl_8032055C __attribute__((section(".sbss")));

long long fn_8003552C();

inline long long resetTime(unsigned high, unsigned low) {
    return ((unsigned long long)high << 32) | low;
}

inline unsigned timerFrequency() {
    return *(unsigned*)0x800000f8 / 4;
}

inline unsigned resetDebounceTicks() {
    return (timerFrequency() / 125000 * 100) / 8;
}

// 0x8003395C (244 bytes): fn_8003395C
void fn_8003395C(short, SchedulerContext*) {
    long long start = fn_8003552C();
    lbl_8032055C = (unsigned)start;
    lbl_80320558 = start >> 32;
    unsigned delay = resetDebounceTicks();
    while (fn_8003552C() - resetTime(lbl_80320558, lbl_8032055C) < delay) {
        if (processorInterface[0] & 0x10000)
            break;
    }
    if (!(processorInterface[0] & 0x10000)) {
        lbl_80320544 = 1;
        lbl_80320548 = 1;
        fn_80032DDC(0x200);
        ResetSwitchCallback callback = lbl_80320540;
        if (callback) {
            lbl_80320540 = 0;
            callback();
        }
    }
    processorInterface[0] = 2;
}
}

extern "C" {
// 0x80033A50 (664 bytes): fn_80033A50
int fn_80033A50() {
    int enabled = fn_80032A14();
    long long now = fn_8003552C();
    int state;
    if (!(processorInterface[0] & 0x10000)) {
        if (!lbl_80320544) {
            lbl_80320544 = 1;
            state = resetTime(lbl_80320550, lbl_80320554) != 0;
            lbl_8032055C = (unsigned)now;
            lbl_80320558 = now >> 32;
        } else {
            state = resetTime(lbl_80320550, lbl_80320554) != 0 ||
                    now - resetTime(lbl_80320558, lbl_8032055C) > resetDebounceTicks();
        }
    } else if (lbl_80320544) {
        lbl_80320544 = 0;
        state = lbl_80320548;
        lbl_80320554 = state ? (unsigned)now : 0;
        lbl_80320550 = state ? now >> 32 : 0;
    } else {
        long long released = resetTime(lbl_80320550, lbl_80320554);
        if (released && now - released < timerFrequency() / 1000 * 40) {
            state = 1;
        } else {
            state = 0;
            lbl_80320554 = 0;
            lbl_80320550 = 0;
        }
    }
    lbl_80320548 = state;

    // After the configured delay, alternate two seconds on and two off.
    unsigned minutes = *(unsigned char*)0x800030e3 & 63;
    if (minutes) {
        long long deadline = resetTime(lbl_803204E8, lbl_803204EC) +
                             (long long)(minutes * 60) * timerFrequency();
        if (deadline < now)
            state = !(((now - deadline) / timerFrequency() / 2) & 1);
    }
    fn_80032A3C(enabled);
    return state;
}
}

extern "C" {
// 0x80033CE8 (32 bytes): fn_80033CE8
int fn_80033CE8() {
    return fn_80033A50();
}
}

extern "C" {
struct SramControl {
    union {
        unsigned char bytes[64];
        unsigned short words[32];
    };
    unsigned dirtyOffset;
    int interrupts;
    int locked;
    int synced;
};
extern SramControl lbl_80302A60;

typedef void (*SramCallback)(int, SchedulerContext*);
int fn_80026890(unsigned, int, SramCallback);
int fn_80026198(unsigned, int, int);
void fn_80026984(unsigned);
int fn_80025644(unsigned, void*, int, int, SramCallback);
int fn_80025A2C(unsigned);
int fn_800258A0(unsigned, void*, int, int);
int fn_80025940(unsigned, void*, int, int, SramCallback);
int fn_800262C4(unsigned);
int fn_80033D68(void*, unsigned, unsigned);

// 0x80033D08 (96 bytes): fn_80033D08
void fn_80033D08(int, SchedulerContext*) {
    SramControl* control = &lbl_80302A60;
    unsigned offset = control->dirtyOffset;
    control->synced = fn_80033D68(control->bytes + offset, offset, 64 - offset);
    if (control->synced)
        control->dirtyOffset = 64;
}
}

extern "C" {
// 0x80033D68 (280 bytes): fn_80033D68
inline int writeSram(void* data, unsigned offset, unsigned length) {
    if (!fn_80026890(0, 1, fn_80033D08))
        return 0;
    if (!fn_80026198(0, 1, 3)) {
        fn_80026984(0);
        return 0;
    }
    unsigned command = 0xa0000000u | (0x100 + (offset << 6));
    int failed = !fn_80025644(0, &command, 4, 1, 0);
    failed |= !fn_80025A2C(0);
    failed |= !fn_800258A0(0, data, length, 1);
    failed |= !fn_800262C4(0);
    fn_80026984(0);
    return !failed;
}

int fn_80033D68(void* data, unsigned offset, unsigned length) {
    return writeSram(data, offset, length);
}
}

extern "C" {
// 0x80033E80 (308 bytes): fn_80033E80
inline int readSram(void* data) {
    fn_800317E4(data, 64);
    if (!fn_80026890(0, 1, 0))
        return 0;
    if (!fn_80026198(0, 1, 3)) {
        fn_80026984(0);
        return 0;
    }
    unsigned command = 0x20000100;
    int failed = !fn_80025644(0, &command, 4, 1, 0);
    failed |= !fn_80025A2C(0);
    failed |= !fn_80025940(0, data, 64, 0, 0);
    failed |= !fn_80025A2C(0);
    failed |= !fn_800262C4(0);
    fn_80026984(0);
    return !failed;
}

void fn_80033E80() {
    SramControl* control = &lbl_80302A60;
    control->interrupts = 0;
    control->locked = 0;
    control->synced = readSram(control->bytes);
    control->dirtyOffset = 64;
}
}

extern "C" {
// 0x80033FB4 (92 bytes): fn_80033FB4
inline unsigned short* lockSram(unsigned offset) {
    SramControl* control = &lbl_80302A60;
    int enabled = fn_80032A14();
    if (control->locked) {
        fn_80032A3C(enabled);
        return 0;
    }
    control->interrupts = enabled;
    control->locked = 1;
    return control->words + offset / 2;
}

unsigned char* fn_80033FB4() {
    return (unsigned char*)lockSram(0);
}
}

extern "C" {
// 0x80034010 (92 bytes): fn_80034010
unsigned short* fn_80034010() {
    return lockSram(20);
}
}

extern "C" {
// 0x8003406C (776 bytes): fn_8003406C
int fn_8003406C(int commit, unsigned offset) {
    SramControl* control = &lbl_80302A60;
    if (commit) {
        unsigned short* words = control->words;
        if (!offset) {
            unsigned char& flags = control->bytes[19];
            if ((flags & 3) > 2)
                flags &= ~3;
            // The two checksums cover only the four configuration words.
            words[0] = words[1] = 0;
            for (unsigned short* p = words + 6; p < words + 10; ++p) {
                words[0] += *p;
                words[1] += ~*p;
            }
        }
        // A pending base write also covers any newer extended settings.
        if (offset < control->dirtyOffset)
            control->dirtyOffset = offset;
        unsigned start = control->dirtyOffset;
        control->synced = writeSram(control->bytes + start, start, 64 - start);
        if (control->synced)
            control->dirtyOffset = 64;
    }
    control->locked = 0;
    fn_80032A3C(control->interrupts);
    return control->synced;
}
}

extern "C" {
// 0x80034374 (36 bytes): fn_80034374
int fn_80034374(int commit) {
    return fn_8003406C(commit, 0);
}
}

extern "C" {
// 0x80034398 (36 bytes): fn_80034398
int fn_80034398(int commit) {
    return fn_8003406C(commit, 20);
}
}

extern "C" {
// 0x800343BC (16 bytes): fn_800343BC
int fn_800343BC() {
    return lbl_80302A60.synced;
}
}

extern "C" {
// 0x800343CC (128 bytes): fn_800343CC
unsigned fn_800343CC() {
    unsigned char* data = (unsigned char*)lockSram(0);
    unsigned stereo = (data[19] & 4) != 0;
    fn_8003406C(0, 0);
    return stereo;
}
}

extern "C" {
// 0x8003444C (164 bytes): fn_8003444C
void fn_8003444C(unsigned mode) {
    unsigned stereo = (mode & 1) << 2;
    unsigned char* data = (unsigned char*)lockSram(0);
    if (stereo == (data[19] & 4)) {
        fn_8003406C(0, 0);
    } else {
        data[19] &= ~4;
        data[19] |= stereo;
        fn_8003406C(1, 0);
    }
}
}

extern "C" {
// 0x800344F0 (108 bytes): fn_800344F0
unsigned char fn_800344F0() {
    unsigned char* data = (unsigned char*)lockSram(0);
    unsigned char language = data[18];
    fn_8003406C(0, 0);
    return language;
}
}

extern "C" {
// 0x8003455C (132 bytes): fn_8003455C
unsigned short fn_8003455C(int channel) {
    unsigned short* extended = lockSram(20);
    unsigned short id = extended[14 + channel];
    fn_8003406C(0, 20);
    return id;
}
}

extern "C" {
// 0x800345E0 (172 bytes): fn_800345E0
void fn_800345E0(int channel, unsigned short id) {
    unsigned short* extended = lockSram(20);
    if (extended[14 + channel] != id) {
        extended[14 + channel] = id;
        fn_8003406C(1, 20);
    } else {
        fn_8003406C(0, 20);
    }
}
}

extern "C" {
// 0x8003468C (32 bytes): fn_8003468C
void fn_8003468C() {
}
}

extern "C" {
// 0x800346AC (100 bytes): fn_800346AC
void fn_800346AC() {
}
}

extern "C" {
struct SchedulerStorage {
    SchedulerQueue ready[32];
    SchedulerThread idle;
    SchedulerThread initial;
    SchedulerContext idleContext;
};
extern SchedulerStorage lbl_80302AB8;
extern volatile unsigned lbl_80320560 __attribute__((section(".sbss")));
extern int lbl_80320564 __attribute__((section(".sbss")));
extern int lbl_80320568 __attribute__((section(".sbss")));
void fn_80034838(SchedulerQueue*);

// 0x80034710 (296 bytes): fn_80034710
void fn_80034710() {
    SchedulerThread* thread = &lbl_80302AB8.initial;
    thread->state = 2;
    thread->attributes = 1;
    thread->priority = thread->basePriority = 16;
    thread->suspendCount = 0;
    thread->result = (void*)-1;
    thread->waitingFor = 0;
    fn_80034838(&thread->join);
    thread->firstOwned = thread->lastOwned = 0;
    SchedulerLowMemory* memory = schedulerMemory();
    memory->floatingPointOwner = &thread->context;
    fn_8003225C(&thread->context);
    fn_80032094(&thread->context);
    // Initial stack bounds in the GJXP51 executable.
    thread->stackTop = (unsigned*)0x80331580;
    thread->stackBottom = (unsigned*)0x80321580;
    *thread->stackBottom = 0xdeadbabe;
    lbl_80320560 = 0;
    memory->currentThread = thread;
    lbl_80320564 = 0;
    for (int i = 0; i < 32; ++i)
        fn_80034838(&lbl_80302AB8.ready[i]);
    fn_80034838(&memory->active);
    memory->active.head = memory->active.tail = thread;
    thread->previousActive = thread->nextActive = 0;
    fn_8003225C(&lbl_80302AB8.idleContext);
    lbl_80320568 = 0;
}
}

extern "C" {
// 0x80034838 (16 bytes): fn_80034838
void fn_80034838(SchedulerQueue* q) {
    q->head = 0;
    q->tail = 0;
}
}

extern "C" {
// 0x80034848 (12 bytes): fn_80034848
SchedulerThread* fn_80034848() {
    return schedulerMemory()->currentThread;
}
}

extern "C" {
// 0x80034854 (64 bytes): fn_80034854
int fn_80034854() {
    int enabled = fn_80032A14();
    int previous = lbl_80320568++;
    fn_80032A3C(enabled);
    return previous;
}
}

extern "C" {
// 0x80034894 (64 bytes): fn_80034894
int fn_80034894() {
    int enabled = fn_80032A14();
    int previous = lbl_80320568--;
    fn_80032A3C(enabled);
    return previous;
}
}

extern "C" {
// 0x800348D4 (104 bytes): fn_800348D4

inline void unlinkThread(SchedulerThread* thread, SchedulerQueue* queue) {
    SchedulerThread* next = thread->next;
    SchedulerThread* previous = thread->previous;
    if (!next)
        queue->tail = previous;
    else
        next->previous = previous;
    if (!previous)
        queue->head = next;
    else
        previous->next = next;
}

void fn_800348D4(SchedulerThread* thread) {
    SchedulerQueue* queue = thread->queue;
    unlinkThread(thread, queue);
    if (!queue->head)
        lbl_80320560 &= ~(1u << (31 - thread->priority));
    thread->queue = 0;
}
}

extern "C" {
// 0x8003493C (60 bytes): fn_8003493C
int fn_8003493C(SchedulerThread* thread) {
    int priority = thread->basePriority;
    for (SchedulerMutex* mutex = thread->firstOwned; mutex; mutex = mutex->next) {
        SchedulerThread* waiter = mutex->waiters.head;
        if (waiter && waiter->priority < priority)
            priority = waiter->priority;
    }
    return priority;
}
}

extern "C" {
// 0x80034978 (448 bytes): fn_80034978
inline void appendThread(SchedulerThread* thread) {
    SchedulerThread* tail = thread->queue->tail;
    if (!tail)
        thread->queue->head = thread;
    else
        tail->next = thread;
    thread->previous = tail;
    thread->next = 0;
    thread->queue->tail = thread;
}

inline void queueRunnable(SchedulerThread* thread) {
    thread->queue = &lbl_80302AB8.ready[thread->priority];
    appendThread(thread);
    lbl_80320560 |= 1u << (31 - thread->priority);
    lbl_80320564 = 1;
}

inline void queueByPriority(SchedulerThread* thread) {
    SchedulerThread* next = thread->queue->head;
    while (next && next->priority <= thread->priority)
        next = next->next;
    if (!next) {
        appendThread(thread);
    } else {
        thread->next = next;
        SchedulerThread* previous = next->previous;
        next->previous = thread;
        thread->previous = previous;
        if (!previous)
            thread->queue->head = thread;
        else
            previous->next = thread;
    }
}

SchedulerThread* fn_80034978(SchedulerThread* thread, int priority) {
    switch (thread->state) {
    case 1: // Ready
        fn_800348D4(thread);
        thread->priority = priority;
        queueRunnable(thread);
        break;
    case 4: // Waiting
        unlinkThread(thread, thread->queue);
        thread->priority = priority;
        queueByPriority(thread);
        if (thread->waitingFor)
            return thread->waitingFor->owner;
        break;
    case 2: // Running
        lbl_80320564 = 1;
        thread->priority = priority;
        break;
    }
    return 0;
}
}

extern "C" {
// 0x80034B38 (512 bytes): fn_80034B38
inline int firstReadyPriority(unsigned bits) {
    int priority = 0;
    while (bits && !(bits & 0x80000000u)) {
        ++priority;
        bits <<= 1;
    }
    return bits ? priority : 32;
}

inline SchedulerThread* popThread(SchedulerQueue* queue) {
    SchedulerThread* thread = queue->head;
    SchedulerThread* next = thread->next;
    if (next)
        next->previous = 0;
    else
        queue->tail = 0;
    queue->head = next;
    return thread;
}

SchedulerThread* fn_80034B38(int yield) {
    if (lbl_80320568 > 0)
        return 0;
    SchedulerContext* context = fn_800320F0();
    SchedulerLowMemory* memory = schedulerMemory();
    SchedulerThread* current = memory->currentThread;
    if (context != (SchedulerContext*)current)
        return 0;
    if (current) {
        if (current->state == 2) {
            if (!yield && current->priority <= firstReadyPriority(lbl_80320560))
                return 0;
            current->state = 1;
            queueRunnable(current);
        }
        if (!(current->context.state & 2) && fn_800320FC(&current->context))
            return 0;
    }

    memory->currentThread = 0;
    if (!lbl_80320560) {
        SchedulerContext* idle = &lbl_80302AB8.idleContext;
        fn_80032094(idle);
        do {
            fn_80032A28();
            // Interrupt handlers can enqueue a thread while the CPU is idle.
            while (!lbl_80320560)
                continue;
            fn_80032A14();
        } while (!lbl_80320560);
        fn_8003225C(idle);
    }
    lbl_80320564 = 0;
    int priority = firstReadyPriority(lbl_80320560);
    SchedulerQueue* queue = &lbl_80302AB8.ready[priority];
    SchedulerThread* next = popThread(queue);
    if (!queue->head)
        lbl_80320560 &= ~(1u << (31 - priority));
    next->queue = 0;
    next->state = 2;
    memory->currentThread = next;
    fn_80032094(&next->context);
    fn_8003217C(&next->context);
    return next;
}
}

extern "C" {
// 0x80034D38 (48 bytes): fn_80034D38
void fn_80034D38() {
    if (lbl_80320564)
        fn_80034B38(0);
}
}

extern "C" {
// 0x80034D68 (444 bytes): fn_80034D68
void fn_80035624(SchedulerThread*);
void fn_80035408(SchedulerQueue*);

inline void updateOwners(SchedulerThread* waiter) {
    if (!waiter->waitingFor)
        return;
    SchedulerThread* owner = waiter->waitingFor->owner;
    while (owner && owner->suspendCount <= 0) {
        int priority = fn_8003493C(owner);
        if (priority == owner->priority)
            break;
        owner = fn_80034978(owner, priority);
    }
}

void fn_80034D68(SchedulerThread* thread) {
    int enabled = fn_80032A14();
    switch (thread->state) {
    case 1:
        if (thread->suspendCount <= 0)
            fn_800348D4(thread);
        break;
    case 2:
        lbl_80320564 = 1;
        break;
    case 4:
        unlinkThread(thread, thread->queue);
        thread->queue = 0;
        if (thread->suspendCount <= 0)
            updateOwners(thread);
        break;
    default:
        fn_80032A3C(enabled);
        return;
    }
    fn_8003225C(&thread->context);
    if (thread->attributes & 1) {
        SchedulerThread* next = thread->nextActive;
        SchedulerThread* previous = thread->previousActive;
        if (next)
            next->previousActive = previous;
        else
            schedulerMemory()->active.tail = previous;
        if (previous)
            previous->nextActive = next;
        else
            schedulerMemory()->active.head = next;
        thread->state = 0;
    } else {
        thread->state = 8;
    }
    fn_80035624(thread);
    fn_80035408(&thread->join);
    if (lbl_80320564)
        fn_80034B38(0);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80034F24 (648 bytes): fn_80034F24
int fn_80034F24(SchedulerThread* thread) {
    int enabled = fn_80032A14();
    int previous = thread->suspendCount--;
    if (thread->suspendCount < 0) {
        thread->suspendCount = 0;
    } else if (!thread->suspendCount) {
        switch (thread->state) {
        case 1:
            thread->priority = fn_8003493C(thread);
            queueRunnable(thread);
            break;
        case 4:
            unlinkThread(thread, thread->queue);
            thread->priority = fn_8003493C(thread);
            queueByPriority(thread);
            updateOwners(thread);
            break;
        }
        if (lbl_80320564)
            fn_80034B38(0);
    }
    fn_80032A3C(enabled);
    return previous;
}
}

extern "C" {
// 0x800351AC (368 bytes): fn_800351AC
int fn_800351AC(SchedulerThread* thread) {
    int enabled = fn_80032A14();
    int previous = thread->suspendCount++;
    if (!previous) {
        switch (thread->state) {
        case 2:
            lbl_80320564 = 1;
            thread->state = 1;
            break;
        case 1:
            fn_800348D4(thread);
            break;
        case 4:
            unlinkThread(thread, thread->queue);
            thread->priority = 32;
            appendThread(thread);
            updateOwners(thread);
            break;
        }
        if (lbl_80320564)
            fn_80034B38(0);
    }
    fn_80032A3C(enabled);
    return previous;
}
}

extern "C" {
// 0x8003531C (236 bytes): fn_8003531C
void fn_8003531C(SchedulerQueue* queue) {
    int enabled = fn_80032A14();
    SchedulerThread* thread = schedulerMemory()->currentThread;
    thread->state = 4;
    thread->queue = queue;
    queueByPriority(thread);
    lbl_80320564 = 1;
    if (lbl_80320564)
        fn_80034B38(0);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80035408 (260 bytes): fn_80035408
void fn_80035408(SchedulerQueue* queue) {
    int enabled = fn_80032A14();
    while (queue->head) {
        SchedulerThread* thread = popThread(queue);
        thread->state = 1;
        if (thread->suspendCount <= 0)
            queueRunnable(thread);
    }
    if (lbl_80320564)
        fn_80034B38(0);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x8003550C (24 bytes): x_GetTimerTicks__Fv
unsigned long long x_GetTimerTicks__Fv() {
    // Stub for the time-base register read.
    return 0;
}
}

extern "C" {
// 0x80035524 (8 bytes): fn_80035524
unsigned fn_80035524() {
    return (unsigned)x_GetTimerTicks__Fv();
}
}

extern "C" {
// 0x8003552C (100 bytes): fn_8003552C
long long fn_8003552C() {
    int enabled = fn_80032A14();
    unsigned long long time = x_GetTimerTicks__Fv() + *(unsigned long long*)0x800030d8;
    fn_80032A3C(enabled);
    return time;
}
}

extern "C" {
void _Exit();
void fn_8001A2A0();
extern void (*lbl_8028B1D8[])();

// 0x80035590 (32 bytes): fn_80035590
void fn_80035590() {
    _Exit();
}
}

extern "C" {
// 0x800355B0 (84 bytes): Exit
void Exit() {
    for (void (**entry)() = lbl_8028B1D8; *entry; ++entry)
        (*entry)();
    _Exit();
}
}

extern "C" {
// 0x80035604 (32 bytes): _Exit
void _Exit() {
    fn_8001A2A0();
}
}

extern "C" {
// 0x80035624 (112 bytes): fn_80035624
void fn_80035624(SchedulerThread* thread) {
    while (thread->firstOwned) {
        SchedulerMutex* mutex = thread->firstOwned;
        SchedulerMutex* next = mutex->next;
        if (next)
            next->previous = 0;
        else
            thread->lastOwned = 0;
        thread->firstOwned = next;
        mutex->count = 0;
        mutex->owner = 0;
        fn_80035408(&mutex->waiters);
    }
}
}

extern "C" {
// 0x80035694 (44 bytes): fn_80035694
void fn_80035694(void (*entry)()) {
    fn_80032A14();
    fn_80031914();
    // The target synchronizes the instruction stream before the transfer.
    entry();
}
}

extern "C" {
// 0x800356C0 (20 bytes): fn_800356C0
void fn_800356C0() {
}
}

extern "C" {
// 0x800356D4 (12 bytes): fn_800356D4
void fn_800356D4() { lbl_80320578 = 1; }
}

extern "C" {
struct RebootHeader {
    char date[16];
    unsigned entry;
    unsigned loaderSize;
    unsigned rebootSize;
    unsigned reserved;
};
struct RebootCommand {
    RebootCommand* next;
    RebootCommand* previous;
    unsigned command;
    int state;
    unsigned offset, length;
    void* destination;
    unsigned currentTransfer, transferred;
    void* discId;
    void (*callback)(int, RebootCommand*);
    void* userData;
};
extern RebootHeader lbl_803034A0;
extern unsigned lbl_80320570 __attribute__((section(".sbss")));
extern unsigned lbl_80320574 __attribute__((section(".sbss")));
void fn_80021CF4();
int fn_80023BD4(int);
void fn_80024010(void (*)());
int fn_80023F2C();
int fn_80023870(RebootCommand*, void*, unsigned, unsigned, void (*)(int, RebootCommand*));

inline void waitForRebootRead(volatile RebootCommand* request) {
    for (;;) {
        int state = request->state;
        if (!state)
            return;
        if (state == -1 || (state >= 2 && state < 12))
            fn_8003366C(*(volatile unsigned*)0x817ffffc);
    }
}

// 0x800356E0 (448 bytes): fn_800356E0
void fn_800356E0(unsigned, int) {
    SchedulerContext context;
    RebootCommand headerRead, codeRead;
    fn_80032A14();
    *(unsigned*)0x817ffffc = 0;
    *(unsigned*)0x817ffff8 = 0;
    *(unsigned char*)0x800030e2 = 1;
    *(unsigned*)0x812fdff0 = lbl_80320570;
    *(unsigned*)0x812fdfec = lbl_80320574;
    fn_8003225C(&context);
    fn_80032094(&context);
    fn_80021CF4();
    fn_80023BD4(1);
    fn_80024010(fn_800356D4);
    if (!fn_80023F2C())
        fn_8003366C(*(unsigned*)0x817ffffc);
    fn_80032DDC(0xffffffe0u);
    fn_80032E64(0x400);
    fn_80032A28();
    while (!lbl_80320578)
        continue;
    fn_80023870(&headerRead, &lbl_803034A0, 32, 0x2440, 0);
    waitForRebootRead(&headerRead);

    unsigned length = (lbl_803034A0.rebootSize + 31) & ~31u;
    unsigned offset = 0x2440 + 32 + lbl_803034A0.loaderSize;
    while (!lbl_80320578)
        continue;
    void* destination = (void*)0x81300000;
    fn_80023870(&codeRead, destination, length, offset, 0);
    waitForRebootRead(&codeRead);
    fn_800318DC(destination, length);
    fn_80035694((void (*)())destination);
}
}

extern "C" {
struct ControllerStatus {
    unsigned short buttons;
    signed char x, y, subX, subY;
    unsigned char left, right, analogA, analogB;
    signed char error;
};
typedef void (*ControllerDecoder)(int, ControllerStatus*, const unsigned*);
extern unsigned lbl_803205A8 __attribute__((section(".sbss")));
extern unsigned lbl_8031FFB0 __attribute__((section(".sdata")));
extern unsigned lbl_8031FFB4 __attribute__((section(".sdata")));
extern ControllerDecoder lbl_8031FFB8 __attribute__((section(".sdata")));
struct ControllerOrigins {
    ControllerStatus status[4];
    unsigned probe[4];
};
extern ControllerOrigins lbl_803034D0;

void fn_80036A7C(int, ControllerStatus*, const unsigned*);
void fn_80036BF0(int, ControllerStatus*, const unsigned*);
void fn_80036D64(int, ControllerStatus*, const unsigned*);

typedef void (*SerialCallback)(int, unsigned, SchedulerContext*);
typedef void (*TypeCallback)(int, unsigned);

extern int lbl_8031FFA8 __attribute__((section(".sdata")));
extern unsigned lbl_8031FFAC __attribute__((section(".sdata")));
extern unsigned char lbl_8031FFBC[] __attribute__((section(".sdata")));
extern unsigned char lbl_8031FFC0[] __attribute__((section(".sdata")));
extern unsigned lbl_803034C0[4];
extern ResetCallback lbl_802A42A8;
extern unsigned lbl_80320580 __attribute__((section(".sbss")));
extern unsigned lbl_80320584 __attribute__((section(".sbss")));
extern unsigned lbl_80320588 __attribute__((section(".sbss")));
extern unsigned lbl_8032058C __attribute__((section(".sbss")));
extern unsigned lbl_80320590 __attribute__((section(".sbss")));
extern unsigned lbl_80320594 __attribute__((section(".sbss")));
extern unsigned lbl_80320598 __attribute__((section(".sbss")));
extern unsigned lbl_803205B8 __attribute__((section(".sbss")));

void fn_80035CA0(int, unsigned);
void fn_80036A1C(unsigned);
int fn_800374B4(int);
unsigned fn_80038038(int);
void fn_800380B4(int, unsigned);
void fn_800380C8();
unsigned fn_80038144(unsigned);
unsigned fn_800381E0(unsigned);
int fn_80038320(int, unsigned*);
int fn_80038470(int, void*, unsigned, void*, unsigned, SerialCallback, long long);
unsigned fn_80038874(int);
unsigned fn_80038A38(int, TypeCallback);
void fn_80038C58();

inline unsigned controllerBit(int channel) {
    return 0x80000000u >> channel;
}

// 0x800358A0 (420 bytes): fn_800358A0
void fn_800358A0(int channel) {
    ControllerStatus& origin = lbl_803034D0.status[channel];
    switch (lbl_8031FFB0 & 0x700) {
    case 0:
    case 0x500:
    case 0x600:
    case 0x700:
        origin.left &= 0xf0;
        origin.right &= 0xf0;
        origin.analogA &= 0xf0;
        origin.analogB &= 0xf0;
        break;
    case 0x100:
        origin.subX &= 0xf0;
        origin.subY &= 0xf0;
        origin.analogA &= 0xf0;
        origin.analogB &= 0xf0;
        break;
    case 0x200:
        origin.subX &= 0xf0;
        origin.subY &= 0xf0;
        origin.left &= 0xf0;
        origin.right &= 0xf0;
        break;
    }
    origin.x -= 128;
    origin.y -= 128;
    origin.subX -= 128;
    origin.subY -= 128;
    if ((lbl_8031FFAC & controllerBit(channel)) && origin.x > 64 &&
        (fn_80038874(channel) & 0xffff0000u) == 0x09000000)
        origin.x = 0;
}
}

extern "C" {
inline void enableController(int channel) {
    unsigned response[2];
    lbl_80320584 |= controllerBit(channel);
    fn_80038320(channel, response);
    fn_800380B4(channel, 0x400000 | lbl_8031FFB0);
    fn_80038144(lbl_80320584);
}

inline void disableController(int channel) {
    unsigned bit = controllerBit(channel);
    int enabled = fn_80032A14();
    fn_800381E0(bit);
    lbl_80320584 &= ~bit;
    lbl_80320590 &= ~bit;
    lbl_80320594 &= ~bit;
    lbl_80320598 &= ~bit;
    fn_800345E0(channel, 0);
    fn_80032A3C(enabled);
}

inline void nextController() {
    int channel = firstReadyPriority(lbl_80320588);
    lbl_8031FFA8 = channel;
    if (channel != 32) {
        lbl_80320588 &= ~controllerBit(channel);
        fn_8003C3E8(&lbl_803034D0.status[channel], 0, sizeof(ControllerStatus));
        fn_80038A38(channel, fn_80035CA0);
    }
}

// 0x80035A44 (196 bytes): fn_80035A44
void fn_80035A44(int, unsigned error, SchedulerContext*) {
    if (!(error & 15)) {
        fn_800358A0(lbl_8031FFA8);
        enableController(lbl_8031FFA8);
    }
    nextController();
}
}

extern "C" {
// 0x80035B08 (192 bytes): fn_80035B08
void fn_80035B08(int channel, unsigned error, SchedulerContext*) {
    if (lbl_80320584 & controllerBit(channel)) {
        if (!(error & 15))
            fn_800358A0(channel);
        if (error & 8)
            disableController(channel);
    }
}
}

extern "C" {
// 0x80035BC8 (216 bytes): fn_80035BC8
void fn_80035BC8(int, unsigned error, SchedulerContext*) {
    if (!(error & 15)) {
        enableController(lbl_8031FFA8);
        lbl_80320590 |= controllerBit(lbl_8031FFA8);
    }
    nextController();
}
}

extern "C" {
// 0x80035CA0 (812 bytes): fn_80035CA0
void fn_80035CA0(int, unsigned type) {
    int channel = lbl_8031FFA8;
    unsigned bit = controllerBit(channel);
    unsigned calibrate = lbl_8032058C & bit;
    lbl_8032058C &= ~bit;
    if (type & 15) {
        nextController();
        return;
    }
    type &= ~255u;
    lbl_803034C0[channel] = type;
    if ((type & 0x18000000) != 0x08000000 || !(type & 0x01000000)) {
        nextController();
        return;
    }
    if (lbl_8031FFB4 < 2) {
        enableController(channel);
        nextController();
        return;
    }

    ControllerStatus* origin = &lbl_803034D0.status[channel];
    int started = 1;
    if (!(type & 0x80000000u) || (type & 0x04000000)) {
        if (calibrate)
            started = fn_80038470(channel, lbl_8031FFC0, 3, origin, 10, fn_80035A44, 0);
        else
            started = fn_80038470(channel, lbl_8031FFBC, 1, origin, 10, fn_80035A44, 0);
    } else if ((type & 0x001c0000) == 0x00100000) {
        if (type & 0x40000000)
            started = fn_80038470(channel, lbl_8031FFBC, 1, origin, 10, fn_80035A44, 0);
        else
            started = fn_80038470(channel, &lbl_803034D0.probe[channel], 3, origin, 8, fn_80035BC8, 0);
    }
    if (!started) {
        lbl_80320598 |= bit;
        nextController();
    }
}
}

extern "C" {
// 0x80035FCC (308 bytes): fn_80035FCC
void fn_80035FCC(int channel, unsigned type) {
    unsigned bit = controllerBit(channel);
    if (!(lbl_80320584 & bit))
        return;
    lbl_80320590 &= ~bit;
    lbl_80320594 &= ~bit;
    if ((type & 0xc41c000fu) == 0xc0100000u)
        fn_80038470(channel, lbl_8031FFBC, 1, &lbl_803034D0.status[channel], 10, fn_80035B08, 0);
    else
        disableController(channel);
}
}

extern "C" {
inline int resetControllers(unsigned mask, int explicitRequest) {
    int enabled = fn_80032A14();
    mask |= lbl_80320598;
    mask &= ~(lbl_80320590 | lbl_80320594);
    lbl_80320598 = 0;
    lbl_80320588 |= mask;
    unsigned active = lbl_80320584 & lbl_80320588;
    lbl_80320584 &= ~mask;
    if (explicitRequest ? !(*(unsigned char*)0x800030e3 & 0x40) : lbl_8031FFB4 == 4)
        lbl_8032058C |= mask;
    fn_800381E0(active);
    if (lbl_8031FFA8 == 32)
        nextController();
    fn_80032A3C(enabled);
    return 1;
}

// 0x80036100 (256 bytes): fn_80036100
int fn_80036100(unsigned mask) {
    return resetControllers(mask, 0);
}
}

extern "C" {
// 0x80036200 (260 bytes): fn_80036200
int fn_80036200(unsigned mask) {
    return resetControllers(mask, 1);
}
}

extern "C" {
// 0x80036304 (528 bytes): fn_80036304
int fn_80036304() {
    if (lbl_80320580)
        return 1;
    if (lbl_803205A8)
        fn_80036A1C(lbl_803205A8);
    lbl_80320580 = 1;
    unsigned short* id = (unsigned short*)0x800030e0;
    if (lbl_803205B8) {
        unsigned long long ticks = x_GetTimerTicks__Fv();
        unsigned sum = (ticks & 0xffff) + ((ticks >> 16) & 0xffff) +
                       ((ticks >> 32) & 0xffff) + (ticks >> 48);
        lbl_8032058C = 0xf0000000u;
        *id = sum & 0x3fff;
    }
    for (int channel = 0; channel < 4; ++channel)
        lbl_803034D0.probe[channel] = 0x4d000000 | (channel << 22) | ((*id & 0x3fff) << 8);
    fn_80038C58();
    fn_80033578(&lbl_802A42A8);
    return fn_80036100(0xf0000000u);
}
}

extern "C" {
// 0x80036514 (940 bytes): fn_80036514
inline void clearController(ControllerStatus* status, int error) {
    status->error = error;
    fn_8003C3E8(status, 0, 10);
}

unsigned fn_80036514(ControllerStatus* status) {
    unsigned motors = 0;
    int enabled = fn_80032A14();
    for (int channel = 0; channel < 4; ++channel, ++status) {
        unsigned bit = controllerBit(channel);
        unsigned response[2];
        if (lbl_80320598 & bit) {
            fn_80036100(0);
            clearController(status, -2);
        } else if ((lbl_80320588 & bit) || channel == lbl_8031FFA8) {
            clearController(status, -2);
        } else if (!(lbl_80320584 & bit)) {
            clearController(status, -1);
        } else if (fn_800374B4(channel)) {
            clearController(status, -3);
        } else if (fn_80038038(channel) & 8) {
            fn_80038320(channel, response);
            if (lbl_80320590 & bit) {
                clearController(status, 0);
                if (!(lbl_80320594 & bit)) {
                    lbl_80320594 |= bit;
                    fn_80038A38(channel, fn_80035FCC);
                }
            } else {
                disableController(channel);
                clearController(status, -1);
            }
        } else {
            if (!(fn_80038874(channel) & 0x20000000))
                motors |= bit;
            if (!fn_80038320(channel, response) || (response[0] & 0x80000000u)) {
                clearController(status, -3);
                continue;
            }
            lbl_8031FFB8(channel, status, response);
            if (status->buttons & 0x2000) {
                clearController(status, -3);
                fn_80038470(channel, lbl_8031FFBC, 1, &lbl_803034D0.status[channel], 10, fn_80035B08, 0);
            } else {
                status->error = 0;
                status->buttons &= ~0x80;
            }
        }
    }
    fn_80032A3C(enabled);
    return motors;
}
}

extern "C" {
inline int setMotorCommand(int channel, unsigned command) {
    if (!(lbl_80320584 & controllerBit(channel)) || (fn_80038874(channel) & 0x20000000))
        return 0;
    if (lbl_8031FFB4 < 2 && command == 2)
        command = 0;
    fn_800380B4(channel, 0x400000 | lbl_8031FFB0 | (command & 3));
    return 1;
}

// 0x800368C0 (184 bytes): fn_800368C0
void fn_800368C0(const unsigned* commands) {
    int enabled = fn_80032A14();
    int changed = 0;
    for (int channel = 0; channel < 4; ++channel)
        changed |= setMotorCommand(channel, commands[channel]);
    if (changed)
        fn_800380C8();
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80036978 (164 bytes): fn_80036978
void fn_80036978(int channel, unsigned command) {
    int enabled = fn_80032A14();
    if (setMotorCommand(channel, command))
        fn_800380C8();
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80036A1C (96 bytes): fn_80036A1C
void fn_80036A1C(unsigned spec) {
    lbl_803205A8 = 0;
    switch (spec) {
    case 0:
        lbl_8031FFB8 = fn_80036A7C;
        break;
    case 1:
        lbl_8031FFB8 = fn_80036BF0;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        lbl_8031FFB8 = fn_80036D64;
        break;
    }
    lbl_8031FFB4 = spec;
}
}

extern "C" {
// 0x80036A7C (372 bytes): fn_80036A7C
inline void centerControllerSticks(ControllerStatus* status) {
    status->x -= 128;
    status->y -= 128;
    status->subX -= 128;
    status->subY -= 128;
}

inline void decodeLegacyAxes(ControllerStatus* status, const unsigned* packet) {
    status->x = packet[1] >> 16;
    status->y = packet[1] >> 24;
    status->subX = packet[1];
    status->subY = packet[1] >> 8;
    status->left = packet[0] >> 8;
    status->right = packet[0];
    status->analogA = 0;
    status->analogB = 0;
    if (status->left >= 170)
        status->buttons |= 0x40;
    if (status->right >= 170)
        status->buttons |= 0x20;
    centerControllerSticks(status);
}

void fn_80036A7C(int, ControllerStatus* status, const unsigned* packet) {
    status->buttons = 0;
    status->buttons |= packet[0] & 0x00080000 ? 0x0100 : 0;
    status->buttons |= packet[0] & 0x00200000 ? 0x0200 : 0;
    status->buttons |= packet[0] & 0x01000000 ? 0x0400 : 0;
    status->buttons |= packet[0] & 0x00010000 ? 0x0800 : 0;
    status->buttons |= packet[0] & 0x00100000 ? 0x1000 : 0;
    decodeLegacyAxes(status, packet);
}
}

extern "C" {
// 0x80036BF0 (372 bytes): fn_80036BF0
void fn_80036BF0(int, ControllerStatus* status, const unsigned* packet) {
    status->buttons = 0;
    status->buttons |= packet[0] & 0x00800000 ? 0x0100 : 0;
    status->buttons |= packet[0] & 0x01000000 ? 0x0200 : 0;
    status->buttons |= packet[0] & 0x00200000 ? 0x0400 : 0;
    status->buttons |= packet[0] & 0x00100000 ? 0x0800 : 0;
    status->buttons |= packet[0] & 0x02000000 ? 0x1000 : 0;
    decodeLegacyAxes(status, packet);
}
}

extern "C" {
// 0x80036D64 (1016 bytes): fn_80036D64
inline signed char calibratedAxis(signed char value, signed char origin) {
    if (origin > 0) {
        signed char minimum = origin - 128;
        if (value < minimum)
            value = minimum;
    } else if (origin < 0) {
        signed char maximum = origin + 127;
        if (value > maximum)
            value = maximum;
    }
    return value - origin;
}

inline unsigned char calibratedTrigger(unsigned char value, unsigned char origin) {
    if (value < origin)
        value = origin;
    return value - origin;
}

void fn_80036D64(int channel, ControllerStatus* status, const unsigned* packet) {
    status->buttons = (packet[0] >> 16) & 0x3fff;
    status->x = packet[0] >> 8;
    status->y = packet[0];

    // Each mode allocates the second word differently. Four-bit samples
    // occupy the upper nibble of the corresponding output byte.
    switch (lbl_8031FFB0 & 0x700) {
    case 0:
    case 0x500:
    case 0x600:
    case 0x700:
        status->subX = packet[1] >> 24;
        status->subY = packet[1] >> 16;
        status->left = (packet[1] >> 8) & 0xf0;
        status->right = (packet[1] >> 4) & 0xf0;
        status->analogA = packet[1] & 0xf0;
        status->analogB = packet[1] << 4;
        break;
    case 0x100:
        status->subX = (packet[1] >> 24) & 0xf0;
        status->subY = (packet[1] >> 20) & 0xf0;
        status->left = packet[1] >> 16;
        status->right = packet[1] >> 8;
        status->analogA = packet[1] & 0xf0;
        status->analogB = packet[1] << 4;
        break;
    case 0x200:
        status->subX = (packet[1] >> 24) & 0xf0;
        status->subY = (packet[1] >> 20) & 0xf0;
        status->left = (packet[1] >> 16) & 0xf0;
        status->right = (packet[1] >> 12) & 0xf0;
        status->analogA = packet[1] >> 8;
        status->analogB = packet[1];
        break;
    case 0x300:
        status->subX = packet[1] >> 24;
        status->subY = packet[1] >> 16;
        status->left = packet[1] >> 8;
        status->right = packet[1];
        status->analogA = 0;
        status->analogB = 0;
        break;
    case 0x400:
        status->subX = packet[1] >> 24;
        status->subY = packet[1] >> 16;
        status->left = 0;
        status->right = 0;
        status->analogA = packet[1] >> 8;
        status->analogB = packet[1];
        break;
    }
    centerControllerSticks(status);
    const ControllerStatus& origin = lbl_803034D0.status[channel];
    status->x = calibratedAxis(status->x, origin.x);
    status->y = calibratedAxis(status->y, origin.y);
    status->subX = calibratedAxis(status->subX, origin.subX);
    status->subY = calibratedAxis(status->subY, origin.subY);
    status->left = calibratedTrigger(status->left, origin.left);
    status->right = calibratedTrigger(status->right, origin.right);
}
}

extern "C" {
// 0x8003715C (116 bytes): fn_8003715C
void fn_8003715C(unsigned mode) {
    int enabled = fn_80032A14();
    unsigned channels = lbl_80320584;
    lbl_8031FFB0 = mode << 8;
    lbl_80320584 &= ~channels;
    lbl_80320590 &= ~channels;
    lbl_80320594 &= ~channels;
    fn_800381E0(channels);
    fn_80032A3C(enabled);
}
}

extern "C" {
typedef void (*SamplingCallback)();
extern SamplingCallback lbl_803205A0 __attribute__((section(".sbss")));
extern int lbl_803205A4 __attribute__((section(".sbss")));
SamplingCallback fn_800373C4(SamplingCallback);
int fn_80037494();
int fn_80037BC8(SystemInterruptHandler);
int fn_80037C94(SystemInterruptHandler);

// 0x800371D0 (404 bytes): fn_800371D0
int fn_800371D0(int final) {
    if (lbl_803205A0)
        fn_800373C4(0);
    if (final) {
        lbl_803205A4 = 0;
        return 1;
    }
    int ready = !lbl_80320588 && lbl_8031FFA8 == 32 && !fn_80037494();
    if (!lbl_803205A4 && ready) {
        fn_80036200(0xf0000000u);
        lbl_803205A4 = 1;
        return 0;
    }
    return ready;
}
}

extern "C" {
// 0x80037364 (96 bytes): fn_80037364
void fn_80037364(short, SchedulerContext* interrupted) {
    SchedulerContext temporary;
    if (lbl_803205A0) {
        fn_8003225C(&temporary);
        fn_80032094(&temporary);
        lbl_803205A0();
        fn_8003225C(&temporary);
        fn_80032094(interrupted);
    }
}
}

extern "C" {
// 0x800373C4 (84 bytes): fn_800373C4
SamplingCallback fn_800373C4(SamplingCallback callback) {
    SamplingCallback previous = lbl_803205A0;
    lbl_803205A0 = callback;
    if (callback)
        fn_80037BC8(fn_80037364);
    else
        fn_80037C94(fn_80037364);
    return previous;
}
}

extern "C" {
// 0x80037418 (124 bytes): fn_80037418
int fn_80037418(int disable) {
    int enabled = fn_80032A14();
    unsigned char* flags = (unsigned char*)0x800030e3;
    int previous = (*flags & 0x40) != 0;
    *flags &= ~0x40;
    if (disable)
        *flags |= 0x40;
    fn_80032A3C(enabled);
    return previous;
}
}

extern "C" {
// 0x80037494 (32 bytes): fn_80037494
struct SerialTransfer {
    int channel;
    unsigned polling, inputLength;
    void* input;
    void (*callback)(int, unsigned, SchedulerContext*);
};
struct SerialPacket {
    int channel;
    void* output;
    unsigned outputLength;
    void* input;
    unsigned inputLength;
    void (*callback)(int, unsigned, SchedulerContext*);
    long long fireTime;
};
extern SerialTransfer lbl_802A42B8;
extern SerialPacket lbl_80303510[4];

int fn_80037494() {
    return lbl_802A42B8.channel != -1;
}
}

extern "C" {
// 0x800374B4 (60 bytes): fn_800374B4
int fn_800374B4(int channel) {
    return lbl_80303510[channel].channel != -1 || lbl_802A42B8.channel == channel;
}
}

extern "C" {
struct SerialRegisters {
    struct Channel {
        unsigned command, responseHigh, responseLow;
    } channels[4];
    unsigned polling, control, status;
};
static volatile SerialRegisters* const serialRegisters = (volatile SerialRegisters*)0xcc006400;

extern unsigned lbl_802A42CC[4];
extern SystemAlarm lbl_80303590[4];
extern long long lbl_80303630[4];
extern long long lbl_80303650[4];
extern TypeCallback lbl_80303670[4][4];
struct SerialResponseCache {
    SystemInterruptHandler pollingHandlers[4];
    int valid[4];
    unsigned data[4][2];
    unsigned scanline[4];
    unsigned pairing[4];
};
extern SerialResponseCache lbl_803036B0;

static volatile unsigned* const serialBuffer = (volatile unsigned*)0xcc006480;

extern unsigned lbl_803205B0 __attribute__((section(".sbss")));
unsigned fn_8003A524();
unsigned fn_8003A5BC();
void fn_80038B74(unsigned);
int fn_8003824C(int);
void fn_800385DC(int, unsigned, SchedulerContext*);
int fn_80037E2C(int, void*, unsigned, void*, unsigned, SerialCallback);

// 0x800374F0 (764 bytes): fn_800374F0
unsigned fn_800374F0() {
    unsigned control = serialRegisters->control;
    unsigned status = serialRegisters->status;
    serialRegisters->control = (control | 0x80000000u) & ~1u;
    int channel = lbl_802A42B8.channel;
    if (channel == -1)
        return status;
    lbl_80303650[channel] = fn_8003552C();
    unsigned length = lbl_802A42B8.inputLength;
    unsigned char* destination = (unsigned char*)lbl_802A42B8.input;
    for (unsigned i = 0; i < length; i += 4) {
        unsigned word = serialBuffer[i / 4];
        for (unsigned j = 0; j < 4 && i + j < length; ++j)
            destination[i + j] = word >> (24 - 8 * j);
    }
    if (serialRegisters->control & 0x20000000) {
        status = (status >> (8 * (3 - channel))) & 15;
        if ((status & 8) && !(lbl_802A42CC[channel] & 0x80))
            lbl_802A42CC[channel] = 8;
        if (!status)
            status = 4;
    } else {
        lbl_80303630[channel] = fn_8003552C();
        status = 0;
    }
    lbl_802A42B8.channel = -1;
    return status;
}
}

extern "C" {
// 0x800377EC (836 bytes): fn_800377EC
void fn_800377EC(short interrupt, SchedulerContext* context) {
    unsigned control = serialRegisters->control;
    if ((control & 0xc0000000u) == 0xc0000000u) {
        int channel = lbl_802A42B8.channel;
        unsigned error = fn_800374F0();
        SerialCallback callback = lbl_802A42B8.callback;
        lbl_802A42B8.callback = 0;
        for (int i = 1; i <= 4; ++i) {
            int index = (channel + i) % 4;
            SerialPacket* packet = &lbl_80303510[index];
            if (packet->channel == -1 || fn_8003552C() < packet->fireTime)
                continue;
            if (fn_80037E2C(packet->channel, packet->output, packet->outputLength,
                            packet->input, packet->inputLength, packet->callback)) {
                fn_80030E70(&lbl_80303590[index]);
                packet->channel = -1;
            }
            break;
        }
        if (callback)
            callback(channel, error, context);
        serialRegisters->status &= 0x0f000000u >> (8 * channel);
        if (lbl_802A42CC[channel] == 0x80 && !fn_800374B4(channel))
            fn_80038470(channel, &lbl_803205B0, 1, &lbl_802A42CC[channel], 3,
                        fn_800385DC, timerFrequency() / 125000 * 65 / 8);
    }
    if ((control & 0x18000000) == 0x18000000) {
        unsigned line = fn_8003A524() + 1;
        unsigned interval = (lbl_802A42B8.polling >> 16) & 0x3ff;
        for (int i = 0; i < 4; ++i) {
            if (fn_8003824C(i))
                lbl_803036B0.scanline[i] = line;
        }
        // Wait for all enabled channels to report in the same polling window.
        for (int i = 0; i < 4; ++i) {
            unsigned last = lbl_803036B0.scanline[i];
            if ((lbl_802A42B8.polling & (0x80 >> i)) && (!last || last + interval / 2 < line))
                return;
        }
        for (int i = 0; i < 4; ++i)
            lbl_803036B0.scanline[i] = 0;
        for (int i = 0; i < 4; ++i) {
            SystemInterruptHandler handler = lbl_803036B0.pollingHandlers[i];
            if (handler)
                handler(interrupt, context);
        }
    }
}
}

extern "C" {
// 0x80037B30 (152 bytes): fn_80037B30
int fn_80037B30(int enable) {
    int enabled = fn_80032A14();
    unsigned control = serialRegisters->control;
    int previous = (control & 0x08000000) != 0;
    if (enable) {
        for (int i = 0; i < 4; ++i)
            lbl_803036B0.scanline[i] = 0;
        control |= 0x08000000;
    } else {
        control &= ~0x08000000;
    }
    serialRegisters->control = control & 0x7ffffffe;
    fn_80032A3C(enabled);
    return previous;
}
}

extern "C" {
// 0x80037BC8 (204 bytes): fn_80037BC8
int fn_80037BC8(SystemInterruptHandler handler) {
    int enabled = fn_80032A14();
    SystemInterruptHandler* handlers = lbl_803036B0.pollingHandlers;
    for (int i = 0; i < 4; ++i) {
        if (handlers[i] == handler) {
            fn_80032A3C(enabled);
            return 1;
        }
    }
    for (int i = 0; i < 4; ++i) {
        if (!handlers[i]) {
            handlers[i] = handler;
            fn_80037B30(1);
            fn_80032A3C(enabled);
            return 1;
        }
    }
    fn_80032A3C(enabled);
    return 0;
}
}

extern "C" {
// 0x80037C94 (244 bytes): fn_80037C94
int fn_80037C94(SystemInterruptHandler handler) {
    int enabled = fn_80032A14();
    SystemInterruptHandler* handlers = lbl_803036B0.pollingHandlers;
    for (int i = 0; i < 4; ++i) {
        if (handlers[i] == handler) {
            handlers[i] = 0;
            int j = 0;
            while (j < 4 && !handlers[j])
                ++j;
            if (j == 4)
                fn_80037B30(0);
            fn_80032A3C(enabled);
            return 1;
        }
    }
    fn_80032A3C(enabled);
    return 0;
}
}

extern "C" {
// 0x80037D88 (164 bytes): fn_80037D88
void fn_80037D88() {
    for (int i = 0; i < 4; ++i)
        lbl_80303510[i].channel = -1;
    lbl_802A42B8.polling = 0;
    fn_80038B74(0);
    while (serialRegisters->control & 1)
        continue;
    serialRegisters->control = 0x80000000u;
    fn_80032A60(20, fn_800377EC);
    fn_80032E64(0x800);
    for (int i = 0; i < 4; ++i)
        fn_80038874(i);
}
}

extern "C" {
// 0x80037E2C (524 bytes): fn_80037E2C
int fn_80037E2C(int channel, void* output, unsigned outputLength, void* input,
                unsigned inputLength, SerialCallback callback) {
    int enabled = fn_80032A14();
    if (lbl_802A42B8.channel != -1) {
        fn_80032A3C(enabled);
        return 0;
    }
    serialRegisters->status &= 0x0f000000u >> (channel * 8);
    lbl_802A42B8.channel = channel;
    lbl_802A42B8.callback = callback;
    lbl_802A42B8.inputLength = inputLength;
    lbl_802A42B8.input = input;

    const unsigned char* bytes = (const unsigned char*)output;
    for (unsigned i = 0; i < outputLength; i += 4) {
        unsigned word = 0;
        for (unsigned j = 0; j < 4 && i + j < outputLength; ++j)
            word |= (unsigned)bytes[i + j] << (24 - j * 8);
        serialBuffer[i / 4] = word;
    }

    // Both seven-bit length fields encode a full 128-byte transfer as zero.
    unsigned control = serialRegisters->control & ~0xc07f7f07u;
    control |= 0x80000001u | (channel << 1);
    if (callback)
        control |= 0x40000000;
    control |= (outputLength & 127) << 16;
    control |= (inputLength & 127) << 8;
    serialRegisters->control = control;
    fn_80032A3C(enabled);
    return 1;
}
}

extern "C" {
// 0x80038038 (124 bytes): fn_80038038
unsigned fn_80038038(int channel) {
    int enabled = fn_80032A14();
    unsigned status = serialRegisters->status >> ((3 - channel) * 8);
    if ((status & 8) && !(lbl_802A42CC[channel] & 0x80))
        lbl_802A42CC[channel] = 8;
    fn_80032A3C(enabled);
    return status;
}
}

extern "C" {
// 0x800380B4 (20 bytes): fn_800380B4
void fn_800380B4(int channel, unsigned command) {
    serialRegisters->channels[channel].command = command;
}
}

extern "C" {
// 0x800380C8 (16 bytes): fn_800380C8
void fn_800380C8() {
    serialRegisters->status = 0x80000000u;
}
}

extern "C" {
// 0x800380D8 (108 bytes): fn_800380D8
unsigned fn_800380D8(unsigned lines, unsigned count) {
    unsigned timing = (lines << 16) | (count << 8);
    int enabled = fn_80032A14();
    lbl_802A42B8.polling &= ~0x03ffff00u;
    lbl_802A42B8.polling |= timing;
    unsigned value = lbl_802A42B8.polling;
    serialRegisters->polling = value;
    fn_80032A3C(enabled);
    return value;
}
}

extern "C" {
// 0x80038144 (156 bytes): fn_80038144
unsigned fn_80038144(unsigned mask) {
    if (!mask)
        return lbl_802A42B8.polling;
    int enabled = fn_80032A14();
    unsigned channels = mask >> 24;
    unsigned selected = channels >> 4;
    lbl_802A42B8.polling &= ~selected;
    lbl_802A42B8.polling |= channels & (0xf0 | selected);
    unsigned value = lbl_802A42B8.polling;
    serialRegisters->status = 0x80000000u;
    serialRegisters->polling = value;
    fn_80032A3C(enabled);
    return value;
}
}

extern "C" {
// 0x800381E0 (108 bytes): fn_800381E0
unsigned fn_800381E0(unsigned mask) {
    if (!mask)
        return lbl_802A42B8.polling;
    int enabled = fn_80032A14();
    unsigned value = lbl_802A42B8.polling & ~((mask >> 24) & 0xf0);
    serialRegisters->polling = value;
    lbl_802A42B8.polling = value;
    fn_80032A3C(enabled);
    return value;
}
}

extern "C" {
// 0x8003824C (212 bytes): fn_8003824C
inline int cacheSerialResponse(int channel) {
    if (!(fn_80038038(channel) & 0x20))
        return 0;
    unsigned* data = lbl_803036B0.data[channel];
    data[0] = serialRegisters->channels[channel].responseHigh;
    data[1] = serialRegisters->channels[channel].responseLow;
    lbl_803036B0.valid[channel] = 1;
    return 1;
}

int fn_8003824C(int channel) {
    return cacheSerialResponse(channel);
}
}

extern "C" {
// 0x80038320 (196 bytes): fn_80038320
int fn_80038320(int channel, unsigned* response) {
    int enabled = fn_80032A14();
    cacheSerialResponse(channel);
    int valid = lbl_803036B0.valid[channel];
    lbl_803036B0.valid[channel] = 0;
    if (valid) {
        response[0] = lbl_803036B0.data[channel][0];
        response[1] = lbl_803036B0.data[channel][1];
    }
    fn_80032A3C(enabled);
    return valid;
}
}

extern "C" {
// 0x800383E4 (140 bytes): fn_800383E4
void fn_800383E4(SystemAlarm* alarm, SchedulerContext*) {
    SerialPacket* packet = &lbl_80303510[alarm - lbl_80303590];
    if (packet->channel != -1 &&
        fn_80037E2C(packet->channel, packet->output, packet->outputLength,
                    packet->input, packet->inputLength, packet->callback))
        packet->channel = -1;
}
}

extern "C" {
// 0x80038470 (364 bytes): fn_80038470
int fn_80038470(int channel, void* output, unsigned outputLength, void* input,
                unsigned inputLength, SerialCallback callback, long long delay) {
    SerialPacket* packet = &lbl_80303510[channel];
    int enabled = fn_80032A14();
    if (packet->channel != -1 || lbl_802A42B8.channel == channel) {
        fn_80032A3C(enabled);
        return 0;
    }
    long long now = fn_8003552C();
    long long fire = delay ? lbl_80303650[channel] + delay : now;
    if (now < fire) {
        fn_80030E08(&lbl_80303590[channel], fire - now, fn_800383E4);
    } else if (fn_80037E2C(channel, output, outputLength, input, inputLength, callback)) {
        fn_80032A3C(enabled);
        return 1;
    }
    packet->channel = channel;
    packet->output = output;
    packet->outputLength = outputLength;
    packet->input = input;
    packet->inputLength = inputLength;
    packet->callback = callback;
    packet->fireTime = fire;
    fn_80032A3C(enabled);
    return 1;
}
}

extern "C" {
// 0x800385DC (664 bytes): fn_800385DC
void fn_800385DC(int channel, unsigned error, SchedulerContext*) {
    unsigned* type = &lbl_802A42CC[channel];
    *type = (*type & ~0x80u) | error;
    lbl_80303630[channel] = fn_8003552C();
    unsigned bit = controllerBit(channel);
    unsigned fix = lbl_803205B8 & bit;
    lbl_803205B8 &= ~bit;
    unsigned device = *type;
    if ((error & 15) || (device & 0x9c000000u) != 0x88000000u) {
        fn_800345E0(channel, 0);
    } else {
        unsigned saved = (unsigned)fn_8003455C(channel) << 8;
        unsigned id = device & 0x00cfff00;
        unsigned command = 0;
        if (fix && (saved & 0x100000)) {
            command = 0x4e100000 | (saved & 0x00cfff00);
        } else if (device & 0x100000) {
            if ((saved & 0x00cfff00) != id) {
                if (!(saved & 0x100000)) {
                    saved = id | 0x100000;
                    fn_800345E0(channel, saved >> 8);
                }
                command = 0x4e000000 | saved;
            }
        } else if (device & 0x40000000) {
            saved = id | 0x100000;
            fn_800345E0(channel, saved >> 8);
            command = 0x4e000000 | saved;
        } else {
            fn_800345E0(channel, 0);
        }
        if (command) {
            lbl_803036B0.pairing[channel] = command;
            *type = 0x80;
            fn_80038470(channel, &lbl_803036B0.pairing[channel], 3, type, 3, fn_800385DC, 0);
            return;
        }
    }
    unsigned result = *type;
    for (int i = 0; i < 4; ++i) {
        TypeCallback callback = lbl_80303670[channel][i];
        if (callback) {
            lbl_80303670[channel][i] = 0;
            callback(channel, result);
        }
    }
}
}

extern "C" {
extern unsigned lbl_803205B4 __attribute__((section(".sbss")));

// 0x80038874 (452 bytes): fn_80038874
unsigned fn_80038874(int channel) {
    int enabled = fn_80032A14();
    unsigned* type = &lbl_802A42CC[channel];
    unsigned result = *type;
    long long elapsed = fn_8003552C() - lbl_80303630[channel];
    if (lbl_802A42B8.polling & (0x80 >> channel)) {
        if (result != 8) {
            lbl_80303630[channel] = fn_8003552C();
            fn_80032A3C(enabled);
            return result;
        }
        result = 0x80;
    } else if (elapsed <= timerFrequency() / 1000 * 50 && result != 8) {
        fn_80032A3C(enabled);
        return result;
    } else if (elapsed > timerFrequency() / 1000 * 75) {
        result = 0x80;
    }
    *type = 0x80;
    lbl_80303630[channel] = fn_8003552C();
    fn_80038470(channel, &lbl_803205B4, 1, type, 3, fn_800385DC,
                timerFrequency() / 125000 * 65 / 8);
    fn_80032A3C(enabled);
    return result;
}
}

extern "C" {
// 0x80038A38 (316 bytes): fn_80038A38
unsigned fn_80038A38(int channel, TypeCallback callback) {
    int enabled = fn_80032A14();
    unsigned type = fn_80038874(channel);
    if (lbl_802A42CC[channel] & 0x80) {
        TypeCallback* list = lbl_80303670[channel];
        for (int i = 0; i < 4; ++i) {
            if (list[i] == callback)
                break;
            if (!list[i]) {
                list[i] = callback;
                break;
            }
        }
    } else {
        callback(channel, type);
    }
    fn_80032A3C(enabled);
    return type;
}
}

extern "C" {
struct PollingRate {
    unsigned short lines;
    unsigned char count;
    unsigned char reserved;
};
struct PollingTables {
    PollingRate ntsc[12];
    PollingRate pal[12];
    char warning[56];
};
extern PollingTables lbl_802A4388;
extern unsigned lbl_803205C0 __attribute__((section(".sbss")));

// 0x80038B74 (228 bytes): fn_80038B74
void fn_80038B74(unsigned rate) {
    if (rate > 11)
        rate = 11;
    int enabled = fn_80032A14();
    lbl_803205C0 = rate;
    PollingRate* table;
    switch (fn_8003A5BC()) {
    case 0:
    case 2:
    case 5:
        table = lbl_802A4388.ntsc;
        break;
    case 1:
        table = lbl_802A4388.pal;
        break;
    default:
        fn_800325F4(lbl_802A4388.warning);
        rate = 0;
        table = lbl_802A4388.ntsc;
        break;
    }
    unsigned scale = (*(volatile unsigned short*)0xcc00206c & 1) ? 2 : 1;
    fn_800380D8(scale * table[rate].lines, table[rate].count);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x80038C58 (36 bytes): fn_80038C58
void fn_80038C58() {
    fn_80038B74(lbl_803205C0);
}
}

extern "C" {
struct VideoTiming {
    unsigned char equalization;
    unsigned short active, preOdd, preEven, postOdd, postEven;
    unsigned char burstStart[4];
    unsigned short burstEnd[4];
    unsigned short halfLines, halfLineWidth;
    unsigned char sync, colorStart, colorEnd, blankEnd;
    unsigned short blankStart;
    unsigned char digitalBlankEnd;
    unsigned short digitalBlankStart;
};
struct VideoTables {
    VideoTiming timings[8];
    unsigned short filter[26];
};
extern VideoTables lbl_802A4420;

struct VideoDisplay {
    unsigned short x, y, width, height;
    unsigned short adjustedX, adjustedY, adjustedHeight, adjustedPanY, adjustedPanHeight;
    unsigned short bufferWidth, bufferHeight, panX, panY, panWidth, panHeight;
    unsigned fieldMode, nonInterlaced, tv;
    unsigned char wordsPerLine, stride, visibleWords;
    unsigned buffer, top, bottom;
    unsigned char xOffset;
    int black, stereo;
    unsigned rightBuffer, rightTop, rightBottom;
    VideoTiming* timing;
};

extern unsigned short lbl_80303710[60];
extern volatile unsigned lbl_803205F0 __attribute__((section(".sbss")));
extern volatile unsigned lbl_803205F4 __attribute__((section(".sbss")));

extern VideoTiming* lbl_80320608 __attribute__((section(".sbss")));

// The video interface exposes live vertical and horizontal counters.
static volatile unsigned short* const videoRegisters = (volatile unsigned short*)0xcc002000;

typedef void (*RetraceCallback)(unsigned);
extern unsigned short lbl_80303788[60];
extern VideoDisplay lbl_80303800;
extern char lbl_802A45DC[6][44];
extern int lbl_803205CC __attribute__((section(".sbss")));
extern SchedulerQueue lbl_803205D0 __attribute__((section(".sbss")));
extern RetraceCallback lbl_803205D8 __attribute__((section(".sbss")));
extern RetraceCallback lbl_803205DC __attribute__((section(".sbss")));
extern unsigned lbl_803205E0 __attribute__((section(".sbss")));
extern short lbl_803205E4 __attribute__((section(".sbss")));
extern short lbl_803205E6 __attribute__((section(".sbss")));
extern unsigned lbl_803205E8 __attribute__((section(".sbss")));
extern unsigned lbl_803205F8 __attribute__((section(".sbss")));
extern unsigned lbl_80320600 __attribute__((section(".sbss")));
extern unsigned lbl_80320604 __attribute__((section(".sbss")));
extern unsigned lbl_8032060C __attribute__((section(".sbss")));
extern int lbl_80320610 __attribute__((section(".sbss")));
extern int lbl_80320614 __attribute__((section(".sbss")));
unsigned fn_8003A414();

inline unsigned nextVideoRegister(unsigned high, unsigned low) {
    return high ? firstReadyPriority(high) : 32 + firstReadyPriority(low);
}

// 0x80038C7C (552 bytes): fn_80038C7C
void fn_80038C7C(short, SchedulerContext* interrupted) {
    unsigned pending = 0;
    for (int i = 0; i < 4; ++i) {
        unsigned index = 24 + 2 * i;
        unsigned short value = videoRegisters[index];
        if (value & 0x8000) {
            videoRegisters[index] = value & ~0x8000;
            pending |= 1u << i;
        }
    }
    if (pending & 12) {
        fn_80032094(interrupted);
        return;
    }

    ++lbl_803205C8;
    SchedulerContext temporary;
    fn_8003225C(&temporary);
    fn_80032094(&temporary);
    if (lbl_803205D8)
        lbl_803205D8(lbl_803205C8);

    // A scan-mode change must wait for the first field.
    if (lbl_803205CC && (lbl_803205F8 != 1 || fn_8003A414())) {
        while (lbl_80320600 || lbl_80320604) {
            unsigned index = nextVideoRegister(lbl_80320600, lbl_80320604);
            videoRegisters[index] = lbl_80303788[index];
            if (index < 32)
                lbl_80320600 &= ~(0x80000000u >> index);
            else
                lbl_80320604 &= ~(0x80000000u >> (index - 32));
        }
        lbl_803205F8 = 0;
        lbl_80320608 = lbl_80303800.timing;
        lbl_8032060C = lbl_80303800.tv;
        lbl_803205CC = 0;
        fn_80038C58();
    }
    if (lbl_803205DC) {
        fn_8003225C(&temporary);
        lbl_803205DC(lbl_803205C8);
    }
    fn_80035408(&lbl_803205D0);
    fn_8003225C(&temporary);
    fn_80032094(interrupted);
}
}

extern "C" {
// 0x80038EA4 (144 bytes): fn_80038EA4
VideoTiming* fn_80038EA4(unsigned mode) {
    VideoTiming* timings = lbl_802A4420.timings;
    switch (mode) {
    case 0:  return &timings[0];
    case 1:  return &timings[1];
    case 4:  return &timings[2];
    case 5:  return &timings[3];
    case 20: return &timings[0];
    case 21: return &timings[1];
    case 8:  return &timings[4];
    case 9:  return &timings[5];
    case 2:  return &timings[6];
    case 3:  return &timings[7];
    case 16: return &timings[2];
    case 17: return &timings[3];
    default: return 0;
    }
}
}

extern "C" {
// 0x80038F34 (504 bytes): fn_80038F34
inline unsigned videoBurst(const VideoTiming* timing, unsigned index) {
    return timing->burstStart[index] | (timing->burstEnd[index] << 5);
}

void fn_80038F34(unsigned mode) {
    unsigned tv = mode >> 2;
    *(unsigned*)0x800000cc = tv;
    VideoTiming* timing = fn_80038EA4(mode);
    videoRegisters[1] = 2;
    // The VI reset needs a settling delay before the next hardware write.
    for (volatile unsigned delay = 0; delay < 1000; delay += 8)
        continue;
    videoRegisters[1] = 0;
    videoRegisters[3] = timing->halfLineWidth;
    videoRegisters[2] = timing->colorEnd | (timing->colorStart << 8);
    videoRegisters[5] = timing->sync | (timing->blankEnd << 7);
    videoRegisters[4] = timing->blankStart << 1;
    videoRegisters[0] = timing->equalization;
    videoRegisters[7] = timing->preOdd + 2 * timing->active - 2;
    videoRegisters[6] = timing->postOdd + 2;
    videoRegisters[9] = timing->preEven + 2 * timing->active - 2;
    videoRegisters[8] = timing->postEven + 2;
    videoRegisters[11] = videoBurst(timing, 0);
    videoRegisters[10] = videoBurst(timing, 2);
    videoRegisters[13] = videoBurst(timing, 1);
    videoRegisters[12] = videoBurst(timing, 3);
    videoRegisters[36] = 0x2828;
    videoRegisters[27] = 1;
    videoRegisters[26] = 0x1001;
    videoRegisters[25] = timing->halfLineWidth + 1;
    videoRegisters[24] = 0x1000 | (timing->halfLines / 2 + 1);
    if (mode == 2 || mode == 3) {
        videoRegisters[1] = (tv << 8) | 5;
        videoRegisters[54] = 1;
    } else {
        videoRegisters[1] = (tv << 8) | ((mode & 2) << 2) | 1;
        videoRegisters[54] = 0;
    }
}
}

extern "C" {
// 0x8003912C (1144 bytes): fn_8003912C
inline void adjustVideoPosition(VideoDisplay* display) {
    int x = (short)display->x + lbl_803205E4;
    int limit = 720 - display->width;
    display->adjustedX = x > limit ? limit : x < 0 ? 0 : x;
    int scale = display->fieldMode ? 1 : 2;
    int parity = display->y & 1;
    int y = (short)display->y + lbl_803205E6;
    int top = y < parity ? parity - y : 0;
    int bottom = y + (short)display->height - (2 * (short)display->timing->active - parity);
    if (bottom < 0)
        bottom = 0;
    display->adjustedY = y + top;
    display->adjustedHeight = display->height - top - bottom;
    display->adjustedPanY = display->panY + top / scale;
    display->adjustedPanHeight = display->panHeight - top / scale - bottom / scale;
}

void fn_8003912C() {
    lbl_803205E0 = 1;
    if (!(videoRegisters[1] & 1))
        fn_80038F34(0);
    lbl_803205C8 = 0;
    lbl_803205F4 = 0;
    lbl_803205F0 = 0;
    lbl_80320604 = lbl_80320600 = 0;
    lbl_803205E8 = lbl_803205F8 = 0;
    lbl_803205CC = 0;

    // The first nine filter taps use ten bits each. The rest use eight.
    const unsigned short* filter = lbl_802A4420.filter;
    for (int i = 0; i < 3; ++i, filter += 3) {
        videoRegisters[39 + 2 * i] = filter[0] | (filter[1] << 10);
        videoRegisters[38 + 2 * i] = (filter[1] >> 6) | (filter[2] << 4);
    }
    for (int i = 0; i < 4; ++i, filter += 4) {
        videoRegisters[45 + 2 * i] = filter[0] | (filter[1] << 8);
        videoRegisters[44 + 2 * i] = filter[2] | (filter[3] << 8);
    }
    videoRegisters[56] = 640;
    unsigned char* settings = fn_80033FB4();
    lbl_803205E4 = (signed char)settings[16];
    lbl_803205E6 = 0;
    fn_80034374(0);

    unsigned control = videoRegisters[1];
    VideoDisplay* display = &lbl_80303800;
    display->nonInterlaced = (control >> 2) & 1;
    display->tv = (control >> 8) & 3;
    unsigned format = display->tv == 3 ? 0 : display->tv;
    display->timing = fn_80038EA4(format * 4 + display->nonInterlaced);
    lbl_80303710[1] = control;
    lbl_80320608 = display->timing;
    lbl_8032060C = display->tv;
    display->width = 640;
    display->height = 2 * display->timing->active;
    display->x = (720 - display->width) / 2;
    display->y = 0;
    adjustVideoPosition(display);
    display->bufferWidth = 640;
    display->bufferHeight = 2 * display->timing->active;
    display->panX = display->panY = 0;
    display->panWidth = 640;
    display->panHeight = display->bufferHeight;
    display->fieldMode = 0;
    display->wordsPerLine = display->stride = display->visibleWords = 40;
    display->xOffset = 0;
    display->black = 1;
    display->stereo = 0;
    fn_80034838(&lbl_803205D0);
    videoRegisters[24] &= 0x7fff;
    videoRegisters[26] &= 0x7fff;
    lbl_803205D8 = lbl_803205DC = 0;
    fn_80032A60(24, fn_80038C7C);
    fn_80032E64(0x80);
}
}

extern "C" {
// 0x800395A4 (84 bytes): fn_800395A4
void fn_800395A4() {
    int enabled = fn_80032A14();
    unsigned count = lbl_803205C8;
    do {
        fn_8003531C(&lbl_803205D0);
    } while (count == lbl_803205C8);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x800395F8 (724 bytes): fn_800395F8
inline void setVideoRegister(unsigned index, unsigned value) {
    lbl_80303710[index] = value;
    // The first register occupies the most significant bit of the dirty mask.
    unsigned high = lbl_803205F0;
    unsigned low = lbl_803205F4;
    if (index < 32)
        high |= 0x80000000u >> index;
    else
        low |= 0x80000000u >> (index - 32);
    lbl_803205F4 = low;
    lbl_803205F0 = high;
}

inline void videoFieldAddresses(const VideoDisplay* display, unsigned base,
                                unsigned* top, unsigned* bottom) {
    unsigned pitch = display->wordsPerLine * 32;
    unsigned row = display->adjustedPanY * pitch;
    unsigned column = (display->panX & ~15u) * 2;
    unsigned y = display->adjustedY;
    unsigned mode = display->fieldMode;
    *top = base + row + column;
    *bottom = mode ? *top + pitch : *top;
    if (y & 1) {
        unsigned first = *top;
        *top = *bottom;
        *bottom = first;
    }
    *top &= 0x3fffffff;
    *bottom &= 0x3fffffff;
}

void fn_800395F8(VideoDisplay* display, unsigned* top, unsigned* bottom,
                 unsigned* rightTop, unsigned* rightBottom) {
    videoFieldAddresses(display, display->buffer, top, bottom);
    if (display->stereo)
        videoFieldAddresses(display, display->rightBuffer, rightTop, rightBottom);

    // All four addresses use the same unit, either bytes or 32-byte blocks.
    unsigned blocks = *top >= 0x1000000 || *bottom >= 0x1000000 ||
                      *rightTop >= 0x1000000 || *rightBottom >= 0x1000000;
    if (blocks) {
        *top >>= 5;
        *bottom >>= 5;
        *rightTop >>= 5;
        *rightBottom >>= 5;
    }
    setVideoRegister(15, *top);
    setVideoRegister(14, (blocks << 12) | (display->xOffset << 8) | (*top >> 16));
    setVideoRegister(19, *bottom);
    setVideoRegister(18, *bottom >> 16);
    if (display->stereo) {
        setVideoRegister(17, *rightTop);
        setVideoRegister(16, *rightTop >> 16);
        setVideoRegister(21, *rightBottom);
        setVideoRegister(20, *rightBottom >> 16);
    }
}
}

extern "C" {
// 0x800398CC (416 bytes): fn_800398CC
void fn_800398CC(unsigned short y, unsigned short height, unsigned char equalization,
                 unsigned short active, unsigned short preOdd, unsigned short preEven,
                 unsigned short postOdd, unsigned short postEven, int black) {
    unsigned short fields = equalization >= 10 ? 1 : 2;
    unsigned short scale = equalization >= 10 ? 2 : 1;
    unsigned before = scale * y;
    unsigned after = scale * (fields * active - height - y);
    unsigned short oddStart = (y & 1 ? preEven : preOdd) + before;
    unsigned short evenStart = (y & 1 ? preOdd : preEven) + before;
    unsigned short oddEnd = (y & 1 ? postEven : postOdd) + after;
    unsigned short evenEnd = (y & 1 ? postOdd : postEven) + after;
    unsigned short lines = height / fields;
    if (black) {
        oddStart += 2 * lines - 2;
        evenStart += 2 * lines - 2;
        oddEnd += 2;
        evenEnd += 2;
        lines = 0;
    }
    setVideoRegister(0, equalization | (lines << 4));
    setVideoRegister(7, oddStart);
    setVideoRegister(6, oddEnd);
    setVideoRegister(9, evenStart);
    setVideoRegister(8, evenEnd);
}
}

extern "C" {
// 0x80039A6C (1948 bytes): fn_80039A6C
struct VideoRenderMode {
    unsigned mode;
    unsigned short bufferWidth, embeddedHeight, bufferHeight;
    unsigned short x, y, width, height;
    unsigned fieldMode;
};

void fn_80039A6C(const VideoRenderMode* mode) {
    int enabled = fn_80032A14();
    VideoDisplay* display = &lbl_80303800;
    unsigned scan = mode->mode & 3;
    if (display->nonInterlaced != scan)
        lbl_803205E8 = 1;
    display->nonInterlaced = scan;
    unsigned format = mode->mode >> 2;
    unsigned bootFormat = *(unsigned*)0x800000cc;
    if (format == 4 && !lbl_80320614) {
        lbl_80320614 = 1;
        for (unsigned i = 0; i < 6; ++i)
            fn_800325F4(lbl_802A45DC[i]);
        fn_800325F4(lbl_802A45DC[0]);
    }
    display->tv = (format == 0 || format == 2) ? bootFormat : format;
    display->x = mode->x;
    display->y = scan == 1 ? mode->y * 2 : mode->y;
    display->width = mode->width;
    display->bufferWidth = mode->bufferWidth;
    display->bufferHeight = mode->bufferHeight;
    display->fieldMode = mode->fieldMode;
    display->panWidth = display->bufferWidth;
    display->panHeight = display->bufferHeight;
    display->panX = display->panY = 0;
    display->height = scan >= 2 || display->fieldMode ? display->panHeight : display->panHeight * 2;
    display->stereo = scan == 3;
    VideoTiming* timing = fn_80038EA4(display->tv * 4 + scan);
    display->timing = timing;
    adjustVideoPosition(display);
    if (!lbl_803205E0)
        display->tv = 3;

    setVideoRegister(25, (timing->halfLines & 1 ? timing->halfLineWidth : 0) + 1);
    setVideoRegister(24, 0x1000 | (timing->halfLines / 2 + 1));
    unsigned control = lbl_80303710[1] & ~0x30c;
    if (scan)
        control |= 4;
    if (display->stereo)
        control |= 8;
    if (display->tv != 4 && display->tv != 5)
        control |= display->tv << 8;
    setVideoRegister(1, control);
    unsigned progressive = mode->mode == 2 || mode->mode == 3;
    setVideoRegister(54, (lbl_80303710[54] & ~1) | progressive);

    unsigned width = display->width;
    unsigned short source = display->stereo ? display->panWidth * 2 : display->panWidth;
    if (source < width) {
        setVideoRegister(37, 0x1000 | ((source * 256u + width - 1) / width));
        setVideoRegister(56, source);
    } else {
        setVideoRegister(37, 256);
    }
    unsigned end = timing->blankEnd + display->adjustedX - 40;
    unsigned start = timing->blankStart + 40 + display->adjustedX - (720 - width);
    setVideoRegister(3, timing->halfLineWidth);
    setVideoRegister(2, timing->colorEnd | (timing->colorStart << 8));
    setVideoRegister(5, timing->sync | ((end & 0x1ff) << 7));
    setVideoRegister(4, (end >> 9) | (start << 1));
    setVideoRegister(11, videoBurst(timing, 0));
    setVideoRegister(10, videoBurst(timing, 2));
    setVideoRegister(13, videoBurst(timing, 1));
    setVideoRegister(12, videoBurst(timing, 3));

    display->wordsPerLine = (display->bufferWidth + 15) / 16;
    display->stride = display->fieldMode ? 2 * display->wordsPerLine : display->wordsPerLine;
    display->xOffset = display->panX % 16;
    display->visibleWords = (display->xOffset + display->panWidth + 15) / 16;
    setVideoRegister(36, display->stride | (display->visibleWords << 8));
    if (lbl_80320610)
        fn_800395F8(display, &display->top, &display->bottom, &display->rightTop, &display->rightBottom);
    fn_800398CC(display->adjustedY, display->adjustedHeight, timing->equalization,
                timing->active, timing->preOdd, timing->preEven,
                timing->postOdd, timing->postEven, display->black);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x8003A208 (284 bytes): fn_8003A208
void fn_8003A208() {
    int enabled = fn_80032A14();
    lbl_803205F8 |= lbl_803205E8;
    lbl_803205E8 = 0;
    lbl_80320600 |= lbl_803205F0;
    lbl_80320604 |= lbl_803205F4;
    while (lbl_803205F0 || lbl_803205F4) {
        unsigned index = nextVideoRegister(lbl_803205F0, lbl_803205F4);
        lbl_80303788[index] = lbl_80303710[index];
        if (index < 32)
            lbl_803205F0 &= ~(0x80000000u >> index);
        else
            lbl_803205F4 &= ~(0x80000000u >> (index - 32));
    }
    lbl_803205CC = 1;
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x8003A324 (108 bytes): fn_8003A324
void fn_8003A324(void* buffer) {
    int enabled = fn_80032A14();
    VideoDisplay* display = &lbl_80303800;
    display->buffer = (unsigned)buffer;
    lbl_80320610 = 1;
    fn_800395F8(display, &display->top, &display->bottom, &display->rightTop, &display->rightBottom);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x8003A390 (124 bytes): fn_8003A390
void fn_8003A390(int black) {
    int enabled = fn_80032A14();
    VideoDisplay* display = &lbl_80303800;
    display->black = black;
    VideoTiming* timing = display->timing;
    fn_800398CC(display->adjustedY, display->height, timing->equalization,
                timing->active, timing->preOdd, timing->preEven,
                timing->postOdd, timing->postEven, display->black);
    fn_80032A3C(enabled);
}
}

extern "C" {
// 0x8003A40C (8 bytes): fn_8003A40C
int fn_8003A40C() { return lbl_803205C8; }
}

extern "C" {
// 0x8003A414 (104 bytes): fn_8003A414
inline unsigned videoHalfLine() {
    unsigned vertical = videoRegisters[22] & 0x7ff;
    unsigned previous, horizontal;
    do {
        previous = vertical;
        vertical = videoRegisters[22] & 0x7ff;
        horizontal = videoRegisters[23] & 0x7ff;
    } while (previous != vertical);
    return 2 * (vertical - 1) + (horizontal - 1) / lbl_80320608->halfLineWidth;
}

unsigned fn_8003A414() {
    return videoHalfLine() < lbl_80320608->halfLines;
}
}

extern "C" {
// 0x8003A47C (168 bytes): fn_8003A47C
unsigned fn_8003A47C() {
    int enabled = fn_80032A14();
    unsigned first = videoHalfLine() < lbl_80320608->halfLines;
    fn_80032A3C(enabled);
    return (first ^ 1) ^ (lbl_80303800.adjustedY & 1);
}
}

extern "C" {
// 0x8003A524 (152 bytes): fn_8003A524
unsigned fn_8003A524() {
    VideoTiming* timing = lbl_80320608;
    int enabled = fn_80032A14();
    unsigned line = videoHalfLine();
    fn_80032A3C(enabled);
    if (line >= timing->halfLines)
        line -= timing->halfLines;
    return line / 2;
}
}

extern "C" {

// 0x8003A5BC (124 bytes): fn_8003A5BC
unsigned fn_8003A5BC() {
    int enabled = fn_80032A14();
    unsigned format = lbl_8032060C;
    switch (format) {
    case 0:
    case 3:
        format = 0;
        break;
    case 1:
    case 4:
        format = 1;
        break;
    }
    fn_80032A3C(enabled);
    return format;
}
}

extern "C" {
// 0x8003A638 (28 bytes): fn_8003A638
int fn_8003A638(int c) { const unsigned char* p=platform_ctype_offset+c; return (*p & 1) ? c+32 : c; }
}

extern "C" {
// 0x8003A654 (216 bytes): x_sprintf__FPcPCce
int x_sprintf__FPcPCce(char* dest, const char* format, ...) { PlatformVaList args; RecoveryFormatBuffer stream; stream.flags=520; stream.cursor=dest; stream.limit1=0x7fffffff; stream.limit2=0x7fffffff; stream.begin=dest; stream.state=lbl_8031FFEC; platform_va_start(args,format); int result=x_vsprintf_pointer((char*)&stream,format,args); platform_va_end(args); *stream.cursor=0; return result; }
}

extern "C" {
// 0x8003A72C (92 bytes): fn_8003A72C
int fn_8003A72C(char* str, int n) { if (n > 0) { --n; if (str[n] > '4') { do { str[n] = '0'; --n; } while (n > 0 && str[n] == '9'); if (str[n] == '9') return 0; str[n]++; } } return 1; }
}

extern "C" {
// 0x8003A788 (76 bytes): fn_8003A788
void fn_8003A788(char* str) {
    int i = 0; while (str[i]) ++i; int j = 0; --i; while (j < i) { char c = str[j]; str[j] = str[i]; str[i] = c; ++j; --i; }
}
}

extern "C" {
// 0x8003A7D4 (124 bytes): fn_8003A7D4
void fn_8003A7D4(unsigned int number, char* out, int base) { unsigned int negative = number >> 31; if (negative && base == 10) number = -number; int i = 0; do { out[i++] = lbl_802A46E4[number % (unsigned int)base]; number /= (unsigned int)base; } while (number); if (negative) out[i++] = '-'; out[i] = 0; fn_8003A788(out); }
}

extern "C" {
// 0x8003A850 (1152 bytes): fn_8003A850
extern char* lbl_80320618 __attribute__((section(".sbss")));
extern const double lbl_80258DE0, lbl_80258DE8, lbl_80258DF0, lbl_80258E00;
extern double lbl_80258E08;
double fn_8003CB98(double);
double fn_8003C6E0(double, double);

char* fn_8003A850(char* out, double value, int precision, int format, int trim) {
    int remaining = precision;
    int count = 0;
    if (value < lbl_80258DE0) {
        *out = '-';
        value = -value;
        lbl_80320618 = out + 1;
    } else {
        lbl_80320618 = out;
    }

    // Extract the whole part from least to most significant digit.
    if (value >= lbl_80258DE8) {
        double whole = fn_8003CB98(value);
        value -= whole;
        do {
            int digit = int(fn_8003C6E0(whole, 10.0));
            lbl_80320618[count++] = '0' + digit;
            whole -= digit;
            whole /= lbl_80258DF0;
        } while (whole >= lbl_80258DE8);
        for (int i = 0, j = count - 1; i < j; ++i, --j) {
            char tmp = lbl_80320618[i];
            lbl_80320618[i] = lbl_80320618[j];
            lbl_80320618[j] = tmp;
        }
    }

    int exponent = count;
    if (count == 0) {
        if (format != 'f') {
            if (value != lbl_80258DE0) {
                while ((value *= lbl_80258DF0) < lbl_80258DE8 && exponent > -1021)
                    --exponent;
                --exponent;
            }
            if (value >= lbl_80258DE8) {
                value /= lbl_80258DF0;
                ++remaining;
            }
        } else {
            lbl_80320618[count++] = '0';
        }
    }

    int last;
    if (exponent < 0)
        last = remaining;
    else if (format == 'f')
        last = remaining + (exponent < 1 ? 1 : exponent);
    else
        last = remaining + 1;

    // Stop extracting digits once the residual is within the accumulated error.
    double tolerance = lbl_80258E00;
    for (;;) {
        value *= lbl_80258DF0;
        int digit = int(value);
        tolerance *= lbl_80258DF0;
        value -= digit;
        if (count < last && value >= tolerance && value <= lbl_80258DE8 - tolerance) {
            lbl_80320618[count++] = '0' + digit;
        } else {
            if (value >= lbl_80258E08)
                ++digit;
            lbl_80320618[count++] = '0' + digit;
            break;
        }
    }
    while (count <= last)
        lbl_80320618[count++] = '0';
    if (!fn_8003A72C(lbl_80320618, last + 1)) {
        lbl_80320618[0] = '1';
        ++last;
        ++exponent;
    }
    if (precision != 0) {
        int point;
        if (format == 'f') {
            point = 1;
            if (exponent > 0)
                point = exponent;
        } else {
            point = 1;
        }
        for (count = last; count > point; --count)
            lbl_80320618[count] = lbl_80320618[count - 1];
        lbl_80320618[point] = '.';
    } else {
        --last;
    }
    if (trim) {
        while (last && lbl_80320618[last] == '0')
            --last;
        if (lbl_80320618[last] == '.')
            --last;
    }
    if (format != 'f') {
        lbl_80320618[++last] = format;
        if (exponent >= 0) {
            lbl_80320618[++last] = '+';
            if (exponent)
                --exponent;
            if (exponent <= 9)
                lbl_80320618[++last] = '0';
        } else {
            lbl_80320618[++last] = '-';
            if (exponent > -10)
                lbl_80320618[++last] = '0';
            exponent = -exponent;
        }
        ++last;
        fn_8003A7D4(exponent, lbl_80320618 + last, 10);
    } else {
        lbl_80320618[last + 1] = 0;
    }
    return out;
}
}

extern "C" {
// 0x8003ACD0 (56 bytes): x_vsprintf_pointer
struct FormatContext { char prefix[92]; char* buffer; };
int x_vsprintf_pointer(char* p, const char* format, void* args) { return x_vsprintf__FPcPCcPc(((FormatContext*)p)->buffer, p, format, args); }
}

extern "C" {
// 0x8003AD08 (4976 bytes): x_vsprintf__FPcPCcPc
extern const char lbl_80258E10[], lbl_80258E20[], lbl_80258E30[], lbl_80258E44[];
extern const char lbl_80258E4C[], lbl_80258E60[];
extern const double lbl_80258E80, lbl_80258E88, lbl_80258E90;
extern unsigned lbl_8031FFD8 __attribute__((section(".sdata")));
extern char lbl_80303858[128];
void* fn_8003C108(const void*, int, unsigned);
void* fn_8003C258(void*, const void*, unsigned);
unsigned fn_8003C47C(const char*);
char* fn_8003C5C0();
int fn_8003C5E4(void*, int*, const unsigned char*, unsigned, int*);
double fn_8003CA6C(double);
unsigned long long fn_8003EF84(unsigned long long, unsigned long long);
unsigned long long fn_8003F49C(unsigned long long, unsigned long long);
int fn_800032FC(int, const char*, int);

enum FormatFlags {
    AlternateForm = 1, HexPrefix = 2, LeftAdjust = 4, LongDoubleArg = 8,
    LongArg = 16, QuadArg = 32, ShortArg = 64, ZeroFill = 128
};

// The saved integer registers precede the eight saved floating registers.
struct FormatRegisterSave {
    unsigned integer[8];
    double floating[8];
};

inline char* formatIntegerSlot(PlatformVaState* args, int words) {
    int index = (signed char)args->gpr;
    if (unsigned(index + words) <= 8) {
        if (words == 2 && (index & 1))
            ++index;
        args->gpr = index + words;
        FormatRegisterSave* saved = (FormatRegisterSave*)args->saved;
        return (char*)&saved->integer[index];
    }
    if (index < 8)
        args->gpr = 8;
    char* slot = args->overflow;
    args->overflow += 4 * words;
    return slot;
}

inline int formatInt(PlatformVaState* args) {
    return *(int*)formatIntegerSlot(args, 1);
}

inline double formatDouble(PlatformVaState* args) {
    int index = (signed char)args->fpr;
    if (index < 8) {
        ++args->fpr;
        FormatRegisterSave* saved = (FormatRegisterSave*)args->saved;
        return saved->floating[index];
    }
    char* slot = args->overflow;
    args->overflow += 8;
    return *(double*)slot;
}

inline unsigned long long formatUnsigned(PlatformVaState* args, int flags) {
    if (flags & QuadArg)
        return *(unsigned long long*)formatIntegerSlot(args, 2);
    if (flags & LongArg)
        return (unsigned)formatInt(args);
    if (flags & ShortArg)
        return (unsigned short)formatInt(args);
    return (unsigned)formatInt(args);
}

inline void writeFormat(RecoveryFormatBuffer* stream, const char* text, int count) {
    if (stream->flags & 0x200) {
        fn_8003C258(stream->cursor, text, count);
        stream->cursor += count;
    } else {
        if (!stream->flags && !stream->descriptor)
            stream->descriptor = 1;
        fn_800032FC(stream->descriptor, text, count);
    }
}

inline void fillFormat(RecoveryFormatBuffer* stream, const char* block, int count) {
    if (count > 0) {
        while (count > 16) {
            writeFormat(stream, block, 16);
            count -= 16;
        }
        writeFormat(stream, block, count);
    }
}

int x_vsprintf__FPcPCcPc(char*, void* output, const char* format, void* arguments) {
    RecoveryFormatBuffer* stream = (RecoveryFormatBuffer*)output;
    PlatformVaState* args = (PlatformVaState*)arguments;
    char buffer[348];
    char prefix[2];
    int total = 0;
    fn_8003C5C0();
    int character, state = 0;
    int* conversionState = &state;
    for (;;) {
        const char* text = format;
        int consumed;
        while ((consumed = fn_8003C5E4(lbl_8031FFEC, &character, (const unsigned char*)format,
                                       lbl_8031FFD8, conversionState)) > 0) {
            format += consumed;
            if (character == '%') {
                --format;
                break;
            }
        }
        int length = format - text;
        if (length) {
            writeFormat(stream, text, length);
            total += length;
        }
        if (consumed <= 0)
            break;
        ++format;
        char sign = 0;
        int width = 0, precision = -1, minimumDigits = 0, flags = 0;
        int conversion;
        const char* digits = 0;
        unsigned long long number;
        int base;
        bool integer = false;

        for (;;) {
            conversion = (signed char)*format++;
            if (conversion == ' ') {
                if (!sign)
                    sign = ' ';
            } else if (conversion == '+') {
                sign = '+';
            } else if (conversion == '#') {
                flags |= AlternateForm;
            } else if (conversion == '-') {
                flags |= LeftAdjust;
            } else if (conversion == '0') {
                flags |= ZeroFill;
            } else if (conversion == '*') {
                width = formatInt(args);
                if (width < 0) {
                    width = -width;
                    flags |= LeftAdjust;
                }
            } else if (conversion == '.') {
                if (*format == '*') {
                    ++format;
                    precision = formatInt(args);
                    if (precision < 0)
                        precision = -1;
                } else {
                    precision = 0;
                    while (*format >= '0' && *format <= '9')
                        precision = precision * 10 + *format++ - '0';
                }
            } else if (conversion >= '1' && conversion <= '9') {
                width = conversion - '0';
                while (*format >= '0' && *format <= '9')
                    width = width * 10 + *format++ - '0';
            } else if (conversion == 'h') {
                flags |= ShortArg;
            } else if (conversion == 'l') {
                if (*format == 'l') {
                    ++format;
                    flags |= QuadArg;
                } else {
                    flags |= LongArg;
                }
            } else if (conversion == 'q') {
                flags |= QuadArg;
            } else if (conversion == 'L') {
                flags |= LongDoubleArg;
            } else {
                break;
            }
        }

        text = 0;
        switch (conversion) {
        case 'D':
            flags |= LongArg;
        case 'd':
        case 'i': {
            long long value;
            if (flags & QuadArg)
                value = *(long long*)formatIntegerSlot(args, 2);
            else if (flags & LongArg)
                value = formatInt(args);
            else if (flags & ShortArg)
                value = (short)formatInt(args);
            else
                value = formatInt(args);
            number = value;
            if (value < 0) {
                sign = '-';
                number = -number;
            }
            base = 10;
            integer = true;
            break;
        }
        case 'e':
        case 'E':
        case 'f':
        case 'g':
        case 'G': {
            int trim = 0;
            if (precision == -1)
                precision = 6;
            double value = formatDouble(args);
            if (conversion == 'g' || conversion == 'G') {
                double magnitude = value == lbl_80258E80 ? lbl_80258E88 :
                    fn_8003CA6C(value < lbl_80258E80 ? -value : value);
                if (magnitude < lbl_80258E90 || magnitude >= precision)
                    conversion = conversion == 'g' ? 'e' : 'E';
                else
                    conversion = 'f';
                trim = 1;
            }
            if (flags & AlternateForm) {
                if (!precision)
                    precision = 1;
                trim = 0;
            }
            text = fn_8003A850(lbl_80303858, value, precision, conversion, trim);
            length = fn_8003C47C(text);
            break;
        }
        case 'n': {
            void* dest = *(void**)formatIntegerSlot(args, 1);
            if (flags & QuadArg)
                *(long long*)dest = total;
            else if (flags & LongArg)
                *(long*)dest = total;
            else if (flags & ShortArg)
                *(short*)dest = total;
            else
                *(int*)dest = total;
            continue;
        }
        case 's': {
            text = *(const char**)formatIntegerSlot(args, 1);
            if (!text)
                text = lbl_80258E44;
            if (precision >= 0) {
                const char* end = (const char*)fn_8003C108(text, 0, precision);
                length = end ? end - text : precision;
                if (length > precision)
                    length = precision;
            } else {
                length = fn_8003C47C(text);
            }
            sign = 0;
            break;
        }
        case 'p':
            number = (unsigned)formatInt(args);
            digits = lbl_80258E30;
            flags |= HexPrefix;
            conversion = 'x';
            base = 16;
            integer = true;
            sign = 0;
            break;
        case 'O':
            flags |= LongArg;
        case 'o':
            number = formatUnsigned(args, flags);
            base = 8;
            integer = true;
            sign = 0;
            break;
        case 'U':
            flags |= LongArg;
        case 'u':
            number = formatUnsigned(args, flags);
            base = 10;
            integer = true;
            sign = 0;
            break;
        case 'x':
        case 'X':
            digits = conversion == 'x' ? lbl_80258E30 : lbl_80258E4C;
            number = formatUnsigned(args, flags);
            if ((flags & AlternateForm) && number)
                flags |= HexPrefix;
            base = 16;
            integer = true;
            sign = 0;
            break;
        case 'c':
            conversion = formatInt(args);
            break;
        default:
            if (!conversion)
                return total;
            break;
        }
        if (integer) {
            minimumDigits = precision;
            if (precision >= 0)
                flags &= ~ZeroFill;
            char* start = buffer + sizeof(buffer);
            if (number || precision != 0) {
                switch (base) {
                case 8:
                    do {
                        *--start = '0' + (number & 7);
                        number >>= 3;
                    } while (number);
                    if ((flags & AlternateForm) && *start != '0')
                        *--start = '0';
                    break;
                case 10:
                    while (number > 9) {
                        *--start = '0' + fn_8003F49C(number, 10);
                        number = fn_8003EF84(number, 10);
                    }
                    *--start = '0' + number;
                    break;
                case 16:
                    do {
                        *--start = digits[number & 15];
                        number >>= 4;
                    } while (number);
                    break;
                default:
                    start = 0;
                    break;
                }
            }
            if (start) {
                text = start;
                length = buffer + sizeof(buffer) - start;
            } else {
                text = lbl_80258E60;
                length = fn_8003C47C(text);
            }
        } else if (!text) {
            buffer[0] = conversion;
            sign = 0;
            text = buffer;
            length = 1;
        }

        int field = length < minimumDigits ? minimumDigits : length;
        if (sign)
            ++field;
        else if (flags & HexPrefix)
            field += 2;
        if (!(flags & (LeftAdjust | ZeroFill)))
            fillFormat(stream, lbl_80258E10, width - field);
        if (sign)
            writeFormat(stream, &sign, 1);
        else if (flags & HexPrefix) {
            prefix[0] = '0';
            prefix[1] = conversion;
            writeFormat(stream, prefix, 2);
        }
        if ((flags & (LeftAdjust | ZeroFill)) == ZeroFill)
            fillFormat(stream, lbl_80258E20, width - field);
        fillFormat(stream, lbl_80258E20, minimumDigits - length);
        writeFormat(stream, text, length);
        if (flags & LeftAdjust)
            fillFormat(stream, lbl_80258E10, width - field);
        total += field < width ? width : field;
    }
    return total;
}
}

extern "C" {
// 0x8003C078 (52 bytes): fn_8003C078
int fn_8003C078(const char* format, void* args) {
    return x_vsprintf_pointer(lbl_8031FFEC[2], format, args);
}
}

extern "C" {
// 0x8003C0AC (92 bytes): fn_8003C0AC
int fn_8003C0AC(char* dest, const char* format, void* args) { RecoveryFormatBuffer stream; stream.limit1 = 0x7fffffff; stream.flags = 520; stream.limit2 = 0x7fffffff; stream.cursor = dest; stream.begin = dest; stream.state = lbl_8031FFEC; int result = x_vsprintf_pointer((char*)&stream, format, args); *stream.cursor = 0; return result; }
}

extern "C" {
// 0x8003C108 (192 bytes): fn_8003C108
void *fn_8003C108(const void *src_void, int c, unsigned int length) {
    const unsigned char *src = (const unsigned char*)src_void; unsigned long *asrc; unsigned long buffer, mask; unsigned char d; int i,j; d=c; if (length >= sizeof(long) && !((long)src & (sizeof(long)-1))) { asrc=(unsigned long*)src; mask=0; for(i=0;i<sizeof(long);i++) mask=(mask<<8)+d; while(length>=sizeof(long)) { buffer=*asrc; buffer^=mask; if (((buffer-0x01010101) & ~buffer & 0x80808080)) { src=(unsigned char*)asrc; for(j=0;j<sizeof(long);j++) { if(*src==d) return (void*)src; src++; } } length-=sizeof(long); asrc++; } src=(unsigned char*)asrc; } while(length--) { if(*src==d) return (void*)src; src++; } return 0;
}
}

extern "C" {
// 0x8003C1C8 (144 bytes): fn_8003C1C8
int fn_8003C1C8(const void *m1, const void *m2, unsigned int n) {
    unsigned char *s1 = (unsigned char *)m1; unsigned char *s2 = (unsigned char *)m2; unsigned long *a1; unsigned long *a2;
 if (n >= sizeof(long) && !(((long)s1 & (sizeof(long)-1)) | ((long)s2 & (sizeof(long)-1)))) { a1 = (unsigned long*)s1; a2 = (unsigned long*)s2; while (n >= sizeof(long)) { if (*a1 != *a2) break; a1++; a2++; n -= sizeof(long); } s1 = (unsigned char*)a1; s2 = (unsigned char*)a2; }
 while (n--) { if (*s1 != *s2) return *s1 - *s2; s1++; s2++; } return 0;
}
}

extern "C" {
// 0x8003C258 (164 bytes): fn_8003C258
void* fn_8003C258(void* dst0, const void* src0, unsigned int len0) { char* dst = (char*)dst0; const char* src = (const char*)src0; long* aligned_dst; const long* aligned_src; if (len0 >= 16 && !(((long)src & 3) | ((long)dst & 3))) { aligned_dst = (long*)dst; aligned_src = (const long*)src; while (len0 >= 16) { *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; len0 -= 16; } while (len0 >= 4) { *aligned_dst++ = *aligned_src++; len0 -= 4; } dst = (char*)aligned_dst; src = (const char*)aligned_src; } while (len0--) *dst++ = *src++; return dst0; }
}

extern "C" {
// 0x8003C2FC (236 bytes): fn_8003C2FC
void* fn_8003C2FC(void* dst_void, const void* src_void, unsigned int length) { char* dst = (char*)dst_void; const char* src = (const char*)src_void; long* aligned_dst; const long* aligned_src; unsigned int len = length; if (src < dst && dst < src + len) { src += len; dst += len; while (len--) *--dst = *--src; } else { if (len >= 16 && !(((long)src & 3) | ((long)dst & 3))) { aligned_dst = (long*)dst; aligned_src = (const long*)src; while (len >= 16) { *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; len -= 16; } while (len >= 4) { *aligned_dst++ = *aligned_src++; len -= 4; } dst = (char*)aligned_dst; src = (const char*)aligned_src; } while (len--) *dst++ = *src++; } return dst_void; }
}

extern "C" {
// 0x8003C3E8 (148 bytes): fn_8003C3E8
// Adapted from newlib libc/string/memset.c.
void* fn_8003C3E8(void *m, int c, unsigned int n)
{
    char *s = (char *)m;
    int i;
    unsigned long buffer;
    unsigned long *aligned_addr;

    if (n >= sizeof(long) && !((long)m & (sizeof(long)-1))) {
        /* If we get this far, we know that n is large and m is word-aligned. */

        aligned_addr = (unsigned long *)m;

        /* Store C into each char sized location in BUFFER so that
           we can set large blocks quickly.  */
        c &= 0xff;
        if (sizeof(long) == 4) {
            buffer = (c << 8) | c;
            buffer |= (buffer << 16);
        } else {
            buffer = 0;
            for (i = 0; i < sizeof(long); i++)
                buffer = (buffer << 8) | c;
        }

        while (n >= sizeof(long) * 4) {
            *aligned_addr++ = buffer;
            *aligned_addr++ = buffer;
            *aligned_addr++ = buffer;
            *aligned_addr++ = buffer;
            n -= 4 * sizeof(long);
        }

        while (n >= sizeof(long)) {
            *aligned_addr++ = buffer;
            n -= sizeof(long);
        }
        /* Pick up the remainder with a bytewise loop.  */
        s = (char *)aligned_addr;
    }

    while (n--) {
        *s++ = (char)c;
    }

    return m;
}

}

extern "C" {
// 0x8003C47C (108 bytes): fn_8003C47C
unsigned int fn_8003C47C(const char* s) { const char* start = s; if (((unsigned int)s & 3) == 0) { unsigned int x = *(const unsigned int*)s; x = (x - 0x01010101) & ~x; while (!(x & 0x80808080)) { s += 4; x = *(const unsigned int*)s; x = (x - 0x01010101) & ~x; } } while (*s) ++s; return s - start; }
}

extern "C" {
// 0x8003C4E8 (204 bytes): fn_8003C4E8
char* fn_8003C4E8(char* dst0, const char* src0, unsigned int count) { char* dst = dst0; const char* src = src0; long* aligned_dst; const long* aligned_src; if (!(((long)src & 3) | ((long)dst & 3)) && count >= sizeof(long)) { aligned_dst = (long*)dst; aligned_src = (const long*)src; while (count >= sizeof(long) && !(((*aligned_src - 0x01010101) & ~*aligned_src & 0x80808080))) { count -= sizeof(long); *aligned_dst++ = *aligned_src++; } dst = (char*)aligned_dst; src = (char*)aligned_src; } while (count > 0) { --count; if ((*dst++ = *src++) == '\0') break; } while (count-- > 0) *dst++ = '\0'; return dst0; }
}

extern "C" {
// 0x8003C5B4 (12 bytes): fn_8003C5B4
char* fn_8003C5B4(void*) {
    return lbl_80258EA0;
}
}

extern "C" {
// 0x8003C5C0 (36 bytes): fn_8003C5C0
char* fn_8003C5C0() {
    return fn_8003C5B4(lbl_8031FFEC);
}
}

extern "C" {
// 0x8003C5E4 (84 bytes): fn_8003C5E4
int fn_8003C5E4(void*, int* out, const unsigned char* str, unsigned int n, int*) { int temp; if (!out) out = &temp; if (str) { if (!n) return -1; *out = *str; int r = 0; if (*str) r = 1; return r; } return 0; }
}

extern "C" {
// 0x8003C638 (168 bytes): fn_8003C638
int fn_8003C638(const char *s1, const char *s2) {
    unsigned long *a1; unsigned long *a2; if (!(((long)s1 & (sizeof(long)-1)) | ((long)s2 & (sizeof(long)-1)))) { a1=(unsigned long*)s1; a2=(unsigned long*)s2; while (*a1 == *a2) { if (((*a1 - 0x01010101) & ~*a1 & 0x80808080)) return 0; a1++; a2++; } s1=(char*)a1; s2=(char*)a2; } while (*s1 != '\0' && *s1 == *s2) { s1++; s2++; } return (*(unsigned char*)s1)-(*(unsigned char*)s2);
}
}

extern "C" {
// 0x8003C6E0 (908 bytes): fn_8003C6E0
/* A union which permits us to convert between a double and two 32 bit ints.  */
typedef union {
    double value;
    struct {
        unsigned int msw;
        unsigned int lsw;
    } parts;
} ieee_double_shape_type;

/* Get two 32 bit ints from a double.  */
#define EXTRACT_WORDS(ix0, ix1, d) \
    do { \
        ieee_double_shape_type ew_u; \
        ew_u.value = (d); \
        (ix0) = ew_u.parts.msw; \
        (ix1) = ew_u.parts.lsw; \
    } while (0)
/* Set a double from two 32 bit ints.  */
#define INSERT_WORDS(d, ix0, ix1) \
    do { \
        ieee_double_shape_type iw_u; \
        iw_u.parts.msw = (ix0); \
        iw_u.parts.lsw = (ix1); \
        (d) = iw_u.value; \
    } while (0)
extern const double lbl_80320AE0[] __attribute__((section(".sdata2")));

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
double fn_8003C6E0(double x, double y)
{
    int n;
    int hx, hy, hz, ix, iy, sx, i;
    unsigned int lx, ly, lz;

    EXTRACT_WORDS(hx, lx, x);
    EXTRACT_WORDS(hy, ly, y);
    sx = hx & 0x80000000;
    hx ^= sx;
    hy &= 0x7fffffff;

    if ((((hy | ly) == 0) | (hx >= 0x7ff00000)) || ((hy | ((ly | -ly) >> 31)) > 0x7ff00000))
        return (x*y)/(x*y);
    if (hx <= hy) {
        if ((hx < hy) | (lx < ly))
            return x;
        if (lx == ly)
            return lbl_80320AE0[(unsigned int)sx >> 31];
    }

    if (hx < 0x00100000) {
        if (hx == 0) {
            i = lx;
            ix = -1043;
            while (i > 0) {
                i = int(unsigned(i) << 1);
                --ix;
            }
        } else {
            i = (hx << 11);
            ix = -1022;
            while (i > 0) {
                i = int(unsigned(i) << 1);
                --ix;
            }
        }
    } else {
        ix = (hx >> 20) - 1023;
    }

    if (hy < 0x00100000) {
        if (hy == 0) {
            i = ly;
            iy = -1043;
            while (i > 0) {
                i = int(unsigned(i) << 1);
                --iy;
            }
        } else {
            i = (hy << 11);
            iy = -1022;
            while (i > 0) {
                i = int(unsigned(i) << 1);
                --iy;
            }
        }
    } else {
        iy = (hy >> 20) - 1023;
    }

    if (ix >= -1022)
        hx = 0x00100000 | (0x000fffff & hx);
    else {
        n = -1022 - ix;
        if (n <= 31) {
            hx = (hx << n) | (lx >> (32 - n));
            lx <<= n;
        } else {
            hx = lx << (n - 32);
            lx = 0;
        }
    }

    if (iy >= -1022)
        hy = 0x00100000 | (0x000fffff & hy);
    else {
        n = -1022 - iy;
        if (n <= 31) {
            hy = (hy << n) | (ly >> (32 - n));
            ly <<= n;
        } else {
            hy = ly << (n - 32);
            ly = 0;
        }
    }

    // Subtract aligned significands, propagating the low-word borrow.
    n = ix - iy;
    for (;;) {
        int old = n--;
        if (!old)
            break;

        hz = hx - hy;
        lz = lx - ly;
        int noBorrow = lx >= ly;
        unsigned keep = -noBorrow;
        hz = (hz & keep) | ((hz - 1) & ~keep);
        if (hz < 0) {
            hx = hx + hx + (lx >> 31);
            lx += lx;
        } else {
            if ((hz | lz) == 0)
                return lbl_80320AE0[(unsigned int)sx >> 31];
            hx = hz + hz + (lz >> 31);
            lx = lz + lz;
        }
    }

    hz = hx - hy;
    lz = lx - ly;
    int noBorrow = lx >= ly;
    unsigned keep = -noBorrow;
    hz = (hz & keep) | ((hz - 1) & ~keep);
    if (hz >= 0) {
        hx = hz;
        lx = lz;
    }
    if ((hx | lx) == 0)
        return lbl_80320AE0[(unsigned int)sx >> 31];

    while (hx < 0x00100000) {
        hx = hx + hx + (lx >> 31);
        lx = lx + lx;
        iy -= 1;
    }

    if (iy >= -1022) {
        hx = ((hx - 0x00100000) | ((iy + 1023) << 20));
        INSERT_WORDS(x, hx | sx, lx);
    } else {
        n = -1022 - iy;
        if (n <= 20) {
            lx = (lx >> n) | ((unsigned int)hx << (32 - n));
            hx >>= n;
        } else if (n <= 31) {
            lx = (hx << (32 - n)) | (lx >> n);
            hx = sx;
        } else {
            lx = hx >> (n - 32);
            hx = sx;
        }
        INSERT_WORDS(x, hx | sx, lx);
        x *= 1.0;
    }
    return x;
}
}

extern "C" {
// 0x8003CA6C (300 bytes): fn_8003CA6C
/* newlib 1.8.2 libm/math/e_log10.c */

/* @(#)e_log10.c 5.1 93/09/24 */
/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
/* Get the more significant 32 bit int from a double.  */
#define GET_HIGH_WORD(i, d) \
    do { \
        ieee_double_shape_type gh_u; \
        gh_u.value = (d); \
        (i) = gh_u.parts.msw; \
    } while (0)
#define SET_HIGH_WORD(d, v) \
    do { \
        ieee_double_shape_type sh_u; \
        sh_u.value = (d); \
        sh_u.parts.msw = (v); \
        (d) = sh_u.value; \
    } while (0)
extern double lbl_8031FFF0 __attribute__((section(".sdata")));
extern double lbl_8031FFF8 __attribute__((section(".sdata")));
extern double lbl_80320000 __attribute__((section(".sdata")));
extern double lbl_80320008 __attribute__((section(".sdata")));
extern double lbl_80320010 __attribute__((section(".sdata")));
extern double lbl_80320018 __attribute__((section(".sdata")));
extern double lbl_80320020 __attribute__((section(".sdata")));
double fn_8003CE60(double);
double fn_8003CA6C(double x) {
    int k, hx;
    unsigned lx;
    EXTRACT_WORDS(hx, lx, x);
    k = 0;
    if (hx < 0x00100000) {
        if (((hx & 0x7fffffff) | lx) == 0)
            return lbl_8031FFF0;
        if (hx < 0)
            return (x - x) / lbl_8031FFF8;
        k -= 54;
        x *= lbl_80320000;
        GET_HIGH_WORD(hx, x);
    }
    if (hx >= 0x7ff00000)
        return x + x;
    k += (hx >> 20) - 1023;

    int i = unsigned(k) >> 31;
    hx = (hx & 0x000fffff) | ((0x3ff - i) << 20);
    // Convert the signed exponent by biasing the low word of a double.
    ieee_double_shape_type packed;
    SET_HIGH_WORD(x, hx);
    packed.parts.msw = 0x43300000;
    packed.parts.lsw = unsigned(k + i) ^ 0x80000000u;
    double y = packed.value - lbl_80320008;
    double z = y * lbl_80320010 + fn_8003CE60(x) * lbl_80320018;
    return z + y * lbl_80320020;
}
}

extern "C" {
// 0x8003CB98 (364 bytes): fn_8003CB98
/* newlib 1.8.2 libm/math/s_floor.c */

/* @(#)s_floor.c 5.1 93/09/24 */
/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
extern double lbl_80320028 __attribute__((section(".sdata")));
extern double lbl_80320030 __attribute__((section(".sdata")));
double fn_8003CB98(double x) {
    int high, low, exponent;
    unsigned mask, rounded;
    EXTRACT_WORDS(high, low, x);
    exponent = ((high >> 20) & 0x7ff) - 1023;
    // Adding the large constant raises inexact for fractional inputs.
    if (exponent < 20) {
        if (exponent < 0) {
            if (x + lbl_80320028 > lbl_80320030) {
                if (high >= 0) {
                    high = low = 0;
                } else if (((high & 0x7fffffff) | low) != 0) {
                    high = 0xbff00000;
                    low = 0;
                }
            }
        } else {
            mask = 0x000fffff >> exponent;
            if (((high & mask) | low) == 0) return x;
            if (x + lbl_80320028 > lbl_80320030) {
                if (high < 0) high += 0x00100000 >> exponent;
                high &= ~mask;
                low = 0;
            }
        }
    } else if (exponent > 51) {
        if (exponent == 0x400) return x + x;
        return x;
    } else {
        mask = 0xffffffffu >> (exponent - 20);
        if ((low & mask) == 0) return x;
        if (x + lbl_80320028 > lbl_80320030) {
            if (high < 0) {
                if (exponent == 20) {
                    high += 1;
                } else {
                    rounded = low + (1u << (52 - exponent));
                    // Increment the upper word only when the lower word wraps.
                    int noCarry = rounded >= (unsigned)low;
                    unsigned keep = -noCarry;
                    high = (high & keep) | ((high + 1) & ~keep);
                    low = rounded;
                }
            }
            low &= ~mask;
        }
    }
    INSERT_WORDS(x, high, low);
    return x;
}
#undef INSERT_WORDS

}

extern "C" {
// 0x8003CD04 (220 bytes): fn_8003CD04
/* newlib 1.8.2 libm/math/sf_cos.c */
/* sf_cos.c -- float version of s_cos.c.
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
union FloatWord { float value; unsigned word; int signedWord; };
#define GET_FLOAT_WORD(i, d) \
    do { \
        FloatWord gf_u; \
        gf_u.value = (d); \
        (i) = gf_u.word; \
    } while (0)

/* Set a float from a 32 bit int.  */
#define SET_FLOAT_WORD(d, i) \
    do { \
        FloatWord sf_u; \
        sf_u.word = (i); \
        (d) = sf_u.value; \
    } while (0)
float fn_8003D0F0(float x, float y);
float fn_8003D1D8(float x, float y, int iy);
float fn_8003D284(float x, float y, int iy);
int fn_8003D4A8(float x, float* y);
extern float lbl_80320038 __attribute__((section(".sdata")));
// The reducer writes a leading value and the residual correction.
// The scoped pair keeps both accesses frame-relative with ProDG.
struct ReducedAngle {
    float parts[2];
    ~ReducedAngle() {}
};

float fn_8003CD04(float x) {
    ReducedAngle angle;
    float zero = lbl_80320038;
    int quadrant, bits;
    GET_FLOAT_WORD(bits, x);
    bits &= 0x7fffffff;
    if (bits <= 0x3f490fd8) return fn_8003D0F0(x, zero);
    if (bits >= 0x7f800000) return x - x;

    quadrant = fn_8003D4A8(x, angle.parts);
    switch (quadrant & 3) {
    case 0: return fn_8003D0F0(angle.parts[0], angle.parts[1]);
    case 1: return -fn_8003D1D8(angle.parts[0], angle.parts[1], 1);
    case 2: return -fn_8003D0F0(angle.parts[0], angle.parts[1]);
    default: return fn_8003D1D8(angle.parts[0], angle.parts[1], 1);
    }
}
}

extern "C" {
// 0x8003CDE0 (128 bytes): fn_8003CDE0
/* newlib 1.8.2 libm/math/sf_tan.c */
/* sf_tan.c -- float version of s_tan.c.
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
extern float lbl_80320040 __attribute__((section(".sdata")));
float fn_8003CDE0(float x) {
    ReducedAngle angle;
    float zero = lbl_80320040;
    int quadrant, bits;
    GET_FLOAT_WORD(bits, x);
    bits &= 0x7fffffff;
    if (bits <= 0x3f490fda) return fn_8003D284(x, zero, 1);
    if (bits >= 0x7f800000) return x - x;

    quadrant = fn_8003D4A8(x, angle.parts);
    return fn_8003D284(angle.parts[0], angle.parts[1], 1 - ((quadrant & 1) << 1));
}
}

extern "C" {
// 0x8003CE60 (656 bytes): fn_8003CE60
/* newlib 1.8.2 libm/math/e_log.c */

/* @(#)e_log.c 5.1 93/09/24 */
/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
extern double lbl_80320048 __attribute__((section(".sdata")));
extern double lbl_80320050 __attribute__((section(".sdata")));
extern double lbl_80320058 __attribute__((section(".sdata")));
extern double lbl_80320060 __attribute__((section(".sdata")));
extern double lbl_80320068 __attribute__((section(".sdata")));
extern double lbl_80320070 __attribute__((section(".sdata")));
extern double lbl_80320078 __attribute__((section(".sdata")));
extern double lbl_80320080 __attribute__((section(".sdata")));
extern double lbl_80320088 __attribute__((section(".sdata")));
extern double lbl_80320090 __attribute__((section(".sdata")));
extern double lbl_80320098 __attribute__((section(".sdata")));
extern double lbl_803200A0 __attribute__((section(".sdata")));
extern double lbl_803200A8 __attribute__((section(".sdata")));
extern double lbl_803200B0 __attribute__((section(".sdata")));
extern double lbl_803200B8 __attribute__((section(".sdata")));
extern double lbl_803200C0 __attribute__((section(".sdata")));
extern double lbl_803200C8 __attribute__((section(".sdata")));
inline double logExponent(int k) {
    ieee_double_shape_type packed;
    packed.parts.lsw = unsigned(k) ^ 0x80000000u;
    packed.parts.msw = 0x43300000;
    return packed.value - lbl_80320068;
}

double fn_8003CE60(double x) {
    int k, hx;
    unsigned lx;
    EXTRACT_WORDS(hx, lx, x);
    k = 0;
    if (hx < 0x00100000) {
        if (((hx & 0x7fffffff) | lx) == 0)
            return lbl_80320048;
        if (hx < 0)
            return (x - x) / lbl_80320050;
        k -= 54;
        x *= lbl_80320058;
        GET_HIGH_WORD(hx, x);
    }
    if (hx >= 0x7ff00000)
        return x + x;
    k += (hx >> 20) - 1023;

    // Normalize the mantissa around one.
    hx &= 0x000fffff;
    int i = (hx + 0x95f64) & 0x100000;
    SET_HIGH_WORD(x, hx | (i ^ 0x3ff00000));
    k += i >> 20;
    double f = x - lbl_80320060;
    double dk, r;
    if (((2 + hx) & 0x000fffff) < 3) {
        if (f == lbl_80320050) {
            if (k == 0)
                return lbl_80320050;
            dk = logExponent(k);
            return dk * lbl_80320070 + dk * lbl_80320078;
        }
        r = f * f * (lbl_80320088 - lbl_80320080 * f);
        if (k == 0)
            return f - r;
        dk = logExponent(k);
        return dk * lbl_80320070 - ((r - dk * lbl_80320078) - f);
    }

    double s = f / (lbl_80320090 + f);
    dk = logExponent(k);
    double z = s * s;
    i = hx - 0x6147a;
    double w = z * z;
    int j = 0x6b851 - hx;
    double t1 = w * (lbl_803200A8 + w * (lbl_803200A0 + w * lbl_80320098));
    double t2 = z * (lbl_803200C8 + w * (lbl_803200C0 + w * (lbl_803200B8 + w * lbl_803200B0)));
    i |= j;
    r = t2 + t1;
    if (i > 0) {
        double hfsq = lbl_80320088 * f * f;
        if (k == 0)
            return f - (hfsq - s * (hfsq + r));
        return dk * lbl_80320070 - ((hfsq - (s * (hfsq + r) + dk * lbl_80320078)) - f);
    }
    if (k == 0)
        return f - s * (f - r);
    return dk * lbl_80320070 - ((s * (f - r) - dk * lbl_80320078) - f);
}
#undef EXTRACT_WORDS
#undef GET_HIGH_WORD
#undef SET_HIGH_WORD
}

extern "C" {
// 0x8003D0F0 (232 bytes): fn_8003D0F0
/* newlib 1.8.2 libm/math/kf_cos.c */
/* kf_cos.c -- float version of k_cos.c
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
extern float lbl_803200D0 __attribute__((section(".sdata")));
extern float lbl_803200D4 __attribute__((section(".sdata")));
extern float lbl_803200D8 __attribute__((section(".sdata")));
extern float lbl_803200DC __attribute__((section(".sdata")));
extern float lbl_803200E0 __attribute__((section(".sdata")));
extern float lbl_803200E4 __attribute__((section(".sdata")));
extern float lbl_803200E8 __attribute__((section(".sdata")));
extern float lbl_803200EC __attribute__((section(".sdata")));
extern float lbl_803200F0 __attribute__((section(".sdata")));
float fn_8003D0F0(float x, float y) {
    int bits;
    GET_FLOAT_WORD(bits, x);
    bits &= 0x7fffffff;
    if (bits < 0x32000000 && int(x) == 0)
        return lbl_803200D0;

    float xy = x * y;
    float z = x * x;
    float r = z * (z * (z * (z * (z * (z * lbl_803200D4 + lbl_803200D8)
                + lbl_803200DC) + lbl_803200E0) + lbl_803200E4) + lbl_803200E8);
    if (bits < 0x3e99999a)
        return lbl_803200D0 - (z * lbl_803200EC - (z * r - xy));

    // Split the leading term to keep precision near the end of the interval.
    float qx;
    if (bits > 0x3f480000)
        qx = lbl_803200F0;
    else
        SET_FLOAT_WORD(qx, bits - 0x01000000);
    float hz = z * lbl_803200EC - qx;
    float a = lbl_803200D0 - qx;
    return a - (hz - (z * r - xy));
}
}

extern "C" {
// 0x8003D1D8 (172 bytes): fn_8003D1D8
/* newlib 1.8.2 libm/math/kf_sin.c */
/* kf_sin.c -- float version of k_sin.c
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
extern float lbl_803200F4 __attribute__((section(".sdata")));
extern float lbl_803200F8 __attribute__((section(".sdata")));
extern float lbl_803200FC __attribute__((section(".sdata")));
extern float lbl_80320100 __attribute__((section(".sdata")));
extern float lbl_80320104 __attribute__((section(".sdata")));
extern float lbl_80320108 __attribute__((section(".sdata")));
extern float lbl_8032010C __attribute__((section(".sdata")));
float fn_8003D1D8(float x, float y, int iy) {
    int bits;
    GET_FLOAT_WORD(bits, x);
    if ((bits & 0x7fffffff) < 0x32000000 && int(x) == 0)
        return x;

    float z = x * x;
    float v = z * x;
    float r = z * (z * (z * (z * lbl_803200F4 + lbl_803200F8) + lbl_803200FC) + lbl_80320100) + lbl_80320104;
    if (iy == 0)
        return v * (z * r + lbl_80320108) + x;
    return x - ((z * (y * lbl_8032010C - v * r) - y) - v * lbl_80320108);
}
}

extern "C" {
// 0x8003D284 (548 bytes): fn_8003D284
/* newlib 1.8.2 libm/math/kf_tan.c */
/* kf_tan.c -- float version of k_tan.c
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
float fn_8003D7F8(float);
extern float lbl_80320110 __attribute__((section(".sdata")));
extern float lbl_80320114 __attribute__((section(".sdata")));
extern float lbl_80320118 __attribute__((section(".sdata")));
extern float lbl_8032011C __attribute__((section(".sdata")));
extern float lbl_80320120 __attribute__((section(".sdata")));
extern const float lbl_80320BC4 __attribute__((section(".sdata2")));
extern const float lbl_80320BC8 __attribute__((section(".sdata2")));
extern const float lbl_80320BCC __attribute__((section(".sdata2")));
extern const float lbl_80320BD0 __attribute__((section(".sdata2")));
extern const float lbl_80320BD4 __attribute__((section(".sdata2")));
extern const float lbl_80320BD8 __attribute__((section(".sdata2")));
extern const float lbl_80320BDC __attribute__((section(".sdata2")));
extern const float lbl_80320BE0 __attribute__((section(".sdata2")));
extern const float lbl_80320BE4 __attribute__((section(".sdata2")));
extern const float lbl_80320BE8 __attribute__((section(".sdata2")));
extern const float lbl_80320BEC __attribute__((section(".sdata2")));
extern const float lbl_80320BF0 __attribute__((section(".sdata2")));
extern const float lbl_80320BF4 __attribute__((section(".sdata2")));
float fn_8003D284(float x, float y, int iy) {
    int hx;
    GET_FLOAT_WORD(hx, x);
    int ix = hx & 0x7fffffff;
    if (ix < 0x31800000 && int(x) == 0) {
        if ((ix | (iy + 1)) == 0)
            return lbl_80320110 / fn_8003D7F8(x);
        return iy == 1 ? x : lbl_80320114 / x;
    }

    // Near pi/4 evaluate the polynomial on the complementary angle.
    if (ix >= 0x3f2ca140) {
        if (hx < 0) {
            x = -x;
            y = -y;
        }
        float high = lbl_80320118 - x;
        float low = lbl_8032011C - y;
        x = high + low;
        y = lbl_80320120;
    }

    float z = x * x;
    float w = z * z;
    float r = w * (w * (w * (w * (w * lbl_80320BF0 + lbl_80320BE8) + lbl_80320BE0)
                  + lbl_80320BD8) + lbl_80320BD0) + lbl_80320BC8;
    float v = z * (w * (w * (w * (w * (w * lbl_80320BF4 + lbl_80320BEC) + lbl_80320BE4)
                  + lbl_80320BDC) + lbl_80320BD4) + lbl_80320BCC);
    float s = z * x;
    r = z * (s * (r + v) + y) + y;
    r = lbl_80320BC4 * s + r;
    w = x + r;
    if (ix >= 0x3f2ca140) {
        v = float(iy);
        float delta = x - (w * w / (w + v) - r);
        return float(1 - ((hx >> 30) & 2)) * (v - (delta + delta));
    }
    if (iy == 1)
        return w;

    // Split both operands before correcting the negative reciprocal.
    int bits;
    GET_FLOAT_WORD(bits, w);
    SET_FLOAT_WORD(z, bits & 0xfffff000);
    v = r - (z - x);
    float a = lbl_80320114 / w;
    float t;
    GET_FLOAT_WORD(bits, a);
    SET_FLOAT_WORD(t, bits & 0xfffff000);
    s = t * z + lbl_80320110;
    return a * (t * v + s) + t;
}
}

extern "C" {
// 0x8003D4A8 (848 bytes): fn_8003D4A8
/* newlib 1.8.2 libm/math/ef_rem_pio2.c */
/* ef_rem_pio2.c -- float version of e_rem_pio2.c
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 *
 */
int fn_8003D81C(float* x, float* y, int e0, int nx, int prec, const int* ipio2);
extern float lbl_80320130 __attribute__((section(".sdata")));
extern float lbl_80320134 __attribute__((section(".sdata")));
extern float lbl_80320138 __attribute__((section(".sdata")));
extern float lbl_8032013C __attribute__((section(".sdata")));
extern float lbl_80320140 __attribute__((section(".sdata")));
extern float lbl_80320144 __attribute__((section(".sdata")));
extern float lbl_80320148 __attribute__((section(".sdata")));
extern float lbl_80320158 __attribute__((section(".sdata")));
extern float lbl_8032015C __attribute__((section(".sdata")));
extern float lbl_80320160 __attribute__((section(".sdata")));
extern const int lbl_80320BF8[] __attribute__((section(".sdata2")));
extern const unsigned lbl_80320F10[] __attribute__((section(".sdata2")));
int fn_8003D4A8(float x, float* y) {
    float z, w, t, r, fn;
    float tx[3];
    int i, j, n, ix, hx;
    int e0, nx;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7fffffff;
    if (ix <= 0x3f490fd8) {
        y[0] = x;
        y[1] = lbl_80320130;
        return 0;
    }

    // For one quadrant, use an extra term when x is close to pi/2.
    if (ix < 0x4016cbe4) {
        if (hx > 0) {
            z = x - lbl_80320134;
            if ((ix & 0xfffffff0) != 0x3fc90fd0) {
                y[0] = z - lbl_80320138;
                y[1] = (z - y[0]) - lbl_80320138;
            } else {
                z -= lbl_8032013C;
                y[0] = z - lbl_80320140;
                y[1] = (z - y[0]) - lbl_80320140;
            }
            return 1;
        }
        z = x + lbl_80320134;
        if ((ix & 0xfffffff0) != 0x3fc90fd0) {
            y[0] = z + lbl_80320138;
            y[1] = (z - y[0]) + lbl_80320138;
        } else {
            z += lbl_8032013C;
            y[0] = z + lbl_80320140;
            y[1] = (z - y[0]) + lbl_80320140;
        }
        return -1;
    }

    if (ix <= 0x43490f80) {
        t = fn_8003D7F8(x);
        n = int(t * lbl_80320144 + lbl_80320148);
        fn = float(n);
        r = t - fn * lbl_80320134;
        w = fn * lbl_80320138;
        if (n < 32 && (ix & 0xffffff00) != lbl_80320F10[n - 1]) {
            y[0] = r - w;
        } else {
            // Recover low bits lost to cancellation near multiples of pi/2.
            unsigned high;
            j = ix >> 23;
            y[0] = r - w;
            GET_FLOAT_WORD(high, y[0]);
            i = j - ((high >> 23) & 0xff);
            if (i > 8) {
                t = r;
                w = fn * lbl_8032013C;
                r = t - w;
                w = fn * lbl_80320140 - ((t - r) - w);
                y[0] = r - w;
                GET_FLOAT_WORD(high, y[0]);
                i = j - ((high >> 23) & 0xff);
                if (i > 25) {
                    t = r;
                    w = fn * lbl_80320158;
                    r = t - w;
                    w = fn * lbl_8032015C - ((t - r) - w);
                    y[0] = r - w;
                }
            }
        }
        y[1] = (r - y[0]) - w;
    } else {
        if (ix >= 0x7f800000) {
            y[0] = y[1] = x - x;
            return 0;
        }
        // Split the significand into three base-256 digits.
        e0 = (ix >> 23) - 134;
        SET_FLOAT_WORD(z, ix - (e0 << 23));
        for (i = 0; i < 2; ++i) {
            tx[i] = float(int(z));
            z = (z - tx[i]) * lbl_80320160;
        }
        tx[2] = z;
        nx = 3;
        while (tx[nx - 1] == lbl_80320130)
            --nx;
        n = fn_8003D81C(tx, y, e0, nx, 2, lbl_80320BF8);
    }
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}
}

extern "C" {
// 0x8003D7F8 (36 bytes): fn_8003D7F8
// Derived from Sun fdlibm. Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
// Permission to use, copy, modify, and distribute this software is freely granted,
// provided that this notice is preserved.
float fn_8003D7F8(float x) {
    unsigned int ix;
    GET_FLOAT_WORD(ix, x);
    SET_FLOAT_WORD(x, ix & 0x7fffffff);
    return x;
}
}

extern "C" {
// 0x8003D81C (2188 bytes): fn_8003D81C
/* newlib 1.8.2 libm/math/kf_rem_pio2.c */
/* kf_rem_pio2.c -- float version of k_rem_pio2.c
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

float fn_8003E0A8(float);
float fn_8003E180(float, int);
extern const int lbl_80320FB8[] __attribute__((section(".sdata2")));
extern const float lbl_80320FC4[] __attribute__((section(".sdata2")));
extern float lbl_80320170 __attribute__((section(".sdata")));
extern float lbl_80320174 __attribute__((section(".sdata")));
extern float lbl_80320178 __attribute__((section(".sdata")));
extern float lbl_8032017C __attribute__((section(".sdata")));
extern float lbl_80320180 __attribute__((section(".sdata")));
extern float lbl_80320184 __attribute__((section(".sdata")));
extern float lbl_80320188 __attribute__((section(".sdata")));
int fn_8003D81C(float* x, float* y, int e0, int nx, int prec, const int* ipio2) {
    int jz, jx, jv, jp, jk, carry, n, iq[20], i, j, k, m, q0, ih;
    float z, fw, f[20], fq[20], q[20];

    // Convolve the input digits with the relevant window of 2/pi.
    jk = lbl_80320FB8[prec];
    jp = jk;
    jx = nx - 1;
    jv = (e0 - 3) / 8;
    if (jv < 0)
        jv = 0;
    q0 = e0 - 8 * (jv + 1);
    j = jv - jx;
    m = jx + jk;
    for (i = 0; i <= m; ++i, ++j)
        f[i] = j < 0 ? lbl_80320170 : float(ipio2[j]);
    for (i = 0; i <= jk; ++i) {
        for (j = 0, fw = lbl_80320170; j <= jx; ++j)
            fw += x[j] * f[jx + i - j];
        q[i] = fw;
    }

    jz = jk;
recompute:
    // Extract base-256 digits starting with the least significant.
    for (i = 0, j = jz, z = q[jz]; j > 0; ++i, --j) {
        fw = float(int(lbl_80320174 * z));
        iq[i] = int(z - lbl_80320178 * fw);
        z = q[j - 1] + fw;
    }
    z = fn_8003E180(z, q0);
    z -= lbl_80320180 * fn_8003E0A8(z * lbl_8032017C);
    n = int(z);
    z -= float(n);
    ih = 0;
    if (q0 > 0) {
        i = iq[jz - 1] >> (8 - q0);
        n += i;
        iq[jz - 1] -= i << (8 - q0);
        ih = iq[jz - 1] >> (7 - q0);
    } else if (q0 == 0) {
        ih = iq[jz - 1] >> 8;
    } else if (z >= lbl_80320184) {
        ih = 2;
    }

    // Round up by complementing the fractional digits.
    if (ih > 0) {
        ++n;
        carry = 0;
        for (i = 0; i < jz; ++i) {
            j = iq[i];
            if (carry == 0) {
                if (j != 0) {
                    carry = 1;
                    iq[i] = 0x100 - j;
                }
            } else {
                iq[i] = 0xff - j;
            }
        }
        if (q0 > 0) {
            switch (q0) {
            case 1: iq[jz - 1] &= 0x7f; break;
            case 2: iq[jz - 1] &= 0x3f; break;
            }
        }
        if (ih == 2) {
            z = lbl_80320188 - z;
            if (carry != 0)
                z -= fn_8003E180(lbl_80320188, q0);
        }
    }

    // Extend the convolution if cancellation consumed all guard digits.
    if (z == lbl_80320170) {
        j = 0;
        for (i = jz - 1; i >= jk; --i)
            j |= iq[i];
        if (j == 0) {
            for (k = 1; iq[jk - k] == 0; ++k) {}
            for (i = jz + 1; i <= jz + k; ++i) {
                f[jx + i] = float(ipio2[jv + i]);
                for (j = 0, fw = lbl_80320170; j <= jx; ++j)
                    fw += x[j] * f[jx + i - j];
                q[i] = fw;
            }
            jz += k;
            goto recompute;
        }
    }

    if (z == lbl_80320170) {
        --jz;
        q0 -= 8;
        while (iq[jz] == 0) {
            --jz;
            q0 -= 8;
        }
    } else {
        z = fn_8003E180(z, -q0);
        if (z >= lbl_80320178) {
            fw = float(int(lbl_80320174 * z));
            iq[jz] = int(z - lbl_80320178 * fw);
            ++jz;
            q0 += 8;
            iq[jz] = int(fw);
        } else {
            iq[jz] = int(z);
        }
    }

    // Multiply the fractional remainder by the split pi/2 table.
    fw = fn_8003E180(lbl_80320188, q0);
    for (i = jz; i >= 0; --i) {
        q[i] = fw * float(iq[i]);
        fw *= lbl_80320174;
    }
    for (i = jz; i >= 0; --i) {
        for (fw = lbl_80320170, k = 0; k <= jp && k <= jz - i; ++k)
            fw += lbl_80320FC4[k] * q[i + k];
        fq[jz - i] = fw;
    }
    switch (prec) {
    case 0:
        fw = lbl_80320170;
        for (i = jz; i >= 0; --i)
            fw += fq[i];
        y[0] = ih == 0 ? fw : -fw;
        break;
    case 1:
    case 2:
        fw = lbl_80320170;
        for (i = jz; i >= 0; --i)
            fw += fq[i];
        y[0] = ih == 0 ? fw : -fw;
        fw = fq[0] - fw;
        for (i = 1; i <= jz; ++i)
            fw += fq[i];
        y[1] = ih == 0 ? fw : -fw;
        break;
    case 3:
        for (i = jz; i > 0; --i) {
            fw = fq[i - 1] + fq[i];
            fq[i] += fq[i - 1] - fw;
            fq[i - 1] = fw;
        }
        for (i = jz; i > 1; --i) {
            fw = fq[i - 1] + fq[i];
            fq[i] += fq[i - 1] - fw;
            fq[i - 1] = fw;
        }
        for (fw = lbl_80320170, i = jz; i >= 2; --i)
            fw += fq[i];
        y[0] = ih == 0 ? fq[0] : -fq[0];
        y[1] = ih == 0 ? fq[1] : -fq[1];
        y[2] = ih == 0 ? fw : -fw;
    }
    return n & 7;
}
}

extern "C" {
// 0x8003E0A8 (216 bytes): fn_8003E0A8
extern float lbl_80320190 __attribute__((section(".sdata")));
extern float lbl_80320194 __attribute__((section(".sdata")));
float fn_8003E0A8(float x) {
    int bits;
    {
        FloatWord u;
        u.value = x;
        bits = u.signedWord;
    }
    int exponent = ((bits >> 23) & 0xff) - 127;
    if (exponent < 23) {
        if (exponent < 0) {
            if (x + lbl_80320190 > lbl_80320194) {
                if (bits >= 0) bits = 0;
                else {
                    // Preserve negative zero and round other negative fractions to -1.
                    int zero = (bits & 0x7fffffff) == 0;
                    int keep = -zero;
                    bits = (bits & keep) | (0xbf800000u & ~keep);
                }
            }
        } else {
            unsigned mask = 0x007fffff >> exponent;
            if (!(bits & mask)) return x;
            if (x + lbl_80320190 > lbl_80320194) {
                if (bits < 0) bits += 0x00800000 >> exponent;
                bits &= ~mask;
            }
        }
    } else {
        if (exponent == 128) return x + x;
        return x;
    }
    FloatWord result;
    result.signedWord = bits;
    return result.value;
}
}

extern "C" {
// 0x8003E180 (284 bytes): fn_8003E180
/* newlib 1.8.2 libm/common/sf_scalbn.c */
/* sf_scalbn.c -- float version of s_scalbn.c.
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

extern float lbl_80320198 __attribute__((section(".sdata")));
extern float lbl_8032019C __attribute__((section(".sdata")));
extern float lbl_803201A0 __attribute__((section(".sdata")));
extern float lbl_803201A4 __attribute__((section(".sdata")));
float fn_8003E29C(float, float);
float fn_8003E180(float x, int n) {
    int exponent;
    unsigned bits;
    GET_FLOAT_WORD(bits, x);
    exponent = (bits & 0x7f800000) >> 23;
    if (exponent == 0) {
        if ((bits & 0x7fffffff) == 0) return x;
        // Normalize a subnormal input by multiplying by 2^25.
        x *= lbl_80320198;
        GET_FLOAT_WORD(bits, x);
        exponent = int((bits & 0x7f800000) >> 23) - 25;
        if (n < -50000) return lbl_8032019C * x;
    }
    if (exponent == 0xff) return x + x;

    exponent = int(unsigned(exponent) + unsigned(n));
    if (exponent > 0xfe)
        return fn_8003E29C(lbl_803201A0, x) * lbl_803201A0;
    if (exponent > 0) {
        SET_FLOAT_WORD(x, (bits & 0x807fffff) | (exponent << 23));
        return x;
    }
    if (exponent <= -25) {
        // A very large positive n can wrap the exponent sum.
        if (n > 50000)
            return fn_8003E29C(lbl_803201A0, x) * lbl_803201A0;
        return fn_8003E29C(lbl_8032019C, x) * lbl_8032019C;
    }

    exponent += 25;
    SET_FLOAT_WORD(x, (bits & 0x807fffff) | (exponent << 23));
    return x * lbl_803201A4;
}
}

extern "C" {
// 0x8003E29C (52 bytes): fn_8003E29C
/* newlib 1.8.2 libm/common/sf_copysign.c */
/* sf_copysign.c -- float version of s_copysign.c.
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

/*
 * copysignf(float x, float y)
 * copysignf(x,y) returns a value with the magnitude of x and
 * with the sign bit of y.
 */

float fn_8003E29C(float x, float y) {
    unsigned int ix, iy;
    GET_FLOAT_WORD(ix, x);
    GET_FLOAT_WORD(iy, y);
    SET_FLOAT_WORD(x, (ix & 0x7fffffff) | (iy & 0x80000000));
    return x;
}
#undef GET_FLOAT_WORD
#undef SET_FLOAT_WORD
}

extern "C" {
// 0x8003E2D0 (144 bytes): fn_8003E2D0
void fn_8003E2D0() { unsigned long nptrs = (unsigned long)lbl_80256F40[0]; unsigned i; if (nptrs == (unsigned long)-1) for (nptrs = 0; lbl_80256F40[nptrs + 1] != 0; nptrs++); for (i = nptrs; i >= 1; i--) lbl_80256F40[i](); }
}

extern "C" {
// 0x8003E360 (52 bytes): fn_8003E360
void fn_8003E360() {
    if (!lbl_8032061C) { lbl_8032061C = 1; fn_8003E2D0(); }
}
}

extern "C" {
// 0x8003E394 (64 bytes): fn_8003E394
unsigned long long fn_8003E394(unsigned long long x, int count) { RecoveryWordPair v, r; v.value=x; if (!count) return x; int inverse=32-count; if (inverse<=0) { r.words.low=0; r.words.high=v.words.low << -inverse; } else { unsigned int b = v.words.low >> inverse; r.words.low = v.words.low << count; unsigned int a = v.words.high << count; r.words.high = a | b; } return r.value; }
}

extern "C" {
// 0x8003E3D4 (64 bytes): fn_8003E3D4
long long fn_8003E3D4(long long x, int count) { RecoveryWordPair v, r; v.value=x; if (!count) return x; int inverse=32-count; if (inverse<=0) { r.words.high=(int)v.words.high >> 31; r.words.low=(int)v.words.high >> -inverse; } else { unsigned int b = v.words.high << inverse; r.words.high = (int)v.words.high >> count; unsigned int a = v.words.low >> count; r.words.low = a | b; } return r.value; }
}

extern "C" {
extern const unsigned char lbl_80321014[] __attribute__((section(".sdata2")));
extern const unsigned char lbl_80321114[] __attribute__((section(".sdata2")));
extern const unsigned char lbl_80321214[] __attribute__((section(".sdata2")));
extern const unsigned char lbl_80321314[] __attribute__((section(".sdata2")));
}

namespace {
typedef unsigned long long WideUnsigned;

inline unsigned normalizationShift(unsigned word, const unsigned char* lengths) {
    unsigned offset;
    if (word <= 0xffff)
        offset = word > 255 ? 8 : 0;
    else {
        int large = word > 0xffffff;
        offset = (24 & -large) | 16;
    }
    return 32 - (lengths[word >> offset] + offset);
}

// Estimate one base-65536 quotient digit. The normalized divisor has its
// top bit set, so at most two corrections are needed for its lower half.
#define DIVIDE_DIGIT(partial, digit, divisor, result) do { \
    unsigned estimate = partial / top; \
    unsigned product = estimate * bottom; \
    unsigned next = ((partial % top) << 16) | (digit); \
    if (next < product) { \
        --estimate; \
        next += divisor; \
        if (next >= divisor && next < product) { \
            --estimate; \
            next += divisor; \
        } \
    } \
    partial = next - product; \
    result = estimate; \
} while (0)

#define DIVIDE_WORD(hi, lo, divisor, quotient, remainder) do { \
    unsigned top = divisor >> 16, bottom = divisor & 0xffff; \
    unsigned partial = hi; \
    unsigned qh, ql; \
    DIVIDE_DIGIT(partial, (lo) >> 16, divisor, qh); \
    DIVIDE_DIGIT(partial, (lo) & 0xffff, divisor, ql); \
    remainder = partial; \
    quotient = (qh << 16) | ql; \
} while (0)

#define MULTIPLY_WORDS(a, b, high, low) do { \
    unsigned a0 = a & 0xffff, a1 = a >> 16; \
    unsigned b0 = b & 0xffff, b1 = b >> 16; \
    unsigned bottom = a0 * b0; \
    unsigned middle = a0 * b1 + (bottom >> 16); \
    unsigned cross = a1 * b0; \
    unsigned top = a1 * b1; \
    middle += cross; \
    int noCarry = middle >= cross; \
    unsigned mask = -noCarry; \
    top = (top & mask) | ((top + 0x10000) & ~mask); \
    high = top + (middle >> 16); \
    low = (middle << 16) + (bottom & 0xffff); \
} while (0)

#define SUBTRACT_WORDS(high, low, dh, dl) do { \
    unsigned difference = low - dl; \
    high = high - dh - (difference > low); \
    low = difference; \
} while (0)

inline WideUnsigned joinWords(unsigned high, unsigned low) {
    RecoveryWordPair result;
    result.words.high = high;
    result.words.low = low;
    return result.value;
}

inline WideUnsigned negateMagnitude(WideUnsigned value) {
    RecoveryWordPair input;
    input.value = value;
    unsigned low = -input.words.low;
    unsigned high = -input.words.high;
    unsigned borrow = (low | input.words.low) >> 31;
    return joinWords(high - borrow, low);
}

template<const unsigned char* lengths>
inline WideUnsigned divideMagnitude(WideUnsigned dividend, WideUnsigned divisor,
                                    WideUnsigned* remainder) {
    RecoveryWordPair numerator, denominator;
    numerator.value = dividend;
    denominator.value = divisor;
    unsigned high = numerator.words.high, low = numerator.words.low;
    unsigned dh = denominator.words.high, dl = denominator.words.low;
    unsigned upper, lower;

    if (dh == 0) {
        // A single-word divisor can produce two words of quotient.
        unsigned shift;
        if (dl > high) {
            shift = normalizationShift(dl, lengths);
            if (shift) {
                high = (high << shift) | (low >> (32 - shift));
                dl <<= shift;
                low <<= shift;
            }
            DIVIDE_WORD(high, low, dl, lower, high);
            upper = 0;
        } else {
            if (dl == 0)
                dl = 1u / dl;
            shift = normalizationShift(dl, lengths);
            if (shift == 0) {
                high -= dl;
                upper = 1;
            } else {
                unsigned inverse = 32 - shift;
                unsigned extra = high >> inverse;
                high = (high << shift) | (low >> inverse);
                dl <<= shift;
                low <<= shift;
                DIVIDE_WORD(extra, high, dl, upper, high);
            }
            DIVIDE_WORD(high, low, dl, lower, high);
        }
        if (remainder)
            *remainder = joinWords(0, high >> shift);
    } else if (dh > high) {
        upper = lower = 0;
        if (remainder)
            *remainder = dividend;
    } else {
        upper = 0;
        unsigned shift = normalizationShift(dh, lengths);
        if (shift == 0) {
            lower = 0;
            // The quotient is at most one.
            if ((high > dh) | (low >= dl)) {
                lower = 1;
                SUBTRACT_WORDS(high, low, dh, dl);
            }
            if (remainder)
                *remainder = joinWords(high, low);
        } else {
            unsigned inverse = 32 - shift;
            unsigned extra = high >> inverse;
            dh = (dh << shift) | (dl >> inverse);
            dl <<= shift;
            high = (high << shift) | (low >> inverse);
            low <<= shift;
            DIVIDE_WORD(extra, high, dh, lower, high);

            // Correct the quotient if the low divisor word causes a borrow.
            unsigned ph, pl;
            MULTIPLY_WORDS(lower, dl, ph, pl);
            if (ph > high || ((ph == high) & (pl > low))) {
                --lower;
                SUBTRACT_WORDS(ph, pl, dh, dl);
            }
            if (remainder) {
                SUBTRACT_WORDS(high, low, ph, pl);
                *remainder = joinWords(high >> shift, (high << inverse) | (low >> shift));
            }
        }
    }
    return joinWords(upper, lower);
}
#undef DIVIDE_DIGIT
#undef DIVIDE_WORD
#undef MULTIPLY_WORDS
#undef SUBTRACT_WORDS
}

extern "C" {
// 0x8003E414 (1424 bytes): fn_8003E414
long long fn_8003E414(long long a, long long b) {
    WideUnsigned x = a, y = b;
    int negative = 0;
    if (a < 0) {
        x = negateMagnitude(x);
        negative = -1;
    }
    if (b < 0) {
        y = negateMagnitude(y);
        negative = ~negative;
    }
    WideUnsigned quotient = divideMagnitude<lbl_80321014>(x, y, 0);
    return negative ? negateMagnitude(quotient) : quotient;
}
}

extern "C" {
// 0x8003E9A4 (92 bytes): __floatdidf
extern const double lbl_80259008, lbl_80259010, lbl_80259018;
double __floatdidf(long long value) {
    RecoveryWordPair input;
    input.value = value;
    ieee_double_shape_type packed;
    packed.parts.msw = 0x43300000;
    packed.parts.lsw = input.words.high ^ 0x80000000u;
    double high = packed.value - lbl_80259008;
    ieee_double_shape_type lower;
    lower.parts.msw = 0x43300000;
    lower.parts.lsw = input.words.low;
    double low = lower.value - lbl_80259018;
    return (high * lbl_80259010) * lbl_80259010 + low;
}
}

extern "C" {
// 0x8003EA00 (64 bytes): fn_8003EA00
unsigned long long fn_8003EA00(unsigned long long x, int count) { RecoveryWordPair v, r; v.value=x; if (!count) return x; int inverse=32-count; if (inverse<=0) { r.words.high=0; r.words.low=v.words.high >> -inverse; } else { unsigned int b = v.words.high << inverse; r.words.high = v.words.high >> count; unsigned int a = v.words.low >> count; r.words.low = a | b; } return r.value; }
}

extern "C" {
// 0x8003EA40 (1348 bytes): fn_8003EA40
long long fn_8003EA40(long long a, long long b) {
    WideUnsigned x = a, y = b, remainder;
    if (a < 0)
        x = negateMagnitude(x);
    if (b < 0)
        y = negateMagnitude(y);
    divideMagnitude<lbl_80321114>(x, y, &remainder);
    return a < 0 ? negateMagnitude(remainder) : remainder;
}
}

extern "C" {
// 0x8003EF84 (1304 bytes): fn_8003EF84
WideUnsigned fn_8003EF84(WideUnsigned a, WideUnsigned b) {
    return divideMagnitude<lbl_80321214>(a, b, 0);
}
}

extern "C" {
// 0x8003F49C (1224 bytes): fn_8003F49C
WideUnsigned fn_8003F49C(WideUnsigned a, WideUnsigned b) {
    WideUnsigned remainder;
    divideMagnitude<lbl_80321314>(a, b, &remainder);
    return remainder;
}
}

extern "C" {
// 0x8003F964 (356 bytes): fn_8003F964
extern void* (*_STDIO_Open)(char*, const char*);
extern void (*_STDIO_Close)(void*);
extern char lbl_80259268[];
extern const char lbl_80259294[];
extern float lbl_80259298, lbl_8025929C, lbl_802592A0;
void Reset__8x_bitmapFv(void*);
void fn_801346F8(void*, void*);
void fn_8000D15C(void*);
void fn_80005288();
void fn_80006164();
void fn_80011F2C(unsigned);
void ENG_SetFogLocked__Fi(int);
void fn_8000D1D4(void*);
struct Color { unsigned char r, g, b, a; };
void fn_80013E24(const Color&, float, float, float, float, float);
void fn_80006174();
void fn_80134084(void*, int);
inline void setWhite(Color* color, int channel) {
    color->a = channel;
    color->r = channel;
    color->g = channel;
    color->b = channel;
}

inline void drawSplash(void* bitmap, Color& white) {
    Color* color = &white;
    fn_80006164();
    fn_80011F2C(0x55555333);
    ENG_SetFogLocked__Fi((int)bitmap);
    fn_8000D1D4(bitmap);
    float z = lbl_80259298;
    float w = lbl_8025929C;
    setWhite(color, -1);
    float h = lbl_802592A0;
    fn_80013E24(*color, z, z, z, w, h);
    fn_80006174();
}

void fn_8003F964() {
    // Load the front-end splash image and draw it to both buffers.
    void* file = _STDIO_Open(lbl_80259268, lbl_80259294);
    void* bitmap = __nw__FUi(32);
    Reset__8x_bitmapFv(bitmap);
    if (file) {
        if (bitmap) {
            Color white;
            fn_801346F8(bitmap, file);
            fn_8000D15C(bitmap);
            fn_80005288();
            drawSplash(bitmap, white);
            fn_80005288();
            drawSplash(bitmap, white);
            fn_80005288();
        }
        _STDIO_Close(file);
    }
    if (bitmap)
        fn_80134084(bitmap, 3);
}
}

extern "C" {
// 0x8003FAC8 (696 bytes): QuagMain__FiPPc
void ENG_Activate__Fiiii(int, int, int, int);
struct HostLayout { char prefix[16]; int locale; };
struct AudioLayout { char prefix[20]; void* vtable; };
struct MaterialLayout {
    char prefix[8];
    char* current;
    char reserved[12608];
    void* vtable;
};
struct FogLayout { char prefix[68]; void* vtable; };
struct ActorLayout {
    char prefix[552];
    int active;
    char reserved[52];
    void* vtable;
};
struct ShadowLayout { char prefix[228]; unsigned collecting; };
struct StringHeader { unsigned length, capacity; };
struct StringIndex { void* spare; int* begin; int* end; };
struct StringGroupLayout { void* header; StringIndex index; };
struct GameLayout {
    void* current;
    void* system;
    char active[16], pending[16];
    char* root;
    unsigned creation[12];
    char* filename;
    char* title;
    char names[16], listeners[16];
    unsigned delta;
    union { unsigned time; float elapsed; };
    union { unsigned scale; float levelTime; };
    unsigned state, rate;
    char* host;
    char* config;
    void* values;
    void* fonts;
    struct Timer { unsigned high, low; } timer;
    union { void* resource; RecoveredSafePointer histories; };
    float nearPlane;
    unsigned flags;
    float farPlane;
    unsigned char color[4];
    void* language;
    void* files;
    void* memory;
    void* sound;
    void* input;
    int locale;
    void* renderer;
    char enabled, paused, headless, unused;
    char* message;
    struct Counters { unsigned a, b, c; } counters;
    char pad[16];
    void* vtable;
};
struct LevelLayout {
    char prefix[44];
    char* filename;
    int id;
    char reserved[20];
    unsigned flags, flags2;
    char environment[316];
    float time;
    char reserved2[68];
    void* actors;
    char reserved3[312];
    int state;
    char tail[72];
    void* vtable;
};
struct GameConfigLayout {
    char prefix[8];
    int width, height;
    char reserved[12];
    int mode;
    char tail[76];
    void* vtable;
};
extern char* _g_Game;
extern void* _g_pMaterialManager;
extern char* lbl_802A629C;
extern char* lbl_802A62A0;
extern int lbl_802A4A10;
extern char lbl_803038D8[];
extern const float lbl_802592A4, lbl_802592A8;
void __ct__4viewFv(void*);
void SetZLimits__4viewff(void*, float, float);
void SetViewport__4viewiiii(void*, int, int, int, int);
void fn_80159AB4();
void platform_system_install();
void fn_800862C4();
void platform_profiler_install();
void fn_800AC4C8(int, int);
void fn_800AA2E4();
void fn_800ABCD0();
void fn_800AD340();
void fn_800AA8C0();
char* MakeGame();
void fn_8007BDBC(int, int);
void Install__5CFontFv();
void Install__21UncompressedAnimationFUiUi(unsigned, unsigned);
void fn_8013877C(int*, int*);
void fn_801387C8();
void fn_8013882C();
void fn_800AD6B8(void*, void (*)(), void (*)());
void fn_800AD6B4(void*, int, int);
void fn_8008609C();
void fn_80201F9C();
void fn_80041BB0(char*);
void fn_800AD6B0(void*, int, int, int, int, int);
void fn_800B18C0(void*, int);
void fn_80005388(void*);
int APP_Quitting();
void fn_800ABACC(void*, int);
void fn_800AB7F8(void*, int);
void platform_post_remove();
void fn_800B2514();
void platform_profiler_remove();
void fn_800862E4();
void fn_80201F40();
void fn_800AC584();
void fn_800AA330();
void fn_800ABD10();
void fn_800ACEA4();
void fn_800AA918();
void fn_800FDD28();
void fn_80005EE8();
void fn_8001166C(void*, int);
int QuagMain__FiPPc(int, char**) {
    struct Slot { short offset, pad; void (*call)(void*); };
    struct IntSlot { short offset, pad; void (*call)(void*, int); };
    ENG_Activate__Fiiii(640, 480, 1, 0xc0000);
    fn_8003F964();
    unsigned view[110];
    __ct__4viewFv(view);
    int width, height;
    ENG_GetResolution__FRiRi(width, height);
    SetZLimits__4viewff(view, lbl_802592A4, lbl_802592A8);
    SetViewport__4viewiiii(view, 0, 0, width, height);
    fn_80159AB4();
    platform_system_install();
    fn_800862C4();
    platform_profiler_install();
    fn_800AC4C8(0, 0);
    fn_800AA2E4();
    fn_800ABCD0();
    fn_800AD340();
    fn_800AA8C0();
    _g_Game = MakeGame();
    fn_8007BDBC(width, height);
    IntSlot* init = (IntSlot*)((GameLayout*)_g_Game)->vtable;
    init[2].call(_g_Game + init[2].offset, 0);
    Slot* table = (Slot*)((AudioLayout*)lbl_802A62A0)->vtable;
    table[10].call(lbl_802A62A0 + table[10].offset);
    Install__5CFontFv();
    Install__21UncompressedAnimationFUiUi(32, 65536);
    int first, second;
    fn_8013877C(&first, &second);
    fn_800AD6B8(lbl_803038D8, fn_801387C8, fn_8013882C);
    fn_800AD6B4(lbl_803038D8, 1, 0);
    while (!lbl_802A4A10) {
        fn_8008609C();
        fn_80201F9C();
        fn_80041BB0(_g_Game);
        fn_800AD6B4(lbl_803038D8, 1, 0);
        fn_80006164();
        Slot* game = (Slot*)((GameLayout*)_g_Game)->vtable;
        game[4].call(_g_Game + game[4].offset);
        char* materials = (char*)_g_pMaterialManager;
        Slot* material = (Slot*)((MaterialLayout*)materials)->vtable;
        material[16].call(materials + material[16].offset);
        fn_800AD6B0(lbl_803038D8, 1, 99999, 99999, 99999, 99999);
        fn_800B18C0(0, 1);
        fn_80006174();
        fn_80005388(view);
        fn_80005288();
        fn_800ABACC(lbl_802A629C, APP_Quitting());
        fn_800AB7F8(lbl_802A629C, 0);
    }
    if (_g_Game) {
        IntSlot* destroy = (IntSlot*)((GameLayout*)_g_Game)->vtable;
        destroy[1].call(_g_Game + destroy[1].offset, 3);
    }
    _g_Game = 0;
    platform_post_remove();
    fn_800B2514();
    platform_profiler_remove();
    fn_800862E4();
    fn_80201F40();
    fn_800AC584();
    fn_800AA330();
    fn_800ABD10();
    fn_800ACEA4();
    fn_800AA918();
    fn_800FDD28();
    fn_80005EE8();
    fn_8001166C(view, 2);
    return 0;
}
}

extern "C" {
// 0x8003FD80 (100 bytes): fn_8003FD80
int fn_8003FD80(int mode, unsigned int kind) { if (kind == 65535) { if (mode) return fn_800AD684(lbl_803038D8, 600, 3, -1, -1); else return fn_800AD688(lbl_803038D8, 2); } return mode; }
}

extern "C" {
// 0x8003FDE4 (32 bytes): fn_8003FDE4
void fn_8003FDE4() {
    fn_8015971C();
}
}

extern "C" {
// 0x8003FE04 (44 bytes): fn_8003FE04
int fn_8003FE04() { return fn_8003FD80(1, 65535); }
}

extern "C" {
// 0x8003FE30 (44 bytes): fn_8003FE30
int fn_8003FE30() { return fn_8003FD80(0, 65535); }
}

extern "C" {
// 0x8003FE5C (872 bytes): fn_8003FE5C
void fn_800DCB2C(void*, int);
void fn_8007EB28(void*, int);
void fn_800855B4(void*, int);
void fn_80044EA0(void*, int);
void fn_80083020(void*, int);
void fn_801245C4(void*, int);
void fn_801266F0(void*, int);
void fn_80044BD0(void*, int);
void fn_800AD92C(void*, int);
extern char lbl_802A8190[];
extern char* m_EmptyData__Q25x_std6string;
void fn_80043418(RecoveryGameLevels*);
void fn_800415B8(RecoveryGameLevels*);
void fn_0x802229A8(void*);
void fn_8007EB88(void*);
void Delete__Q25x_std6stringFv(void*);
void __builtin_delete(void*);
void fn_80222928(void*, int);
void fn_80222894(void*, int);
void fn_80222208(void*, int);
void* fn_80044B68(void*);
void* fn_80044778(void*);
void* fn_80082FCC(void*);
void* platform_fonts_ctor(void*);
void* fn_800AD8E8(void*);
void* platform_tree_files_ctor(void*);
void* fn_80085504(void*);
void* fn_8007EABC(void*);
void* fn_800DCAC4(void*, int);
void* platform_actor_values_ctor(void*);
void fn_80222844(void*, void*);
void fn_8022286C(void*, void*);
void fn_80222900(void*, void*);
unsigned* __ct__Q25CGame18CLevelCreationInfoFv(unsigned*);
void reserve__Q25x_std6stringFUi(void*, unsigned);
void fn_8022240C(void*, int);
void fn_80222530(void*, int);
void fn_80222684(void*, int);
extern const unsigned lbl_802593A0;
extern const float lbl_802593A4, lbl_802593A8;
// Layout inferred from the constructor and cleanup accesses.
GameLayout* fn_8003FE5C(GameLayout* self, const char* title) {
    char allocators[4];
    // Share the zero value across pointer and flag initialization.
    unsigned zero = 0;
    self->vtable = lbl_802A8190;
    self->system = (void*)zero;
    fn_80222844(self->active, allocators);
    fn_80222844(self->pending, allocators + 1);
    char** root = &self->root;
    *root = m_EmptyData__Q25x_std6string;
    __ct__Q25CGame18CLevelCreationInfoFv(self->creation);
    self->filename = m_EmptyData__Q25x_std6string;
    char** titleSlot = &self->title;
    *titleSlot = m_EmptyData__Q25x_std6string;
    fn_8022286C(self->names, allocators + 2);
    fn_80222900(self->listeners, allocators + 3);
    self->host = 0;
    self->config = 0;
    void** valuesSlot = &self->values;
    self->values = 0;
    self->fonts = 0;
    self->resource = (void*)zero;
    self->language = 0;
    self->files = 0;
    self->memory = 0;
    self->sound = 0;
    self->input = 0;
    self->renderer = 0;
    self->message = m_EmptyData__Q25x_std6string;
    self->delta = lbl_802593A0;
    self->state = 0;
    __as__Q25x_std6stringFPCc(root, lbl_80259344);
    self->time = lbl_802593A0;
    GameLayout::Timer timer = {0, 0};
    self->timer = timer;
    self->scale = lbl_802593A0;
    self->paused = 0;
    self->current = 0;
    if (self->resource) fn_80046C28(self->resource, 3);
    self->resource = (void*)zero;
    self->rate = lbl_802593A0;
    self->headless = zero;
    self->farPlane = lbl_802593A4;
    self->color[0] = 255;
    self->color[1] = 255;
    self->color[2] = 255;
    self->color[3] = 255;
    self->nearPlane = lbl_802593A8;
    self->flags = 0x05035000;
    void* host = fn_80044B68(__nw__FUi(20));
    if (self->host) fn_80044BD0(self->host, 3);
    self->host = (char*)host;
    void* input = fn_80044778(__nw__FUi(28));
    __builtin_delete(self->input);
    self->input = input;
    __as__Q25x_std6stringFPCc(titleSlot, title);
    void* language = fn_80082FCC(__nw__FUi(16));
    if (self->language) fn_80083020(self->language, 3);
    self->language = language;
    void* fonts = platform_fonts_ctor(__nw__FUi(16));
    if (self->fonts) fn_801245C4(self->fonts, 3);
    self->fonts = fonts;
    void* system = fn_800AD8E8(__nw__FUi(20));
    if (self->system) fn_800AD92C(self->system, 3);
    self->system = system;
    void* files = platform_tree_files_ctor(__nw__FUi(112));
    if (self->files) fn_80044EA0(self->files, 3);
    self->files = files;
    void* memory = fn_80085504(__nw__FUi(300));
    if (self->memory) fn_800855B4(self->memory, 3);
    self->memory = memory;
    void* sound = fn_8007EABC(__nw__FUi(12));
    if (self->sound) fn_8007EB28(self->sound, 3);
    self->sound = sound;
    self->enabled = zero;
    self->locale = ((HostLayout*)self->host)->locale;
    void* renderer = fn_800DCAC4(__nw__FUi(28), 0);
    if (self->renderer) fn_800DCB2C(self->renderer, 3);
    self->renderer = renderer;
    void* values = platform_actor_values_ctor(__nw__FUi(32));
    if (*valuesSlot) fn_801266F0(*valuesSlot, 3);
    *valuesSlot = values;
    self->counters.a = 0;
    self->counters.b = 0;
    self->counters.c = 0;
    reserve__Q25x_std6stringFUi(&self->filename, 500);
    fn_8022240C(self->active, 10);
    fn_8022240C(self->pending, 10);
    fn_80222530(self->names, 10);
    fn_80222684(self->listeners, 10);
    reserve__Q25x_std6stringFUi(&self->message, 100);
    return self;
}
}

extern "C" {
// 0x800401C4 (636 bytes): fn_800401C4
inline void disposeString(char** str) {
    if (*str != m_EmptyData__Q25x_std6string) Delete__Q25x_std6stringFv(str);
}
inline void disposeCreationInfo(char* info) {
    disposeString(&((char**)info)[10]);
    disposeString((char**)info);
}
void fn_800401C4(char* self, int flags) {
    ((GameLayout*)self)->vtable = lbl_802A8190;
    fn_80043418((RecoveryGameLevels*)self);
    fn_800415B8((RecoveryGameLevels*)self);
    RecoveryGamePending* game = (RecoveryGamePending*)self;
    while (game->levels()->end > game->levels()->begin) {
        char* level = game->levels()->end[-1];
        fn_0x802229A8(game->levels());
        fn_80043048(self, level, 0, 0, 0);
    }
    fn_8007EB88(((GameLayout*)self)->sound);
    char* empty = m_EmptyData__Q25x_std6string;
    ((GameLayout*)self)->files = 0;
    char** str = &((GameLayout*)self)->message;
    if (*str != empty) Delete__Q25x_std6stringFv(str);
    if (((GameLayout*)self)->renderer) fn_800DCB2C(((GameLayout*)self)->renderer, 3);
    __builtin_delete(((GameLayout*)self)->input);
    if (((GameLayout*)self)->sound) fn_8007EB28(((GameLayout*)self)->sound, 3);
    if (((GameLayout*)self)->memory) fn_800855B4(((GameLayout*)self)->memory, 3);
    if (((GameLayout*)self)->files) fn_80044EA0(((GameLayout*)self)->files, 3);
    if (((GameLayout*)self)->language) fn_80083020(((GameLayout*)self)->language, 3);
    if (((GameLayout*)self)->resource) fn_80046C28(((GameLayout*)self)->resource, 3);
    if (((GameLayout*)self)->fonts) fn_801245C4(((GameLayout*)self)->fonts, 3);
    if (((GameLayout*)self)->values) fn_801266F0(((GameLayout*)self)->values, 3);
    char* manager = ((GameLayout*)self)->config;
    if (manager) {
        struct Slot { short offset, pad; void (*call)(void*, int); };
        Slot* table = (Slot*)((GameConfigLayout*)manager)->vtable;
        table[1].call(manager + table[1].offset, 3);
    }
    if (((GameLayout*)self)->host) fn_80044BD0(((GameLayout*)self)->host, 3);
    fn_80222928(self + 116, 2);
    fn_80222894(self + 100, 2);
    disposeString(&((GameLayout*)self)->title);
    disposeString(&((GameLayout*)self)->filename);
    disposeCreationInfo(self + 44);
    disposeString(&((GameLayout*)self)->root);
    fn_80222208(self + 24, 2);
    fn_80222208(self + 8, 2);
    if (((GameLayout*)self)->system) fn_800AD92C(((GameLayout*)self)->system, 3);
    if (flags & 1) __builtin_delete(self);
}
}

extern "C" {
// 0x80040440 (412 bytes): fn_80040440
void* fn_80042B44(RecoveryGamePending*, const char*);
char* FindLevelByFileName__5CGameCFPCc(RecoveryGameLevels*, const char*);
void fn_800525D0(void*, int);
void Load__6CLevelFPCc(void*, const char*);
inline void notifyLevelActor(char* actor) {
    if (actor) {
        struct Slot { short offset, pad; void (*call)(void*, int, int, void*); };
        Slot* table = (Slot*)((ActorLayout*)actor)->vtable;
        int event = 64;
        table[13].call(actor + table[13].offset, 28, 0, &event);
    }
}
inline void sendStandby(char* level) {
    platform_level_standby(level, 1);
    int event = 128;
    fn_80051D20(level, 28, 0, &event);
}
char* fn_80040440(char* self, const char* name, int, int callbacks, char* actor, int flags) {
    char* level = (char*)fn_80042B44((RecoveryGamePending*)self, name);
    if (!level) {
        level = FindLevelByFileName__5CGameCFPCc((RecoveryGameLevels*)self, name);
        if (level) {
            sendStandby(level);
            notifyLevelActor(actor);
        }
    }
    if (!level) {
        struct Factory { short offset, pad; char* (*create)(void*, const char*); };
        struct Slot { short offset, pad; void (*call)(void*); };
        Factory* factory = (Factory*)((GameLayout*)self)->vtable;
        level = factory[20].create(self + factory[20].offset, name);
        fn_800525D0(level, flags);
        if (!((GameConfigLayout*)((GameLayout*)self)->config)->mode) {
            if (callbacks) {
                Slot* table = (Slot*)((GameLayout*)self)->vtable;
                table[9].call(self + table[9].offset);
            }
            Load__6CLevelFPCc(level, name);
            fn_802229B8(self + 24, &level);
            if (callbacks) {
                Slot* table = (Slot*)((GameLayout*)self)->vtable;
                table[12].call(self + table[12].offset);
            }
            notifyLevelActor(actor);
        }
    }
    return level;
}
}

extern "C" {
// 0x800405DC (348 bytes): fn_800405DC
int x_stricmp__FPCcT0(const char*, const char*);
inline void tryStandby(char* level) {
    if (!level[849] && !level[850]) sendStandby(level);
}
struct ReverseLevel {
    char** cursor;
    ReverseLevel() : cursor(0) {}
    ReverseLevel(char** end) : cursor(end) {}
    bool operator!=(const ReverseLevel& rhs) const { return cursor != rhs.cursor; }
    char* operator*() const { return cursor[-1]; }
    void operator++() { --cursor; }
};
struct StandbyEvent { int code; ~StandbyEvent() {} };
int fn_800405DC(RecoveryGameLevels* self, const char* name) {
    StandbyEvent event;
    int found = 0;
    if (!name) {
        ReverseLevel it;
        // Keep the initial null cursor store separate from the end assignment.
        ((volatile ReverseLevel&)it).cursor = self->levels()->end;
        while (!found && it != ReverseLevel(self->levels()->begin)) {
            char* level = *it;
            if (!level[849]) {
                if (!level[850]) {
                    platform_level_standby(level, 1);
                    event.code = 128;
                    fn_80051D20(level, 28, 0, &event);
                }
                found = 1;
            }
            ++it;
        }
    } else {
        char** it = self->levels()->begin;
        while (!found && it != self->levels()->end) {
            char* level = *it;
            if (!x_stricmp__FPCcT0(((LevelLayout*)level)->filename, name)) {
                tryStandby(level);
                found = 1;
            }
            ++it;
        }
    }
    return found;
}
}

extern "C" {
// 0x80040738 (312 bytes): fn_80040738
int fn_800442D8(char*);
extern const char lbl_802593AC[];
void LogWarning__5CGameFPCce(void*, ...);
inline unsigned* initLevelInfo(unsigned* info, unsigned* second) {
    unsigned empty = (unsigned)m_EmptyData__Q25x_std6string;
    info[0] = empty;
    *second = empty;
    info[1] = 1;
    info[2] = 1;
    info[3] = 0;
    info[4] = 0;
    info[6] = 0;
    info[7] = 0;
    info[8] = 1;
    info[9] = 0;
    info[5] = 0;
    info[11] = 0;
    return info;
}
inline void copyLevelOptions(volatile unsigned* dest, const volatile unsigned* info) {
    dest[1] = info[1];
    dest[2] = info[2];
    dest[3] = info[3];
    dest[4] = info[4];
    dest[5] = info[5];
    dest[6] = info[6];
    dest[7] = info[7];
    dest[8] = info[8];
    dest[9] = info[9];
}
inline void assignLevelInfo(char* self, const volatile unsigned* info) {
    unsigned* dest = ((GameLayout*)self)->creation;
    *(x_std::string*)dest = *(const x_std::string*)info;
    copyLevelOptions(dest, info);
    *(x_std::string*)(dest + 10) = *(const x_std::string*)(info + 10);
    ((volatile unsigned*)dest)[11] = info[11];
}
inline void queueLevel(char* self, const volatile unsigned* info) {
    if (fn_800442D8(self))
        LogWarning__5CGameFPCce(self, lbl_802593AC, *(char**)info, (char*)((GameLayout*)self)->creation[0]);
    assignLevelInfo(self, info);
}
inline void clearLevelInfo(unsigned* info, unsigned* second) {
    if (*(volatile unsigned*)second != (unsigned)m_EmptyData__Q25x_std6string)
        Delete__Q25x_std6stringFv(second);
    if (info[0] != (unsigned)m_EmptyData__Q25x_std6string)
        Delete__Q25x_std6stringFv(info);
}
void ChangeToDataFileName__5CGameCFRQ25x_std6string(void*, char**);
void fn_80040738(char* self, const char* file, int a, int b) {
    unsigned info[12];
    initLevelInfo(info, info + 10);
    assignLevelInfo(self, info);
    clearLevelInfo(info, info + 10);
    char** name = (char**)((GameLayout*)self)->creation;
    __as__Q25x_std6stringFPCc(name, file);
    ((GameLayout*)self)->creation[4] = a;
    ((GameLayout*)self)->creation[3] = b;
    ChangeToDataFileName__5CGameCFRQ25x_std6string(self, name);
}
}

inline x_std::string::~string() {
    if (name != m_EmptyData__Q25x_std6string)
        Delete__Q25x_std6stringFv(this);
}

extern "C" {
// 0x80040870 (1012 bytes): fn_80040870
void fn_80043114(void*);
int x_TotalAllocatedBlocks__Fv();
void fn_8005263C(void*, int);
char** fn_80222ABC(char**, char**, char**);
void platform_level_set_rendered(void*, int);
void platform_level_moved(void*, int);
void platform_level_portal(void*, int);
void platform_level_reload(void*, int);
void SetUpdated__6CLevelFi(void*, int);
inline char* findPending(RecoveryGamePending* self, const char* name) {
    for (unsigned i = 0; i < (unsigned)self->levels()->size(); ++i) {
        char* level = self->levels()->at(i);
        if (!x_strcmp__FPCcT0(((LevelLayout*)level)->filename, name))
            return self->levels()->at(i);
    }
    return 0;
}
inline char* removePending(RecoveryGamePending* self, const char* name) {
    char* found = 0;
    char** it = self->levels()->begin;
    while (!found && it < self->levels()->end) {
        char* level = *it;
        if (!x_strcmp__FPCcT0(((LevelLayout*)level)->filename, name)) {
            it = fn_80222A28(self->levels(), it);
            found = level;
        } else ++it;
    }
    return found;
}
inline x_std::string makePath(const unsigned* info) { return x_std::string(*(const x_std::string*)info); }
char* fn_80040870(char* self, const unsigned* info) {
    struct Slot { short offset, pad; void (*call)(void*); };
    struct Factory { short offset, pad; char* (*call)(void*, const char*); };
    struct Ready { short offset, pad; void (*call)(void*, void*, int); };
    RecoveryGameLevels* game = (RecoveryGameLevels*)self;
    RecoveryGamePending* pending = (RecoveryGamePending*)self;
    fn_80043114(self);
    x_std::string copy = makePath(info);
    ChangeToDataFileName__5CGameCFRQ25x_std6string(self, &copy.name);
    char* level = findPending(pending, copy.name);
    int created = 0;
    int push = 1;
    if (!level) {
        level = FindLevelByFileName__5CGameCFPCc(game, copy.name);
        if (!level) {
            int blocks = x_TotalAllocatedBlocks__Fv();
            Factory* factory = (Factory*)((GameLayout*)self)->vtable;
            level = factory[20].call(self + factory[20].offset, copy.name);
            fn_8005263C(level, blocks);
            fn_800525D0(level, info[11]);
            created = 1;
        } else {
            RecoveryLevelArray* active = game->levels();
            push = 0;
            char** it = fn_80222ABC(active->begin, active->end, &level);
            if (it != active->end) {
                fn_80222A28(active, it);
                fn_802229B8(active, &level);
                if (info[9]) platform_level_set_rendered(level, 1);
            }
        }
    } else {
        removePending(pending, copy.name);
        platform_level_moved(level, 1);
        if (info[9]) platform_level_set_rendered(level, 1);
    }
    __as__Q25x_std6stringFPCc(level + 168, (const char*)info[10]);
    if (push) ((CGame*)self)->PushLevel(level, info[4], info[3]);
    platform_level_portal(level, info[5]);
    platform_level_reload(level, info[1]);
    SetUpdated__6CLevelFi(level, info[2]);
    if (info[6]) {
        RecoveryLevelArray* v = game->levels();
        if (v->end[-1] == level && (unsigned)v->size() > 1) {
            int n = v->size();
            char** previous = v->slot(n - 2);
            char** last = v->slot(n - 1);
            char* temp = *last;
            *last = *previous;
            *previous = temp;
        }
    } else if (info[7]) {
        RecoveryLevelArray* v = game->levels();
        if (v->end[-1] == level) {
            char* last = v->end[-1];
            char** first = v->begin;
            v->end[-1] = *first;
            *first = last;
        }
    }
    if (created && level) {
        if (info[8]) {
            Slot* table = (Slot*)((GameLayout*)self)->vtable;
            table[9].call(self + table[9].offset);
            table = (Slot*)((GameLayout*)self)->vtable;
            table[10].call(self + table[10].offset);
        }
        if (((GameConfigLayout*)((GameLayout*)self)->config)->mode) {
            ((CActor*)self)->HandleSpawnedParticle(level);
        } else {
            Load__6CLevelFPCc(level, copy.name);
            Slot* table = (Slot*)((GameLayout*)self)->vtable;
            table[12].call(self + table[12].offset);
        }
    }
    if (!((GameConfigLayout*)((GameLayout*)self)->config)->mode) {
        Ready* table = (Ready*)((GameLayout*)self)->vtable;
        table[35].call(self + table[35].offset, level, !self[225]);
        self[225] = 1;
    }
    return level;
}
}

extern "C" {
// 0x80040C64 (1656 bytes): fn_80040C64
inline void copyPendingName(void* src, void* dst) {
    __as__Q25x_std6stringFRCQ25x_std6string(dst, src);
}

// Layout shared with the text group and collision octree readers.
struct GameFileParser {
    struct Method {
        short offset, pad;
        int (*call)(void*, const char*);
        int invoke(char* object, const char* keyword) const {
            return call(object + offset, keyword);
        }
    };
    Method* table;
    char state[2192];
    int* file;
    int tokenType;
    char value[1040];
    int line;
    char reserved[4];
    char key[2060];

    int* source() { return file; }
    int isKey(const char* keyword) {
        return table[11].invoke((char*)this, keyword);
    }
    int sameLine() const { return *file == line; }
    int open() const { return file != 0; }
    int finished() const { return !open() || tokenType == 5; }
};
void __ct__20CPlainTextFileParserFPCc(GameFileParser*, const char*);
void __dt__20CPlainTextFileParserFv(GameFileParser*, int);

void GetNext__20CPlainTextFileParserFv(GameFileParser*);
int Load__20CPlainTextFileParserFPCc(GameFileParser*, const char*, int);
int fn_800B7180(GameFileParser*);
const char* platform_text_filename(void*);
void Add__19CIndexedStringGroupFPCcUi(void*, const char*, unsigned);
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
void __apl__Q25x_std6stringFPCc(void*, const char*);
void insert__Q25x_std6stringFUiRCQ25x_std6stringUiUi(void*, unsigned, const void*, unsigned, unsigned);
void fn_800431C4(char*, const char*);
char* DataFileName__5CGameCFPCc(void*, const char*);
void ReportSeriousError__5CGameFPCce(void*, ...);
extern char lbl_80309C16[], lbl_80309C00[];
extern const char lbl_802593E8[], lbl_80259400[], lbl_80259408[], lbl_8025940C[], lbl_80259444[];
extern const char lbl_80259470[], lbl_8025947C[], lbl_80259480[], lbl_8025949C[], lbl_802594A4[];
extern const char lbl_802594B8[], lbl_80259500[], lbl_80259534[];
inline int driveLetter(int c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}
struct GameFileName { char* text; ~GameFileName() { disposeString(&text); } };
int fn_80040C64(void* object, const char* filename) {
    struct StartLevel { short offset, pad; const char* (*call)(void*); };
    GameLayout* game = (GameLayout*)object;
    char* self = (char*)object;
    GameFileParser parser;
    __ct__20CPlainTextFileParserFPCc(&parser, filename);
    int success;
    {
        int error = 0;
        GameFileName current;
        __ct__Q25x_std6stringFPCc(&current, filename);
        // The initial level and the three directives use the same local storage.
        union FileArgument {
            unsigned info[12];
            struct { char* directory; unsigned reserved; char* redirected; } redirect;
            char* path;
            char* name;
        } work;
        StartLevel* table = (StartLevel*)game->vtable;
        const char* initial = table[16].call(self + table[16].offset);
        int useFile = initial == 0;
        if (initial) {
            Add__19CIndexedStringGroupFPCcUi(game->system, initial, 0);
            initLevelInfo(work.info, work.info + 10);
            __as__Q25x_std6stringFPCc(work.info, initial);
            work.info[8] = 1;
            if (fn_800442D8(self))
                LogWarning__5CGameFPCce(self, lbl_802593AC, *(char**)work.info, (char*)((GameLayout*)self)->creation[0]);
            unsigned* dest = ((GameLayout*)self)->creation;
            __as__Q25x_std6stringFRCQ25x_std6string((void*)dest, work.info);
            ((volatile unsigned*)dest)[1] = ((volatile unsigned*)work.info)[1];
            ((volatile unsigned*)dest)[2] = ((volatile unsigned*)work.info)[2];
            ((volatile unsigned*)dest)[3] = ((volatile unsigned*)work.info)[3];
            ((volatile unsigned*)dest)[4] = ((volatile unsigned*)work.info)[4];
            ((volatile unsigned*)dest)[5] = ((volatile unsigned*)work.info)[5];
            ((volatile unsigned*)dest)[6] = ((volatile unsigned*)work.info)[6];
            ((volatile unsigned*)dest)[7] = ((volatile unsigned*)work.info)[7];
            ((volatile unsigned*)dest)[8] = ((volatile unsigned*)work.info)[8];
            ((volatile unsigned*)dest)[9] = ((volatile unsigned*)work.info)[9];
            copyPendingName(work.info + 10, &dest[10]);
            ((volatile unsigned*)dest)[11] = ((volatile unsigned*)work.info)[11];
            clearLevelInfo(work.info, work.info + 10);
        }
        if (parser.open()) {
            Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_802593E8, current.text);
            GetNext__20CPlainTextFileParserFv(&parser);
            while (!parser.finished() && !error) {
                if (parser.isKey(lbl_80259400 /* GoTo */)) {
                    work.redirect.directory = m_EmptyData__Q25x_std6string;
                    const char* path = parser.value;
                    if (*path == '\\' || (driveLetter(*path) && path[1] == ':'))
                        __as__Q25x_std6stringFPCc(&work.redirect.directory, path);
                    else
                        __as__Q25x_std6stringFPCc(&work.redirect.directory, DataFileName__5CGameCFPCc(self, path));
                    work.redirect.redirected = m_EmptyData__Q25x_std6string;
                    __as__Q25x_std6stringFRCQ25x_std6string(&work.redirect.redirected, &work.redirect.directory);
                    if (((StringHeader*)work.redirect.redirected)[-1].length)
                        __apl__Q25x_std6stringFPCc(&work.redirect.redirected, lbl_80259408);
                    *(x_std::string*)&work.redirect.redirected += *(const x_std::string*)&current;
                    fn_800431C4(self, work.redirect.directory);
                    if (!Load__20CPlainTextFileParserFPCc(&parser, work.redirect.redirected, 0))
                        Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_8025940C, work.redirect.redirected);
                    else {
                        Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_80259444, work.redirect.directory);
                        __as__Q25x_std6stringFRCQ25x_std6string(&current, &work.redirect.redirected);
                    }
                    GetNext__20CPlainTextFileParserFv(&parser);
                    disposeString(&work.redirect.redirected);
                    disposeString(&work.redirect.directory);
                } else if (parser.isKey(lbl_80259470 /* DataPath */)) {
                    __ct__Q25x_std6stringFPCc(&work.path, parser.value);
                    if (!driveLetter(*work.path) || work.path[1] != ':') {
                        unsigned split = find_last_of__Q25x_std6stringCFPCcUi(&current, lbl_8025947C, npos__Q25x_std6string);
                        if (split != npos__Q25x_std6string)
                            insert__Q25x_std6stringFUiRCQ25x_std6stringUiUi(&work.path, 0, &current, 0, split + 1);
                    }
                    fn_800431C4(self, work.path);
                    Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_80259480, game->root);
                    GetNext__20CPlainTextFileParserFv(&parser);
                    disposeString(&work.path);
                } else if (parser.isKey(lbl_8025949C /* Level */) && parser.sameLine()) {
                    if (useFile) {
                        Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_802594A4, parser.value);
                        void* levels = game->system;
                        new (&work.name) x_std::string(((CGame*)game)->MakeDataFileName(parser.value));
                        Add__19CIndexedStringGroupFPCcUi(levels, work.name, 0);
                        disposeString(&work.name);
                    }
                    GetNext__20CPlainTextFileParserFv(&parser);
                } else if (parser.isKey(lbl_8025949C /* Level */)) {
                    ReportSeriousError__5CGameFPCce(self, lbl_802594B8);
                    error = 1;
                } else {
                    Print__7CDebugIFiPCce(lbl_80309C00, 0, lbl_80259500, parser.key,
                        fn_800B7180(&parser) ? platform_text_filename(parser.source()) : lbl_80259344);
                    error = 1;
                    GetNext__20CPlainTextFileParserFv(&parser);
                }
            }
        } else {
            ReportSeriousError__5CGameFPCce(self, lbl_80259534, current.text);
            error = 1;
        }
        success = !error;
    }
    __dt__20CPlainTextFileParserFv(&parser, 2);
    return success;
}
}

extern "C" {
// 0x800412DC (496 bytes): fn_800412DC
char* fn_80044A4C(void*);
void fn_80126744(void*, int, int);
void fn_800ADB08(void*);
void fn_80074D74(void*);
void fn_80124484(void*, const char*);
void fn_80043AF0(char*);
void fn_80082CC0(void*, const char*);
void fn_80045844(void*, const char*, int, int, int);
void fn_8007EC58(void*, const char*);
void fn_8007EBA8(void*, const char*);
void fn_8007EC34(void*, const char*);
void platform_memory_unit_initialize(void*, const char*);
char* DataFileName__5CGameCFPCc(void*, const char*);
extern int lbl_8030A970;
extern const char lbl_8025957C[], lbl_80259598[], lbl_802595B4[];
extern const char lbl_802595CC[], lbl_802595E4[], lbl_802595FC[];
void fn_800412DC(char* self, char* config) {
    if (!config) config = fn_80044A4C(__nw__FUi(112));
    char* old = ((GameLayout*)self)->config;
    if (old) {
        struct Slot { short offset, pad; void (*call)(void*, int); };
        Slot* table = (Slot*)((GameConfigLayout*)old)->vtable;
        table[1].call(old + table[1].offset, 3);
    }
    ((GameLayout*)self)->config = config;
    fn_80126744(((GameLayout*)self)->values, ((GameConfigLayout*)config)->width, ((GameConfigLayout*)config)->height);
    fn_800ADB08(((GameLayout*)self)->system);
    RecoveryGameLevels* game = (RecoveryGameLevels*)self;
    while (game->levels()->end > game->levels()->begin) ((CGame*)self)->PopLevel();
    struct Slot { short offset, pad; void (*call)(void*); };
    Slot* table = (Slot*)((GameLayout*)self)->vtable;
    table[13].call(self + table[13].offset);
    if (!self[226]) {
        fn_80074D74(_g_pMaterialManager);
        fn_80124484(((GameLayout*)self)->fonts, lbl_8025957C);
    }
    fn_80043AF0(self);
    fn_80082CC0(((GameLayout*)self)->language, lbl_80259598);
    fn_8008317C(((GameLayout*)self)->language);
    if (!self[226]) {
        if (!lbl_8030A970) {
            fn_80045844(((GameLayout*)self)->files, DataFileName__5CGameCFPCc(self, lbl_802595B4), 0, 0, 0);
            fn_8007EC58(((GameLayout*)self)->sound, DataFileName__5CGameCFPCc(self, lbl_802595CC));
            fn_8007EBA8(((GameLayout*)self)->sound, DataFileName__5CGameCFPCc(self, lbl_802595E4));
            fn_8007EC34(((GameLayout*)self)->sound, DataFileName__5CGameCFPCc(self, lbl_802595B4));
        }
        platform_memory_unit_initialize(((GameLayout*)self)->memory, DataFileName__5CGameCFPCc(self, lbl_802595FC));
    }
    if (((GameConfigLayout*)((GameLayout*)self)->config)->mode) ((CPortalManager*)self)->Initialize();
}
}

extern "C" {
// 0x800414CC (236 bytes): fn_800414CC
void fn_80050484(void*);
int FollowBehavior__13CJinxedCameraCFv(void*);
void platform_level_set_rendered(void*, int);
void fn_800414CC(RecoveryGameLevels* self) {
    char** it = self->levels()->begin;
    while (it != self->levels()->end) {
        char* level = *it;
        if (level[850]) {
            platform_level_standby(level, 0);
            it = fn_80222A28(self->levels(), it);
            fn_802229B8(((RecoveryGamePending*)self)->levels(), &level);
            fn_80050484(level);
            if ((FollowBehavior__13CJinxedCameraCFv(level) & 2) &&
                !level[849] && !(((LevelLayout*)level)->flags & 2048)) {
                platform_level_set_rendered(level, 0);
                struct Slot { short offset, pad; void (*call)(void*, int); };
                Slot* table = (Slot*)((LevelLayout*)level)->vtable;
                table[1].call(level + table[1].offset, 0);
            }
        } else {
            ++it;
        }
    }
}
}

extern "C" {
// 0x800415B8 (264 bytes): fn_800415B8
void fn_800415B8(RecoveryGameLevels* self) {
    for (int i = self->levels()->size() - 1; i >= 0; --i) {
        char** it = self->levels()->begin + i;
        char* level = *it;
        if (level[849]) {
            fn_80222A28(self->levels(), it);
            fn_80043048(self, level, 1, 1, 1);
            GameLayout::Timer empty = {0, 0};
            ((GameLayout*)self)->timer = empty;
        }
    }
    RecoveryGamePending* game = (RecoveryGamePending*)self;
    for (int i = game->levels()->size() - 1; i >= 0; --i) {
        char** it = game->levels()->begin + i;
        char* level = *it;
        if (level[849]) {
            fn_80222A28(game->levels(), it);
            fn_80043048(self, level, 1, 1, 0);
        }
    }
}
}

extern "C" {
// 0x800416C0 (312 bytes): fn_800416C0
void ENG_BeginRenderMode();
void fn_800DCCFC(void*, void*);
void fn_800DCC58(void*);
void fn_80043114(void*);
void fn_80072A70(void*, int);
void fn_8007ED84(void*);
inline void releaseLevel(void* game, void* object, int materials, int flush, int sound) {
    char* self = (char*)game;
    char* level = (char*)object;
    ENG_BeginRenderMode();
    fn_800DCCFC(((GameLayout*)self)->renderer, level);
    if (level) {
        struct Slot { short offset, pad; void (*call)(void*, int); };
        Slot* table = (Slot*)((LevelLayout*)level)->vtable;
        table[2].call(level + table[2].offset, 3);
    }
    fn_800DCC58(((GameLayout*)self)->renderer);
    fn_80043114(self);
    if (materials) fn_80072A70(_g_pMaterialManager, 2);
    if (flush) {
        struct Slot { short offset, pad; void (*call)(void*); };
        char* manager = lbl_802A629C;
        Slot* table = (Slot*)((AudioLayout*)manager)->vtable;
        Slot* method = table + 7;
        method->call(manager + method->offset);
    }
    if (sound) fn_8007ED84(((GameLayout*)self)->sound);
}
void fn_80051134(void*);
int fn_80051F54(void*);
void fn_800416C0(RecoveryGameLevels* self) {
    for (int i = self->levels()->size() - 1; i >= 0; --i) {
        char* level = self->levels()->at(i);
        fn_80051134(level);
        if (fn_80051F54(level)) {
            int state = ((LevelLayout*)level)->state;
            int ready = 0;
            if (!state) ready = 1;
            else if (state == 11) ready = 1;
            if (ready) {
                fn_80222A28(self->levels(), self->levels()->begin + i);
                releaseLevel(self, level, 1, 1, 0);
                GameLayout::Timer empty = {0, 0};
                ((GameLayout*)self)->timer = empty;
            }
        }
    }
}
}

extern "C" {
// 0x800417F8 (952 bytes): fn_800417F8
extern int lbl_8030A9B4;
extern char lbl_8031FB30[], lbl_803038D8[];
extern const float lbl_80259634;
char* Player__6CLevelCFi(char*, int);
int fn_800D2424(void*);
int* fn_800D5F8C(void*);
struct GameListeners;
void fn_80041DD4(GameListeners*);
void Tick__13CSoundManagerFv(void*);
void fn_80044618(void*, float);
int fn_801387C0();
void fn_800AD6BC(void*, int);
void fn_800846D0(void*);
void fn_80050F80(void*);
void fn_800DCC54(void*);
void fn_800441E8(void*);
inline char* currentLevel(RecoveryLevelArray* list) {
    int empty = list->end <= list->begin;
    return !empty ? list->end[-1] : 0;
}
inline int playerActive(char* player) {
    return ((ActorLayout*)player)->active && fn_800D2424(player);
}
inline int inputPressed(int* input) {
    struct Device { char pad[32]; int flags; char rest[48]; };
    int pressed = 1;
    Device* devices = (Device*)lbl_8031FB30;
    int* flags = &devices->flags;
    if (!(flags[input[1]*21] & 8)) pressed = 0;
    return pressed;
}
void __ct__Q25x_std6stringFRCQ25x_std6string(void*, const void*);
void fn_800417F8(char* self, float delta) {
    struct Slot { short offset, pad; void (*call)(void*); };
    struct Action { short offset, pad; void (*call)(void*, int); };
    struct Update { short offset, pad; void (*call)(void*, float); };
    RecoveryGameLevels* game = (RecoveryGameLevels*)self;
    if (lbl_8030A9B4 && currentLevel(game->levels()) && Player__6CLevelCFi(currentLevel(game->levels()), 0)
        && playerActive(Player__6CLevelCFi(currentLevel(game->levels()), 0))
        && inputPressed(fn_800D5F8C(Player__6CLevelCFi(currentLevel(game->levels()), 0)))) {
        Action* table = (Action*)((GameLayout*)self)->vtable;
        table[51].call(self + table[51].offset, 0);
    }
    fn_800416C0(game);
    fn_800415B8(game);
    fn_800414CC(game);
    fn_80041DD4((GameListeners*)self);
    int tick = 1;
    if (self[224] && !((GameConfigLayout*)((GameLayout*)self)->config)->mode) {
        Slot* table = (Slot*)((GameLayout*)self)->vtable;
        table[10].call(self + table[10].offset);
        tick = 1;
    }
    if (tick) {
        // A single pass keeps delta in f31 across the manager calls.
        do {
            ((GameLayout*)self)->elapsed += delta;
            Tick__13CSoundManagerFv(((GameLayout*)self)->sound);
            fn_80044618(((GameLayout*)self)->input, delta);
        } while (false);
        if (fn_800442D8(self)) {
            fn_800AD6BC(lbl_803038D8, fn_801387C0());
            unsigned data[12];
            float frameSpace[4]; // Preserve the 112-byte frame.
            (void)frameSpace;
            unsigned* copy = data;
            const volatile unsigned* pending = ((GameLayout*)self)->creation;
            new(data) x_std::string(*(x_std::string*)(self + 44));
            copyLevelOptions(copy, pending);
            __ct__Q25x_std6stringFRCQ25x_std6string(data + 10, self + 84);
            copy[11] = pending[11];
            __as__Q25x_std6stringFPCc(self + 44, lbl_80259344);
            fn_80040870(self, data);
            if (data[10] != (unsigned)m_EmptyData__Q25x_std6string)
                Delete__Q25x_std6stringFv(data + 10);
            if (data[0] != (unsigned)m_EmptyData__Q25x_std6string)
                Delete__Q25x_std6stringFv(data);
        }
        fn_800846D0(((GameLayout*)self)->memory);
        int allow = 1;
        for (int i = game->levels()->size() - 1; i >= 0; --i) {
            char* level = game->levels()->at(i);
            int run = !level[850] && allow && level[844];
            if (run) {
                ((GameLayout*)self)->levelTime = ((LevelLayout*)level)->time + delta;
                Update* table = (Update*)((LevelLayout*)level)->vtable;
                table[6].call(level + table[6].offset, delta);
                ((GameLayout*)self)->levelTime = lbl_80259634;
            } else fn_80050F80(level);
            allow = allow && level[846];
        }
        ++((GameLayout*)self)->state;
    }
    fn_800DCC54(((GameLayout*)self)->renderer);
    fn_800441E8(self);
}
}

extern "C" {
// 0x80041BB0 (548 bytes): fn_80041BB0
long long fn_8013ACB8();
extern double g_sOneOverTimerTicksPerSecond;
extern const float lbl_8025965C;
extern void* lbl_802A4B48;
extern const char lbl_80259638[];
extern void (*lbl_802A6758)();
const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float*, const float*);
void fn_80074E70(void*);
void VRAM_NewVramChain(void*, float);
void fn_80084444(void*);
int fn_80044104(void**);
char* fn_80044120(void**, int);
void ReportSeriousError__5CGameFPCce(void*, ...);
void fn_80052464(void*);
void fn_80041BB0(char* self) {
    struct Frame { char pad[132]; float delta; char gap[32]; long long last; };
    Frame* frame = (Frame*)self;
    struct Tick { short offset, pad; float (*call)(void*, float); };
    struct Change { short offset, pad; void (*call)(void*, int, int); };
    int previous = *(int*)((GameLayout*)self)->input;
    long long now = fn_8013ACB8();
    long long elapsed = frame->last ? now - frame->last : 0;
    float seconds = elapsed * g_sOneOverTimerTicksPerSecond;
    float minimum = lbl_8025965C;
    *(volatile float*)&frame->delta = seconds;
    float speed = lbl_8030A8B4;
    frame->last = now;
    frame->delta = seconds * speed;
    frame->delta = *max__H1Zf_5x_stdRCX01T1_RCX01(&frame->delta, &minimum);
    Tick* table = (Tick*)((GameLayout*)self)->vtable;
    frame->delta = table[38].call(self + table[38].offset, frame->delta);
    fn_80074E70(_g_pMaterialManager);
    VRAM_NewVramChain(self, frame->delta);
    table = (Tick*)((GameLayout*)self)->vtable;
    table[3].call(self + table[3].offset, frame->delta);
    ((CGame*)self)->UpdateFakeJoystickInputs();
    int current = *(int*)((GameLayout*)self)->input;
    if (previous != current) {
        Change* changes = (Change*)((GameLayout*)self)->vtable;
        changes[36].call(self + changes[36].offset, previous, current);
    }
    if (lbl_802A4B48) fn_80084444(lbl_802A4B48);
    if (!((RecoveryGameLevels*)self)->levels()->size() && !fn_800442D8(self)) {
        if (fn_80044104((void**)self) <= 0)
            ReportSeriousError__5CGameFPCce(self, lbl_80259638);
        else fn_80040738(self, fn_80044120((void**)self, 0), 0, 0);
    }
    RecoveryGamePending* pending = (RecoveryGamePending*)self;
    for (unsigned i = 0; i < (unsigned)pending->levels()->size(); ++i)
        fn_80052464(pending->levels()->at(i));
    lbl_802A6758();
}
}

extern "C" {
// 0x80041DD4 (548 bytes): fn_80041DD4
struct LevelListener {
    void* links[2];
    void* actor;
    char* level;
};
struct LevelListeners {
    void* spare;
    LevelListener* begin;
    LevelListener* end;
};
struct GameListeners {
    char pad[116];
    LevelListeners listeners;
    LevelListeners* list() { return &listeners; }
};
int fn_800524F0(char*);
char* __rf__17safe_ptrCFv(void*);
LevelListener* fn_80222B18(LevelListeners*, LevelListener*);
inline void notifyListeners(GameListeners* self, char* level) {
    if (fn_800524F0(level)) {
        LevelListener* it = self->list()->begin;
        while (it != self->list()->end) {
            int remove;
            if (!it->actor) remove = 1;
            else {
                if (it->level == level) {
                    int event = 64;
                    char* actor = __rf__17safe_ptrCFv(it);
                    struct Slot { short offset, pad; void (*call)(void*, int, int, void*); };
                    Slot* table = (Slot*)((ActorLayout*)actor)->vtable;
                    table[13].call(actor + table[13].offset, 28, 0, &event);
                    remove = 1;
                } else remove = 0;
            }
            if (remove) it = fn_80222B18(self->list(), it);
            else ++it;
        }
    }
}
void fn_80041DD4(GameListeners* self) {
    RecoveryGamePending* pending = (RecoveryGamePending*)self;
    for (unsigned i = 0; i < (unsigned)pending->levels()->size(); ++i)
        notifyListeners(self, pending->levels()->at(i));
    RecoveryGameLevels* active = (RecoveryGameLevels*)self;
    for (unsigned i = 0; i < (unsigned)((RecoveryGameLevels*)self)->levels()->size(); ++i)
        notifyListeners(self, active->levels()->at(i));
}
}

extern "C" {
// 0x80041FF8 (344 bytes): fn_80041FF8
void fn_80041FF8(char* self, const char* name) {
    fn_80043418((RecoveryGameLevels*)self);
    unsigned info[12];
    initLevelInfo(info, info + 10);
    __as__Q25x_std6stringFPCc(info, ((GameLayout*)self)->filename);
    __as__Q25x_std6stringFPCc(info + 10, name);
    queueLevel(self, info);
    clearLevelInfo(info, info + 10);
}
}

extern "C" {
// 0x80042150 (396 bytes): fn_80042150
extern char* _g_pFogManager;
extern const float lbl_80259660, lbl_80259664;
void fn_800056FC(int, float);
void fn_800B18C0(void*, int);
void fn_80042150(char* self) {
    volatile float frameSpace[2]; // Preserve the render routine's stack frame.
    (void)frameSpace;
    struct Slot { short offset, pad; void (*call)(void*); };
    if (self[224]) {
        Slot* table = (Slot*)((GameLayout*)self)->vtable;
        table[11].call(self + table[11].offset);
    }
    RecoveryGameLevels* game = (RecoveryGameLevels*)self;
    int start = 0;
    int i = game->levels()->size() - 1;
    if (i >= 0) {
        do {
            char* level = game->levels()->at(i);
            start = i;
            --i;
            if (!level[847]) break;
        } while (i >= 0);
    }
    int first = 1;
    for (unsigned k = start; k < (unsigned)game->levels()->size(); ) {
        char* level = game->levels()->at(k);
        char* material = (char*)_g_pMaterialManager;
        *(char**)self = level;
        ((MaterialLayout*)material)->current = level;
        if (!first) fn_800056FC(0, lbl_80259660);
        ((GameLayout*)self)->levelTime = ((LevelLayout*)level)->time;
        if (level[845]) {
            Slot* table = (Slot*)((LevelLayout*)level)->vtable;
            table[9].call(level + table[9].offset);
            fn_800B18C0(level, 0);
        }
        ++k;
        *(char**)self = 0;
        ((GameLayout*)self)->levelTime = lbl_80259664;
        first = 0;
    }
    char* fog = _g_pFogManager;
    if (fog) {
        Slot* table = (Slot*)((FogLayout*)fog)->vtable;
        table[3].call(fog + table[3].offset);
    }
}
}

extern "C" {
// 0x800422DC (552 bytes): GetDataFileName__5CGameCFPCcPc
int x_memcmp__FPCvT0i(const void*, const void*, int);
int x_strncmp__FPCcT0i(const char*, const char*, int);
void* x_memcpy_pointer(void*, const void*, int);
char* x_strcpy__FPcPCc(char*, const char*);
inline int inPathRange(int c, int low, int high) {
    int inRange = 0;
    if (c >= low) inRange = c <= high;
    return inRange;
}
void GetDataFileName__5CGameCFPCcPc(void* self, const char* name, char* output) {
    const char* root = ((GameLayout*)self)->root;
    const char* path = name;
    int length = ((const StringHeader*)root)[-1].length;
    int prepend = 1;
    if (driveLetter(*path) && name[1] == ':') {
        if ((length > 2 && root[length-1] == '.' && root[length-2] == '\\' &&
             !x_memcmp__FPCvT0i(root, name, length - 2)) ||
            (length > 0 && !x_strncmp__FPCcT0i(root, name, length))) {
            prepend = 0;
        } else path += 2;
    }
    if (*path == '\\' || *path == '/') ++path;
    if (*path == '$') {
        ++path;
        while (*path == '\\' || *path == '/') ++path;
    }
    if (prepend) {
        int suffix = x_strlen__FPCc(path);
        char* cursor = output;
        if (length > 0) {
            int trim = 0;
            if (root[length-1] == '.' && (length <= 1 || root[length-2] != '.')) trim = 1;
            x_memcpy_pointer(output, root, length);
            cursor += length;
            if (trim) --cursor;
            if (cursor == output || cursor[-1] != '\\') *cursor++ = '\\';
        }
        x_memcpy_pointer(cursor, path, suffix + 1);
    } else x_strcpy__FPcPCc(output, path);
    for (char* p = output; *p; ++p) {
        if (inPathRange(*p, 'A', 'Z')) *p += 'a' - 'A';
        else if (*p == '/') *p = '\\';
    }
}
}

extern "C" {
// 0x80042504 (256 bytes): fn_80042504
struct GameFlags { char pad[184]; unsigned state; };
void fn_80042504(GameFlags* self, unsigned flags) {
    if ((flags & 0x50000) == 0x50000) self->state = (self->state & ~0x30000u) | 0x50000;
    else if ((flags & 0x30000) == 0x30000) self->state = (self->state & ~0x50000u) | 0x30000;
    if ((flags & 0x30000000) == 0x30000000) self->state = (self->state & ~0x50000000u) | 0x30000000;
    else if ((flags & 0x50000000) == 0x50000000) self->state = (self->state & ~0x30000000u) | 0x50000000;
    if ((flags & 0x5000000) == 0x5000000) self->state = (self->state & ~0x3000000u) | 0x5000000;
    else if ((flags & 0x3000000) == 0x3000000) self->state = (self->state & ~0x5000000u) | 0x3000000;
    if ((flags & 0x5000) == 0x5000) self->state = (self->state & ~0x3000u) | 0x5000;
    else if ((flags & 0x3000) == 0x3000) self->state = (self->state & ~0x5000u) | 0x3000;
}
}

extern "C" {
// 0x80042604 (232 bytes): fn_80042604
void* x_memcpy__FPvPCvi(void*, const void*, int);
int fn_80042604(char** str) {
    int removed = 0;
    if (*(unsigned*)(*str - 8)) {
        char* p = x_data__Q25x_std6stringFv(str);
        char* start = p;
        if (*p && p[1] == ':') p += 2;
        if (*p == '$' && (p[1] == '\\' || p[1] == '/')) p += 2;
        while (*p == '/' || *p == '\\') ++p;
        int skip = p - start;
        if (skip > 0) x_memcpy__FPvPCvi(start, p, x_strlen__FPCc(p) + 1);
        removed = skip;
        x_resize__Q25x_std6stringFUi(str, *(unsigned*)(*str - 8) - removed);
    }
    return removed;
}
}

extern "C" {
// 0x800426EC (272 bytes): FindLevelByFileName__5CGameCFPCc
char* FindLevelByFileName__5CGameCFPCc(RecoveryGameLevels* self, const char* name) {
    char* found = 0;
    for (int i = self->levels()->size() - 1; !found && i >= 0; --i) {
        char* level = self->levels()->at(i);
        const char* file = ((LevelLayout*)level)->filename;
        if (!level[849] && !x_stricmp__FPCcT0(file, name)) found = level;
    }
    for (int i = ((RecoveryGamePending*)self)->levels()->size() - 1; !found && i >= 0; --i) {
        char* level = ((RecoveryGamePending*)self)->levels()->at(i);
        const char* file = ((LevelLayout*)level)->filename;
        if (!level[849] && !x_stricmp__FPCcT0(file, name)) found = level;
    }
    return found;
}
}

extern "C" {
// 0x800427FC (436 bytes): fn_800427FC
void __ct__Q25x_std6stringFRCQ25x_std6string(void*, const void*);
void fn_80222B58(void*);
bool platform_has_pending_levels(void*);
int fn_800427FC(char* self, unsigned flags) {
    int pending = platform_has_pending_levels(self);
    if (pending) {
        struct Entry { char* name; unsigned char a, b; };
        struct List { void* spare; Entry* begin; Entry* end; };
        List* list = (List*)((GameLayout*)self)->names;
        Entry* last = list->end - 1;
        struct Pending { Entry copy; unsigned info[12]; } work;
        Entry* entry = &work.copy;
        __ct__Q25x_std6stringFRCQ25x_std6string(entry, last);
        entry->a = last->a;
        entry->b = last->b;
        fn_80222B58(list);
        unsigned* info = initLevelInfo(work.info, work.info + 10);
        *(x_std::string*)info = *(const x_std::string*)entry;
        work.info[4] = work.copy.a;
        work.info[3] = work.copy.b;
        work.info[8] = flags;
        if (fn_800442D8(self))
            LogWarning__5CGameFPCce(self, lbl_802593AC, *(char**)work.info, (char*)((GameLayout*)self)->creation[0]);
        unsigned* dest = ((GameLayout*)self)->creation;
        __as__Q25x_std6stringFRCQ25x_std6string((void*)dest, work.info);
        ((volatile unsigned*)dest)[1] = ((volatile unsigned*)work.info)[1];
        ((volatile unsigned*)dest)[2] = ((volatile unsigned*)work.info)[2];
        ((volatile unsigned*)dest)[3] = ((volatile unsigned*)work.info)[3];
        ((volatile unsigned*)dest)[4] = ((volatile unsigned*)work.info)[4];
        ((volatile unsigned*)dest)[5] = ((volatile unsigned*)work.info)[5];
        ((volatile unsigned*)dest)[6] = ((volatile unsigned*)work.info)[6];
        ((volatile unsigned*)dest)[7] = ((volatile unsigned*)work.info)[7];
        ((volatile unsigned*)dest)[8] = ((volatile unsigned*)work.info)[8];
        ((volatile unsigned*)dest)[9] = ((volatile unsigned*)work.info)[9];
        copyPendingName(work.info + 10, (void*)&dest[10]);
        ((volatile unsigned*)dest)[11] = ((volatile unsigned*)work.info)[11];
        clearLevelInfo(work.info, work.info + 10);
        if (entry->name != m_EmptyData__Q25x_std6string)
            Delete__Q25x_std6stringFv(entry);
    }
    return pending;
}
}

extern "C" {
// 0x800429B0 (152 bytes): fn_800429B0
void fn_800429B0(RecoveryGameLevels* self) { int event[2]; int* payload=event; unsigned i=0; fn_8005E3D4(payload); for (; i<(unsigned)self->levels()->size(); ++i) { char* level=self->levels()->at(i); if (!level[849]) fn_80051D20(level,19,0,payload); } }
}

extern "C" {
// 0x80042A48 (8 bytes): fn_80042A48
void* fn_80042A48(void*, void* value) {
    return value;
}
}

extern "C" {
// 0x80042A50 (76 bytes): LogWarning__5CGameFPCce
void LogWarning__5CGameFPCce(void*, ...) {
}
}

extern "C" {
// 0x80042A9C (76 bytes): ReportSeriousError__5CGameFPCce
void ReportSeriousError__5CGameFPCce(void*, ...) {
}
}

extern "C" {
// 0x80042AE8 (76 bytes): NarrateLink__5CGameFP6CActorPCce
void NarrateLink__5CGameFP6CActorPCce(void*, ...) {
}
}

extern "C" {
// 0x80042B34 (8 bytes): fn_80042B34
int fn_80042B34() {
    return 0;
}
}

extern "C" {
// 0x80042B3C (8 bytes): fn_80042B3C
int fn_80042B3C() {
    return 0;
}
}

extern "C" {
// 0x80042B44 (152 bytes): fn_80042B44
void* fn_80042B44(RecoveryGamePending* self, const char* name) { for (unsigned i=0; i<(unsigned)self->levels()->size(); ++i) { char* level=self->levels()->at(i); if (x_strcmp__FPCcT0(((LevelLayout*)level)->filename,name)==0) return self->levels()->at(i); } return 0; }
}

extern "C" {
// 0x80042BDC (220 bytes): fn_80042BDC
int fn_80042BDC(RecoveryGamePending* self, int mask1, int mask2) { int found=0; char** it=self->levels()->begin; while (it<self->levels()->end) { char* level=*it; bool matches=(!mask1 || (((LevelLayout*)level)->flags&mask1)) && (!mask2 || (((LevelLayout*)level)->flags2&mask2)); if (matches) { it=fn_80222A28(self->levels(),it); found=1; fn_80043048(self,level,1,1,0); } else ++it; } return found; }
}

extern "C" {
// 0x80042CB8 (172 bytes): fn_80042CB8
int fn_80042CB8(RecoveryGamePending* self, const char* name) { int found=0; RecoveryLevelArray* v=self->levels(); char** it=v->begin; while (!found && it<self->levels()->end) { char* level=*it; if (x_strcmp__FPCcT0(((LevelLayout*)level)->filename,name)==0) { it=fn_80222A28(self->levels(),it); found=1; fn_80043048(self,level,1,1,0); } else ++it; } return found; }
}

extern "C" {
// 0x80042D64 (224 bytes): fn_80042D64
int fn_80042D64(RecoveryGameLevels* self, int mask1, int mask2) { int found=0; for (char** it=self->levels()->begin; it!=self->levels()->end; ++it) { char* level=*it; bool matches=(!level[849] && (!mask1 || (((LevelLayout*)level)->flags&mask1)) && (!mask2 || (((LevelLayout*)level)->flags2&mask2))); if (matches) { platform_level_standby(level,1); found=1; int event=128; fn_80051D20(level,28,0,&event); } } return found; }
}

// 0x80042E44 (104 bytes): CGame::MoveLevelToStandby
void CGame::MoveLevelToStandby(void* level) { char* p = (char*)level; if (!p[849] && !p[850]) { platform_level_standby(level, 1); int event = 128; fn_80051D20(level, 28, 0, &event); } }

extern "C" {
// 0x80042EAC (8 bytes): fn_80042EAC
int fn_80042EAC() {
    return 0;
}
}

extern "C" {
// 0x80042EB4 (72 bytes): __ct__Q25CGame18CLevelCreationInfoFv
unsigned* __ct__Q25CGame18CLevelCreationInfoFv(unsigned* info) { return initLevelInfo(info, info + 10); }
}

extern "C" {
// 0x80042EFC (192 bytes): PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo
void PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo(char* self, const unsigned* info) { queueLevel(self, info); }
}

extern "C" {
// 0x80042FBC (36 bytes): fn_80042FBC
void* fn_80042FBC(char* p, const char* value) {
    return __as__Q25x_std6stringFPCc(p + 92, value);
}
}

// 0x80042FE0 (4 bytes): CActor::HandleSpawnedParticle
void CActor::HandleSpawnedParticle(void*) {
}

extern "C" {
// 0x80042FE4 (4 bytes): fn_80042FE4
void fn_80042FE4() {
}
}

// 0x80042FE8 (4 bytes): CPortalManager::Initialize
void CPortalManager::Initialize() {
}

// 0x80042FEC (92 bytes): CGame::InitializeFileSystem
void CGame::InitializeFileSystem() { char* self = (char*)this; while (!fn_80040C64(this, platform_initial_game_filename(((GameLayout*)self)->host, ((GameLayout*)self)->title))) x_printf__FPCce(lbl_80259618); }

extern "C" {
// 0x80043048 (204 bytes): fn_80043048
void fn_80043048(void* game, void* object, int materials, int flush, int sound) {
    releaseLevel(game, object, materials, flush, sound);
}
}

extern "C" {
// 0x80043114 (76 bytes): fn_80043114
extern char* _g_GameAllocator;
void fn_800FECCC();
void fn_800FDD00();
void fn_80043114(void*) {
    struct Slot { short offset, pad; void (*call)(void*); };
    char* allocator = _g_GameAllocator;
    if (allocator) {
        Slot* table = *(Slot**)allocator;
        table[5].call(allocator + table[5].offset);
    }
    fn_800FECCC();
    fn_800FDD00();
}
}

extern "C" {
// 0x80043160 (76 bytes): fn_80043160
float fn_80043160(float x) { float upper = lbl_80259B80 * lbl_8030A8B4; float lower = lbl_80259704; float result; if (x <= lower) result = lower; else if (x >= upper) result = upper; else result = x; return result; }
}

// 0x800431AC (4 bytes): CGame::UpdateFakeJoystickInputs
void CGame::UpdateFakeJoystickInputs() {
}

extern "C" {
// 0x800431B0 (4 bytes): VRAM_NewVramChain
void VRAM_NewVramChain(void*, float) {
}
}

extern "C" {
// 0x800431B4 (8 bytes): fn_800431B4
int fn_800431B4() {
    return -1;
}
}

extern "C" {
// 0x800431BC (8 bytes): fn_800431BC
int fn_800431BC() {
    return 0;
}
}

extern "C" {
// 0x800431C4 (136 bytes): fn_800431C4
inline int recovery_name_length(const char* name) { if (name) return x_strlen__FPCc(name); return 0; }
void fn_800431C4(char* self, const char* name) { if (recovery_name_length(name) <= 259) { void* str = self + 40; __as__Q25x_std6stringFPCc(str, name); if (!compare__Q25x_std6stringCFPCc(str, lbl_80259668)) __as__Q25x_std6stringFPCc(str, lbl_80259344); x_to_lower__Q25x_std6stringFv(str); } }
}

extern "C" {
// 0x8004324C (52 bytes): DataFileName__5CGameCFPCc
char* DataFileName__5CGameCFPCc(void* self, const char* name) { GetDataFileName__5CGameCFPCcPc(self, name, platform_full_name); return platform_full_name; }
}

extern "C" {
// 0x80043280 (72 bytes): MakeDataFileName__5CGameCFPCc
void* MakeDataFileName__5CGameCFPCc(void* result, void* self, const char* name) { char path[260]; GetDataFileName__5CGameCFPCcPc(self, name, path); __ct__Q25x_std6stringFPCc(result, path); return result; }
}

extern "C" {
// 0x800432C8 (100 bytes): ChangeToDataFileName__5CGameCFRQ25x_std6string
void ChangeToDataFileName__5CGameCFRQ25x_std6string(void* self, char** str) { char path[260]; if (*(int*)(*str - 8)) { if (**str == '$') { GetDataFileName__5CGameCFPCcPc(self, *str, path); __as__Q25x_std6stringFPCc(str, path); } else { NormalizePath__5CGameFRQ25x_std6string(str); } } }
}

// 0x8004332C (172 bytes): CGame::PushLevel
void* CGame::PushLevel(void* level, int dead, int others) { char* self=(char*)this; if (!level) { struct VSlot { short offset; short pad; void* (*call)(void*,int); }; VSlot* table=(VSlot*)((GameLayout*)self)->vtable; level=table[20].call(self+table[20].offset,0); } fn_802229B8(self+8,&level); platform_level_set_dead(level,dead); SetAllowsOthersToUpdate__6CLevelFi(level,others); fn_80050268(level,0); platform_level_standby(level,0); GameLayout::Timer empty={0,0}; ((GameLayout*)self)->timer=empty; return level; }

extern "C" {
// 0x800433D8 (4 bytes): fn_800433D8
void fn_800433D8() {
}
}

// 0x800433DC (60 bytes): CGame::PopLevel
void CGame::PopLevel() { void*** p = (void***)((GameLayout*)this)->active; if (p[2] > p[1]) fn_80050268(p[2][-1], 1); }

extern "C" {
// 0x80043418 (120 bytes): fn_80043418
void fn_80043418(RecoveryGameLevels* self) { for (unsigned int i=0; i<(unsigned int)self->levels()->size(); ++i) fn_80050268(self->levels()->at(i),1); }
}

extern "C" {
// 0x80043490 (44 bytes): fn_80043490
void fn_80043490(void*, void* p) { if (p) fn_80050268(p, 1); }
}

extern "C" {
// 0x800434BC (132 bytes): fn_800434BC
void fn_800434BC(RecoveryGameLevels* self, void* skip) { for (unsigned int i=0; i<(unsigned int)self->levels()->size(); ++i) { char* p=self->levels()->at(i); if (p!=skip) fn_80050268(p,1); } }
}

extern "C" {
// 0x80043540 (4 bytes): fn_80043540
void fn_80043540() {
}
}

extern "C" {
// 0x80043544 (36 bytes): fn_80043544
void fn_80043544(void*, void* p) { fn_80057438(p); }
}

extern "C" {
// 0x80043568 (36 bytes): fn_80043568
void fn_80043568(void*, void* p) { fn_80059030(p); }
}

extern "C" {
// 0x8004358C (36 bytes): fn_8004358C
void fn_8004358C(void*, void* p) { fn_800578E8(p); }
}

extern "C" {
// 0x800435B0 (4 bytes): fn_800435B0
void fn_800435B0() {
}
}

extern "C" {
// 0x800435B4 (56 bytes): fn_800435B4
void* fn_800435B4(void*, void* value) {
    return fn_80070F60(__nw__19CGameClassAllocatorUi(48), value);
}
}

extern "C" {
// 0x800435EC (40 bytes): fn_800435EC
void* fn_800435EC() {
    return fn_800D92B4(fn_800D9314(20));
}
}

extern "C" {
// 0x80043614 (80 bytes): fn_80043614
void* fn_80043614(void*, void* a) {
    int n = x_TotalAllocatedBlocks__Fv(); void* p = fn_80046F80(__nw__FUi(864), a); fn_8005263C(p, n); return p;
}
}

extern "C" {
// 0x80043664 (240 bytes): CreateActor__5CGameFP6CLevelPCcPCcPCc
struct ActorFactory {
    const char* type;
    void* (*create)(const char*, const char*, const char*);
};
extern const ActorFactory lbl_80259884[];
extern const char lbl_8025968C[];
const ActorFactory* FindCreationInfo__13ActorCreationFPCcPCQ213ActorCreation13CCreationInfoi(const char*, const ActorFactory*, int);
void* __ct__6CActorFPCcPCcPCc_800BA2D4(void*, const char*, const char*, const char*);
void* fn_800E7BAC(void*, const char*, const char*, const char*);
void* CreateActor__5CGameFP6CLevelPCcPCcPCc(void*, char* level, const char* name, const char* type, const char* args) {
    const ActorFactory* factory = type && *type
        ? FindCreationInfo__13ActorCreationFPCcPCQ213ActorCreation13CCreationInfoi(type, lbl_80259884, 26)
        : 0;
    void* actor;
    if (factory) {
        if (!factory->create)
            actor = __ct__6CActorFPCcPCcPCc_800BA2D4(__nw__FUi(616), name, type, args);
        else
            actor = factory->create(name, type, args);
    } else {
        actor = 0;
    }
    if (!actor && !x_stricmp__FPCcT0(type, lbl_8025968C))
        actor = fn_800E7BAC(((LevelLayout*)level)->actors, name, type, args);
    return actor;
}
}

extern "C" {
// 0x80043754 (120 bytes): NormalizePath__5CGameFRQ25x_std6string
int NormalizePath__5CGameFRQ25x_std6string(char** str) {
    if (*(int*)(*str - 8)) {
        char* p = x_data__Q25x_std6stringFv(str);
        while (*p) { if (*p == '/') *p = '\\'; ++p; }
        x_resize__Q25x_std6stringFUi(str, *(unsigned int*)(*str - 8));
    }
    return 0;
}
}

extern "C" {
// 0x800437CC (124 bytes): fn_800437CC
void fn_800437CC(char** str) {
    fn_80042604(str);
    if (*(int*)(*str - 8)) {
        char* p = x_data__Q25x_std6stringFv(str);
        while (*p) { if (*p == '/') *p = '\\'; ++p; }
        x_resize__Q25x_std6stringFUi(str, *(unsigned int*)(*str - 8));
    }
}
}

extern "C" {
// 0x80043848 (12 bytes): fn_80043848
char* fn_80043848() {
    return lbl_80259694;
}
}

// 0x80043854 (44 bytes): CGame::ScreenWidth
int CGame::ScreenWidth() { int width, height; ENG_GetResolution__FRiRi(width, height); return width; }

// 0x80043880 (44 bytes): CGame::ScreenHeight
int CGame::ScreenHeight() { int width, height; ENG_GetResolution__FRiRi(width, height); return height; }

extern "C" {
// 0x800438AC (196 bytes): fn_800438AC
void* fn_800438AC(char* self, int mask, int require1, int require2) { RecoveryLevelArray* levels = ((RecoveryGameLevels*)self)->levels(); int covered1 = 0, covered2 = 0; char* result = 0; for (int i=levels->size()-1; !result && i>=0; --i) { char* level=levels->at(i); if (!level[849] && (((LevelLayout*)level)->flags & mask) && (!require1 || (level[844] && !covered1)) && (!require2 || (level[845] && !covered2))) result=level; if (!level[846]) covered1=1; if (!level[847]) covered2=1; } return result; }
}

extern "C" {
// 0x80043970 (184 bytes): fn_80043970
void* fn_80043970(char* self, int id) { RecoveryLevelArray* active = ((RecoveryGameLevels*)self)->levels(); char* result = 0; for (int i = ((RecoveryGameLevels*)self)->levels()->size() - 1; !result && i >= 0; --i) { char* level = ((RecoveryGameLevels*)self)->levels()->at(i); if (((LevelLayout*)level)->id == id) result = level; } RecoveryLevelArray* pending = ((RecoveryGamePending*)self)->levels(); for (int i = pending->size() - 1; !result && i >= 0; --i) { char* level = pending->at(i); if (((LevelLayout*)level)->id == id) result = level; } return result; }
}

extern "C" {
// 0x80043A28 (40 bytes): fn_80043A28
void* fn_80043A28() {
    return fn_8007934C(__nw__19CGameClassAllocatorUi(72));
}
}

extern "C" {
// 0x80043A50 (40 bytes): fn_80043A50
void* fn_80043A50() {
    return fn_80079B30(__nw__19CGameClassAllocatorUi(172));
}
}

extern "C" {
// 0x80043A78 (40 bytes): fn_80043A78
void* fn_80043A78() {
    return fn_80076E98(__nw__19CGameClassAllocatorUi(112));
}
}

extern "C" {
// 0x80043AA0 (40 bytes): fn_80043AA0
void* fn_80043AA0() { return platform_navlink_ctor(__nw__19CGameClassAllocatorUi(36)); }
}

extern "C" {
// 0x80043AC8 (40 bytes): fn_80043AC8
void* fn_80043AC8() {
    return fn_80076200(__nw__FUi(92));
}
}

extern "C" {
// 0x80043AF0 (108 bytes): fn_80043AF0
void fn_80043AF0(char* self) { GetDataFileName__5CGameCFPCcPc(self, lbl_802A4A1C, platform_full_name); char* filename = platform_full_name; void* mem = __nw__FUi(20); void* value = fn_80046BCC(mem, filename); void** slot = &((GameLayout*)self)->resource; if (*slot) fn_80046C28(*slot, 3); *slot = value; }
}

// 0x80043B5C (60 bytes): CGame::ResetHistories
void CGame::ResetHistories() { RecoveredSafePointer p = ((GameLayout*)this)->histories; if (p) fn_80046CEC(p.p); }

extern "C" {
// 0x80043B98 (4 bytes): fn_80043B98
void fn_80043B98() {
}
}

extern "C" {
// 0x80043B9C (140 bytes): fn_80043B9C
void fn_80043B9C(char* self, void* name, int value, int, int, int enabled, int arg) { RecoveredSafePointer* manager = &((GameLayout*)self)->histories; if (*manager && name && fn_80046314(manager->p, name, value) && enabled) fn_80043E58(self, name, value, arg); }
}

extern "C" {
// 0x80043C28 (160 bytes): fn_80043C28
void fn_80043C28(char* self, void* name, int value, int enabled, int arg) { RecoveredSafePointer* manager = &((GameLayout*)self)->histories; if (*manager && name) { int result = fn_80043CC8(self, name) + value; if (fn_80046600(manager->p, name, value) && enabled) fn_80043E58(self, name, result, arg); } }
}

extern "C" {
// 0x80043CC8 (68 bytes): fn_80043CC8
int fn_80043CC8(char* self, void* a) { RecoveredSafePointer* p = &((GameLayout*)self)->histories; return *p ? fn_8004671C(p->p, a) : 0; }
}

extern "C" {
// 0x80043D0C (72 bytes): fn_80043D0C
int fn_80043D0C(char* self) { RecoveredSafePointer* p = &((GameLayout*)self)->histories; int result = 0; if (*p) result = fn_80046F40(p->p); return result; }
}

extern "C" {
// 0x80043D54 (260 bytes): fn_80043D54
int FollowBehavior__13CJinxedCameraCFv(void*);
void fn_80043D54(RecoveryGameLevels* self, int event, int arg, void* data, int pending) {
    for (unsigned i = 0; i < (unsigned)self->levels()->size(); ++i) {
        char* level = self->levels()->at(i);
        if (!level[849]) fn_80051D20(level, event, arg, data);
    }
    if (pending) {
        RecoveryLevelArray* v = ((RecoveryGamePending*)self)->levels();
        for (char** it = v->begin; it != ((RecoveryGamePending*)self)->levels()->end; ++it) {
            char* level = *it;
            if (!level[849] && !(FollowBehavior__13CJinxedCameraCFv(level) & 2))
                fn_80051D20(level, event, arg, data);
        }
    }
}
}

extern "C" {
// 0x80043E58 (256 bytes): fn_80043E58
void fn_8004F3FC(void*, void*);
void fn_80043E58(char* self, void* name, int value, int target) {
    struct Event { void* name; int value; int flags; };
    Event event;
    Event* payload = &event;
    payload->name = name;
    payload->value = value;
    payload->flags = 0;
    if (!target) {
        for (unsigned i = 0; i < (unsigned)((RecoveryGameLevels*)self)->levels()->size(); ++i) {
            char* level = ((RecoveryGameLevels*)self)->levels()->at(i);
            if (!level[849]) fn_8004F3FC(level, &event);
        }
        RecoveryLevelArray* pending = ((RecoveryGamePending*)self)->levels();
        for (char** it = pending->begin; it != pending->end; ++it) {
            char* level = *it;
            if (!level[849] && !(FollowBehavior__13CJinxedCameraCFv(level) & 2))
                fn_8004F3FC(level, &event);
        }
    } else {
        fn_8004F3FC((void*)target, &event);
    }
}
}

extern "C" {
// 0x80043F58 (140 bytes): TriggerAllUniversalSoundLinks__5CGameFv
void TriggerAllUniversalSoundLinks__5CGameFv(RecoveryGameLevels* self) { for (unsigned int i=0; i<(unsigned int)self->levels()->size(); ++i) { char* level=self->levels()->at(i); if (!level[849]) Update__13CSoundManagerFP5CGameP6CLevel(((GameLayout*)self)->sound,self,level); } }
}

extern "C" {
// 0x80043FE4 (8 bytes): fn_80043FE4
int fn_80043FE4() {
    return 1;
}
}

extern "C" {
// 0x80043FEC (216 bytes): fn_80043FEC
void fn_80222B9C(void*, void*);
inline void resolveFilename(void* self, const char* name, char* path) {
    GetDataFileName__5CGameCFPCcPc(self, name, path);
}
void fn_80043FEC(char* self, const char* name, int a, int b) {
    if (name && *name) {
        struct Entry { char* name; unsigned char a, b; };
        struct List { void* spare; Entry* begin; Entry* end; };
        struct Workspace { Entry initial; char path[260]; } work;
        List* list = (List*)((GameLayout*)self)->names;
        Entry* temp = &work.initial;
        temp->name = m_EmptyData__Q25x_std6string;
        fn_80222B9C(list, temp);
        if (temp->name != m_EmptyData__Q25x_std6string)
            Delete__Q25x_std6stringFv(temp);
        Entry* entry = list->end - 1;
        __as__Q25x_std6stringFPCc(entry, name);
        entry->a = a;
        entry->b = b;
        if (((const StringHeader*)entry->name)[-1].length) {
            if (*entry->name == '$') {
                resolveFilename(self, entry->name, work.path);
                __as__Q25x_std6stringFPCc(entry, work.path);
            } else NormalizePath__5CGameFRQ25x_std6string(&entry->name);
        }
    }
}
}

extern "C" {
// 0x800440C4 (36 bytes): fn_800440C4
void fn_800440C4(char* p) { fn_802222A4(p + 100); }
}

// 0x800440E8 (28 bytes): CGame::HasPendingLevels
bool CGame::HasPendingLevels() { void** p = (void**)((GameLayout*)this)->names; return p[2] > p[1]; }

extern "C" {
// 0x80044104 (28 bytes): fn_80044104
int fn_80044104(void** p) { StringIndex* index = &((StringGroupLayout*)p[1])->index; return index->end - index->begin; }
}

extern "C" {
// 0x80044120 (44 bytes): fn_80044120
char* fn_80044120(void** self, int index) { char** q=(char**)self[1]; int* p=(int*)q[2]+index; int off=*p; return off ? q[0]+off : 0; }
}

extern "C" {
// 0x8004414C (4 bytes): fn_8004414C
void fn_8004414C() {
}
}

extern "C" {
// 0x80044150 (4 bytes): fn_80044150
void fn_80044150() {
}
}

extern "C" {
// 0x80044154 (4 bytes): fn_80044154
void fn_80044154() {
}
}

extern "C" {
// 0x80044158 (4 bytes): fn_80044158
void fn_80044158() {
}
}

extern "C" {
// 0x8004415C (4 bytes): fn_8004415C
void fn_8004415C() {
}
}

extern "C" {
// 0x80044160 (4 bytes): fn_80044160
void fn_80044160() {
}
}

extern "C" {
// 0x80044164 (4 bytes): fn_80044164
void fn_80044164() {
}
}

extern "C" {
// 0x80044168 (4 bytes): fn_80044168
void fn_80044168() {
}
}

// 0x8004416C (12 bytes): CGame::InitializeLoadingScreen
void CGame::InitializeLoadingScreen() { ((GameLayout*)this)->enabled = 1; }

// 0x80044178 (4 bytes): CGame::UpdateLoadingScreen
void CGame::UpdateLoadingScreen() {
}

// 0x8004417C (4 bytes): CGame::RenderLoadingScreen
void CGame::RenderLoadingScreen() {
}

extern "C" {
// 0x80044180 (12 bytes): fn_80044180
void fn_80044180(char* p) {
    p[224] = 0;
}
}

// 0x8004418C (84 bytes): CGame::SetLanguage
void CGame::SetLanguage(int language) { char* p = (char*)this; if (((GameLayout*)p)->locale != language && language) { fn_800831D8(((GameLayout*)p)->language); ((GameLayout*)p)->locale = language; fn_8008317C(((GameLayout*)p)->language); } }

extern "C" {
// 0x800441E0 (8 bytes): fn_800441E0
int fn_800441E0() {
    return 0;
}
}

extern "C" {
// 0x800441E8 (4 bytes): fn_800441E8
void fn_800441E8(void*) {
}
}

extern "C" {
// 0x800441EC (176 bytes): fn_800441EC
void fn_800441EC(void*, RecoveryNameList* list) { unsigned int index=1; for (RecoveryNamePair* it=list->begin; it!=list->end; ++it, ++index) { char** name=&it->second; __as__Q25x_std6stringFRCQ25x_std6string(name,&it->first); unsigned int pos=find_last_of__Q25x_std6stringCFPCcUi(name,lbl_802596D0,npos__Q25x_std6string); if (pos!=npos__Q25x_std6string) erase__Q25x_std6stringFUiUi(name,0,pos+1); fn_80015884(name,lbl_802596D4,index,it->second); } }
}

extern "C" {
// 0x8004429C (8 bytes): fn_8004429C
void* fn_8004429C(void*, void* value) {
    return value;
}
}

// 0x800442A4 (8 bytes): CShadowManager::IsCollectingShadows
unsigned int CShadowManager::IsCollectingShadows() { return ((ShadowLayout*)this)->collecting; }

extern "C" {
// 0x800442AC (36 bytes): fn_800442AC
void* fn_800442AC(char* p, const char* value) {
    return __as__Q25x_std6stringFPCc(p + 228, value);
}
}

extern "C" {
// 0x800442D0 (8 bytes): fn_800442D0
void* fn_800442D0(void*, void* value) {
    return value;
}
}

extern "C" {
// 0x800442D8 (24 bytes): fn_800442D8
inline int recovery_string_empty(const char* data) { return ((const StringHeader*)data)[-1].length == 0; }
int fn_800442D8(char* self) { char* data = *(char**)((GameLayout*)self)->creation; return !recovery_string_empty(data); }
}

extern "C" {
// 0x800442F0 (64 bytes): fn_800442F0
void* fn_800442F0(void*, void* a, void* b) {
    return fn_800DDBB0(__nw__FUi(736), a, b);
}
}

extern "C" {
// 0x80044330 (220 bytes): fn_80044330
void fn_80044330(RecoveryGameLevels* self) {
    for (int i = 0; i < self->levels()->size(); ++i) {
        char* level = self->levels()->at(i);
        unsigned flags = ((LevelLayout*)level)->flags;
        if (flags & 128) {
            if (level) fn_80050268(level, 1);
        } else if ((flags & 768) && !level[849] && !level[850]) {
            platform_level_standby(level, 1);
            int event = 128;
            fn_80051D20(level, 28, 0, &event);
        }
    }
}
}

extern "C" {
// 0x8004440C (8 bytes): fn_8004440C
int fn_8004440C() {
    return 0;
}
}

extern "C" {
// 0x80044414 (116 bytes): fn_80044414
void* fn_80044414(void* a, void* b, void* c) {
    struct Slot { short offset, pad; void* (*call)(void*, void*, void*, void*); };
    char* game = _g_Game;
    Slot* table = (Slot*)((GameLayout*)game)->vtable;
    void* result = table[22].call(game + table[22].offset, a, b, c);
    if (!result) result = fn_800DDBB0(__nw__FUi(736), a, b);
    return result;
}
}

extern "C" {
// 0x80044488 (4 bytes): fn_80044488
void fn_80044488() {
}
}
