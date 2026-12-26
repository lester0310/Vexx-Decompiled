// Vexx (GJXP51) - CMemoryBucket: memory for many objects of one size, in pages
// Range: 0x80207978 - 0x8020860C (3220 bytes, 11 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x802896E0-0x80289AF8, so the strings must stay literals.
#ifdef TARGET_GC
#pragma implementation "memory_bucket.hpp"
#endif
#include "memory_bucket.hpp"
#ifdef TARGET_GC
#include "platform_game_varargs.hpp"
#else
#include <cstdarg>
#include <cstdio>
#include <limits>
#include <new>
#endif

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802896E0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028970C[] = "OS HALTED in DebugHalt()\n";
}

class CDebugI {
public:
    void Print(int channel, const char* format, ...) __asm__("Print__7CDebugIFiPCce");
};

extern "C" {
PrintFunction print_function;  // where the statistics go; 0 is the debug output
extern CDebugI lbl_80309C00;
#ifdef TARGET_GC
int vsprintf(char* buffer, const char* format, PlatformVaState* arguments);
#endif
}
void Print(const char* format, ...);  // prints one line of the statistics

extern void *game_allocate_bytes(game_size_t size) __asm__("__nwa__FUi");
#ifdef TARGET_GC
extern const unsigned int &maximum_unsigned(const unsigned int &, const unsigned int &) __asm__("maximum_unsigned__FRCUiRCUi");
extern int bucket_diagnostic(const char *, ...) __asm__("x_printf__FPCce");
#else
static inline const unsigned int &maximum_unsigned(const unsigned int &a, const unsigned int &b) { return a > b ? a : b; }
#endif

// 0x80207978 (280 bytes): makes a page with its list of free blocks. A capacity of 0 fills about 4 KB.
extern "C" BucketPage *Construct__12CMemoryChunkFUiUi(unsigned int payload, unsigned int capacity, CSmallBlockAllocator *arena)
{
    unsigned int stride = ((payload + bucket_alignment - 1) & ~(bucket_alignment - 1)) + bucket_slot_prefix;
    if (!capacity) {
        unsigned int one = 1;
        unsigned int possible = 3968 / stride;
        capacity = maximum_unsigned(one, possible);
    }
    unsigned int header = (sizeof(BucketPage) + bucket_alignment - 1) & ~(bucket_alignment - 1);
#ifndef TARGET_GC
    if (capacity > (std::numeric_limits<unsigned int>::max() - header) / stride) throw std::bad_alloc();
#endif
    unsigned int bytes = stride * capacity + header;
    BucketPage *page = 0;
    if (arena) {
        if (bytes <= arena->block_bytes) page = static_cast<BucketPage *>(arena->Allocate(arena->block_bytes));
#ifdef TARGET_GC
        if (!page) bucket_diagnostic("*** GAME ALLOCATOR OVRRUN!!! ***\n");
#endif
    }
    if (!page) page = static_cast<BucketPage *>(game_allocate_bytes(bytes));
#ifndef TARGET_GC
    if (!page) throw std::bad_alloc();
#endif
    page->payload_bytes = payload;
    page->capacity = capacity;
    page->used = 0;
    page->next = 0;
    page->previous = 0;
    page->arena = arena;
    char *cursor = reinterpret_cast<char *>(page) + header;
    page->free_head = reinterpret_cast<BucketSlot *>(cursor);
    unsigned int remaining = capacity;
    while (remaining > 1) {
        BucketSlot *slot = reinterpret_cast<BucketSlot *>(cursor);
        --remaining;
        cursor += stride;
        slot->owner = page;
        slot->next_free = reinterpret_cast<BucketSlot *>(cursor);
    }
    BucketSlot *last = reinterpret_cast<BucketSlot *>(cursor);
    last->owner = page;
    last->next_free = 0;
    return page;
}

