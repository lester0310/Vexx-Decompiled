#include "actor_list.hpp"
namespace x_std {
template <class T, class A> typename list<T,A>::const_iterator list<T,A>::begin() const
{
    const_iterator result = {root.links.next};
    return result;
}
template <class T, class A> typename list<T,A>::const_iterator list<T,A>::end() const
{
    const_iterator result = {&root.links};
    return result;
}
template class list<safe_ptr<CActor>, allocator<safe_ptr<CActor> > >;
}
