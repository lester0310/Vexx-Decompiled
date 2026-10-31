#ifndef GAME_SAFE_PTR_DESTRUCTOR_IMPL_HPP
#define GAME_SAFE_PTR_DESTRUCTOR_IMPL_HPP
#include "safe_ptr.hpp"
template <class T> inline safe_ptr<T>::~safe_ptr()
{
    if (target_8) {
        safe_ptr *first = link_0;
        safe_ptr *second = link_4;
        first->link_4 = second;
        second->link_0 = first;
    }
}
#endif
