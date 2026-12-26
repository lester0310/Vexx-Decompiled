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
int s_SPUMemoryInitialized = 0;           // set after the first initialisation
volatile int s_TransfersToARAM = 0;  // transfers to ARAM in progress
volatile int s_TransfersFromARAM = 0;  // transfers from ARAM in progress
int NUM_BLOCKS;           // number of regions
unsigned int s_FirstFreeARAM;  // first free ARAM address
unsigned int s_FreeARAMBytes;  // free ARAM bytes
SPURegion lbl_8030B33C[4];
ARQRequest lbl_8030B3AC;

unsigned int ARInit(void* stack, unsigned int entries);  // ARInit
unsigned int ARGetBaseAddress();                                   // ARGetBaseAddress
unsigned int ARGetSize();                                   // ARGetSize
void ARQInit();                                           // ARQInit
void ARQPostRequest(ARQRequest*, unsigned int owner, unsigned int type, unsigned int priority, void* source, void* destination,
                 unsigned int length, void (*callback)(void*));  // ARQPostRequest
int OSDisableInterrupts();                                            // OSDisableInterrupts
int OSRestoreInterrupts(int);                                         // OSRestoreInterrupts
void DCStoreRange(void*, unsigned int);                        // DCFlushRange
void DCInvalidateRange(void*, unsigned int);                        // DCInvalidateRange

void GCNTransferToSPUDone__FPv(void*);
void GCNTransferFromSPUDone__FPv(void*);

// 0x8014358C (380 bytes): sets up the regions. limits is a zero-terminated list of region end addresses, or null.
// Name INFERRED (not recovered): describes what the code does.
void GCNInitSPUMemory__FPv(const SPULimits* limits) {
    if (!s_SPUMemoryInitialized) {
        ARInit(0, 0);
        ARQInit();
        int start = s_FirstFreeARAM = ARGetBaseAddress();
        s_FreeARAMBytes = ARGetSize() - s_FirstFreeARAM;
        NUM_BLOCKS = 0;
        s_TransfersToARAM = 0;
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
        lbl_8030B33C[NUM_BLOCKS].size = s_FreeARAMBytes - start;
        NUM_BLOCKS++;
        s_SPUMemoryInitialized = 1;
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
// Name INFERRED (not recovered): describes what the code does.
unsigned int GCNAllocateSPUMemory__Fii(int size, int region) {
    if (region >= NUM_BLOCKS) region = NUM_BLOCKS - 1;
    SPURegion* owner = &lbl_8030B33C[region];
    VAGMEM* block = static_cast<VAGMEM*>(x_fn_malloc__FiPCci(sizeof(VAGMEM), "", 0));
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
                x_free__FPv(block);
            }
        }
    }
}

// Counts one more transfer to ARAM. The end-of-transfer callback changes the count too, so interrupts are off.
static inline void BeginTransfer() {
    int enabled = OSDisableInterrupts() != 0;
    s_TransfersToARAM++;
    OSRestoreInterrupts(enabled);
}

static inline void WaitForTransfers() {
    do {
        // wait for the interrupt
    } while (s_TransfersToARAM);
}

// 0x801439DC (200 bytes): copies main memory to ARAM, and waits for the end unless async is set
// Name INFERRED (not recovered): describes what the code does.
void GCNCopyToSPUMemory__FPvPvUii(void* source, void* destination, unsigned int length, int async) {
    while (s_TransfersToARAM) continue;  // until the interrupt
    BeginTransfer();
    DCStoreRange(source, length);
    ARQPostRequest(&lbl_8030B3AC, 0, 0, 1, source, destination, length, GCNTransferToSPUDone__FPv);
    while (s_TransfersToARAM && !async) continue;  // until the interrupt
}

// 0x80143AA4 (144 bytes): copies ARAM to main memory and waits for the end
// Name INFERRED (not recovered): describes what the code does.
void GCNCopyFromSPUMemory__FPvPvUi(void* destination, void* source, unsigned int length) {
    s_TransfersFromARAM++;
    DCInvalidateRange(destination, length);
    ARQPostRequest(&lbl_8030B3AC, 0, 1, 1, source, destination, length, GCNTransferFromSPUDone__FPv);
    while (s_TransfersFromARAM) continue;  // until the interrupt
}

// 0x80143B34 (224 bytes): fills ARAM with one byte value
// Name INFERRED (not recovered): describes what the code does.
void* GCNFillSPUMemory__FPviUi(void* destination, int value, unsigned int length) {
    void* buffer = x_fn_malloc__FiPCci(length, "", 0);
    x_memset__FPvii(buffer, value, length);
    WaitForTransfers();
    BeginTransfer();
    DCStoreRange(buffer, length);
    ARQPostRequest(&lbl_8030B3AC, 0, 0, 1, buffer, destination, length, GCNTransferToSPUDone__FPv);
    WaitForTransfers();
    x_free__FPv(buffer);
    return destination;
}

// 0x80143C14 (56 bytes): free bytes of a region
int PlatformReturnFreeAudioMem__Fv(int region) {
    if (region >= NUM_BLOCKS) region = NUM_BLOCKS - 1;
    return lbl_8030B33C[region].size - lbl_8030B33C[region].used;
}

// 0x80143C4C (20 bytes): end of a transfer to ARAM
// Name INFERRED (not recovered): describes what the code does.
void GCNTransferToSPUDone__FPv(void*) { s_TransfersToARAM--; }

// 0x80143C60 (20 bytes): end of a transfer from ARAM
// Name INFERRED (not recovered): describes what the code does.
void GCNTransferFromSPUDone__FPv(void*) { s_TransfersFromARAM--; }
}

// No code of the game reads these
extern "C" {
extern const char lbl_802726D0[] = "***>AUXRAM[ %d ] Free(in decimal bytes): %d\n";
}
