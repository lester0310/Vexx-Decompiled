#ifndef GAME_SAFE_PTR_COPY_IMPL_HPP
#define GAME_SAFE_PTR_COPY_IMPL_HPP
#include "safe_ptr.hpp"
#ifndef TARGET_GC
#include <cstring>
#endif
template <class T> inline safe_ptr<T>::safe_ptr(const safe_ptr &other)
    : link_0(0), link_4(0), target_8(other.target_8)
{
    T *actor = target_8;
    if (actor) {
#ifdef TARGET_GC
        safe_ptr *anchor = reinterpret_cast<safe_ptr *>(actor);
        safe_ptr *previous = anchor->link_0;
        anchor->link_0 = this;
#else
        safe_ptr *previous;
        std::memcpy(&previous, actor, sizeof(previous));
        safe_ptr *self = this;
        std::memcpy(static_cast<void *>(actor), &self, sizeof(self));
#endif
        link_0 = previous;
        link_4 = previous->link_4;
        previous->link_4 = this;
    }
}
#endif
