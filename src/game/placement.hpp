#ifndef GAME_PLACEMENT_HPP
#define GAME_PLACEMENT_HPP
#include "game_allocator.hpp"
#ifdef TARGET_GC
inline void *operator new(game_size_t, void *storage) { return storage; }
#else
#include <new>
#endif
extern void *legacy_placement_new(game_size_t, void *) __asm__("__nw__FUiP23x_std_PlacementNewDummy");
#endif
