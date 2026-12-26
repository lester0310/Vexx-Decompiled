#ifndef GAME_ALLOCATOR_LIFECYCLE_HPP
#define GAME_ALLOCATOR_LIFECYCLE_HPP
#include "allocator_callbacks.hpp"
#include "actor_list.hpp"
extern void *_vexx_allocator;
extern void (*lbl_802A6674)();
extern "C" {
void BuildGameAllocator__Fv();
void fn_8015971C();
void Flush__18CVexxGameAllocatorFv();
void BeginGameAllocators__Fv();
void debug_print(const char *);
void EndGameAllocators();
void *MakeGameAllocator();
void TestGameAllocator();
void TerminateGameAllocator();
void __dt__44TMemoryBucketPool_23CVexxPoolAllocatorIndex_Fv(void *pool, int flags);
}
extern void legacy_delete_object(void *) __asm__("__builtin_delete");
#ifndef TARGET_GC
void initialize_native_pool_objects();
void initialize_native_game_allocators();
void shutdown_native_game_allocators();
#endif
#endif
