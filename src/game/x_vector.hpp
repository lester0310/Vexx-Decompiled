#ifndef GAME_X_VECTOR_HPP
#define GAME_X_VECTOR_HPP

// The x_std vector as an inline template. Retail holds one out-of-line copy of each member per
// element type, so a unit defines those copies as named functions that call the member here.

struct x_std_PlacementNewDummy;
void* operator new(unsigned int, x_std_PlacementNewDummy*);
extern void* x_std_allocate(unsigned int size) __asm__("__nwa__FUiPCci");

namespace x_std {
extern void (*x_std_deallocator_function)(void*);
extern void* (*x_std_allocator_function)(unsigned int) __asm__("_x_std_allocator_function__5x_std");

struct allocator {
    allocator() {}
};

inline void deallocate(void* block) {
    if (x_std_deallocator_function)
        x_std_deallocator_function(block);
    else if (block)
        delete[] static_cast<char*>(block);
}

template <class T> struct vector {
    allocator alloc;
    T* first;
    T* last;
    T* capacity;

    vector(const allocator& a = allocator()) : alloc(a), first(0), last(0), capacity(0) {}

    // Default construction in place: the allocator is copied out and the range is empty.
    inline vector* init() { return assign(alloc); }
    inline vector* assign(allocator source) {
        alloc = source;
        first = 0;
        last = 0;
        capacity = 0;
        return this;
    }

    unsigned int size() const { return static_cast<unsigned int>(last - first); }

    static inline void copyItems(const T* from, unsigned int count, T* to) {
        for (; count != 0; --count) {
            *to = *from;
            ++from;
            ++to;
        }
    }
    static inline void destroyItems(T* item, unsigned int count) {
        for (; count != 0; --count) {
            item->~T();
            ++item;
        }
    }

    inline void erase(unsigned int index, unsigned int count) {
        unsigned int length = size();
        if (index < length) {
            unsigned int tail = length - index;
            if (index + count > length)
                count = tail;
            copyItems(first + (index + count), tail - count, first + index);
            T* item = last - count;
            last = item;
            destroyItems(item, count);
        }
    }
    inline T* erase(T* position) {
        erase(static_cast<unsigned int>(position - first), 1);
        return position;
    }
    inline void clear() { erase(0, size()); }

    inline void destroy() {
        clear();
        deallocate(first);
    }

    inline void reserve(unsigned int count) {
        T* oldFirst = first;
        unsigned int space = static_cast<unsigned int>(capacity - oldFirst);
        if (space >= count)
            return;
        T* oldLast = last;
        if (count < 128 / sizeof(T))
            count = 128 / sizeof(T);
        unsigned int doubled = space + space;
        if (count < doubled)
            count = doubled;
        T* newFirst;
        if (!x_std_allocator_function)
            newFirst = static_cast<T*>(x_std_allocate(count * sizeof(T)));
        else
            newFirst = static_cast<T*>(x_std_allocator_function(count * sizeof(T)));
        T* newLast = newFirst + (oldLast - oldFirst);
        capacity = newFirst + count;
        first = newFirst;
        last = newLast;
        for (T *to = newFirst, *from = oldFirst; to < newLast; ++to, ++from)
            ::new (reinterpret_cast<x_std_PlacementNewDummy*>(to)) T(*from);
        for (T* item = oldFirst; item < oldLast; ++item)
            item->~T();
        deallocate(oldFirst);
    }

    inline void append(const T& value) {
        ::new (reinterpret_cast<x_std_PlacementNewDummy*>(last)) T(value);
        ++last;
    }

    inline void pop_back() {
        --last;
        last->~T();
    }
};
}

#endif
