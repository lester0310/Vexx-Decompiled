#ifndef GAME_BUCKET_PAGE_LIST_HPP
#define GAME_BUCKET_PAGE_LIST_HPP

// A ring of pages. In a header of its own, because GCC would write out the inline functions of memory_bucket.hpp.
#include "bucket_pool.hpp"
#ifdef TARGET_GC
#pragma interface

void operator delete[](void* memory);
#endif

class CPageList {
public:
    CPageList() {
        m_first = 0;
        m_count = 0;
    }
    // Gives the memory of all pages back
    void Free() {
        BucketPage* first = m_first;
        if (first) {
            BucketPage* page = first;
            do {
                BucketPage* next = page->next;
                if (!page->arena || !page->arena->Free(page)) delete[] reinterpret_cast<char*>(page);
                page = next;
            } while (page != first);
        }
        m_first = 0;
        m_count = 0;
    }
    ~CPageList() { Free(); }
    void Add(BucketPage* page) {
        BucketPage* first = m_first;
        if (!first) {
            m_first = page;
            page->next = page;
            page->previous = page;
        } else {
            BucketPage* previous = first->previous;
            page->next = first;
            page->previous = previous;
            first->previous = page;
            previous->next = page;
        }
        ++m_count;
    }
    void Remove(BucketPage* page) {
        BucketPage* next = page->next;
        BucketPage* previous = page->previous;
        previous->next = next;
        next->previous = previous;
        --m_count;
        if (page == m_first) m_first = m_count ? page->next : 0;
    }

    BucketPage* m_first;
    unsigned int m_count;
};

#endif