// In a struct, because GCC would keep a second copy of a plain array. It has the alignment of a text.
struct NewLine {
    char m_text[4];
} __attribute__((aligned(4)));
// Of a function that printed the addresses in a bucket, which the original linker removed
extern "C" {
extern const char lbl_8028974C[] = " %08x";
extern const NewLine lbl_80289754 = {"\n"};  // ShowIntro uses it too
extern const char lbl_80289758[] = "====== Bucket:\n";
extern const char lbl_80289768[] = "----- unused:\n";
extern const char lbl_80289778[] = "----- full:\n";
extern const char lbl_80289788[] = "----- partly:\n";
}

// 0x80207A90 (336 bytes): frees the pages of the three lists
CMemoryBucket::~CMemoryBucket() {}

static inline void *pop_slot(BucketPage *page)
{
    void *result;
    BucketSlot *slot = page->free_head;
    if (slot) {
        page->free_head = slot->next_free;
        ++slot->owner->used;
        result = reinterpret_cast<char *>(slot) + bucket_slot_prefix;
    } else {
        result = 0;
    }
    return result;
}

// 0x80207BE0 (536 bytes)
void *CMemoryBucket::New()
{
    void *result;
    if (BucketPage *page = m_partial.m_first) {
        result = pop_slot(page);
        if (page->used >= page->capacity) {
            m_partial.Remove(page);
            m_full.Add(page);
        }
    } else if (BucketPage *empty_page = m_empty.m_first) {
        result = pop_slot(empty_page);
        m_empty.Remove(empty_page);
        m_partial.Add(empty_page);
    } else {
        BucketPage *new_page = Construct__12CMemoryChunkFUiUi(m_payloadBytes, m_blocksPerPage, m_arena);
        new_page->next = new_page;
        new_page->previous = new_page;
        result = pop_slot(new_page);
        m_partial.Add(new_page);
    }
    return result;
}

// 0x80207DF8 (388 bytes)
void CMemoryBucket::Delete(void *pointer)
{
    if (pointer) {
        BucketSlot *slot = reinterpret_cast<BucketSlot *>(static_cast<char *>(pointer) - bucket_slot_prefix);
        BucketPage *page = slot->owner;
        unsigned int previous_used = page->used;
        BucketSlot *previous_free = page->free_head;
        unsigned int capacity = page->capacity;
        --page->used;
        slot->next_free = previous_free;
        page->free_head = slot;
        if (previous_used >= capacity) {
            m_full.Remove(page);
            m_partial.Add(page);
        } else if (page->used == 0) {
            m_partial.Remove(page);
            CPageList *empty = &m_empty;
            if (m_retainedEmpty && empty->m_count >= m_retainedEmpty) {
                if (!page->arena || !page->arena->Free(page)) delete[] reinterpret_cast<char *>(page);
            } else {
                m_empty.Add(page);
            }
        }
    }
}

// 0x80207F7C (224 bytes)
void Print(const char* format, ...) {
    char text[4000];
#ifdef TARGET_GC
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    vsprintf(text, format, arguments);
    platform_va_end(arguments);
#else
    va_list arguments;
    va_start(arguments, format);
    std::vsnprintf(text, sizeof(text), format, arguments);
    va_end(arguments);
#endif
    if (!print_function)
        lbl_80309C00.Print(0, "%s", text);
    else
        print_function(text);
}

