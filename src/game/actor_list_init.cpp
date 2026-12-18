#include "actor_list.hpp"
namespace x_std {
// NonMatching: retail also copies the empty root.allocator_4 byte to a stack
// temporary (lbz/stb) that GCC 2.95 drops from every pure C++ form tried; see
// analysis-notes/units/actor_list_init/index.md.
template <class T, class A> list<T,A>::list(const A &)
{
    root.links.previous = 0;
    root.links.next = 0;
    root.links.previous = &root.links;
    count = 0;
    root.links.next = &root.links;
}

template class list<safe_ptr<CActor>, allocator<safe_ptr<CActor> > >;
}
