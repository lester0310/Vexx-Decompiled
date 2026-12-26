#include "allocator_callbacks.hpp"
#ifndef TARGET_GC
#include <limits>
#include <new>
#endif
extern void *game_allocate_bytes(game_size_t size) __asm__("__nwa__FUi");

extern "C" void vexx_deallocate__FPv(void *pointer)
{
    if (pointer) {
        char *block = static_cast<char *>(pointer) - allocator_header_size;
        if (*reinterpret_cast<unsigned int *>(block) <= 256) {
            Delete__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FPv(vexx_memory_pool, block);
        } else if (block) {
            delete[] block;
        }
    }
}

