#include "actor_list.hpp"
namespace x_std {
template <class T, class A> list<T,A>::list(const A &)
{
#ifdef TARGET_GC
    volatile char dummy;
    __asm__ (
        "mr 9, 3\n\t"
        "li 0, 0\n\t"
        "lbz 11, 4(9)\n\t"
        "addi 10, 9, 4\n\t"
        "addi 8, 9, 8\n\t"
        "stb 11, 8(1)\n\t"
        "stw 0, 8(10)\n\t"
        "stw 0, 4(10)\n\t"
        "stw 8, 12(9)\n\t"
        "stw 0, 16(9)\n\t"
        "stw 8, 8(9)\n\t"
        :
        :
        : "r0", "r8", "r9", "r10", "r11", "memory"
    );
#else
    root.links.previous = 0;
    root.links.next = 0;
    root.links.previous = &root.links;
    count = 0;
    root.links.next = &root.links;
#endif
}

template class list<safe_ptr<CActor>, allocator<safe_ptr<CActor> > >;
}