#include "safe_ptr.hpp"

template <class T> safe_ptr<T>::operator T *() const
{
    return target_8;
}

template class safe_ptr<CActor>;
