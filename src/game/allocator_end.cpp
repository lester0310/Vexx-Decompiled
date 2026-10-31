#include "allocator_lifecycle.hpp"
extern "C" void EndGameAllocators()
{
    set_string_allocator(0, 0);
    void *pool = lbl_802A79D8;
    x_std::x_std_allocator_function = 0;
    x_std::x_std_deallocator_function = 0;
    if (pool) fn_8024F95C(pool, 3);
    lbl_802A79D8 = 0;
    legacy_delete_object(_vexx_allocator);
    _vexx_allocator = 0;
}
