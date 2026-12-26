// Vexx (GJXP51) - types of the shared inline copies in the *_inlines.cpp files.
// The original linker kept one separate copy of each inline or template function, in the first object file that had it, and put the copies
// of all files behind the ordinary code, in link order. Each *_inlines.cpp file holds the copies of one original file.
#ifndef GAME_SHARED_INLINES_HPP
#define GAME_SHARED_INLINES_HPP

class quaternion {
public:
    float x, y, z, w;
    void Negate();
};

class CGameClassAllocator {
public:
    static void operator delete(void* ptr);
};

template <class T> struct TLinkPair {
    T* next;
    T* prev;
};

struct CSafePtrAnchor {
    void* safe_ptr_head;
    void* safe_ptr_pad;
};

class CActor;
struct CActorsInSameOctreeNodeLinks : TLinkPair<CActor> {};
struct CActorsInSameZoneLinks : TLinkPair<CActor> {};
struct CActorsInSameRenderGridLinks : TLinkPair<CActor> {};
struct CActorSiblingLinks : TLinkPair<CActor> {};

class CActor : public CSafePtrAnchor,
               public CActorsInSameOctreeNodeLinks,
               public CActorsInSameZoneLinks,
               public CActorsInSameRenderGridLinks,
               public CActorSiblingLinks {
public:
    struct CParticleOwnedByActor {
        char data[12];
    };
    char pad[0x260 - 0x28];
    void* vptr;
};

class CRegion : public CActor {};
class CLevel {};
class CLight {};
class CPortal {
public:
    struct CNearbyActorInfo {
        char data[16];
    };
};
class CMachineConnection {};
class CCollisionPart {
public:
    struct CPartInfo {
        char data[16];
    };
};
class CActorTypeInfo {
public:
    class CModeInformation;
    class CTransition;
    class CMorph;
};
class CAnimationLinks {};
class CLightning {
public:
    class CBranch;
};
class CSpringManager {
public:
    class CRegisteredActor {};
};

template <class T> class safe_ptr {
public:
    safe_ptr() : link_0(0), link_4(0), target_8(0) {}
    ~safe_ptr() {
        if (target_8) {
            safe_ptr* first = link_0;
            safe_ptr* second = link_4;
            first->link_4 = second;
            second->link_0 = first;
        }
    }
    T* operator()() const;
    operator T*() const { return target_8; }
    bool operator==(T* other) const { return target_8 == other; }
    bool operator!=(T* other) const { return target_8 != other; }
private:
    safe_ptr* link_0;
    safe_ptr* link_4;
    T* target_8;
};

class x_std_PlacementNewDummy;
void* operator new(unsigned int, x_std_PlacementNewDummy*);
extern void* game_allocate_bytes(unsigned int size) __asm__("__nwa__FUi");

namespace x_std {
extern void (*x_std_deallocator_function)(void*);
extern void* (*x_std_allocator_function)(unsigned int) __asm__("_x_std_allocator_function__5x_std");

template <class T> class allocator {
public:
    allocator() {}
};

template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
};

template <class T, class A> class list : public CGameClassAllocator {
    struct link;
public:
    struct iterator {
        link* position;
        bool operator!=(const iterator& o) const { return position != o.position; }
        iterator& operator++() { position = position->next; return *this; }
    };
    struct const_iterator { const link* position; };
    unsigned int size() const;
    bool empty() const;
    iterator begin();
    iterator end();
    void push_back(const T& value);
    iterator erase(iterator position);
    inline void pushItem(const T& value);
    inline void eraseItem(iterator& position);
private:
    struct link { link* next; link* previous; };
    struct node { link links; T value; };
    A allocator_0;
    struct root_storage { A allocator_4; link links; } root;
    unsigned int count;
};

template <class T, class A> inline void list<T, A>::pushItem(const T& value) {
    node* entry;
    if (!x_std_allocator_function) {
        entry = static_cast<node*>(game_allocate_bytes(sizeof(node)));
    } else {
        entry = static_cast<node*>(x_std_allocator_function(sizeof(node)));
    }
    ::new (reinterpret_cast<x_std_PlacementNewDummy*>(&entry->value)) T(value);
    link* sentinel = &root.links;
    link* previous = sentinel->previous;
    previous->next = &entry->links;
    entry->links.previous = previous;
    sentinel->previous = &entry->links;
    entry->links.next = sentinel;
    ++count;
}

