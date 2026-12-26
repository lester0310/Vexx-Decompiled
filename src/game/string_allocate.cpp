#include "allocator_callbacks.hpp"
#ifndef TARGET_GC
#include <limits>
#include <new>
#endif
extern void *game_allocate_bytes(game_size_t size) __asm__("__nwa__FUi");

// Name INFERRED (not recovered): describes what the code does.
extern "C" void *vexx_string_allocate__FUi(unsigned int size)
{
#ifndef TARGET_GC
    if (size > std::numeric_limits<unsigned int>::max() - allocator_header_size) throw std::bad_alloc();
#endif
    unsigned int total = size + allocator_header_size;
    void *block;
    if (total <= 256)
        block = New__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FUi(lbl_802A79DC, total);
    else
        block = 0;
    // A separate local for the merged result makes combine emit the
    // record-form move (mr. r3,r3) that retail uses for the null test.
    void *result = block;
    if (!result)
        result = game_allocate_bytes(total);
#ifndef TARGET_GC
    if (!result) throw std::bad_alloc();
#endif
    *static_cast<unsigned int *>(result) = total;
    return static_cast<char *>(result) + allocator_header_size;
}
