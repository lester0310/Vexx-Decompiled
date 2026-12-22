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

    struct iterator {
        link* position;
        iterator(link* p) : position(p) {}
        T& operator*() const { return static_cast<node*>(static_cast<void*>(position))->value; }
        iterator& operator++() {
            position = position->next;
            return *this;
        }
        bool operator!=(const iterator& other) const { return position != other.position; }
    };

    allocator alloc;
    int unused4;
    link root;                      // 8
    unsigned int count;             // 16

    iterator begin() { return iterator(root.next); }
    iterator end() { return iterator(&root); }
    T& back() { return static_cast<node*>(static_cast<void*>(root.previous))->value; }

    inline iterator erase(iterator position) {
        link* entry = position.position;
        if (entry != &root) {
            position.position = position.position->next;
            link* next = entry->next;
            link* previous = entry->previous;
            next->previous = previous;
            previous->next = next;
            --count;
            static_cast<node*>(static_cast<void*>(entry))->value.~T();
            deallocate(entry);
        }
        return position;
    }
    // The same for a raw link, which keeps the result separate from the erased link.
    inline iterator eraseLink(link* position) {
        link* entry = position;
        if (entry != &root) {
            position = position->next;
            link* next = entry->next;
            link* previous = entry->previous;
            next->previous = previous;
            previous->next = next;
            --count;
            static_cast<node*>(static_cast<void*>(entry))->value.~T();
            deallocate(entry);
        }
        return iterator(position);
    }
    inline void pop_front() {
        link* entry = root.next;
        if (entry != &root) {
            link* next = entry->next;
            link* previous = entry->previous;
            next->previous = previous;
            previous->next = next;
            --count;
            static_cast<node*>(static_cast<void*>(entry))->value.~T();
            deallocate(entry);
        }
    }
    inline void pop_back() {
        link* entry = root.previous;
        if (entry != &root) {
            link* next = entry->next;
            link* previous = entry->previous;
            next->previous = previous;
            previous->next = next;
            --count;
            static_cast<node*>(static_cast<void*>(entry))->value.~T();
            deallocate(entry);
        }
    }
    inline void remove(const T& value) {
        for (iterator it = begin(); it != end();) {
            if (*it == value)
                it = erase(it);
            else
                ++it;
        }
    }

    inline void clear() {
        while (count != 0)
            pop_front();
    }

    static inline node* newNode() {
        if (!x_std_allocator_function)
            return static_cast<node*>(x_std_allocate(sizeof(node)));
        return static_cast<node*>(x_std_allocator_function(sizeof(node)));
    }
    static inline void insertBefore(link* position, link* entry) {
        link* previous = position->previous;
        previous->next = entry;
        entry->previous = previous;
        position->previous = entry;
        entry->next = position;
    }
    static inline void insertAfter(link* position, link* entry) {
        link* next = position->next;
        position->next = entry;
        entry->previous = position;
        next->previous = entry;
        entry->next = next;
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
    inline void push_front(const T& value) {
        node* entry;
        if (!x_std_allocator_function)
            entry = static_cast<node*>(x_std_allocate(sizeof(node)));
        else
            entry = static_cast<node*>(x_std_allocator_function(sizeof(node)));
        ::new (reinterpret_cast<x_std_PlacementNewDummy*>(&entry->value)) T(value);
        insertAfter(&root, &entry->links);
        ++count;
    }
    inline iterator insert(iterator position, const T& value) {
        node* entry;
        if (!x_std_allocator_function)
            entry = static_cast<node*>(x_std_allocate(sizeof(node)));
        else
            entry = static_cast<node*>(x_std_allocator_function(sizeof(node)));
        ::new (reinterpret_cast<x_std_PlacementNewDummy*>(&entry->value)) T(value);
        insertBefore(position.position, &entry->links);
        ++count;
        return iterator(&entry->links);
    }
};
}

#endif
