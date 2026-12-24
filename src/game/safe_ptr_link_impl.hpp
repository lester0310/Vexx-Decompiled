#ifndef GAME_SAFE_PTR_LINK_IMPL_HPP
#define GAME_SAFE_PTR_LINK_IMPL_HPP
#include "safe_ptr.hpp"
#ifndef TARGET_GC
#include <cstring>
#endif

template <class T> inline safe_ptr<T> &safe_ptr<T>::link(T *actor)
{
    if (target_8) {
        safe_ptr *first = link_0;
        safe_ptr *second = link_4;
        first->link_4 = second;
        second->link_0 = first;
    }
    target_8 = actor;
    if (actor) {
#ifdef TARGET_GC
        safe_ptr *anchor = reinterpret_cast<safe_ptr *>(actor);
        safe_ptr *previous = anchor->link_0;
        anchor->link_0 = this;
#else
        // Only the actor's leading pointer is established by this routine.
        // Access its representation without inventing a complete CActor class.
        safe_ptr *previous;
        std::memcpy(&previous, actor, sizeof(previous));
        safe_ptr *self = this;
        std::memcpy(static_cast<void *>(actor), &self, sizeof(self));
#endif
        link_0 = previous;
        link_4 = previous->link_4;
        previous->link_4 = this;
    }
    return *this;
}


#endif