template <class T, class A> inline void list<T, A>::eraseItem(iterator& position) {
    link* entry = position.position;
    if (entry != &root.links) {
        position.position = position.position->next;
        link* next = entry->next;
        link* previous = entry->previous;
        next->previous = previous;
        previous->next = next;
        --count;
        static_cast<node*>(static_cast<void*>(entry))->value.~T();
        if (x_std::x_std_deallocator_function) {
            x_std_deallocator_function(entry);
        } else if (entry) {
            delete[] reinterpret_cast<char*>(entry);
        }
    }
}

template <class T> inline void DestroyItems(T* item, unsigned int count) {
    for (; count != 0; --count) {
        item->~T();
        ++item;
    }
}
template <class T> inline void CopyItems(T* to, const T* from, unsigned int count) {
    for (; count != 0; --count) {
        *to = *from;
        ++to;
        ++from;
    }
}

template <class T> inline void constructCopies(const T* from, unsigned int count, T* to) {
    for (; count != 0; --count) {
        ::new (reinterpret_cast<x_std_PlacementNewDummy*>(to)) T(*from);
        ++to;
        ++from;
    }
}
template <class T> inline void constructCopiesBackward(const T* from, unsigned int count, T* to) {
    for (; count != 0; --count) {
        ::new (reinterpret_cast<x_std_PlacementNewDummy*>(to)) T(*from);
        --to;
        --from;
    }
}
template <class T> inline void constructFill(T* to, unsigned int count, const T& value) {
    for (; count != 0; --count) {
        ::new (reinterpret_cast<x_std_PlacementNewDummy*>(to)) T(value);
        ++to;
    }
}
template <class T> inline void copyItemsBackward(const T* from, unsigned int count, T* to) {
    for (; count != 0; --count) {
        *to = *from;
        --to;
        --from;
    }
}
template <class T> inline void fillItems(T* to, unsigned int count, const T& value) {
    for (; count != 0; --count) {
        *to = value;
        ++to;
    }
}

template <class T, class A> class vector {
public:
    A alloc;
    T* first;
    T* last;
    T* capacity;
    vector(const A& a);
    ~vector();
    unsigned int size() const { return static_cast<unsigned int>(last - first); }
    void clear();
    void clearItems() { eraseItems(0, size()); }
    void eraseItems(unsigned int index, unsigned int count) {
        unsigned int length = size();
        if (index < length) {
            unsigned int tail = length - index;
            if (index + count > length)
                count = tail;
            CopyItems(first + index, first + (index + count), tail - count);
            T* item = last - count;
            last = item;
            DestroyItems(item, count);
        }
    }
    void reserve(unsigned int n);
    void push_back(const T& val);
    T* erase(T* pos);
    void insert(unsigned int pos, unsigned int count, const T& val);
    void resize(unsigned int n, T val);
    inline void reserveItems(unsigned int n);
    inline void pushItem(const T& val);
    inline void insertItems(unsigned int pos, unsigned int count, const T& val);
    inline void destroy();
    inline void freeItems();
    void pop_back();
    void popItem() {
        --last;
        last->~T();
    }
    // Default construction: the allocator is copied out and the range is empty.
    vector() { init(); }
    vector* init() { return assign(alloc); }
    vector* assign(A source) {
        alloc = source;
        first = 0;
        last = 0;
        capacity = 0;
        return this;
    }
};

template <class T, class A> vector<T, A>::vector(const A& a)
    : alloc(a), first(0), last(0), capacity(0) {}

template <class T, class A> vector<T, A>::~vector() { destroy(); }

template <class T, class A> inline void vector<T, A>::destroy() {
    clearItems();
    freeItems();
}

template <class T, class A> inline void vector<T, A>::freeItems() {
    T* p = first;
    if (x_std::x_std_deallocator_function) {
        x_std::x_std_deallocator_function(p);
    } else if (p) {
        delete[] reinterpret_cast<char*>(p);
    }
}

