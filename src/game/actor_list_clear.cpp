#include "actor_list.hpp"
#include "safe_ptr_destructor_impl.hpp"
namespace x_std {
template <class T, class A> unsigned int list<T,A>::size() const
{
    return count;
}
template <class T, class A> void list<T,A>::clear()
{
    while (count != 0) {
        link *entry = root.links.next;
        if (entry != &root.links) {
            link *next = entry->next;
            link *previous = entry->previous;
            next->previous = previous;
            previous->next = next;
            --count;
            static_cast<node *>(static_cast<void *>(entry))->value.~T();
            if (x_std_deallocator_function) {
                x_std_deallocator_function(entry);
            } else if (entry) {
                delete[] reinterpret_cast<char *>(entry);
            }
        }
    }
}
template class list<safe_ptr<CActor>, allocator<safe_ptr<CActor> > >;
}
