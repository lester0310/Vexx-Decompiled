#ifndef GAME_LIBRARY_VECTOR_HPP
#define GAME_LIBRARY_VECTOR_HPP
// An x_std::vector<T> of which the library has the functions. LIBRARY_VECTOR makes such a class; a file must not define these functions itself.
//   CLASS      the class in a symbol, such as Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__
//   ALLOCATOR  its allocator, such as Q25x_std22allocator_P9CHotPoint_
//   VALUE      T, such as P9CHotPoint
// The symbols of the library have < and > for some of the _ here; tools/sym_fixups.json pairs them.
#define LIBRARY_VECTOR(Name, T, CLASS, ALLOCATOR, VALUE)                                                      \
    struct Name {                                                                                             \
        struct Allocator {                                                                                    \
            Allocator() {}                                                                                    \
        };                                                                                                    \
        Name(const Allocator& allocator = Allocator()) __asm__("__ct__" CLASS "FRC" ALLOCATOR);               \
        ~Name();                                                                                              \
        void clear() __asm__("clear__" CLASS "Fv");                                                           \
        void reserve(unsigned int count) __asm__("reserve__" CLASS "FUi");                                    \
        void push_back(T const& value) __asm__("push_back__" CLASS "FRC" VALUE);                              \
        int size() const { return m_last - m_first; }                                                         \
        int capacity() const { return m_end - m_first; }                                                      \
        T* begin() const { return m_first; }                                                                  \
        T* end() const { return m_last; }                                                                     \
        T& back() const { return *(m_last - 1); }                                                             \
        T& operator[](int index) const { return m_first[index]; }                                             \
                                                                                                              \
        int m_allocator;                                                                                      \
        T* m_first;                                                                                           \
        T* m_last;                                                                                            \
        T* m_end;                                                                                             \
    }

#endif
