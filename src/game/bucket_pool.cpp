#include "bucket_pool.hpp"
extern "C" void *New__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FUi(void *opaque, unsigned int size)
{
    MemoryBucketPool *pool = static_cast<MemoryBucketPool *>(opaque);
#ifndef TARGET_GC
    // The original callback never requests zero; avoid its unsigned index
    // underflow when this lower-level interface is used directly on Linux.
    if (!size || ((size - 1) >> 3) >= pool->bucket_count) return 0;
#endif
    void *result = 0;
    if (size <= pool->maximum) {
        unsigned int index = (size - 1) >> 3;
        if (!HasFreeChunk__13CMemoryBucketCFv(pool->buckets[index])) {
            unsigned int candidate = index + 1;
            for (; candidate < pool->bucket_count && candidate <= index + 5 && !result; ++candidate) {
                if (HasFreeChunk__13CMemoryBucketCFv(pool->buckets[candidate])) result = New__13CMemoryBucketFv(pool->buckets[candidate]);
            }
            if (!result) result = New__13CMemoryBucketFv(pool->buckets[index]);
        } else {
            result = New__13CMemoryBucketFv(pool->buckets[index]);
        }
    }
    return result;
}
extern "C" void Delete__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FPv(void *opaque, void *pointer)
{
    MemoryBucketPool *pool = static_cast<MemoryBucketPool *>(opaque);
    if (pointer) {
        BucketPage *page = *reinterpret_cast<BucketPage **>(static_cast<char *>(pointer) - bucket_slot_prefix);
        unsigned int index = (page->payload_bytes - 1) >> 3;
        Delete__13CMemoryBucketFPv(pool->buckets[index], pointer);
    }
}
extern "C" void Flush__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_Fv(MemoryBucketPool *pool)
{
    for (unsigned int i = 0; i < pool->bucket_count; ++i) Flush__13CMemoryBucketFv(pool->buckets[i]);
}
