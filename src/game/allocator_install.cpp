#include "allocator_lifecycle.hpp"
#ifdef TARGET_GC
extern "C" void fn_80138448(unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void *fn_8021920C();
extern "C" void fn_802191EC(void (*)(const char *));
extern "C" void fn_800445E0();
#endif
extern "C" void fn_8015971C()
{
#ifdef TARGET_GC
    fn_80138448(5000, 3300, 2200, 1200);
    if (!fn_8021920C()) fn_802191EC(debug_print);
    fn_800445E0();
#endif
    BuildGameAllocator__Fv();
    set_string_allocator(fn_80159860, fn_801598C0);
    x_std::x_std_allocator_function = fn_801597B0;
    x_std::x_std_deallocator_function = fn_80159810;
    lbl_802A6674 = TerminateGameAllocator;
}
