#ifndef GAME_X_LIST_HPP
#define GAME_X_LIST_HPP

// The x_std doubly linked list as an inline template (see x_vector.hpp for the convention).
#include "game/x_vector.hpp"

namespace x_std {
template <class T> struct list {
    struct link {
        link* next;
        link* previous;
    };
    struct node {
        link links;
        T value;                    // 8
    };

    allocator alloc;
    int unused4;
    link root;                      // 8
    unsigned int count;             // 16

    static inline void insertBefore(link* position, link* entry) {
        link* previous = position->previous;
        previous->next = entry;
        entry->previous = previous;
        position->previous = entry;
        entry->next = position;
    }
    inline void push_back(const T& value) {
        node* entry;
        if (!x_std_allocator_function)
            entry = static_cast<node*>(x_std_allocate(sizeof(node)));
        else
            entry = static_cast<node*>(x_std_allocator_function(sizeof(node)));
        ::new (reinterpret_cast<x_std_PlacementNewDummy*>(&entry->value)) T(value);
        insertBefore(&root, &entry->links);
        ++count;
    }
};
}

#endif
