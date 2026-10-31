#include "safe_ptr.hpp"

template <class T> safe_ptr<T>::safe_ptr()
{
    link_0 = 0;
    link_4 = 0;
    target_8 = 0;
}

template class safe_ptr<CActor>;
