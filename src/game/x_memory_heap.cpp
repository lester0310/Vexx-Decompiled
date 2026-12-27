// Vexx (GJXP51) - x_memory_heap
// Range: 0x801368EC - 0x80138964, 32 functions.

// INFERRED: nothing reads it; retail leaves room for it here
static int lbl_8030AD48;

// INFERRED: nothing reads them. Retail has them here, perhaps of a source file that is otherwise gone.
static int lbl_802A6650[5] __attribute__((aligned(8))) = {0, 0, -1, -1, -1};

extern "C" {
extern void* __nw__FUi(unsigned int);
extern void __builtin_delete(void*);
extern void (*_STDIO_Close)(void*);
extern void __builtin_vec_delete(void*);
extern void ignore_arena_count__FRCUi(const unsigned int*);
extern void x_printf__FPCce(const char*, ...);
extern void* __nwa__FUi(unsigned int);
extern void x_free__FPv(void*);
extern void* x_fn_malloc__FiPCci(void*, void*, void*);
// 0x801347B0 (40 bytes): x_Init — x_MemoryInit, x_InitSTDIO, x_InitTime.
extern void x_MemoryInit();
extern void x_MemoryKill__Fv();
// The variables of this file; the compiler places them in this order.
// Free-list heads and end markers: [0] = next, [1] = previous.
extern void* global_head __asm__("_GlobalHead");
extern int high_mem_head __asm__("HighMemHead");
extern int low_mem_tail __asm__("LowMemTail");
extern void* bucket_heads[21][2] __asm__("FreeHead");
extern void* bucket_tails[21][2] __asm__("FreeTail");
extern void* active_head[2] __asm__("HeapHead");
extern void* active_tail[2] __asm__("HeapTail");
extern int arena_free __asm__("HeapBudget");
extern int HeapAmount;
extern int _NumAllocs;
extern int NumFrees, MinUsefulBlockSize;
extern int _TinyBlockOverflows, _SmallBlockOverflows, _MediumBlockOverflows, _LargeBlockOverflows;
extern int init_done __asm__("lbl_8030AEDC");
extern void* arena_blocks[] __asm__("SysMemPtr");
// The Dolphin SDK declares its current heap as volatile (__OSCurrHeap).
extern volatile int main_heap __asm__("__OSCurrHeap");
extern int AllowGrowth, lbl_802A6678, NDonations;
extern char* arena_high() __asm__("OSGetArenaHi");
extern char* arena_low() __asm__("OSGetArenaLo");
extern void* heap_alloc(int, int) __asm__("OSAllocFromHeap");
extern void x_DonateBlock__FPUci(unsigned int, int);

// 0x801368EC (404 bytes): x_MemoryInit — reset the free lists and counters, then
// claim the largest block the system heap can give (minus 102 KB) as the arena.
// Retail traps with an illegal instruction (.long 1) when nothing fits.
void x_MemoryInit() {
    arena_free = 0;
    HeapAmount = 0;
    active_head[1] = 0;
    active_head[0] = active_tail;
    active_tail[0] = 0;
    active_tail[1] = active_head;
    arena_free = 0x7FFFFFFF;
    for (int i = 0; i <= 20; i++) {
        bucket_heads[i][0] = bucket_tails[i];
        bucket_tails[i][0] = 0;
        bucket_heads[i][1] = 0;
        bucket_tails[i][1] = bucket_heads[i];
    }
    MinUsefulBlockSize = 32;
    global_head = 0;
    high_mem_head = 0;
    low_mem_tail = 0;
    _NumAllocs = 0;
    NumFrees = 0;
    _TinyBlockOverflows = 0;
    _SmallBlockOverflows = 0;
    _MediumBlockOverflows = 0;
    _LargeBlockOverflows = 0;
    lbl_802A6678 = 1;
    AllowGrowth = 1;
    int size = arena_high() - arena_low() - 102 * 1024;
    while ((arena_blocks[0] = heap_alloc(main_heap, size)) == 0) {
        size -= 1024;
        if (size == 0) {
            // ASM EXCEPTION (docs/asm-exceptions.md): retail stops the console with an illegal instruction.
            asm(".long 1");
        }
    }
    arena_free = size;
    x_DonateBlock__FPUci((unsigned int)arena_blocks[0], size);
    NDonations = 1;
    init_done = 1;
}
extern int MinUsefulBlockSize;
extern void* _GlobalHead;
extern void* MergeNeighboringFrees__FP11s_mem_block(void*);
extern void* FreeHead[];

// 0x80136A80 (332 bytes): x_DonateBlock__FPUci — x_AddArena: align arena [base, base+sz)
// to 32B, insert into sorted _GlobalHead list, coalesce via MergeNeighboringFrees__FP11s_mem_block, and
// insert into size-bucket free list FreeHead.
void x_DonateBlock__FPUci(unsigned int base, int size) {
    unsigned int end = (base + size) & ~31u;
    unsigned int aligned = (base + 31u) & ~31u;
    int sz = (int)(end - aligned);
    if (sz <= 1023 || sz < MinUsefulBlockSize) {
        return;
    }
    char* blk = (char*)aligned;
    char* head = (char*)_GlobalHead;
    int zero = 0;
    *(int*)(blk + 20) = sz;
    *(short*)(blk + 28) = 1;
    *(int*)(blk + 0) = zero;
    *(int*)(blk + 4) = zero;
    *(int*)(blk + 8) = zero;
    *(int*)(blk + 12) = zero;
    *(void**)(blk + 16) = blk;
    *(int*)(blk + 24) = zero;
    *(short*)(blk + 30) = (short)zero;
    if (head == 0) {
        _GlobalHead = blk;
    } else if ((unsigned int)blk < (unsigned int)head) {
        *(void**)(blk + 8) = head;
        *(void**)(head + 12) = blk;
        _GlobalHead = blk;
    } else {
        char* cur = head;
        while (cur != 0) {
            if ((unsigned int)blk < (unsigned int)cur) {
                *(void**)(blk + 8) = cur;
                char* prev = *(char**)(cur + 12);
                *(void**)(blk + 12) = prev;
                *(void**)(prev + 8) = blk;
                *(void**)(*(char**)(blk + 8) + 12) = blk;
                break;
            }
            if (*(void**)(cur + 8) == 0) {
                *(void**)(cur + 8) = blk;
                *(void**)(blk + 12) = cur;
                break;
            }
            cur = *(char**)(cur + 8);
        }
    }
    blk = (char*)MergeNeighboringFrees__FP11s_mem_block(blk);
    int bsz = *(int*)(blk + 20) >> 1;
    int bucket = 0;
    while (bsz > 0 && bucket < 20) {
        bucket++;
        bsz >>= 1;
    }
    void** slot = (void**)((char*)FreeHead + (bucket << 3));
    *(void**)(blk + 4) = slot;
    *(void**)blk = *slot;
    *slot = blk;
    *(void**)(*(char**)blk + 4) = blk;
}
extern void* _gkTinyBlockAllocator;
extern void* _gkSmallBlockAllocator;
extern void* _gkMediumBlockAllocator;
extern void* _gkLargeBlockAllocator;
extern void safe_small_block_allocator_dtor(void*, int);

// 0x80136BCC (260 bytes): x_SmallBlockKill — destroy all four small-block
// allocators and delete their backing buffers.
void x_SmallBlockKill() {
    if (_gkTinyBlockAllocator != 0) {
        void* buf = *(void**)_gkTinyBlockAllocator;
        safe_small_block_allocator_dtor(_gkTinyBlockAllocator, 3);
        _gkTinyBlockAllocator = 0;
        if (buf != 0) {
            __builtin_vec_delete(buf);
        }
    }
    if (_gkSmallBlockAllocator != 0) {
        void* buf = *(void**)_gkSmallBlockAllocator;
        safe_small_block_allocator_dtor(_gkSmallBlockAllocator, 3);
        _gkSmallBlockAllocator = 0;
        if (buf != 0) {
            __builtin_vec_delete(buf);
        }
    }
    if (_gkMediumBlockAllocator != 0) {
        void* buf = *(void**)_gkMediumBlockAllocator;
        safe_small_block_allocator_dtor(_gkMediumBlockAllocator, 3);
        _gkMediumBlockAllocator = 0;
        if (buf != 0) {
            __builtin_vec_delete(buf);
        }
    }
    if (_gkLargeBlockAllocator != 0) {
        void* buf = *(void**)_gkLargeBlockAllocator;
        safe_small_block_allocator_dtor(_gkLargeBlockAllocator, 3);
        _gkLargeBlockAllocator = 0;
        if (buf != 0) {
            __builtin_vec_delete(buf);
        }
    }
}
}

