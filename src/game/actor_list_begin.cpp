#include "actor_list.hpp"
namespace x_std {
template <class T, class A> typename list<T,A>::iterator list<T,A>::begin()
{
    iterator result = {root.links.next};
    return result;
}
template class list<safe_ptr<CActor>, allocator<safe_ptr<CActor> > >;
}