template <class T, class A> inline void vector<T, A>::reserveItems(unsigned int n) {
    T* old_first = first;
    unsigned int cap = static_cast<unsigned int>(capacity - old_first);
    if (cap >= n) return;
    T* old_last = last;
    if (n < 128 / sizeof(T)) n = 128 / sizeof(T);
    unsigned int doubled = cap + cap;
    if (n < doubled) n = doubled;
    T* new_first;
    if (!x_std_allocator_function) {
        new_first = static_cast<T*>(game_allocate_bytes(n * sizeof(T)));
    } else {
        new_first = static_cast<T*>(x_std_allocator_function(n * sizeof(T)));
    }
    T* new_last = new_first + (old_last - old_first);
    capacity = new_first + n;
    first = new_first;
    last = new_last;
    for (T* dst = new_first, *src = old_first; dst < new_last; ++dst, ++src) {
        ::new (reinterpret_cast<x_std_PlacementNewDummy*>(dst)) T(*src);
    }
    for (T* p = old_first; p < old_last; ++p) {
        p->~T();
    }
    if (x_std::x_std_deallocator_function) {
        x_std_deallocator_function(old_first);
    } else if (old_first) {
        delete[] reinterpret_cast<char*>(old_first);
    }
}

template <class T, class A> inline void vector<T, A>::pushItem(const T& val) {
    if (capacity <= last) {
        reserve(static_cast<unsigned int>(last - first) + 1);
    }
    ::new (reinterpret_cast<x_std_PlacementNewDummy*>(last)) T(val);
    ++last;
}

template <class T, class A> inline void vector<T, A>::insertItems(unsigned int index, unsigned int count, const T& value) {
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
        T* newFirst;
        if (!x_std_allocator_function)
            newFirst = static_cast<T*>(game_allocate_bytes(newSpace * sizeof(T)));
        else
            newFirst = static_cast<T*>(x_std_allocator_function(newSpace * sizeof(T)));
        capacity = newFirst + newSpace;
        first = newFirst;
        last = newFirst;
        constructCopies(oldFirst, index, first);
        constructFill(first + index, count, value);
        constructCopies(oldFirst + index, tail, first + (index + count));
        for (T* item = oldFirst; item < oldLast; ++item)
            item->~T();
        if (x_std::x_std_deallocator_function) {
            x_std_deallocator_function(oldFirst);
        } else if (oldFirst) {
            delete[] reinterpret_cast<char*>(oldFirst);
        }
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

template <class InputIt, class T> InputIt find(InputIt first, InputIt last, const T& value);
template <class InputIt, class T> inline InputIt findItem(InputIt first, InputIt last, const T& value) {
    for (; first != last; ++first) {
        if (*first == value) break;
    }
    return first;
}
}

class CLightning::CBranch {
public:
    class CBranchNode {
    public:
        char data[0x30];
    };
    x_std::vector<CBranchNode, x_std::allocator<CBranchNode> > nodes;
};

// Its separate copy is not here in retail.
namespace x_std { template <> vector<int, allocator<int> >::~vector(); }

class CActorTypeInfo::CModeInformation {
public:
    x_std::vector<int, x_std::allocator<int> > vec;
    CModeInformation();
};

template <class T> class CActorList {
public:
    static T* Actor(const x_std::list<safe_ptr<CActor>, x_std::allocator<safe_ptr<CActor> > >::const_iterator& it);
    static inline T* ActorAt(const x_std::list<safe_ptr<CActor>, x_std::allocator<safe_ptr<CActor> > >::const_iterator& it) {
        struct node { void* next; void* prev; safe_ptr<CActor> value; };
        return reinterpret_cast<T*>(static_cast<CActor*>(reinterpret_cast<const node*>(it.position)->value));
    }
};

template <class T, class InfoT> class CActorInfoList : public x_std::list<x_std::pair<safe_ptr<CActor>, InfoT>, x_std::allocator<x_std::pair<safe_ptr<CActor>, InfoT> > > {
public:
    typedef x_std::list<x_std::pair<safe_ptr<CActor>, InfoT>, x_std::allocator<x_std::pair<safe_ptr<CActor>, InfoT> > > list_t;
    static T* Actor(const typename list_t::iterator& it);
    static InfoT* Info(const typename list_t::iterator& it);
    static inline T* ActorAt(const typename list_t::iterator& it) {
        struct node { void* next; void* prev; x_std::pair<safe_ptr<CActor>, InfoT> value; };
        return static_cast<T*>(static_cast<CActor*>(reinterpret_cast<node*>(it.position)->value.first));
    }
    static inline InfoT* InfoAt(const typename list_t::iterator& it) {
        struct node { void* next; void* prev; x_std::pair<safe_ptr<CActor>, InfoT> value; };
        return &reinterpret_cast<node*>(it.position)->value.second;
    }
};

