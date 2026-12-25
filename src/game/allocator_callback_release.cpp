#include "allocator_callbacks.hpp"
#ifndef TARGET_GC
#include <limits>
#include <new>
#endif
extern void *game_allocate_bytes(game_size_t size) __asm__("__nwa__FUiPCci");

extern "C" void fn_80159810(void *pointer)
{
    if (pointer) {
        char *block = static_cast<char *>(pointer) - allocator_header_size;
        if (*reinterpret_cast<unsigned int *>(block) <= 256) {
            Delete__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FPv(lbl_802A79D8, block);
        } else if (block) {
            delete[] block;
        }
    }
}

