// Uncompressed animation cache
struct CacheEntry {
    void* key;
    unsigned index, stamp;
    void* first;
    unsigned firstSize;
    void* second;
    unsigned secondSize;

    CacheEntry() : key(0), index(0), stamp(0), first(0), firstSize(0), second(0), secondSize(0) {}
};

struct CacheManagerTable {
    char pad[8];
    short destroyOffset, reserved;
    void (*destroy)(void*, int);
    char unused[8];
    short releaseOffset, reserved2;
    void (*release)(void*, void*);
};

struct CacheManager {
    char pad[20];
    CacheManagerTable* table;
    void freeBlock(void* block) {
        table->release(reinterpret_cast<char*>(this) + table->releaseOffset, block);
    }
};

struct AnimationCache {
    unsigned hits, misses, capacity, count;
    CacheEntry* entries;
    CacheEntry* next;
    CacheManager* manager;
    unsigned stamp;

    void releaseBlocks() {
        for (unsigned i = 0; i < count; ++i) {
            if (entries[i].first) manager->freeBlock(entries[i].first);
            if (entries[i].second) manager->freeBlock(entries[i].second);
        }
    }
};

extern "C" {
extern AnimationCache* lbl_802A6348;
void* __nw__FUi(unsigned);
void* __nwa__FUiPCci(unsigned);
void __builtin_delete(void*);
void __builtin_vec_delete(void*);
CacheManager* __ct__24CDefraggingMemoryManagerFUiPFR14CMemoryManagerPvUi_vPvb(
    void*, unsigned, void (*)(void*, AnimationCache*, unsigned), AnimationCache*, bool);
AnimationCache* __ct__Q221UncompressedAnimation6CCacheFUiUi(AnimationCache*, unsigned, unsigned);
void fn_800FDE60(AnimationCache*, int);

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
    cache->misses = cache->hits = 0;
    cache->next = cache->entries;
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

void fn_800FDD28() {
    if (lbl_802A6348) fn_800FDE60(lbl_802A6348, 3);
    lbl_802A6348 = 0;
}

void fn_800FDD6C(void*, AnimationCache* cache, unsigned) {
    fn_800FDA48(cache);
}

AnimationCache* __ct__Q221UncompressedAnimation6CCacheFUiUi(
    AnimationCache* cache, unsigned capacity, unsigned bytes) {
    cache->capacity = capacity;
    cache->hits = 0;
    cache->misses = 0;
    cache->count = 0;
    cache->entries = 0;
    cache->next = 0;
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
    cache->next = entries;
    cache->manager = __ct__24CDefraggingMemoryManagerFUiPFR14CMemoryManagerPvUi_vPvb(
        __nw__FUi(68), bytes, fn_800FDD6C, cache, false);
    return cache;
}

void fn_800FDE60(AnimationCache* cache, int flags) {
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
