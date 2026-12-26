// Vexx (GJXP51) - SPU memory allocator
// Range: 0x8014358C - 0x80143C74 (1768 bytes, 9 functions)
// Sound memory is the auxiliary RAM (ARAM). It is divided into at most four regions, each with a list of blocks.

#include "game/audio_driver.hpp"

enum { MAX_REGION_LIMITS = 3, ARAM_ALIGN = 32 };

struct SPURegion {
    int blockCount;
    int unknown4;
    int used;
    VAGMEM* first;
    VAGMEM* last;
    int size;
    unsigned int start;
};

// Zero-terminated list of the end addresses of the first regions.
struct SPULimits { int end[MAX_REGION_LIMITS]; };

// One transfer request of the ARAM queue (ARQRequest).
struct ARQRequest { unsigned char data[32]; };

extern "C" {
extern volatile int lbl_802A677C;  // transfers to ARAM in progress
extern volatile int lbl_802A6780;  // transfers from ARAM in progress
extern int lbl_802A6778;           // set after the first initialisation
extern int NUM_BLOCKS;           // number of regions
extern unsigned int lbl_8030B334;  // first free ARAM address
extern unsigned int lbl_8030B338;  // free ARAM bytes
extern SPURegion lbl_8030B33C[];
extern ARQRequest lbl_8030B3AC;

unsigned int fn_8014EE7C(void* stack, unsigned int entries);  // ARInit
unsigned int fn_8014EF38();                                   // ARGetBaseAddress
unsigned int fn_8014EF40();                                   // ARGetSize
void fn_8014FAA4();                                           // ARQInit
void fn_8014FB0C(ARQRequest*, unsigned int owner, unsigned int type, unsigned int priority, void* source, void* destination,
                 unsigned int length, void (*callback)(void*));  // ARQPostRequest
int OSDisableInterrupts();                                            // OSDisableInterrupts
int OSRestoreInterrupts(int);                                         // OSRestoreInterrupts
void DCStoreRange(void*, unsigned int);                        // DCFlushRange
void DCInvalidateRange(void*, unsigned int);                        // DCInvalidateRange

void fn_80143C4C(void*);
void fn_80143C60(void*);

// 0x8014358C (380 bytes): sets up the regions. limits is a zero-terminated list of region end addresses, or null.
void fn_8014358C(const SPULimits* limits) {
    if (!lbl_802A6778) {
        fn_8014EE7C(0, 0);
        fn_8014FAA4();
        int start = lbl_8030B334 = fn_8014EF38();
        lbl_8030B338 = fn_8014EF40() - lbl_8030B334;
        NUM_BLOCKS = 0;
        lbl_802A677C = 0;
        while (limits && NUM_BLOCKS < MAX_REGION_LIMITS && limits->end[NUM_BLOCKS]) {
            lbl_8030B33C[NUM_BLOCKS].blockCount = 0;
            lbl_8030B33C[NUM_BLOCKS].unknown4 = 0;
            lbl_8030B33C[NUM_BLOCKS].used = 0;
            lbl_8030B33C[NUM_BLOCKS].first = 0;
            lbl_8030B33C[NUM_BLOCKS].last = 0;
            lbl_8030B33C[NUM_BLOCKS].start = start;
            lbl_8030B33C[NUM_BLOCKS].size = limits->end[NUM_BLOCKS] - start;
            start = limits->end[NUM_BLOCKS];
            NUM_BLOCKS++;
        }
        lbl_8030B33C[NUM_BLOCKS].blockCount = 0;
        lbl_8030B33C[NUM_BLOCKS].unknown4 = 0;
        lbl_8030B33C[NUM_BLOCKS].used = 0;
        lbl_8030B33C[NUM_BLOCKS].first = 0;
        lbl_8030B33C[NUM_BLOCKS].last = 0;
        lbl_8030B33C[NUM_BLOCKS].start = start;
        lbl_8030B33C[NUM_BLOCKS].size = lbl_8030B338 - start;
        NUM_BLOCKS++;
        lbl_802A6778 = 1;
    }
}

// No code of the game reads these
extern "C" {
extern const char lbl_802724A0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802724CC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802724E8[] = "\n";
extern const char lbl_802724EC[] = "HEAP %d --------------------------------------------------------------------------------\n";
extern const char lbl_80272548[] = "Total Allocated Memory : %d \n";
extern const char lbl_80272568[] = "Total Free Memory      : %d \n";
extern const char lbl_80272588[] = "                       /-----------------------------------\\\n";
extern const char lbl_802725C8[] = "                       |       Aram Memory Allocations     |\n";
extern const char lbl_80272608[] = "--------------------------------------------------------------------------------\n";
extern const char lbl_8027265C[] = "Address    |    USize    |    ASize    |   SeqNum   |   LNum   |   FileName\n";
extern const char lbl_802726AC[] = "0x%8.8X |   %7d   |   %7d   |";
}

// 0x80143708 (400 bytes): allocates sound memory in a region, first fit. Returns the aligned address, or 0.
unsigned int fn_80143708(int size, int region) {
    if (region >= NUM_BLOCKS) region = NUM_BLOCKS - 1;
    SPURegion* owner = &lbl_8030B33C[region];
    VAGMEM* block = static_cast<VAGMEM*>(fn_801386E4(sizeof(VAGMEM), "", 0));
    x_memset__FPvii(block, 0, sizeof(VAGMEM));
    unsigned int start;
    if (!owner->first) {
        owner->first = block;
        start = owner->start;
        block->next = 0;
        block->previous = 0;
    } else {
        VAGMEM* previous = owner->first;
        while (previous) {
            VAGMEM* next = previous->next;
            if (!next) {
                start = previous->address + previous->size;
                if (start + size - 1 > owner->start + owner->size) return 0;
                previous->next = block;
                block->previous = previous;
                block->next = 0;
                owner->last = block;
                break;
            }
            unsigned int end = previous->address + previous->size;
            if ((int)(next->start - end) >= size) {
                next->previous = block;
                start = end;
                block->next = previous->next;
                previous->next = block;
                block->previous = previous;
                break;
            }
            previous = next;
        }
    }
    owner->blockCount++;
    block->address = (start + ARAM_ALIGN - 1) & ~(ARAM_ALIGN - 1);
    block->start = start;
    block->size = size;
    owner->used += (size + ARAM_ALIGN - 1) & ~(ARAM_ALIGN - 1);
    return block->address;
}

// 0x80143898 (324 bytes): frees the block at this address
void GCNFreeSPUMemory__FP6VAGMEM(unsigned int address) {
    int found = 0;
    SPURegion* region = lbl_8030B33C;
    if (address) {
        for (int i = 0; i < NUM_BLOCKS && !found; i++, region++) {
            if (address >= region->start && address < region->start + region->size) {
                found = 1;
                VAGMEM* block = region->first;
                while (block && block->address != address) block = block->next;
                if (!block) return;
                region->used -= (block->size + ARAM_ALIGN - 1) & ~(ARAM_ALIGN - 1);
                if (block->next) block->next->previous = block->previous;
                if (block->previous && block->next) block->previous->next = block->next;
                if (block->previous && !block->next) block->previous->next = 0;
                if (region->first == block) region->first = block->next;
                if (region->last == block) region->last = block->previous;
                __dt__8CPosTypeFv(block);
            }
        }
    }
}

// Counts one more transfer to ARAM. The end-of-transfer callback changes the count too, so interrupts are off.
static inline void BeginTransfer() {
    int enabled = OSDisableInterrupts() != 0;
    lbl_802A677C++;
    OSRestoreInterrupts(enabled);
}

static inline void WaitForTransfers() {
    do {
        // wait for the interrupt
    } while (lbl_802A677C);
}

// 0x801439DC (200 bytes): copies main memory to ARAM, and waits for the end unless async is set
void fn_801439DC(void* source, void* destination, unsigned int length, int async) {
    while (lbl_802A677C) continue;  // until the interrupt
    BeginTransfer();
    DCStoreRange(source, length);
    fn_8014FB0C(&lbl_8030B3AC, 0, 0, 1, source, destination, length, fn_80143C4C);
    while (lbl_802A677C && !async) continue;  // until the interrupt
}

// 0x80143AA4 (144 bytes): copies ARAM to main memory and waits for the end
void fn_80143AA4(void* destination, void* source, unsigned int length) {
    lbl_802A6780++;
    DCInvalidateRange(destination, length);
    fn_8014FB0C(&lbl_8030B3AC, 0, 1, 1, source, destination, length, fn_80143C60);
    while (lbl_802A6780) continue;  // until the interrupt
}

// 0x80143B34 (224 bytes): fills ARAM with one byte value
void* fn_80143B34(void* destination, int value, unsigned int length) {
    void* buffer = fn_801386E4(length, "", 0);
    x_memset__FPvii(buffer, value, length);
    WaitForTransfers();
    BeginTransfer();
    DCStoreRange(buffer, length);
    fn_8014FB0C(&lbl_8030B3AC, 0, 0, 1, buffer, destination, length, fn_80143C4C);
    WaitForTransfers();
    __dt__8CPosTypeFv(buffer);
    return destination;
}

// 0x80143C14 (56 bytes): free bytes of a region
int PlatformReturnFreeAudioMem__Fv(int region) {
    if (region >= NUM_BLOCKS) region = NUM_BLOCKS - 1;
    return lbl_8030B33C[region].size - lbl_8030B33C[region].used;
}

// 0x80143C4C (20 bytes): end of a transfer to ARAM
void fn_80143C4C(void*) { lbl_802A677C--; }

// 0x80143C60 (20 bytes): end of a transfer from ARAM
void fn_80143C60(void*) { lbl_802A6780--; }
}

// No code of the game reads these
extern "C" {
extern const char lbl_802726D0[] = "***>AUXRAM[ %d ] Free(in decimal bytes): %d\n";
}
