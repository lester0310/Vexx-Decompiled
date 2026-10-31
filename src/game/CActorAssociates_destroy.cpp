#include "CActorAssociates.hpp"
#ifdef TARGET_GC
// This subobject call passes flag 0 in the original ProDG ABI. Ordinary C++
// explicit destruction emits flag 2, so retain the observed ABI boundary.
extern void destroy_actor_list(void *, int) __asm__("_._Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor");
#endif

CActorAssociates::~CActorAssociates()
{
#ifdef TARGET_GC
    destroy_actor_list(&actors_3c, 0);
#else
    reinterpret_cast<ActorList *>(&actors_3c)->~ActorList();
#endif
}