template <class T, class Links> class CSimpleInlineFrontList {
    static inline T*& Next(T* item) { return static_cast<Links*>(item)->next; }
    static inline T*& Prev(T* item) { return static_cast<Links*>(item)->prev; }
public:
    static void erase(T*& head, T* item);
    static void push_front(T*& head, T* item);
    static inline void eraseItem(T*& head, T* item) {
        T* next = Next(item);
        T* prev = Prev(item);
        if (item == head) {
            head = next;
        } else {
            Next(prev) = next;
        }
        if (next) {
            Prev(next) = prev;
        }
    }
    static inline void pushItem(T*& head, T* item) {
        if (head) {
            Prev(head) = item;
        }
        Next(item) = head;
        Prev(item) = 0;
        head = item;
    }
};

// An actor as the list deletes it: only the place of the virtual destructor matters.
struct DeletableActor {
    char unknown0[0x260];
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual ~DeletableActor();
};

template <class T, class Links> class CInlineList {
    static inline T*& Next(T* item) { return static_cast<Links*>(item)->next; }
    static inline T*& Prev(T* item) { return static_cast<Links*>(item)->prev; }
public:
    struct iterator {
        T* node;
        CInlineList* list;
        iterator(T* n, CInlineList* l) { list = l; node = n; }
    };
    T* head;
    T* tail;
    unsigned int count;
    void push_back(T* item);
    iterator erase(T* item, bool destroy);
    inline void pushItem(T* item) {
        Prev(item) = tail;
        Next(item) = 0;
        if (!tail) {
            head = item;
        } else {
            Next(tail) = item;
        }
        tail = item;
        ++count;
    }
    inline iterator eraseItem(T* item, bool destroy) {
        T* prev = Prev(item);
        T* next = Next(item);
        if (!prev) {
            head = next;
        } else {
            Next(prev) = next;
        }
        if (!next) {
            tail = prev;
        } else {
            Prev(next) = prev;
        }
        if (destroy)
            delete reinterpret_cast<DeletableActor*>(item);
        --count;
        return iterator(next, this);
    }
};

// Shapes that the separate container functions below share. The element types are only known by size.
struct Item4 { int a; };
// The complete container templates of the library. This file has its own x_std::vector and x_std::list, whose members are separate
// functions, so the inline ones get other names here.
#define vector inline_vector
#define list inline_list
#define allocator inline_allocator
#include "game/x_list.hpp"
#undef vector
#undef list
#undef allocator

struct Item8 { int a, b; };
struct Item16 { int a, b, c, d; };
struct Item28 { int a[7]; };
struct Item40 { int a[10]; };
typedef x_std::vector<short, x_std::allocator<short> > Vector2;
typedef x_std::vector<Item4, x_std::allocator<Item4> > Vector4;
typedef x_std::vector<Item8, x_std::allocator<Item8> > Vector8;
typedef x_std::vector<Item16, x_std::allocator<Item16> > Vector16;
typedef x_std::vector<Item28, x_std::allocator<Item28> > Vector28;
typedef x_std::vector<Item40, x_std::allocator<Item40> > Vector40;

inline void Deallocate(void* block) {
    if (x_std::x_std_deallocator_function)
        x_std::x_std_deallocator_function(block);
    else if (block)
        delete[] static_cast<char*>(block);
}
inline void* Allocate(unsigned int size) {
    if (!x_std::x_std_allocator_function)
        return game_allocate_bytes(size);
    else
        return x_std::x_std_allocator_function(size);
}

// Header of a list, constructed in place.
class InPlace;
inline void* operator new(unsigned int, InPlace* place) { return place; }
struct ListAnchor {
    x_std::allocator<int> alloc;
    void* next;
    void* previous;
    ListAnchor(const x_std::allocator<int>& source) : alloc(source), next(0), previous(0) {}
};
struct ListHeader {
    int word0;
    ListAnchor anchor;   // 4
    unsigned int count;  // 16
    ListHeader(const x_std::allocator<int>& source) : anchor(source) {
        anchor.next = &anchor.next;
        anchor.previous = &anchor.next;
        count = 0;
    }
    ListHeader* init() { return new (reinterpret_cast<InPlace*>(this)) ListHeader(anchor.alloc); }
};

struct ListNode {
    ListNode* next;
    ListNode* previous;
};
struct IntNode : ListNode { int value; };
struct BranchNode : ListNode { CLightning::CBranch value; char rest[32]; };
struct NodeList {
    int words[2];
    ListNode root;       // 8
    unsigned int count;  // 16
    void pushBack(ListNode* node) {
        ListNode* end = &root;
        ListNode* last = end->previous;
        last->next = node;
        node->previous = last;
        end->previous = node;
        node->next = end;
        ++count;
    }
    void pushFront(ListNode* node) {
        ListNode* end = &root;
        ListNode* first = root.next;
        root.next = node;
        node->previous = end;
        first->previous = node;
        node->next = first;
        ++count;
    }
};
template <class T> struct ValueNode : ListNode { T value; };

