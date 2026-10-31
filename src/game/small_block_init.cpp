#include "small_block.hpp"
#ifndef TARGET_GC
#include <stdexcept>
#endif

CSmallBlockAllocator::CSmallBlockAllocator(void *memory, unsigned int size, unsigned int block)
    : base(static_cast<char *>(memory)),
      bytes(size),
      block_bytes(block),
      used(0),
      peak(0),
      available(size / block)
{
    char *cursor = static_cast<char *>(memory);
    free_head = cursor;
    for (unsigned int i = 0; i < available; ++i) {
        char *next = cursor + block_bytes;
        *reinterpret_cast<char **>(cursor) = next;
        cursor = next;
    }
    cursor -= block_bytes;
    *reinterpret_cast<void **>(cursor) = 0;
}

