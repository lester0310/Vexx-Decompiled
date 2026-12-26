#include "allocator_lifecycle.hpp"
#include "bucket_pool.hpp"
void *lbl_802A79D8 = 0;  // the pools
void *lbl_802A79DC = 0;
void *_vexx_allocator = 0;
#ifdef TARGET_GC
extern void *legacy_new_object(game_size_t) __asm__("__nw__FUi");
extern char __vt__14CGameAllocator[];
extern "C" void *__ct__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FUiUiUi23CVexxPoolAllocatorIndexUiUi(void *, unsigned int, unsigned int, unsigned int,
    const void *, unsigned int, unsigned int, unsigned int);
#endif
extern "C" void BuildGameAllocator__Fv()
{
#ifdef TARGET_GC
    char index;
    if (!lbl_802A79D8) {
        index = 0;
        void *pool = legacy_new_object(sizeof(MemoryBucketPool));
        void **alloc_slot = &_vexx_allocator;
        lbl_802A79D8 = __ct__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FUiUiUi23CVexxPoolAllocatorIndexUiUi(pool, 256, 32, 0, &index, 0, 0, 1030);
        void *backend = legacy_new_object(4);
        *alloc_slot = backend;
        *static_cast<void **>(backend) = __vt__14CGameAllocator;
    }
    if (!lbl_802A79DC) {
        index = 0;
        void *pool = legacy_new_object(sizeof(MemoryBucketPool));
        lbl_802A79DC = __ct__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FUiUiUi23CVexxPoolAllocatorIndexUiUi(pool, 256, 32, 0, &index, 0, 0, 225);
    }
#else
    initialize_native_pool_objects();
#endif
}

extern "C" void HandleFirstChanceGameInitialization() {}
