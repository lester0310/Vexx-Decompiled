#include "bucket_pool.hpp"
extern "C" void fn_8020858C(MemoryBucket *bucket)
{
    BucketPageList *list = &bucket->empty;
    BucketPage *first = list->head;
    if (first) {
        BucketPage *page = first;
        do {
            BucketPage *next = page->next;
            if (!page->arena || !page->arena->Free(page)) delete[] reinterpret_cast<char *>(page);
            page = next;
        } while (page != first);
    }
    list->head = 0;
    list->count = 0;
}
