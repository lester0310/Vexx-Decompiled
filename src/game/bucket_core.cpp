#include "bucket_pool.hpp"

static inline void remove_page(BucketPageList &list, BucketPage *page)
{
    BucketPage *next = page->next;
    BucketPage *previous = page->previous;
    previous->next = next;
    next->previous = previous;
    --list.count;
    if (page == list.head) list.head = list.count ? page->next : 0;
}
static inline void add_page(BucketPageList &list, BucketPage *page)
{
    BucketPage *head = list.head;
    if (!head) {
        list.head = page;
        page->next = page;
        page->previous = page;
    } else {
        BucketPage *previous = head->previous;
        page->next = head;
        page->previous = previous;
        head->previous = page;
        previous->next = page;
    }
    ++list.count;
}
static inline void *pop_slot(BucketPage *page)
{
    void *result;
    BucketSlot *slot = page->free_head;
    if (slot) {
        page->free_head = slot->next_free;
        ++slot->owner->used;
        result = reinterpret_cast<char *>(slot) + bucket_slot_prefix;
    } else {
        result = 0;
    }
    return result;
}
extern "C" void *New__13CMemoryBucketFv(MemoryBucket *bucket)
{
    void *result;
    if (BucketPage *page = bucket->partial.head) {
        result = pop_slot(page);
        if (page->used >= page->capacity) {
            remove_page(bucket->partial, page);
            add_page(bucket->full, page);
        }
    } else if (BucketPage *empty_page = bucket->empty.head) {
        result = pop_slot(empty_page);
        remove_page(bucket->empty, empty_page);
        add_page(bucket->partial, empty_page);
    } else {
        BucketPage *new_page = fn_80207978(bucket->payload_bytes, bucket->blocks_per_page, bucket->arena);
        new_page->next = new_page;
        new_page->previous = new_page;
        result = pop_slot(new_page);
        add_page(bucket->partial, new_page);
    }
    return result;
}

extern "C" void Delete__13CMemoryBucketFPv(MemoryBucket *bucket, void *pointer)
{
    if (pointer) {
        BucketSlot *slot = reinterpret_cast<BucketSlot *>(static_cast<char *>(pointer) - bucket_slot_prefix);
        BucketPage *page = slot->owner;
        unsigned int previous_used = page->used;
        BucketSlot *previous_free = page->free_head;
        unsigned int capacity = page->capacity;
        --page->used;
        slot->next_free = previous_free;
        page->free_head = slot;
        if (previous_used >= capacity) {
            remove_page(bucket->full, page);
            add_page(bucket->partial, page);
        } else if (page->used == 0) {
            remove_page(bucket->partial, page);
            BucketPageList *empty = &bucket->empty;
            if (bucket->retained_empty && empty->count >= bucket->retained_empty) {
                if (!page->arena || !page->arena->Free(page)) delete[] reinterpret_cast<char *>(page);
            } else {
                add_page(bucket->empty, page);
            }
        }
    }
}

