#include "uncompressed_animation_cache.hpp"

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
        else slot = fn_800FDA48(cache);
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
