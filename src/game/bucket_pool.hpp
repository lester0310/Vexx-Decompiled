#ifndef GAME_BUCKET_POOL_HPP
#define GAME_BUCKET_POOL_HPP
#include "small_block.hpp"
#ifndef TARGET_GC
#include <cstddef>
#endif

struct BucketPage;
struct BucketSlot {
    BucketPage *owner;
#ifndef TARGET_GC
    // Align the returned payload and the reused free-list pointer on Linux.
    unsigned char padding[alignof(std::max_align_t) - sizeof(void *)];
#endif
    BucketSlot *next_free;
};
#ifdef TARGET_GC
enum { bucket_slot_prefix = 4, bucket_alignment = 4 };
#else
enum { bucket_slot_prefix = alignof(std::max_align_t), bucket_alignment = alignof(std::max_align_t) };
#endif
struct BucketPage {
    BucketSlot *free_head;
    unsigned int used;
    BucketPage *next;
    BucketPage *previous;
    unsigned int payload_bytes;
    unsigned int capacity;
    unsigned int unknown_18;
    CSmallBlockAllocator *arena;
};
struct BucketPageList {
    BucketPage *head;
    unsigned int count;
};
struct MemoryBucket {
    unsigned int payload_bytes;
    unsigned int blocks_per_page;
    unsigned int retained_empty;
    BucketPageList empty;
    BucketPageList full;
    BucketPageList partial;
    CSmallBlockAllocator *arena;
};
struct MemoryBucketPool {
    unsigned int maximum;
    unsigned int bucket_count;
    unsigned int unknown_8;
    MemoryBucket **buckets;
    CSmallBlockAllocator *arena;
#ifndef TARGET_GC
    char *owned_storage;
    CSmallBlockAllocator *owned_arena;
#endif
};

extern "C" {
BucketPage *Construct__12CMemoryChunkFUiUi(unsigned int payload, unsigned int capacity, CSmallBlockAllocator *arena);
void *New__13CMemoryBucketFv(MemoryBucket *bucket);
void Delete__13CMemoryBucketFPv(MemoryBucket *bucket, void *pointer);
BucketPage *NewChunk__13CMemoryBucketCFv(MemoryBucket *bucket);
int HasFreeChunk__13CMemoryBucketCFv(MemoryBucket *bucket);
void Flush__13CMemoryBucketFv(MemoryBucket *bucket);
void *New__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FUi(void *pool, unsigned int size);
void Delete__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FPv(void *pool, void *pointer);
void Flush__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_Fv(MemoryBucketPool *pool);
}

// Linux construction helpers expose geometry; original pool construction and
// optional reserved-memory ownership are recovered separately.
#ifndef TARGET_GC
MemoryBucketPool *create_bucket_pool(unsigned int maximum = 256,
    unsigned int blocks_per_page = 0, unsigned int retained_empty = 0,
    CSmallBlockAllocator *arena = nullptr);
void destroy_bucket_pool(MemoryBucketPool *pool);
#endif
#endif
