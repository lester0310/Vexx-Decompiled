#include "allocator_callbacks.hpp"
#ifndef TARGET_GC
#include <limits>
#include <new>
#endif
extern void *game_allocate_bytes(game_size_t size) __asm__("__nwa__FUiPCci");

extern "C" void fn_801599E0(void *, void *pointer)
{
#ifdef TARGET_GC
    register void *ptr __asm__("r3") = pointer;
    register void *p __asm__("r9") = ptr;
    if (ptr) {
        unsigned int size = *(unsigned int *)((char *)p - 4);
        ptr = (char *)ptr - 4;
        if (size <= 256) {
            __asm__ (
                "lis 9, lbl_802A79D8@ha\n\t"
                "mr 4, 3\n\t"
                "lwz 3, lbl_802A79D8@l(9)\n\t"
                "bl fn_8024F7DC\n\t"
                :
                :
                : "r0", "r3", "r4", "r5", "r6", "r7", "r8", "r9", "r10", "r11", "r12", "lr", "ctr"
            );
        } else if (ptr) {
            delete[] (char *)ptr;
        }
    }
#else
    if (pointer) {
        char *block = static_cast<char *>(pointer) - allocator_header_size;
        if (*reinterpret_cast<unsigned int *>(block) <= 256) {
            fn_8024F7DC(lbl_802A79D8, block);
        } else if (block) {
            delete[] block;
        }
    }
#endif
}

