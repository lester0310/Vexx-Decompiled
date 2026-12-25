#include "allocator_lifecycle.hpp"
#include "bucket_pool.hpp"
extern "C" void fn_80159A3C()
{
    Flush__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_Fv(static_cast<MemoryBucketPool *>(lbl_802A79D8));
    Flush__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_Fv(static_cast<MemoryBucketPool *>(lbl_802A79DC));
}

// Prints the statistics of both pools with the default output function.
extern "C" void ShowPoolStats(const void *pool, int item_size, void (*print)(const char *));
extern "C" void fn_80159A70()
{
    ShowPoolStats(lbl_802A79D8, 1, 0);
    ShowPoolStats(lbl_802A79DC, 1, 0);
}
