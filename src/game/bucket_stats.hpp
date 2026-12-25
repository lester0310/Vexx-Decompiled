#ifndef GAME_BUCKET_STATS_HPP
#define GAME_BUCKET_STATS_HPP
#include "bucket_pool.hpp"

typedef void (*PrintFunction)(const char* text);

extern "C" {
extern PrintFunction print_function;                 // where the statistics go; 0 is the debug output
void Print__FPCce(const char* format, ...);         // prints one line of the statistics
}

void operator delete[](void* memory);

// A ring of chunks.
class ChunkList {
public:
    BucketPage* head;
    unsigned int count;

    ChunkList() {
        head = 0;
        count = 0;
    }
    ~ChunkList() {
        BucketPage* first = head;
        if (first) {
            BucketPage* page = first;
            do {
                BucketPage* next = page->next;
                if (!page->arena || !page->arena->Free(page))
                    delete[] reinterpret_cast<char*>(page);
                page = next;
            } while (page != first);
        }
        head = 0;
        count = 0;
    }
    void Add(BucketPage* page) {
        BucketPage* first = head;
        if (!first) {
            head = page;
            page->next = page;
            page->previous = page;
        } else {
            BucketPage* previous = first->previous;
            page->next = first;
            page->previous = previous;
            first->previous = page;
            previous->next = page;
        }
        ++count;
    }
};

// The class behind the plain structure MemoryBucket of bucket_pool.hpp.
class CMemoryBucket {
public:
    unsigned int itemSize;
    unsigned int itemsPerChunk;
    unsigned int retainedEmpty;
    ChunkList empty;
    ChunkList full;
    ChunkList partial;
    CSmallBlockAllocator* arena;

    CMemoryBucket(unsigned int itemSize, unsigned int itemsPerChunk, int reserved, unsigned int retainedEmpty,
                  CSmallBlockAllocator* arena);
    ~CMemoryBucket();
    void ShowStats(int detailed, PrintFunction print) const;
    BucketPage* CreateChunk() { return fn_8020838C(reinterpret_cast<MemoryBucket*>(this)); }
};

#endif