struct HeapBlock {
    HeapBlock* nextFree;
    HeapBlock* prevFree;
    HeapBlock* nextGlobal;
    HeapBlock* prevGlobal;
    unsigned char* start;
    int size;
    int reqSize;
    unsigned short isFree;
    short isHigh;
};

struct BlockAlloc {
    int fields[4];
    int count;
};

extern "C" {
extern const char* x_format(const char*, ...) __asm__("fs__FPCce");
extern void x_fprintf__FPUiPCce(void*, const char*, ...);
extern void (*s_pDumpFunction)(void (*)(const char*));
extern void* PrinterFile;
extern void PrintDumpInfo__FPCc(const char*);
extern HeapBlock* heapHead __asm__("_GlobalHead");
extern unsigned int HighMemHead, LowMemTail;
extern BlockAlloc* tinyBlocks __asm__("_gkTinyBlockAllocator");
extern BlockAlloc* smallBlocks __asm__("_gkSmallBlockAllocator");
extern BlockAlloc* mediumBlocks __asm__("_gkMediumBlockAllocator");
extern BlockAlloc* largeBlocks __asm__("_gkLargeBlockAllocator");

// Prints to the dump file when one is open, else to the console.
static inline void PrintLine(void* file, const char* text) {
    if (file != 0) {
        x_fprintf__FPUiPCce(file, text);
    } else {
        x_printf__FPCce(text);
    }
}

static inline int TotalAllocated() {
    int total = 0;
    for (HeapBlock* block = heapHead; block != 0; block = block->nextGlobal) {
        if (block->isFree == 0) total += block->size;
    }
    return total;
}

static inline int TotalFree() {
    int total = 0;
    for (HeapBlock* block = heapHead; block != 0; block = block->nextGlobal) {
        if (block->isFree == 1) total += block->size;
    }
    return total;
}

static inline int LargestFree() {
    int largest = 0;
    for (HeapBlock* block = heapHead; block != 0; block = block->nextGlobal) {
        if (block->isFree == 1 && block->size > largest) largest = block->size;
    }
    return largest;
}

static inline int SizeBin(int size) {
    int bin = 0;
    while ((size >>= 1) > 0 && bin < 20) bin++;
    return bin;
}

static inline int BlocksInUse(BlockAlloc* allocator) {
    int count = 0;
    if (allocator != 0) count = allocator->count;
    return count;
}

extern "C" {
extern const char lbl_802715C8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802715F4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80271610[] = "";
}

// 0x80136CD0 (2312 bytes): x_DumpHeapInfo__FPCci — x_DumpHeapInfo: print every heap block
// and the block-allocator statistics. H: high memory, B: break in the address
// range, F/R: front/rear waste.
void x_DumpHeapInfo__FPCci(const char*, int) {
    unsigned char* blockEnd = 0;
    int wasted = 0;
    void* file = 0;
    if (s_pDumpFunction != 0) {
        PrinterFile = file;
        s_pDumpFunction(PrintDumpInfo__FPCc);
        PrinterFile = 0;
    }
    HeapBlock* block = heapHead;
    PrintLine(file, x_format("\n"));
    PrintLine(file, x_format("H: HighMem B: Break   F: Front waste   R: Rear waste   HI: Heap Index\n"));
    PrintLine(file, x_format("---------------------------------------------------------------------------------------------\n"));
    PrintLine(file, x_format("\n"));
    PrintLine(file, x_format("Total Allocated Memory : %d \n", TotalAllocated()));
    PrintLine(file, x_format("Total Free Memory      : %d \n", TotalFree()));
    PrintLine(file, x_format("Largest Free Memory      : %d \n", LargestFree()));
    PrintLine(file, x_format("\n"));
    PrintLine(file, x_format("                       /----------------------------------\\\n"));
    PrintLine(file, x_format("                       |       BLOCKS IN GLOBAL HEAP      |\n"));
    PrintLine(file, x_format("----------------------------------------------------------------------------------------------\n"));
    PrintLine(file, x_format("HBFR |  Address   |  BSize  |  USize  |  State   | HI | SeqNum | LNum | FileName\n"));
    PrintLine(file, x_format("----------------------------------------------------------------------------------------------\n"));
    while (block != 0) {
        if (block->isFree == 0 && block->isHigh == 1) {
            PrintLine(file, x_format("H"));
        } else {
            PrintLine(file, x_format("."));
        }
        if (blockEnd != block->start) {
            PrintLine(file, x_format("B"));
        } else {
            PrintLine(file, x_format("."));
        }
        if (block->isFree != 0) {
            PrintLine(file, x_format(".. |"));
        } else {
            if (block->start != (unsigned char*)block) {
                PrintLine(file, x_format("F"));
            } else {
                PrintLine(file, x_format("."));
            }
            if (block->start + block->size != (unsigned char*)block + (((block->reqSize + 31) & ~31) + 32)) {
                PrintLine(file, x_format("R |"));
            } else {
                PrintLine(file, x_format(". |"));
            }
        }
        PrintLine(file, x_format(" 0x%8.8X | %7d | %7d |", block->start, block->size, block->reqSize));
        if (block->isFree == 0) wasted += block->size - block->reqSize;
        blockEnd = block->start + block->size;
        if (block->isFree != 0) {
            PrintLine(file, x_format(" FFFFFFFF | %2d |", SizeBin(block->size)));
        } else {
            PrintLine(file, x_format(" AAAAAAAA | %2d |", block->isHigh));
        }
        PrintLine(file, x_format("\n"));
        block = block->nextGlobal;
    }
    PrintLine(file, x_format("---------------------------------------------------------------------------------------------\n"));
    PrintLine(file, x_format("\nTotal wasted space = %ld bytes\n", wasted));
    PrintLine(file, x_format("HighMemHead = %lu\n", HighMemHead));
    PrintLine(file, x_format("LowMemTail  = %lu\n", LowMemTail));
    PrintLine(file, x_format("Total tiny   block alloc overflows (did not get accelerated) = %ld\n", _TinyBlockOverflows));
    PrintLine(file, x_format("Total small  block alloc overflows (did not get accelerated) = %ld\n", _SmallBlockOverflows));
    PrintLine(file, x_format("Total medium block alloc overflows (did not get accelerated) = %ld\n", _MediumBlockOverflows));
    PrintLine(file, x_format("Total large  block alloc overflows (did not get accelerated) = %ld\n", _LargeBlockOverflows));
    PrintLine(file, x_format("Current tiny   blocks allocated = %ld\n\n", BlocksInUse(tinyBlocks)));
    PrintLine(file, x_format("Current small  blocks allocated = %ld\n\n", BlocksInUse(smallBlocks)));
    PrintLine(file, x_format("Current medium blocks allocated = %ld\n\n", BlocksInUse(mediumBlocks)));
    PrintLine(file, x_format("Current large  blocks allocated = %ld\n\n", BlocksInUse(largeBlocks)));
    if (file != 0) _STDIO_Close(file);
}

struct s_mem_block_hdr {
    s_mem_block_hdr* nextFree;
    s_mem_block_hdr* prevFree;
    s_mem_block_hdr* nextGlobal;
    s_mem_block_hdr* prevGlobal;
    unsigned char* start;
    int size;
    int reqSize;
    short isFree;
    short isHigh;

    void Unlink() {
        prevFree->nextFree = nextFree;
        nextFree->prevFree = prevFree;
        nextFree = 0;
        prevFree = 0;
    }
    void Push(s_mem_block_hdr** head) {
        prevFree = (s_mem_block_hdr*)head;
        nextFree = *head;
        *head = this;
        nextFree->prevFree = this;
    }
    void Reset(int bytes, unsigned char* from) {
        nextFree = 0;
        prevFree = 0;
        start = from;
        size = bytes;
        reqSize = 0;
        isFree = 1;
        isHigh = 0;
    }
    void ResetLinked(int bytes, unsigned char* from, s_mem_block_hdr* prev, s_mem_block_hdr* next) {
        nextFree = 0;
        prevFree = 0;
        start = from;
        size = bytes;
        reqSize = 0;
        isFree = 1;
        isHigh = 0;
        nextGlobal = next;
        prevGlobal = prev;
    }
    void ResetAll(int bytes) {
        nextFree = 0;
        prevFree = 0;
        nextGlobal = 0;
        prevGlobal = 0;
        start = (unsigned char*)this;
        size = bytes;
        reqSize = 0;
        isFree = 1;
        isHigh = 0;
    }
};

struct s_mem_bin {
    s_mem_block_hdr* nextFree;
    s_mem_block_hdr* prevFree;
};
extern s_mem_bin s_mem_bins[] __asm__("FreeHead");
extern s_mem_bin s_mem_active __asm__("HeapHead");
extern s_mem_block_hdr* s_mem_global_head __asm__("_GlobalHead");

// Free-list bin for a block size: floor(log2(size)), at most 20.
static inline int mem_bin_index(int size) {
    int bin = 0;
    while ((size >>= 1) > 0 && bin < 20) {
        bin++;
    }
    return bin;
}

// 0x801375D8 (748 bytes): AllocateBlock__FP11s_mem_blockPUciPCci — split and allocate block at alignedPtr.
s_mem_block_hdr* AllocateBlock__FP11s_mem_blockPUciPCci(s_mem_block_hdr* block, unsigned char* alignedPtr, int reqSize, const char* file, int line) {
    _NumAllocs++;
    unsigned char* tailPtr = alignedPtr + ((reqSize + 31) & ~31);
    s_mem_block_hdr* alloc = (s_mem_block_hdr*)(alignedPtr - 32);
    int tailSize = block->start + block->size - tailPtr;
    int leadSize = (unsigned char*)alloc - block->start;
    block->Unlink();
    s_mem_block_hdr saved = *block;
    alloc->ResetLinked(saved.size, saved.start, saved.prevGlobal, saved.nextGlobal);
    if (alloc->nextGlobal) alloc->nextGlobal->prevGlobal = alloc;
    if (alloc->prevGlobal) alloc->prevGlobal->nextGlobal = alloc;
    else s_mem_global_head = alloc;
    alloc->isFree = 0;
    alloc->reqSize = reqSize;
    alloc->Push(&s_mem_active.nextFree);
    if (leadSize >= MinUsefulBlockSize) {
        s_mem_block_hdr* lead = (s_mem_block_hdr*)alloc->start;
        lead->ResetAll(leadSize);
        alloc->start = (unsigned char*)alloc;
        alloc->size -= leadSize;
        lead->prevGlobal = alloc->prevGlobal;
        if (lead->prevGlobal) lead->prevGlobal->nextGlobal = lead;
        else s_mem_global_head = lead;
        lead->nextGlobal = alloc;
        alloc->prevGlobal = lead;
        lead->Push(&s_mem_bins[mem_bin_index(lead->size)].nextFree);
    }
    if (tailSize >= MinUsefulBlockSize) {
        s_mem_block_hdr* tail = (s_mem_block_hdr*)tailPtr;
        tail->ResetAll(tailSize);
        alloc->size -= tailSize;
        tail->nextGlobal = alloc->nextGlobal;
        if (tail->nextGlobal) tail->nextGlobal->prevGlobal = tail;
        tail->prevGlobal = alloc;
        alloc->nextGlobal = tail;
        tail->Push(&s_mem_bins[mem_bin_index(tail->size)].nextFree);
    }
    HeapAmount += alloc->size;
    return alloc;
}
extern unsigned int lbl_8030AEDC;
extern unsigned int HighMemHead;
extern unsigned int LowMemTail;
extern int NumFrees;

// 0x801378C4 (812 bytes): FreeBlock__FP11s_mem_block — free and coalesce s_mem_block.
void FreeBlock__FP11s_mem_block(void* blkVoid) {
    s_mem_block_hdr* blk = (s_mem_block_hdr*)blkVoid;
    unsigned int cnt1 = lbl_8030AEDC;
    ignore_arena_count__FRCUi(&cnt1);
    if (blk->isHigh == 1 && (unsigned int)blk->start <= HighMemHead && (unsigned int)(blk->start + blk->size) >= HighMemHead) {
        HighMemHead = 0;
        s_mem_block_hdr* walk = blk->nextGlobal;
        while (walk != 0 && HighMemHead == 0) {
            if (walk->isFree == 0 && walk->isHigh == 1) HighMemHead = (unsigned int)walk->start;
            walk = walk->nextGlobal;
        }
    }
    if (blk->isHigh == 0 && (unsigned int)blk->start <= LowMemTail && (unsigned int)(blk->start + blk->size) >= LowMemTail) {
        LowMemTail = 0;
        s_mem_block_hdr* walk = blk->prevGlobal;
        while (walk != 0 && LowMemTail == 0) {
            if (walk->isFree == 0 && walk->isHigh == 0) LowMemTail = (unsigned int)(walk->start + walk->reqSize - 1);
            walk = walk->prevGlobal;
        }
    }
    HeapAmount -= blk->size;
    blk->isFree = 1;
    blk->prevFree->nextFree = blk->nextFree;
    blk->nextFree->prevFree = blk->prevFree;
    blk->nextFree = 0;
    blk->prevFree = 0;
    s_mem_block_hdr* nextG = blk->nextGlobal;
    s_mem_block_hdr* prevG = blk->prevGlobal;
    int sz = blk->size;
    blk = (s_mem_block_hdr*)blk->start;
    blk->Reset(sz, (unsigned char*)blk);
    blk->prevGlobal = prevG;
    blk->nextGlobal = nextG;
    if (nextG != 0) {
        nextG->prevGlobal = blk;
    }
    if (prevG != 0) {
        prevG->nextGlobal = blk;
    } else {
        _GlobalHead = blk;
    }
    NumFrees++;
    s_mem_block_hdr* cur = blk;
    s_mem_block_hdr* prev = cur->prevGlobal;
    s_mem_block_hdr* next = cur->nextGlobal;
    if (prev != 0 && *(unsigned short*)&prev->isFree != 0 && prev->start + prev->size == cur->start) {
        prev->prevFree->nextFree = prev->nextFree;
        prev->nextFree->prevFree = prev->prevFree;
        prev->nextFree = 0;
        prev->prevFree = 0;
        prev->nextGlobal = next;
        if (next != 0) {
            next->prevGlobal = prev;
        }
        prev->size += cur->size;
        cur = prev;
    }
    if (next != 0 && *(unsigned short*)&next->isFree != 0 && cur->start + cur->size == next->start) {
        next->prevFree->nextFree = next->nextFree;
        next->nextFree->prevFree = next->prevFree;
        next->nextFree = 0;
        next->prevFree = 0;
        cur->nextGlobal = next->nextGlobal;
        if (cur->nextGlobal != 0) {
            cur->nextGlobal->prevGlobal = cur;
        }
        cur->size += next->size;
    }
    int b = 0;
    int sz2 = cur->size;
    while ((sz2 >>= 1) > 0 && b < 20) {
        b++;
    }
    cur->prevFree = (s_mem_block_hdr*)(FreeHead + b * 2);
    cur->nextFree = *(s_mem_block_hdr**)(FreeHead + b * 2);
    *(s_mem_block_hdr**)(FreeHead + b * 2) = cur;
    cur->nextFree->prevFree = cur;
    unsigned int cnt2 = lbl_8030AEDC;
    ignore_arena_count__FRCUi(&cnt2);
}
extern void* FreeTail[];
extern const char lbl_80271AC0[];

extern "C" {
extern const char lbl_80271AB0[] = "HeapDump.txt";
extern const char lbl_80271AC0[] = "*** Low memory crossing into high memory! ***\n";
}

// 0x80137BF0 (412 bytes): FindAlignedMemory__FPP11s_mem_blockPPUcii
void FindAlignedMemory__FPP11s_mem_blockPPUcii(void** outBlock, unsigned char** outPtr, int size, int alignShift) {
    unsigned int alignMask = (1u << alignShift) - 1;
    int tmp = ((size + 31) & ~31) + 32;
    int bucket = 0;
    while ((tmp >>= 1) > 0 && bucket < 20) {
        bucket++;
    }
    int i = bucket;
    size = (size + 31) & ~31;
    void* bestBlock = 0;
    unsigned char* bestPtr = 0;
    int checked = 0;
    for (; i <= 20; i++) {
        void* node = FreeHead[i * 2];
        while (node != &FreeTail[i * 2]) {
            int bsize = *(int*)((char*)node + 0x14);
            if (bsize - 32 >= size) {
                unsigned char* aligned = (unsigned char*)node + 32;
                aligned = (unsigned char*)(((unsigned int)aligned + alignMask) & ~alignMask);
                if (aligned + size <= *(unsigned char**)((char*)node + 0x10) + bsize) {
                    if (bestBlock == 0 || (unsigned int)node < (unsigned int)bestBlock) {
                        bestPtr = aligned;
                        bestBlock = node;
                    }
                }
            }
            node = *(void**)node;
            checked++;
        }
    }
    if (HighMemHead != 0 && (unsigned int)bestPtr >= HighMemHead) {
        x_printf__FPCce(lbl_80271AC0);
    }
    if (checked > 10000) {
        x_printf__FPCce("Searched %d blocks\n", checked);
    }
    if (bestBlock != 0) {
        unsigned int top = (unsigned int)bestPtr + (unsigned int)size;
        if (LowMemTail == 0 || top > LowMemTail) {
            LowMemTail = top - 1;
        }
    }
    *outBlock = bestBlock;
    *outPtr = bestPtr;
}
extern void* Allocate__20CSmallBlockAllocatorUi(void*, unsigned int);
extern int _TinyBlockOverflows;
extern int _SmallBlockOverflows;
extern int _MediumBlockOverflows;
extern int _LargeBlockOverflows;
extern int AllowGrowth;
extern int NDonations;
extern void* SysMemPtr[];
extern void* __OSCurrHeap;
extern void* OSAllocFromHeap(void*, int);
extern int MoveBlocksToAuxMemory__Fv();

// 0x80137D8C (812 bytes): x_fn_hmalloc__FiPCci — main heap allocator.
void* x_fn_hmalloc__FiPCci(int size, int alignShift, const char* file, int line) {
retry:
    if (size == 0) {
        return (void*)-16;
    }
    {
        unsigned int cnt = lbl_8030AEDC;
        ignore_arena_count__FRCUi(&cnt);
    }
    if (_gkTinyBlockAllocator != 0 && (unsigned int)size <= *(unsigned int*)((char*)_gkTinyBlockAllocator + 8)) {
        void* p = Allocate__20CSmallBlockAllocatorUi(_gkTinyBlockAllocator, (unsigned int)size);
        if (p != 0) {
            unsigned int cnt = lbl_8030AEDC;
            ignore_arena_count__FRCUi(&cnt);
            return p;
        }
        _TinyBlockOverflows++;
    } else if (_gkSmallBlockAllocator != 0 && (unsigned int)size <= *(unsigned int*)((char*)_gkSmallBlockAllocator + 8)) {
        void* p = Allocate__20CSmallBlockAllocatorUi(_gkSmallBlockAllocator, (unsigned int)size);
        if (p != 0) {
            unsigned int cnt = lbl_8030AEDC;
            ignore_arena_count__FRCUi(&cnt);
            return p;
        }
        _SmallBlockOverflows++;
    } else if (_gkMediumBlockAllocator != 0 && (unsigned int)size <= *(unsigned int*)((char*)_gkMediumBlockAllocator + 8)) {
        void* p = Allocate__20CSmallBlockAllocatorUi(_gkMediumBlockAllocator, (unsigned int)size);
        if (p != 0) {
            unsigned int cnt = lbl_8030AEDC;
            ignore_arena_count__FRCUi(&cnt);
            return p;
        }
        _MediumBlockOverflows++;
    } else if (_gkLargeBlockAllocator != 0 && (unsigned int)size <= *(unsigned int*)((char*)_gkLargeBlockAllocator + 8)) {
        void* p = Allocate__20CSmallBlockAllocatorUi(_gkLargeBlockAllocator, (unsigned int)size);
        if (p != 0) {
            unsigned int cnt = lbl_8030AEDC;
            ignore_arena_count__FRCUi(&cnt);
            return p;
        }
        _LargeBlockOverflows++;
    }
    void* blk;
    unsigned char* ptr;
    FindAlignedMemory__FPP11s_mem_blockPPUcii(&blk, &ptr, size, alignShift);
    if (blk == 0 && AllowGrowth != 0) {
        int grow = 0x100000;
        int need = size + (MinUsefulBlockSize + MinUsefulBlockSize) + 64;
        if (grow < need) {
            grow = need;
        }
        int alignedGrow = (grow + 31) & ~31;
        int i = 0;
        while (i <= 31 && SysMemPtr[i] != 0) {
            i++;
        }
        if (i <= 31) {
            void* mem = OSAllocFromHeap(__OSCurrHeap, alignedGrow);
            SysMemPtr[i] = mem;
            if (mem != 0) {
                x_DonateBlock__FPUci((unsigned int)mem, alignedGrow);
                NDonations++;
                FindAlignedMemory__FPP11s_mem_blockPPUcii(&blk, &ptr, size, alignShift);
            }
        }
    }
    if (blk == 0) {
        if (MoveBlocksToAuxMemory__Fv() != 0) {
            unsigned int cnt = lbl_8030AEDC;
            ignore_arena_count__FRCUi(&cnt);
            goto retry;
        }
        {
            unsigned int cnt = lbl_8030AEDC;
            ignore_arena_count__FRCUi(&cnt);
        }
        goto ret_null;
    }
    blk = AllocateBlock__FP11s_mem_blockPUciPCci((s_mem_block_hdr*)blk, ptr, size, file, line);
    {
        unsigned int cnt = lbl_8030AEDC;
        ignore_arena_count__FRCUi(&cnt);
    }
    if (blk != 0) {
        return (char*)blk + 32;
    }
ret_null:
    return 0;
}

static inline void FindHighAlignedMemory(void** outBlock, unsigned char** outPtr, int size, int alignShift) {
    unsigned int alignMask = (1u << alignShift) - 1;
    int alignedSize = (size + 31) & ~31;
    void* bestBlock = 0;
    unsigned char* bestPtr = 0;
    for (int i = 20; i > 0; i--) {
        void* node = bucket_tails[i][1];
        while (node != &FreeHead[i * 2]) {
            int bsize = *(int*)((char*)node + 0x14);
            if (bsize - 32 >= alignedSize) {
                unsigned char* addr = (unsigned char*)node + bsize - alignedSize;
                addr = (unsigned char*)(((unsigned int)addr + alignMask) & ~alignMask);
                if (addr + alignedSize <= *(unsigned char**)((char*)node + 0x10) + bsize) {
                    if ((unsigned int)node > (unsigned int)bestBlock) {
                        bestPtr = addr;
                        bestBlock = node;
                    }
                }
            }
            node = *(void**)((char*)node + 4);
        }
    }
    if (bestBlock != 0) {
        if ((unsigned int)bestPtr > LowMemTail || (unsigned int)bestPtr > HighMemHead) {
            if (HighMemHead == 0 || (unsigned int)bestPtr < HighMemHead) {
                HighMemHead = (unsigned int)bestPtr;
            }
        } else {
            x_printf__FPCce("*** High memory crossing into low memory! ***\n");
            bestBlock = 0;
            bestPtr = 0;
        }
    }
    *outBlock = bestBlock;
    *outPtr = bestPtr;
}

// 0x801380B8 (484 bytes): x_fn_hmalloc_top__FiPCci — high-memory aligned allocator.
void* x_fn_hmalloc_top__FiPCci(int size, int alignShift, const char* file, int line) {
    if (size == 0) return (void*)-16;
    unsigned int countBefore = lbl_8030AEDC;
    ignore_arena_count__FRCUi(&countBefore);
    s_mem_block_hdr* block;
    unsigned char* ptr;
    FindHighAlignedMemory((void**)&block, &ptr, size, alignShift);
    if (block == 0) {
        return x_fn_hmalloc__FiPCci(size, alignShift, file, line);
        // Unreachable: the out-of-memory retry of x_fn_hmalloc, left behind the return.
        // Retail keeps its two stack slots and reloads the block because of it.
        while (block == 0) {
            if (MoveBlocksToAuxMemory__Fv() != 0) {
                unsigned int count = lbl_8030AEDC;
                ignore_arena_count__FRCUi(&count);
                continue;
            }
            unsigned int count = lbl_8030AEDC;
            ignore_arena_count__FRCUi(&count);
            return 0;
        }
    }
    block = AllocateBlock__FP11s_mem_blockPUciPCci(block, ptr, size, file, line);
    block->isHigh = 1;
    unsigned int countAfter = lbl_8030AEDC;
    ignore_arena_count__FRCUi(&countAfter);
    if (!block) return 0;
    return block + 1;
}
extern int Free__20CSmallBlockAllocatorPv(void*, void*);

// 0x8013829C (192 bytes): x_free__FPv — x_free: ignore -16 and 0, try
// tiny/small/medium/large block allocators, fallback to FreeBlock__FP11s_mem_block(ptr - 32).
void x_free__FPv(void* ptr) {
    if (ptr == (void*)-16 || ptr == 0) {
        return;
    }
    if (_gkTinyBlockAllocator != 0 && Free__20CSmallBlockAllocatorPv(_gkTinyBlockAllocator, ptr) != 0) {
        return;
    }
    if (_gkSmallBlockAllocator != 0 && Free__20CSmallBlockAllocatorPv(_gkSmallBlockAllocator, ptr) != 0) {
        return;
    }
    if (_gkMediumBlockAllocator != 0 && Free__20CSmallBlockAllocatorPv(_gkMediumBlockAllocator, ptr) != 0) {
        return;
    }
    if (_gkLargeBlockAllocator != 0 && Free__20CSmallBlockAllocatorPv(_gkLargeBlockAllocator, ptr) != 0) {
        return;
    }
    FreeBlock__FP11s_mem_block((char*)ptr - 32);
}
// 0x8013835C (48 bytes): DefaultAllocateFunction(unsigned int) —
// x_fn_hmalloc(size, 5, "", 0); lbl_80271610 is a four-byte zero word.
extern const char lbl_80271610[];
extern void* x_fn_hmalloc_tail_ref(void*, int, const char*, int)
    __asm__("x_fn_hmalloc__FiPCci");

void* DefaultAllocateFunction__FUi(unsigned int size) {
    return x_fn_hmalloc_tail_ref((void*)size, 5, lbl_80271610, 0);
}

// 0x8013838C (44 bytes)
void* DefaultDebugAllocateFunction__FUiPCci(unsigned int size, const char* file, int line) {
    return x_fn_hmalloc_tail_ref((void*)size, 5, file, line);
}
extern void (*s_pTerminateFunction)();
extern void* SysMemPtr[32];
extern void OSFreeToHeap(void*, void*);
extern int lbl_802A6678;

// 0x801383B8 (144 bytes): x_MemoryKill__Fv — invoke kill callback if set,
// free up to 32 arenas in SysMemPtr via OSFreeToHeap, ignore arena count,
// and clear lbl_802A6678.
void x_MemoryKill__Fv() {
    if (s_pTerminateFunction != 0) {
        s_pTerminateFunction();
    }
    unsigned int cnt;
    unsigned int* count = &cnt;
    int i;
    for (i = 0; i < 32; i++) {
        if (SysMemPtr[i] != 0) {
            OSFreeToHeap(__OSCurrHeap, SysMemPtr[i]);
        }
    }
    cnt = lbl_8030AEDC;
    ignore_arena_count__FRCUi(count);
    lbl_802A6678 = 0;
}
extern void* __20CSmallBlockAllocatorPvUiUi(void*, void*, unsigned int, unsigned int);

// 0x80138448 (240 bytes): x_SmallBlockInit__FUiUiUiUi — x_SmallBlockInit: allocate backing
// buffers and construct the four CSmallBlockAllocator pools (32/64/96/128 B).
// Name INFERRED (not recovered): describes what the code does.
void x_SmallBlockInit__FUiUiUiUi(unsigned int nTiny, unsigned int nSmall, unsigned int nMed, unsigned int nLarge) {
    void** tinyPool = &_gkTinyBlockAllocator;
    unsigned int szTiny = nTiny << 5;
    void* bufTiny = __nwa__FUi(szTiny);
    void** smallPool = &_gkSmallBlockAllocator;
    unsigned int szSmall = nSmall << 6;
    void** medPool = &_gkMediumBlockAllocator;
    unsigned int szMed = nMed * 96;
    *tinyPool = __20CSmallBlockAllocatorPvUiUi(__nw__FUi(28), bufTiny, szTiny, 32);
    void** largePool = &_gkLargeBlockAllocator;
    unsigned int szLarge = nLarge << 7;
    void* bufSmall = __nwa__FUi(szSmall);
    *smallPool = __20CSmallBlockAllocatorPvUiUi(__nw__FUi(28), bufSmall, szSmall, 64);
    void* bufMed = __nwa__FUi(szMed);
    *medPool = __20CSmallBlockAllocatorPvUiUi(__nw__FUi(28), bufMed, szMed, 96);
    void* bufLarge = __nwa__FUi(szLarge);
    *largePool = __20CSmallBlockAllocatorPvUiUi(__nw__FUi(28), bufLarge, szLarge, 128);
}

// 0x80138538 (56 bytes): x_TotalMemoryFree — sum the sizes (0x14) of the
// _GlobalHead list blocks whose type halfword (0x1C) equals 1; leaf loop,
// retail fuses the null-list exit into beqlr.
unsigned int x_TotalMemoryFree__Fv() {
    char* block = (char*)_GlobalHead;
    unsigned int total = 0;
    while (block) {
        if (*(unsigned short*)(block + 0x1C) == 1) {
            total += *(unsigned int*)(block + 0x14);
        }
        block = *(char**)(block + 0x8);
    }
    return total;
}

int x_TotalAllocatedBlocks__Fv() {
    return _NumAllocs;
}

// 0x8013857C (72 bytes): PrintDumpInfo__FPCc — when the dump FILE* at
// PrinterFile is null, x_printf to stdout; otherwise x_fprintf to it. The
// null case is the fall-through path (retail: cmpwi; bne- over the x_printf
// call into the x_fprintf block).
void PrintDumpInfo__FPCc(const char* text) {
    if (PrinterFile == 0) {
        x_printf__FPCce(text);
    } else {
        x_fprintf__FPUiPCce(PrinterFile, text);
    }
}
// 0x801385C4 (44 bytes): x_DumpHeapInfo2 — x_DumpHeapInfo__FPCci("HeapDump.txt", 0).
extern const char lbl_80271AB0[];

void x_DumpHeapInfo2() {
    x_DumpHeapInfo__FPCci(lbl_80271AB0, 0);
}

// 0x801385F0 (244 bytes): MergeNeighboringFrees__FP11s_mem_block — coalesce adjacent free heap blocks
// (prev at +12, next at +8) when contiguous and marked free (+28 != 0).
void* MergeNeighboringFrees__FP11s_mem_block(void* blk) {
    char* cur = (char*)blk;
    char* prev = *(char**)(cur + 12);
    char* next = *(char**)(cur + 8);
    if (prev != 0 && *(unsigned short*)(prev + 28) != 0 &&
        *(unsigned int*)(prev + 16) + *(unsigned int*)(prev + 20) == *(unsigned int*)(cur + 16)) {
        *(void**)(*(char**)(prev + 4)) = *(void**)prev;
        *(void**)(*(char**)prev + 4) = *(void**)(prev + 4);
        *(void**)prev = 0;
        *(void**)(prev + 4) = 0;
        *(char**)(prev + 8) = next;
        if (next != 0) {
            *(char**)(next + 12) = prev;
        }
        *(unsigned int*)(prev + 20) += *(unsigned int*)(cur + 20);
        cur = prev;
    }
    if (next != 0 && *(unsigned short*)(next + 28) != 0 &&
        *(unsigned int*)(cur + 16) + *(unsigned int*)(cur + 20) == *(unsigned int*)(next + 16)) {
        *(void**)(*(char**)(next + 4)) = *(void**)next;
        *(void**)(*(char**)next + 4) = *(void**)(next + 4);
        *(void**)next = 0;
        *(void**)(next + 4) = 0;
        char* after = *(char**)(next + 8);
        *(char**)(cur + 8) = after;
        if (after != 0) {
            *(char**)(after + 12) = cur;
        }
        *(unsigned int*)(cur + 20) += *(unsigned int*)(next + 20);
    }
    return cur;
}
extern void* x_fn_malloc_align__FiiPCci(void*, int, const char*, int);

// 0x801386E4 (44 bytes): x_fn_malloc__FiPCci — x_fn_malloc_align__FiiPCci(arg1, 5, arg2,
// arg3); retail shuffles b to r5 and c to r6 around the constant 5.
void* x_fn_malloc__FiPCci(void* a, void* b, void* c) {
    return x_fn_malloc_align__FiiPCci(a, 5, (const char*)b, (int)c);
}
extern void* fn_8013875C_ref(void*, int, const char*, int) __asm__("x_fn_malloc_align_top__FiiPCci");

// 0x80138710 (44 bytes): x_fn_malloc_top__FiPCci — x_fn_malloc_align_top__FiiPCci(arg1, 5, arg2, arg3);
// retail shuffles b to r5 and c to r6 around the constant 5.
void* x_fn_malloc_top__FiPCci(void* a, void* b, void* c) {
    return fn_8013875C_ref(a, 5, (const char*)b, (int)c);
}

// 0x8013873C (32 bytes): x_fn_malloc_align__FiiPCci — tail call to x_fn_hmalloc with
// pass-through argument registers (retail sets no arguments before the bl).
// Name INFERRED (not recovered): describes what the code does.
void* x_fn_malloc_align__FiiPCci(void* self, int type, const char* file, int line) {
    return x_fn_hmalloc_tail_ref(self, type, file, line);
}
// 0x8013875C (32 bytes): x_fn_malloc_align_top__FiiPCci
extern "C" void fn_801380B8_ref() __asm__("x_fn_hmalloc_top__FiPCci");

// Name INFERRED (not recovered): describes what the code does.
void x_fn_malloc_align_top__FiiPCci() {
    fn_801380B8_ref();
}

struct ArenaLink {
    int pad[2];
    ArenaLink* next;
    ArenaLink* prev;
    void* owner;
    int size;

    ArenaLink*& Next() { return next; }
};

// 0x8013877C (68 bytes): x_GetHeapLimits__FPPvPPv — walk the _GlobalHead list to its last
// node (node->next == 0), then store the head at out1 and tail + tail[0x14]
// (the tail's size field) at out2.
// Name INFERRED (not recovered): describes what the code does.
void x_GetHeapLimits__FPPvPPv(void** out1, void** out2) {
    ArenaLink* cur = (ArenaLink*)_GlobalHead;
    while (cur != 0) {
        ArenaLink* next = cur->next;
        if (next == 0) break;
        cur = cur->Next();
    }
    *out1 = _GlobalHead;
    *out2 = (char*)cur + cur->size;
}

// 0x801387C0 (8 bytes): x_GetHeapState__Fv — li r3, 0: returns null/zero
// Name INFERRED (not recovered): describes what the code does.
void* x_GetHeapState__Fv(void) {
    return 0;
}

// 0x801387C8 (100 bytes): x_GetFirstFreeBlock__FPPvPiPi — walk the _GlobalHead list for a node
// whose short at +28 is 0; on success store node+32, node[5], and -1.
// Name INFERRED (not recovered): describes what the code does.
int x_GetFirstFreeBlock__FPPvPiPi(int* out1, int* out2, int* out3) {
    void* node = _GlobalHead;
    while (node != 0) {
        if (*(unsigned short*)((char*)node + 28) == 0) {
            *out1 = (int)((char*)node + 32);
            *out2 = ((int*)node)[5];
            *out3 = -1;
            return 1;
        }
        node = ((void**)node)[2];
    }
    *out1 = 0;
    *out2 = 0;
    *out3 = 0;
    return 0;
}

// 0x8013882C (92 bytes): x_GetNextFreeBlock__FPvPPvPiPi — walk the list whose head is at
// self-24 for a node whose short at +28 is 0; on success store node+32,
// node[5], and -1.
// Name INFERRED (not recovered): describes what the code does.
int x_GetNextFreeBlock__FPvPPvPiPi(void* self, int* out1, int* out2, int* out3) {
    void* node = *(void**)((char*)self - 24);
    while (node != 0) {
        if (*(unsigned short*)((char*)node + 28) == 0) {
            *out1 = (int)((char*)node + 32);
            *out2 = ((int*)node)[5];
            *out3 = -1;
            return 1;
        }
        node = ((void**)node)[2];
    }
    *out1 = 0;
    *out2 = 0;
    *out3 = 0;
    return 0;
}
// A non-variadic declaration is required: a variadic function-pointer call
// makes ProDG emit a retail-absent crclr before blrl (probe 2026-12-19).
extern void* (*MemoryHandlers)(unsigned int);

// 0x80138888 (44 bytes): __nw__FUi — operator new(unsigned int): tail call
// through the MemoryHandlers function pointer (.data word).
void* __nw__FUi(unsigned int size) {
    return MemoryHandlers(size);
}

// 0x801388B4 (44 bytes): operator new[](unsigned int)
void* __nwa__FUi(unsigned int size) {
    return MemoryHandlers(size);
}
extern void (*PTR_x_free_00384f48)(void*);

// 0x801388E0 (44 bytes): __builtin_delete — operator delete(void*): tail
// call through the x_free handler pointer (.data word).
void __builtin_delete(void* p) {
    PTR_x_free_00384f48(p);
}
extern void* (*s_pDebugAllocateFunction)(unsigned int, const char*, int);

// 0x8013890C (44 bytes): operator new[] with the place of the call
void* __nwa__FUiPCci(unsigned int size, const char* tag, int detail) {
    return s_pDebugAllocateFunction(size, tag, detail);
}
}

