#include "allocator_lifecycle.hpp"
#ifdef TARGET_GC
extern "C" void x_SmallBlockInit__FUiUiUiUi(unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void *print_function__16x_std_statisticsFv();
extern "C" void set_print_function__16x_std_statisticsFPFPCc_v(void (*)(const char *));
extern "C" void InstallFirstChanceAllocator__14CGameAllocatorFv();
#endif
extern "C" void HandleFirstChanceGameInitialization__Fv()
{
#ifdef TARGET_GC
    x_SmallBlockInit__FUiUiUiUi(5000, 3300, 2200, 1200);
    if (!print_function__16x_std_statisticsFv()) set_print_function__16x_std_statisticsFPFPCc_v(debug_print);
    InstallFirstChanceAllocator__14CGameAllocatorFv();
#endif
    BuildGameAllocator__Fv();
    set_string_allocator(vexx_string_allocate__FUi, vexx_string_deallocate__FPv);
    x_std::x_std_allocator_function = vexx_allocate__FUi;
    x_std::x_std_deallocator_function = vexx_deallocate__FPv;
    s_pTerminateFunction = TerminateGameAllocator;
}
