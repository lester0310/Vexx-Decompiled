#include "actor_list.hpp"
#include "safe_ptr_copy_impl.hpp"
#include "placement.hpp"
extern void *game_allocate_bytes(game_size_t size) __asm__("__nwa__FUiPCci");
#ifdef TARGET_GC
class x_std_PlacementNewDummy;
void *operator new(game_size_t, x_std_PlacementNewDummy *);
#endif
namespace x_std {
template <class T, class A> void list<T,A>::push_back(const T &value)
{
    node *entry;
    if (!x_std_allocator_function) entry = static_cast<node *>(game_allocate_bytes(sizeof(node)));
    else entry = static_cast<node *>(x_std_allocator_function(sizeof(node)));
#ifndef TARGET_GC
    if (!entry) throw std::bad_alloc();
#endif
#ifdef TARGET_GC
    ::new (reinterpret_cast<x_std_PlacementNewDummy *>(&entry->value)) T(value);
#else
    ::new (entry) node{{nullptr, nullptr}, value};
#endif
    link *sentinel = &root.links;
    link *previous = sentinel->previous;
    previous->next = &entry->links;
    entry->links.previous = previous;
    sentinel->previous = &entry->links;
    entry->links.next = sentinel;
    ++count;
}
template class list<safe_ptr<CActor>, allocator<safe_ptr<CActor> > >;
}
