#include "bucket_pool.hpp"
#ifndef TARGET_GC
#include <limits>
#include <new>
#endif
extern void *game_allocate_bytes(game_size_t size) __asm__("__nwa__FUiPCci");
#ifdef TARGET_GC
extern const unsigned int &maximum_unsigned(const unsigned int &, const unsigned int &) __asm__("maximum_unsigned__FRCUiRCUi");
extern char lbl_80289728[];
extern int bucket_diagnostic(const char *, ...) __asm__("x_printf__FPCce");
#else
static inline const unsigned int &maximum_unsigned(const unsigned int &a, const unsigned int &b) { return a > b ? a : b; }
#endif
extern "C" BucketPage *fn_80207978(unsigned int payload, unsigned int capacity, CSmallBlockAllocator *arena)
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
        if (!page) bucket_diagnostic(lbl_80289728);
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
