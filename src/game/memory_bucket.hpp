#ifndef GAME_MEMORY_BUCKET_HPP
#define GAME_MEMORY_BUCKET_HPP

// CMemoryBucket: memory for many objects of one size, in pages. The allocator of the game has one bucket for each size. The plain structures are in
// bucket_pool.hpp; MemoryBucket there has the same members. Class and function names are from the PS2 build. Member names are descriptive.
#include "bucket_pool.hpp"
#include "bucket_page_list.hpp"
#ifdef TARGET_GC
#pragma interface
#endif

typedef void (*PrintFunction)(const char* text);

class CMemoryBucket {
public:
    CMemoryBucket(unsigned int payloadBytes, unsigned int blocksPerPage, int reserved, unsigned int retainedEmpty, CSmallBlockAllocator* arena);
    ~CMemoryBucket();
    void* New();
    void Delete(void* pointer);
    BucketPage* fn_8020838C();  // makes a page
    int fn_802083C8();          // is there a free block, without a new page from the game's memory?
    void fn_8020858C();         // frees the empty pages
    void ShowStats(int isDetailed, PrintFunction print) const;
    static void ShowIntro(int isDetailed, PrintFunction print);

    unsigned int m_payloadBytes;    // 0
    unsigned int m_blocksPerPage;   // 4: 0 for as many as fit
    unsigned int m_retainedEmpty;   // 8: 0 for all
    CPageList m_empty;              // 12
    CPageList m_full;               // 20
    CPageList m_partial;            // 28
    CSmallBlockAllocator* m_arena;  // 36
};

#endif
