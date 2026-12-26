#ifndef UNCOMPRESSED_ANIMATION_CACHE_HPP
#define UNCOMPRESSED_ANIMATION_CACHE_HPP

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
    short allocateOffset, reservedAlloc;
    void* (*allocate)(void*, unsigned, const char*, int);
    short releaseOffset, reserved2;
    void (*release)(void*, void*);
    char unused2[8];
    short resolveOffset, reserved3;
    char* (*resolve)(void*, void*);
};

struct CacheManager {
    char pad[20];
    CacheManagerTable* table;
    char* resolve(void* block) {
        return table->resolve(reinterpret_cast<char*>(this) + table->resolveOffset, block);
    }
    void freeBlock(void* block) {
        table->release(reinterpret_cast<char*>(this) + table->releaseOffset, block);
    }
};

struct AnimationCache {
    unsigned requests, misses, capacity, count;
    CacheEntry* entries;
    CacheEntry* recent;
    CacheManager* manager;
    unsigned stamp;

    void releaseBlocks() {
        for (unsigned i = 0; i < count; ++i) {
            if (entries[i].first) manager->freeBlock(entries[i].first);
            if (entries[i].second) manager->freeBlock(entries[i].second);
        }
    }
};

extern "C" int ReleaseOldestBlock__Q221UncompressedAnimation6CCacheFv(AnimationCache*);

struct LoadedBlocks {
    void* first;
    unsigned firstSize;
    void* second;
    unsigned secondSize;
    LoadedBlocks() : first(0), firstSize(0), second(0), secondSize(0) {}
};
typedef void (*LoadBlocks)(void*, unsigned, CacheManager*, LoadedBlocks*);

extern "C" AnimationCache* gUncompressedAnimationCache;
extern "C" char* GetUncompressedData__Q221UncompressedAnimation6CCacheCFUiiPFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo_vPv(AnimationCache*, void*, unsigned, LoadBlocks, void*);

#endif
