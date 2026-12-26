#include "allocator_lifecycle.hpp"
#ifdef TARGET_GC
extern "C" void x_SmallBlockInit__FUiUiUiUi(unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void *fn_8021920C();
extern "C" void fn_802191EC(void (*)(const char *));
extern "C" void fn_800445E0();
#endif
// Name INFERRED (not recovered): describes what the code does.
extern "C" void InstallVexxAllocators__Fv()
{
#ifdef TARGET_GC
    x_SmallBlockInit__FUiUiUiUi(5000, 3300, 2200, 1200);
    if (!fn_8021920C()) fn_802191EC(debug_print);
    fn_800445E0();
#endif
    BuildGameAllocator__Fv();
    set_string_allocator(vexx_string_allocate__FUi, vexx_string_deallocate__FPv);
    x_std::x_std_allocator_function = vexx_allocate__FUi;
    x_std::x_std_deallocator_function = vexx_deallocate__FPv;
    lbl_802A6674 = TerminateGameAllocator;
}
