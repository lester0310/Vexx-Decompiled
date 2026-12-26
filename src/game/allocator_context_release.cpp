#include "allocator_callbacks.hpp"
#include "vexx_allocator.hpp"

void CVexxGameAllocator::Delete(void *pointer)
{
    char *block = static_cast<char *>(pointer);
    if (block) {
        // Reading the size through a separate typed view keeps the header load
        // and the pointer adjustment apart (retail has lwz + addi, not lwzu).
        unsigned int *header = static_cast<unsigned int *>(pointer);
        block -= allocator_header_size;
        if (header[-1] <= 256) {
            Delete__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FPv(vexx_memory_pool, block);
        } else if (block) {
            delete[] block;
        }
    }
}
