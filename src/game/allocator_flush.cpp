#include "allocator_lifecycle.hpp"
#include "bucket_pool.hpp"
#include "vexx_allocator.hpp"

void CVexxGameAllocator::Flush()
{
    Flush__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_Fv(static_cast<MemoryBucketPool *>(lbl_802A79D8));
    Flush__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_Fv(static_cast<MemoryBucketPool *>(lbl_802A79DC));
}

// Prints the statistics of both pools with the default output function.
extern "C" void ShowPoolStats(const void *pool, int item_size, void (*print)(const char *));
void CVexxGameAllocator::ShowStatistics()
{
    ShowPoolStats(lbl_802A79D8, 1, 0);
    ShowPoolStats(lbl_802A79DC, 1, 0);
}
