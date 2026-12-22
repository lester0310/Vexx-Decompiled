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

inline unsigned int larger(unsigned int a, unsigned int b) { return a < b ? b : a; }

template <class T> struct vector {
    struct iterator {
        T* position;
        iterator(T* p) : position(p) {}
        T& operator*() const { return *position; }
        iterator& operator++() {
            ++position;
            return *this;
        }
        iterator& operator--() {
            --position;
            return *this;
        }
    };
    struct const_iterator {
        const T* position;
        const_iterator(const T* p) : position(p) {}
        const T& operator*() const { return *position; }
        const_iterator& operator++() {
            ++position;
            return *this;
        }
        const_iterator& operator--() {
            --position;
            return *this;
        }
    };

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

    T* begin() { return first; }
    T* end() { return last; }
    T& back() { return *(end() - 1); }

    T& operator[](unsigned int index) { return first[index]; }

    static inline void copyItems(T* to, const T* from, unsigned int count) {
        for (; count != 0; --count) {
            *to = *from;
            ++to;
            ++from;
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
            copyItems(first + index, first + (index + count), tail - count);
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
        count = larger(count, space + space);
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

    static inline T* allocateItems(unsigned int count) {
        if (!x_std_allocator_function)
            return static_cast<T*>(x_std_allocate(count * sizeof(T)));
        else
            return static_cast<T*>(x_std_allocator_function(count * sizeof(T)));
    }
    // Replaces the storage with an empty block for at least `count` items.
    inline void allocateNew(unsigned int count) {
        if (count < 128 / sizeof(T))
            count = 128 / sizeof(T);
        unsigned int doubled = static_cast<unsigned int>(capacity - first) * 2;
        if (count < doubled)
            count = doubled;
        first = allocateItems(count);
        last = first;
        capacity = first + count;
    }
    static inline void construct(T* to, const T& value) {
        ::new (reinterpret_cast<x_std_PlacementNewDummy*>(to)) T(value);
    }
    static inline void constructCopies(const T* from, unsigned int count, T* to) {
        for (; count != 0; --count) {
            construct(to, *from);
            ++to;
            ++from;
        }
    }
    static inline void constructCopiesBackward(const T* from, unsigned int count, T* to) {
        for (; count != 0; --count) {
            construct(to, *from);
            --to;
            --from;
        }
    }
    static inline void constructFill(T* to, unsigned int count, const T& value) {
        for (; count != 0; --count) {
            construct(to, value);
            ++to;
        }
    }
    static inline void copyItemsBackward(const T* from, unsigned int count, T* to) {
        for (; count != 0; --count) {
            *to = *from;
            --to;
            --from;
        }
    }
    static inline void fillItems(T* to, unsigned int count, const T& value) {
        for (; count != 0; --count) {
            *to = value;
            ++to;
        }
    }

    static inline void fillRange(T* to, T* end, const T& value) {
        fillItems(to, static_cast<unsigned int>(end - to), value);
    }

    // Opens a gap of `count` copies of `value` at `index`.
    inline void insert(unsigned int index, unsigned int count, const T& value) {
        if (count == 0)
            return;
        T* oldFirst = first;
        T* oldLast = last;
        unsigned int length = static_cast<unsigned int>(oldLast - oldFirst);
        unsigned int space = static_cast<unsigned int>(capacity - oldFirst);
        unsigned int newLength = length + count;
        unsigned int tail = length - index;
        if (space < newLength) {
            unsigned int newSpace = newLength;
            if (newSpace < 128 / sizeof(T))
                newSpace = 128 / sizeof(T);
            unsigned int doubled = space + space;
            if (newSpace < doubled)
                newSpace = doubled;
            T* newFirst = allocateItems(newSpace);
            capacity = newFirst + newSpace;
            first = newFirst;
            last = newFirst;
            constructCopies(oldFirst, index, first);
            constructFill(first + index, count, value);
            constructCopies(oldFirst + index, tail, first + (index + count));
            for (T* item = oldFirst; item < oldLast; ++item)
                item->~T();
            deallocate(oldFirst);
        } else if (count >= tail) {
            unsigned int extra = count - tail;
            constructCopiesBackward(last - 1, tail, first + newLength - 1);
            constructFill(first + (index + tail), extra, value);
            fillItems(first + index, tail, value);
        } else {
            unsigned int rest = length - index - count;
            constructCopiesBackward(last - 1, count, first + newLength - 1);
            copyItemsBackward(last + ~count, rest, last - 1);
            fillItems(first + index, count, value);
        }
        last = first + newLength;
    }

    // Inserts `count` items copied from `values` at `index`.
    inline void insertRange(unsigned int index, unsigned int count, const T* values) {
        T* oldLast = last;
        T* oldFirst = first;
        unsigned int length = static_cast<unsigned int>(oldLast - oldFirst);
        if (count != 0) {
            unsigned int space = static_cast<unsigned int>(capacity - oldFirst);
            unsigned int newLength = length + count;
            unsigned int tail = length - index;
            if (space < newLength) {
                allocateNew(newLength);
                constructCopies(oldFirst, index, first);
                constructCopies(values, count, first + index);
                constructCopies(oldFirst + index, tail, first + (index + count));
                for (T* item = oldFirst; item < oldLast; ++item)
                    item->~T();
                deallocate(oldFirst);
            } else if (count >= tail) {
                unsigned int extra = count - tail;
                constructCopiesBackward(oldLast - 1, tail, oldFirst + (newLength - 1));
                constructCopies(values + tail, extra, first + (index + tail));
                iterator to(first + index);
                const_iterator from(values);
                for (unsigned int left = tail; left != 0; --left) {
                    *to = *from;
                    ++to;
                    ++from;
                }
            } else {
                unsigned int rest = length - index - count;
                constructCopiesBackward(oldLast - 1, count, oldFirst + (newLength - 1));
                {
                    iterator to(last - 1);
                    const_iterator from(last + (-1 - count));
                    for (unsigned int left = rest; left != 0; --left) {
                        *to = *from;
                        --to;
                        --from;
                    }
                }
                iterator to(first + index);
                const_iterator from(values);
                for (unsigned int left = count; left != 0; --left) {
                    *to = *from;
                    ++to;
                    ++from;
                }
            }
            last = first + newLength;
        }
    }

    inline void resize(unsigned int count, const T& value) {
        unsigned int length = size();
        if (count == 0)
            clear();
        else if (count > length)
            insert(length, count - length, value);
        else if (count < length)
            erase(count, length - count);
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
