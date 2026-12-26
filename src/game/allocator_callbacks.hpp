#ifndef GAME_ALLOCATOR_CALLBACKS_HPP
#define GAME_ALLOCATOR_CALLBACKS_HPP
#include "game_allocator.hpp"
#ifdef TARGET_GC
enum { allocator_header_size = 4 };
#else
#include <cstddef>
enum { allocator_header_size = alignof(std::max_align_t) };
#endif

typedef void *(*GameAllocationCallback)(unsigned int);
typedef void (*GameReleaseCallback)(void *);
extern GameAllocationCallback lbl_8029CB70;
extern GameReleaseCallback _deallocator_function;
void set_string_allocator(GameAllocationCallback, GameReleaseCallback);

// Pools are opaque at this callback boundary; their layouts are in bucket_pool.hpp.
extern void *(*s_pDebugAllocateFunction)(unsigned int, const char *, int);
extern void *vexx_memory_pool;
extern void *lbl_802A79DC;
extern "C" {
void *vexx_allocate__FUi(unsigned int size);
void vexx_deallocate__FPv(void *pointer);
void *vexx_string_allocate__FUi(unsigned int size);
void vexx_string_deallocate__FPv(void *pointer);
void *__nwa__FUiPCci(unsigned int size, const char *tag, int detail);
void *New__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FUi(void *pool, unsigned int total_size);
void Delete__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_FPv(void *pool, void *allocation);
}
#endif
