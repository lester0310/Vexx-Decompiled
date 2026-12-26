#include "allocator_lifecycle.hpp"
extern "C" void EndGameAllocators()
{
    set_string_allocator(0, 0);
    void *pool = vexx_memory_pool;
    x_std::x_std_allocator_function = 0;
    x_std::x_std_deallocator_function = 0;
    if (pool) __dt__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_Fv(pool, 3);
    vexx_memory_pool = 0;
    legacy_delete_object(_vexx_allocator);
    _vexx_allocator = 0;
}
