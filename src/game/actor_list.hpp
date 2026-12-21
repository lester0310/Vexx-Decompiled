#ifndef GAME_ACTOR_LIST_HPP
#define GAME_ACTOR_LIST_HPP
#include "game_allocator.hpp"
#include "safe_ptr.hpp"

namespace x_std {
extern void (*x_std_deallocator_function)(void *);
extern void *(*x_std_allocator_function)(unsigned int) __asm__("_x_std_allocator_function__5x_std");
template <class T> class allocator { public: allocator() {} };

template <class T, class A> class list : public CGameClassAllocator {
    struct link;
public:
    struct iterator { link *position; };
    struct const_iterator { const link *position; };
    list(const A &);
    ~list();
    unsigned int size() const;
    bool empty() const;
    void clear();
    void push_back(const T &value);
    iterator erase(iterator position);
    iterator begin();
    const_iterator begin() const;
    const_iterator end() const;
private:
    struct link { link *next; link *previous; };
    struct node { link links; T value; };
    A allocator_0;
    struct root_storage {
        A allocator_4;
        link links;
        root_storage(A alloc);
    } root;
    unsigned int count;
};
}
#endif
