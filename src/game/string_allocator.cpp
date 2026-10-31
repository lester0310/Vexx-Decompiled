#include "allocator_callbacks.hpp"

void set_string_allocator(GameAllocationCallback allocate, GameReleaseCallback release)
{
    lbl_8029CB70 = allocate;
    _deallocator_function = release;
}
