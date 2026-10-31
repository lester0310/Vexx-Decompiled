#include "allocator_callbacks.hpp"
#ifndef TARGET_GC
#include <limits>
#include <new>
#endif
extern void *game_allocate_bytes(game_size_t size) __asm__("__nwa__FUiPCci");

extern "C" void *fn_801597B0(unsigned int size)
{
#ifndef TARGET_GC
    if (size > std::numeric_limits<unsigned int>::max() - allocator_header_size) throw std::bad_alloc();
#endif
    unsigned int total = size + allocator_header_size;
    register void *block __asm__("r3");
    if (total <= 256)
        block = fn_8024F6EC(lbl_802A79D8, total);
    else
        block = 0;
#ifdef TARGET_GC
    __asm__ volatile (
        "mr. 3, 3\n\t"
        "bne 1f\n\t"
        "mr 3, %1\n\t"
        "bl __nwa__FUiPCci\n\t"
        "1:"
        : "+r"(block)
        : "r"(total)
        : "cr0", "lr", "ctr", "r0", "r4", "r5", "r6", "r7", "r8", "r9", "r10", "r11", "r12"
    );
#else
    if (!block)
        block = game_allocate_bytes(total);
    if (!block) throw std::bad_alloc();
#endif
    *static_cast<unsigned int *>(block) = total;
    return static_cast<char *>(block) + allocator_header_size;
}