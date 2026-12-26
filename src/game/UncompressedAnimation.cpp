// Vexx (GJXP51) - UncompressedAnimation::CCache: keeps animation frames that were unpacked a short time ago
// Range: 0x800FD594 - 0x800FDF70 (2524 bytes, 11 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x8026B174-0x8026B1BC. No function reads it: it shows that the original had this file.
#include "uncompressed_animation_cache.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026B174[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026B1A0[] = "OS HALTED in DebugHalt()\n";

struct AnimationFrame {
    char* rotations;
    char* translations;
};

static inline CacheEntry* findEntry(AnimationCache* cache, void* key, unsigned index) {
    CacheEntry* entry = cache->recent;
    if (entry->key == key && entry->index == index) return entry;
    entry = cache->entries;
    for (unsigned i = 0; i < cache->count; ++i, ++entry) {
        if (entry->key == key && entry->index == index) return entry;
    }
    return 0;
}

static inline int reserveEntry(AnimationCache* cache) {
    int slot = -1;
    CacheEntry* entry = cache->entries;
    for (unsigned i = 0; i < cache->count; ++i, ++entry) {
        if (!entry->key) {
            slot = i;
            break;
        }
    }
    if (slot == -1) {
        if (cache->count < cache->capacity) slot = cache->count++;
        else slot = ReleaseOldestBlock__Q221UncompressedAnimation6CCacheFv(cache);
    }
    return slot;
}

extern "C" void GetUncompressedFrame__Q221UncompressedAnimation6CCacheCFUiiiiiPFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo_vPvRQ221UncompressedAnimation18CUncompressedFrame(AnimationCache* cache, void* key, unsigned index,
    int frame, int rotations, int translations, LoadBlocks load, void* context, AnimationFrame* out) {
    ++cache->requests;
    CacheEntry* entry = findEntry(cache, key, index);
    if (entry) {
        out->rotations = cache->manager->resolve(entry->first) + frame * rotations * 16;
        out->translations = 0;
        if (translations > 0)
            out->translations = cache->manager->resolve(entry->second) + translations * frame * 12;
    } else {
        ++cache->misses;
        int slot = reserveEntry(cache);
        entry = &cache->entries[slot];
        LoadedBlocks blocks;
        load(context, index, cache->manager, &blocks);
        entry->first = blocks.first;
        entry->firstSize = blocks.firstSize;
        entry->second = blocks.second;
        entry->secondSize = blocks.secondSize;
        entry->key = key;
        entry->index = index;
        char* first = cache->manager->resolve(entry->first);
        char* second = 0;
        if (translations > 0) second = cache->manager->resolve(entry->second);
        out->rotations = first + frame * rotations * 16;
        out->translations = 0;
        if (translations > 0) out->translations = second + translations * frame * 12;
    }
    entry->stamp = cache->requests;
    cache->recent = entry;
}

extern "C" char* GetUncompressedData__Q221UncompressedAnimation6CCacheCFUiiPFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo_vPv(AnimationCache* cache, void* key, unsigned index,
    LoadBlocks load, void* context) {
    ++cache->requests;
    CacheEntry* entry = findEntry(cache, key, index);
    char* result;
    if (entry) {
        result = cache->manager->resolve(entry->first);
    } else {
        ++cache->misses;
        int slot = reserveEntry(cache);
        entry = &cache->entries[slot];
        LoadedBlocks blocks;
        load(context, index, cache->manager, &blocks);
        entry->first = blocks.first;
        entry->firstSize = blocks.firstSize;
        entry->second = 0;
        entry->secondSize = 0;
        entry->key = key;
        entry->index = index;
        result = cache->manager->resolve(entry->first);
    }
    entry->stamp = cache->requests;
    cache->recent = entry;
    return result;
}

extern "C" {
void* __nw__FUi(unsigned);
void* __nwa__FUi(unsigned);
void __builtin_delete(void*);
void __builtin_vec_delete(void*);
CacheManager* __ct__24CDefraggingMemoryManagerFUiPFR14CMemoryManagerPvUi_vPvb(
    void*, unsigned, void (*)(void*, AnimationCache*, unsigned), AnimationCache*, bool);
AnimationCache* __ct__Q221UncompressedAnimation6CCacheFUiUi(AnimationCache*, unsigned, unsigned);
void __dt__Q221UncompressedAnimation6CCacheFv(AnimationCache*, int);

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int ReleaseOldestBlock__Q221UncompressedAnimation6CCacheFv(AnimationCache* cache) {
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

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void Flush__Q221UncompressedAnimation6CCacheFv(AnimationCache* cache) {
    cache->releaseBlocks();
    for (unsigned i = 0; i < cache->capacity; ++i)
        cache->entries[i] = CacheEntry();
    cache->misses = cache->requests = 0;
    cache->recent = cache->entries;
    cache->count = 0;
}

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
extern "C" {
AnimationCache* gUncompressedAnimationCache __attribute__((aligned(8))) = 0;  // the cache in use
}

void Install__21UncompressedAnimationFUiUi(unsigned capacity, unsigned bytes) {
    AnimationCache*& installed = gUncompressedAnimationCache;
    installed = __ct__Q221UncompressedAnimation6CCacheFUiUi(
        static_cast<AnimationCache*>(__nw__FUi(sizeof(AnimationCache))), capacity, bytes);
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void Flush__21UncompressedAnimationFv() {
    Flush__Q221UncompressedAnimation6CCacheFv(gUncompressedAnimationCache);
}

void Remove__21UncompressedAnimationFv() {
    if (gUncompressedAnimationCache) __dt__Q221UncompressedAnimation6CCacheFv(gUncompressedAnimationCache, 3);
    gUncompressedAnimationCache = 0;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void FreeSomeMemoryCallback__21UncompressedAnimationFPvPvUi(void*, AnimationCache* cache, unsigned) {
    ReleaseOldestBlock__Q221UncompressedAnimation6CCacheFv(cache);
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
    CacheEntry* entries = static_cast<CacheEntry*>(__nwa__FUi(capacity * sizeof(CacheEntry)));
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
        __nw__FUi(68), bytes, FreeSomeMemoryCallback__21UncompressedAnimationFPvPvUi, cache, false);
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

unsigned GetNextUniqueID__Q221UncompressedAnimation6CCacheFv(AnimationCache* cache) {
    return ++cache->stamp;
}
}
