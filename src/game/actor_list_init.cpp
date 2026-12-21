#include "actor_list.hpp"
namespace x_std {
template <class T, class A>
inline list<T,A>::root_storage::root_storage(A alloc) : allocator_4(alloc)
{
    links.next = 0;
    links.previous = 0;
}

template <class T, class A> list<T,A>::list(const A &alloc) : root(alloc)
{
    root.links.next = &root.links;
    root.links.previous = &root.links;
    count = 0;
}

typedef safe_ptr<CActor> actor_ptr;
template list<actor_ptr, allocator<actor_ptr> >::list(const allocator<actor_ptr> &);
}