// 0x80138938 (44 bytes)
void operator delete[](void* memory) {
    PTR_x_free_00384f48(memory);
}

// No code of the game reads these
extern "C" {
extern const char lbl_80271B34[] = "memfail.txt";
extern const char lbl_80271B40[] = "memfrag.txt";
extern const char lbl_80271B4C[] = "w";
extern const char lbl_80271B50[] = "%10ld = %8ld";
extern const char lbl_80271B60[] = "       [ %10ld ]\n";
extern const char lbl_80271B74[] = "\n\nSmall Allocation Count\n----------------------\n\n";
extern const char lbl_80271BA8[] = "%4ld  : %ld\n";
extern const char lbl_80271BB8[] = "\n\nDone\n";
}

// The variables of this file
void* global_head;
int high_mem_head;
int low_mem_tail;
void* bucket_heads[21][2];
void* bucket_tails[21][2];
void* active_head[2];
void* active_tail[2];
int arena_free;
int HeapAmount;
int _NumAllocs;
int NumFrees;
int MinUsefulBlockSize;
int _TinyBlockOverflows;
int _SmallBlockOverflows;
int _MediumBlockOverflows;
int _LargeBlockOverflows;
int init_done;

// The functions that allocate and free, and the block allocators
extern "C" {
void* (*MemoryHandlers)(unsigned int) = DefaultAllocateFunction__FUi;
void* (*s_pDebugAllocateFunction)(unsigned int, const char*, int) = DefaultDebugAllocateFunction__FUiPCci;
void (*PTR_x_free_00384f48)(void*) = x_free__FPv;
void (*s_pDumpFunction)(void (*)(const char*)) = 0;
void (*s_pTerminateFunction)() = 0;
int lbl_802A6678 = 0;
int AllowGrowth = 0;
void* _gkTinyBlockAllocator = 0;
void* _gkSmallBlockAllocator = 0;
void* _gkMediumBlockAllocator = 0;
void* _gkLargeBlockAllocator = 0;
int NDonations = 0;
void* SysMemPtr[32] = {0};
void* PrinterFile = 0;
}