// The first node goes: out of the list, then its value, then its memory.
template <class T> inline void PopFront(NodeList* self, T*) {
    ListNode* entry = self->root.next;
    if (entry != &self->root) {
        ListNode* next = entry->next;
        ListNode* previous = entry->previous;
        next->previous = previous;
        previous->next = next;
        --self->count;
        static_cast<ValueNode<T>*>(entry)->value.~T();
        Deallocate(entry);
    }
}
template <class T> inline void ClearList(NodeList* self, T* type) {
    while (self->count != 0)
        PopFront(self, type);
}

// Weak pointer as an element: it joins the ring of pointers that its target heads.
struct WeakLink {
    WeakLink* next;
    WeakLink* previous;
    WeakLink* target;
    WeakLink(const WeakLink& other) : next(0), previous(0), target(other.target) {
        if (target) {
            WeakLink* first = target->next;
            target->next = this;
            next = first;
            previous = first->previous;
            first->previous = this;
        }
    }
};
typedef x_std::vector<WeakLink, x_std::allocator<WeakLink> > WeakVector;
struct Matrix { float m[4][4]; };
struct Item48 { int a[12]; };
typedef x_std::vector<Item48, x_std::allocator<Item48> > Vector48;

struct NodeIterator {
    ListNode* position;
    void* operator*() const { return position + 1; }
    NodeIterator& operator++() { position = position->next; return *this; }
    bool operator==(const NodeIterator& other) const { return position == other.position; }
    bool operator!=(const NodeIterator& other) const { return position != other.position; }
};
// A connection between two actors. Its class derives from CActor. INFERRED
struct Connection {
    char unknown0[640];
    int from[3];  // 640: weak pointer
    int to[3];    // 652: weak pointer
};
CActor* ActorOf(const void* pointer) __asm__("sym_ActorOfPointer");  // safe_ptr<CActor>::operator CActor*; under its own name the compiler writes a copy here
struct IsConnectedTo {
    CActor* actor;
    bool operator()(const Connection* connection) const {
        return actor == ActorOf(connection->from) || actor == ActorOf(connection->to);
    }
};
struct ConnectionIterator {
    ListNode* position;
    Connection* operator*() const { return static_cast<ValueNode<Connection*>*>(position)->value; }
    ConnectionIterator& operator++() { position = position->next; return *this; }
    bool operator!=(const ConnectionIterator& other) const { return position != other.position; }
};
struct BitReader {
    int bit;   // of the current byte
    int left;  // bits that are not read yet
    int word8;
    const unsigned char* data;
};
struct Vector3f { float x, y, z; };
struct ModeTable {
    struct Waiting {
        unsigned int index;
        void (*function)(void*);
        void* argument;
    };
    struct Entry {
        int word0;
        unsigned int state;  // 4: the last three 16-bit values mean "none". INFERRED
        int words[3];
        bool isNone() const { return !(state - 0xFFFD > 2); }
        bool isEmpty() const { return state == 0xFFFD; }
    };
    int word0;
    Entry* entries;
    int fields[11];
    NodeList waiting;  // 52: calls for when an entry is ready. INFERRED
    const Entry& at(unsigned int index) const { return entries[index]; }
};
template <class T> inline void Append(NodeList* self, const T& value) {
    ValueNode<T>* node = static_cast<ValueNode<T>*>(Allocate(sizeof(ValueNode<T>)));
    new (reinterpret_cast<x_std_PlacementNewDummy*>(&node->value)) T(value);
    self->pushBack(node);
}
// Items that own strings. The string is one pointer; the shared empty text is never freed.
extern "C" void* m_EmptyData__Q25x_std6string;
struct String {
    void* data;
    String(const String& other) __asm__("__ct__Q25x_std6stringFRCQ25x_std6string");
    ~String() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete();
    }
    String& operator=(const String& other) __asm__("__as__Q25x_std6stringFRCQ25x_std6string");
    void Delete() __asm__("Delete__Q25x_std6stringFv");
};
struct StringPair {
    String first, second;
};
struct StringRecord {
    int word0, word4;
    float value;
    int word12, word16;
    String first, second;
};
struct MeshRecord {
    Vector3f low, high;
    unsigned short short24, short26;
    unsigned char byte28, byte29;
    int word32;
    String name;
};
typedef x_std::inline_vector<StringPair> StringPairs;
typedef x_std::inline_vector<StringRecord> StringRecords;
typedef x_std::inline_vector<MeshRecord> MeshRecords;
typedef x_std::inline_vector<Item48> Items48;
// A vector of 48-byte items with its bounds.
struct ItemGroup {
    Items48 items;
    Vector3f center;
    int words[5];
};
// Weak pointer to an actor, with a count and a time.
struct ActorLink {
    ActorLink* next;
    ActorLink* previous;
    ActorLink* target;
    void Join() {
        if (target) {
            ActorLink* first = target->next;
            target->next = this;
            next = first;
            previous = first->previous;
            first->previous = this;
        }
    }
    ActorLink(ActorLink* actor) : next(0), previous(0), target(actor) { Join(); }
    ActorLink(const ActorLink& other) : next(0), previous(0), target(other.target) { Join(); }
    ~ActorLink() {
        if (target) {
            ActorLink* after = next;
            ActorLink* before = previous;
            after->previous = before;
            before->next = after;
        }
    }
};
extern "C" {
// The functions of this unit are shared copies; their constants stand with the files that first used them.
extern const float lbl_80269234[];   // 0.0f; as a single float its load moves up in Add__52CActorInfoList_6CActor_Q27CPortal16CNearbyActorInfo_FP6CActor
extern const float lbl_8026A9C4;   // 1.0f
extern const float lbl_8026A9C8;   // 0.25f
extern const float lbl_8026A9CC;   // 0.5f
extern const float lbl_8026A9D0;   // 0.0f
extern const float lbl_8026A9E0;   // 1.0f
}
struct ActorTime {
    int count;
    float time;
    ActorTime() : count(0), time(lbl_80269234[0]) {}
};
struct ActorTimeItem {
    ActorLink actor;
    ActorTime info;
    ActorTimeItem(const ActorLink& link, const ActorTime& value) : actor(link), info(value) {}
};
inline void AppendTime(x_std::inline_list<ActorTimeItem>* self, const ActorTimeItem& value) {
    x_std::inline_list<ActorTimeItem>::node* node = x_std::inline_list<ActorTimeItem>::newNode();
    new (reinterpret_cast<x_std_PlacementNewDummy*>(&node->value)) ActorTimeItem(value);
    x_std::inline_list<ActorTimeItem>::link* entry = &node->links;
    x_std::inline_list<ActorTimeItem>::link* end = &self->root;
    x_std::inline_list<ActorTimeItem>::link* last = end->previous;
    last->next = entry;
    entry->previous = last;
    end->previous = entry;
    entry->next = end;
    ++self->count;
}
struct ModeHandle {
    unsigned int index;
    void* data;
};
struct Color3 {
    float x, y, z;
    Color3(float a, float b, float c) : x(a), y(b), z(c) {}
};

