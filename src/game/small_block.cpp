#include "small_block.hpp"
#ifndef TARGET_GC
#include <stdexcept>
#endif

#ifdef TARGET_GC
extern void ignore_arena_count(const unsigned int &) __asm__("ignore_arena_count__FRCUi");
#else
static inline void ignore_arena_count(const unsigned int &) {}
#endif
CSmallBlockAllocator::~CSmallBlockAllocator()
{
    unsigned int count = bytes / block_bytes;
    ignore_arena_count(count);
    // Original destruction walks the free chain; backing storage belongs to
    // the caller and is released separately by the pool owner.
    void *cursor = free_head;
    while (cursor) cursor = *static_cast<void **>(cursor);
}

void *CSmallBlockAllocator::Allocate(unsigned int size)
{
    if (size <= block_bytes) {
        void *result = free_head;
        if (result) {
            unsigned int next_used = used + 1;
            free_head = *static_cast<void **>(result);
            used = next_used;
            if (peak < next_used) peak = next_used;
            --available;
            return result;
        }
    }
    return 0;
}

int CSmallBlockAllocator::Free(void *pointer)
{
    game_size_t address = reinterpret_cast<game_size_t>(pointer);
    game_size_t first = reinterpret_cast<game_size_t>(base);
    game_size_t last = first + bytes - block_bytes;
    if (address >= first && address <= last) {
        *static_cast<void **>(pointer) = free_head;
        free_head = pointer;
        --used;
        ++available;
        return 1;
    }
    return 0;
}