// 0x8020838C - 0x8020860C: small functions, inline in the original. They stand here because the texts of ShowIntro come before those of ShowStats.
inline BucketPage* CMemoryBucket::NewChunk() {
    BucketPage* page = Construct__12CMemoryChunkFUiUi(m_payloadBytes, m_blocksPerPage, m_arena);
    page->next = page;
    page->previous = page;
    return page;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
inline int CMemoryBucket::HasFreeChunk() {
    if (m_empty.m_count || m_partial.m_count) return 1;
    CSmallBlockAllocator* arena = m_arena;
    if (arena && arena->available * arena->block_bytes) return 1;
    return 0;
}

inline void CMemoryBucket::ShowIntro(int isDetailed, PrintFunction print) {
    print_function = print;
    if (isDetailed) {
        Print("+---------------------------------------------------+\n");
        Print("| Detailed statistics for memory bucket allocations |\n");
        Print("+---------------------------------------------------+\n");
    } else {
        Print("+----------------+\n");
        Print("| Memory buckets |\n");
        Print("+----------------+\n");
        Print(lbl_80289754.m_text);
        Print(" Each item represents a single allocation, such as x_new CLink\n");
        Print(" Each chunk is a contiguous set of items with %i bytes of overhead at the beginning.\n", sizeof(BucketPage));
        Print(" Each bucket is a collection of chunks with %i bytes of overhead.\n", sizeof(CMemoryBucket));
        Print(lbl_80289754.m_text);
        Print("Legend:\n");
        Print(" . Chunk is completely free\n");
        Print(" - Chunk is 50-99 percent free\n");
        Print(" / Chunk is 1-49 percent free\n");
        Print(" @ Chunk is completely used\n");
        Print(lbl_80289754.m_text);
        Print("Item         Items/  Used    Free    Total  Total     Max   Memory \n");
        Print("size Chunks  Chunk   Items   Items   Items  # new   in use  (bytes)\n");
        Print("---- ------ ------- ------- ------- ------- ------- ------- -------\n");
    }
    print_function = 0;
}

inline void CMemoryBucket::Flush() { m_empty.Free(); }

// 0x8020805C (628 bytes)
// One line of totals, or a picture of all chunks and one line for each.
void CMemoryBucket::ShowStats(int isDetailed, PrintFunction print) const {
    print_function = print;
    int total = 0;
    const CPageList* const lists[4] = { &m_empty, &m_full, &m_partial, 0 };
    int chunks = 0;
    int used = 0;
    int memory = 0;  // never counted
    int capacity = 0;
    for (const CPageList* const* list = lists; *list; ++list) {
        const BucketPage* first = (*list)->m_first;
        const BucketPage* page = first;
        if (first) {
            do {
                ++chunks;
                used += page->used;
                total += page->capacity;
                capacity = page->capacity;
                page = page->next;
            } while (page != first);
        }
    }
    if (!isDetailed) {
        Print("%4i %6i %7i %7i %7i %7i %7i %7i %7i\n", m_payloadBytes, chunks, capacity, used, total - used, total, 0, 0, memory);
    } else {
        char picture[1000];
        char* p = picture;
        int size = -1;
        char* end = picture + sizeof(picture);
        for (const CPageList* const* list = lists; *list; ++list) {
            const BucketPage* first = (*list)->m_first;
            const BucketPage* page = first;
            if (first) {
                do {
                    unsigned int free = page->capacity - page->used;
                    unsigned int percent = free * 100 / page->capacity;
                    if (free != page->capacity) {
                        if (free != 0) {
                            if (percent >= 50)
                                *p = '-';
                            else
                                *p = '/';
                        } else {
                            *p = '@';
                        }
                    } else {
                        *p = '.';
                    }
                    ++p;
                    size = page->payload_bytes;
                    page = page->next;
                } while (page != first && p < end);
            }
        }
        *p = 0;
        Print(" Used  Free  Total [Item size: %4i] Depiction: %s\n", size, picture);
        Print(" ----- ----- ----- \n");
        for (const CPageList* const* list = lists; *list; ++list) {
            const BucketPage* first = (*list)->m_first;
            const BucketPage* page = first;
            if (first) {
                do {
                    Print(" %5i %5i %5i\n", page->used, page->capacity - page->used, page->capacity);
                    page = page->next;
                } while (page != first);
            }
        }
    }
    print_function = 0;
}

// NewChunk, for the constructor: GCC would expand it there.
BucketPage* MakePage(CMemoryBucket*) __asm__("NewChunk__13CMemoryBucketCFv");

// 0x802082D0 (188 bytes): the new bucket gets `reserved` empty pages.
// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
CMemoryBucket::CMemoryBucket(unsigned int payloadBytes, unsigned int blocksPerPage, int reserved, unsigned int retainedEmpty, CSmallBlockAllocator* arena) {
    m_payloadBytes = payloadBytes;
    m_blocksPerPage = blocksPerPage;
    m_retainedEmpty = retainedEmpty;
    m_arena = arena;
    for (; reserved; --reserved) m_empty.Add(MakePage(this));
}
