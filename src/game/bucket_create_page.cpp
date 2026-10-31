#include "bucket_pool.hpp"
extern "C" BucketPage *fn_8020838C(MemoryBucket *bucket)
{
    BucketPage *page = fn_80207978(bucket->payload_bytes, bucket->blocks_per_page, bucket->arena);
    page->next = page;
    page->previous = page;
    return page;
}