// An actor near a portal, with 16 bytes about it.
struct NearbyItem {
    ActorLink actor;
    int info[4];
};

// An actor with two vectors at its end.
struct OwnerActor : CActor {
    char fields[640 - sizeof(CActor)];
    Vector4 first;   // 640
    Vector4 second;  // 656
};

extern "C" {
void ignore_arena_count__FRCUi(const unsigned int&);
void UNREF__FRCUi(const void*);
void __builtin_delete(void* memory);
void __dt__6CActorFv(void* self, int flags);
extern void* __vt__7CRegion[];
extern void* __vt__7CPickup[];
struct ObjectCount { int value; };
extern ObjectCount m_TotalCount__7CRegion;  // number of live objects. INFERRED
void __dt__Q25x_std48vector_P7CRegion_Q25x_std20allocator_P7CRegion__Fv(void* vector, int flags);
}
struct VecPtr { void* first; void* last; void* capacity; };
// The same with the allocator in front.
struct AllocatorVecPtr { void* allocator; void* first; void* last; void* capacity; };
struct LinkNode { LinkNode* next; LinkNode* prev; void* extra; };
// Address of an element whose size is only known at run time.
struct StrideIndex { int stride; };
typedef x_std::vector<void*, x_std::allocator<void*> > PointerVector;
typedef void* Pointer;
typedef x_std::vector<unsigned short, x_std::allocator<unsigned short> > ShortVector;

#endif
