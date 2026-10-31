#include "safe_ptr.hpp"
#ifndef TARGET_GC
#include <cstring>
#endif
template <class T> safe_ptr<T> &safe_ptr<T>::operator=(const safe_ptr &other)
{
    if (target_8) {
        safe_ptr *first = link_0;
        safe_ptr *second = link_4;
        first->link_4 = second;
        second->link_0 = first;
    }
    T *actor = other.target_8;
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
template safe_ptr<CActor> &safe_ptr<CActor>::operator=(const safe_ptr<CActor> &);
