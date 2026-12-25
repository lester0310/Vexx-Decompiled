#include "uncompressed_animation_cache.hpp"

extern "C" {
void* __nw__FUi(unsigned);
void* __nwa__FUiPCci(unsigned);
void __builtin_delete(void*);
void __builtin_vec_delete(void*);
CacheManager* __ct__24CDefraggingMemoryManagerFUiPFR14CMemoryManagerPvUi_vPvb(
    void*, unsigned, void (*)(void*, AnimationCache*, unsigned), AnimationCache*, bool);
AnimationCache* __ct__Q221UncompressedAnimation6CCacheFUiUi(AnimationCache*, unsigned, unsigned);
void __dt__Q221UncompressedAnimation6CCacheFv(AnimationCache*, int);

int fn_800FDA48(AnimationCache* cache) {
    // Retail assumes there is an occupied entry with a stamp below the limit.
    CacheEntry* entry = cache->entries;
    unsigned oldest = 0x40000000;
    int victim = -1;
    for (unsigned i = 0; i < cache->count; ++i, ++entry) {
        if (entry->key && entry->stamp < oldest) {
            oldest = entry->stamp;
            victim = i;
        }
    }
    entry = &cache->entries[victim];
    CacheEntry& slot = *entry;
    if (slot.first) cache->manager->freeBlock(slot.first);
    if (slot.second) cache->manager->freeBlock(slot.second);
    slot = CacheEntry();
    return victim;
}

void fn_800FDB70(AnimationCache* cache) {
    cache->releaseBlocks();
    for (unsigned i = 0; i < cache->capacity; ++i)
        cache->entries[i] = CacheEntry();
    cache->misses = cache->requests = 0;
    cache->recent = cache->entries;
    cache->count = 0;
}

void Install__21UncompressedAnimationFUiUi(unsigned capacity, unsigned bytes) {
    AnimationCache*& installed = lbl_802A6348;
    installed = __ct__Q221UncompressedAnimation6CCacheFUiUi(
        static_cast<AnimationCache*>(__nw__FUi(sizeof(AnimationCache))), capacity, bytes);
}

void fn_800FDD00() {
    fn_800FDB70(lbl_802A6348);
}

void Remove__21UncompressedAnimationFv() {
    if (lbl_802A6348) __dt__Q221UncompressedAnimation6CCacheFv(lbl_802A6348, 3);
    lbl_802A6348 = 0;
}

void fn_800FDD6C(void*, AnimationCache* cache, unsigned) {
    fn_800FDA48(cache);
}

AnimationCache* __ct__Q221UncompressedAnimation6CCacheFUiUi(
    AnimationCache* cache, unsigned capacity, unsigned bytes) {
    cache->capacity = capacity;
    cache->requests = 0;
    cache->misses = 0;
    cache->count = 0;
    cache->entries = 0;
    cache->recent = 0;
    cache->manager = 0;
    cache->stamp = 0;
    CacheEntry* entries = static_cast<CacheEntry*>(__nwa__FUiPCci(capacity * sizeof(CacheEntry)));
    CacheEntry* cursor = entries;
    for (unsigned i = capacity; i--; ++cursor) {
        cursor->key = 0;
        cursor->index = 0;
        cursor->stamp = 0;
        cursor->first = 0;
        cursor->firstSize = 0;
        cursor->second = 0;
        cursor->secondSize = 0;
    }
    cache->entries = entries;
    cache->recent = entries;
    cache->manager = __ct__24CDefraggingMemoryManagerFUiPFR14CMemoryManagerPvUi_vPvb(
        __nw__FUi(68), bytes, fn_800FDD6C, cache, false);
    return cache;
}

void __dt__Q221UncompressedAnimation6CCacheFv(AnimationCache* cache, int flags) {
    cache->releaseBlocks();
    CacheManager* manager = cache->manager;
    if (manager) {
        CacheManagerTable* table = manager->table;
        table->destroy(reinterpret_cast<char*>(manager) + table->destroyOffset, 3);
    }
    if (cache->entries) __builtin_vec_delete(cache->entries);
    if (flags & 1) __builtin_delete(cache);
}

unsigned fn_800FDF5C(AnimationCache* cache) {
    return ++cache->stamp;
}
}
