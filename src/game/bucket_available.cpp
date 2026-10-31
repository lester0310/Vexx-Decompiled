#include "bucket_pool.hpp"
extern "C" int fn_802083C8(MemoryBucket *bucket)
{
    if (bucket->empty.count || bucket->partial.count) return 1;
    CSmallBlockAllocator *arena = bucket->arena;
    if (arena && arena->available * arena->block_bytes) return 1;
    return 0;
}
