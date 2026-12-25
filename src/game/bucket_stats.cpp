// Memory buckets: statistics and construction (0x80207F7C-0x8020838C).
#include "bucket_stats.hpp"
#include "platform_game_varargs.hpp"

class CDebugI {
public:
    void Print(int channel, const char* format, ...) __asm__("Print__7CDebugIFiPCce");
};

extern "C" {
extern CDebugI lbl_80309C00;
extern const char lbl_80289798[];  // "%s"
extern const char lbl_80289A74[];  // "%4i %6i %7i %7i %7i %7i %7i %7i %7i\n"
extern const char lbl_80289A9C[];  // " Used  Free  Total [Item size: %4i] Depiction: %s\n"
extern const char lbl_80289AD0[];  // " ----- ----- ----- \n"
extern const char lbl_80289AE8[];  // " %5i %5i %5i\n"
int vsprintf(char* buffer, const char* format, PlatformVaState* arguments);

void Print__FPCce(const char* format, ...) {
    char text[4000];
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    vsprintf(text, format, arguments);
    platform_va_end(arguments);
    if (!print_function)
        lbl_80309C00.Print(0, lbl_80289798, text);
    else
        print_function(text);
}

}

// One line of totals, or a picture of all chunks and one line for each.
void CMemoryBucket::ShowStats(int detailed, PrintFunction print) const {
    print_function = print;
    int total = 0;
    const ChunkList* const lists[4] = { &empty, &full, &partial, 0 };
    int chunks = 0;
    int used = 0;
    int memory = 0;  // never counted
    int capacity = 0;
    for (const ChunkList* const* list = lists; *list; ++list) {
        const BucketPage* first = (*list)->head;
        const BucketPage* page = first;
        if (first) {
            do {
                ++chunks;
                used += page->used;
                total += page->capacity;
                capacity = page->capacity;
                page = page->next;
            } while (page != first);
        }
    }
    if (!detailed) {
        Print__FPCce(lbl_80289A74, itemSize, chunks, capacity, used, total - used, total, 0, 0, memory);
    } else {
        char picture[1000];
        char* p = picture;
        int size = -1;
        char* end = picture + sizeof(picture);
        for (const ChunkList* const* list = lists; *list; ++list) {
            const BucketPage* first = (*list)->head;
            const BucketPage* page = first;
            if (first) {
                do {
                    unsigned int free = page->capacity - page->used;
                    unsigned int percent = free * 100 / page->capacity;
                    if (free != page->capacity) {
                        if (free != 0) {
                            if (percent >= 50)
                                *p = '-';
                            else
                                *p = '/';
                        } else {
                            *p = '@';
                        }
                    } else {
                        *p = '.';
                    }
                    ++p;
                    size = page->payload_bytes;
                    page = page->next;
                } while (page != first && p < end);
            }
        }
        *p = 0;
        Print__FPCce(lbl_80289A9C, size, picture);
        Print__FPCce(lbl_80289AD0);
        for (const ChunkList* const* list = lists; *list; ++list) {
            const BucketPage* first = (*list)->head;
            const BucketPage* page = first;
            if (first) {
                do {
                    Print__FPCce(lbl_80289AE8, page->used, page->capacity - page->used, page->capacity);
                    page = page->next;
                } while (page != first);
            }
        }
    }
    print_function = 0;
}

// The new bucket gets `reserved` empty chunks.
// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
CMemoryBucket::CMemoryBucket(unsigned int size, unsigned int items, int reserved, unsigned int retained,
                             CSmallBlockAllocator* source) {
    itemSize = size;
    itemsPerChunk = items;
    retainedEmpty = retained;
    arena = source;
    for (; reserved; --reserved)
        empty.Add(CreateChunk());
}
