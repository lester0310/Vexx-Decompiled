#include "CActorAssociates.hpp"
#ifdef TARGET_GC
inline void *operator new(game_size_t, void *storage) { return storage; }
#else
#include <new>
#endif
CActorAssociates::CActorAssociates()
{
    ::new (&actors_3c) ActorList(x_std::allocator<safe_ptr<CActor> >());
    unknown_1c = 0;
    unknown_20 = 0;
}
