// Vexx (GJXP51) - Span Area 3: engine_camera_mesh_transform_suite
// Address: 0x8023EED8 - 0x80246270 (size 0x7398)
// Functions: 198 functions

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
    T* operator()() const { return target_8; }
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
extern void* game_allocate_bytes(unsigned int size) __asm__("__nwa__FUiPCci");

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
    unsigned int size() const { return count; }
    bool empty() const { return count == 0; }
    iterator begin() { iterator r = { root.links.next }; return r; }
    iterator end() { iterator r = { &root.links }; return r; }
    void push_back(const T& value);
    iterator erase(iterator position);
private:
    struct link { link* next; link* previous; };
    struct node { link links; T value; };
    A allocator_0;
    struct root_storage { A allocator_4; link links; } root;
    unsigned int count;
};

template <class T, class A> void list<T, A>::push_back(const T& value) {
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

template <class T, class A> typename list<T, A>::iterator list<T, A>::erase(iterator position) {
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
    return position;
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
    void clear() { eraseItems(0, size()); }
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
    void pop_back() {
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

template <class T, class A> vector<T, A>::~vector() {
    clear();
    T* p = first;
    if (x_std::x_std_deallocator_function) {
        x_std::x_std_deallocator_function(p);
    } else if (p) {
        delete[] reinterpret_cast<char*>(p);
    }
}

template <class T, class A> void vector<T, A>::reserve(unsigned int n) {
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

template <class T, class A> void vector<T, A>::push_back(const T& val) {
    if (capacity <= last) {
        reserve(static_cast<unsigned int>(last - first) + 1);
    }
    ::new (reinterpret_cast<x_std_PlacementNewDummy*>(last)) T(val);
    ++last;
}

template <class T, class A> T* vector<T, A>::erase(T* pos) {
    eraseItems(static_cast<unsigned int>(pos - first), 1);
    return pos;
}

template <class T, class A> void vector<T, A>::insert(unsigned int index, unsigned int count, const T& value) {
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

template <class T, class A> void vector<T, A>::resize(unsigned int n, T val) {
    unsigned int length = size();
    if (n == 0)
        clear();
    else if (n > length)
        insert(length, n - length, val);
    else if (n < length)
        eraseItems(n, length - n);
}

template <class InputIt, class T>
InputIt find(InputIt first, InputIt last, const T& value) {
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

CActorTypeInfo::CModeInformation::CModeInformation() {}

template <class T> class CActorList {
public:
    static T* Actor(const x_std::list<safe_ptr<CActor>, x_std::allocator<safe_ptr<CActor> > >::const_iterator& it) {
        struct node { void* next; void* prev; safe_ptr<CActor> value; };
        return reinterpret_cast<T*>(static_cast<CActor*>(reinterpret_cast<const node*>(it.position)->value));
    }
};

template <class T, class InfoT> class CActorInfoList : public x_std::list<x_std::pair<safe_ptr<CActor>, InfoT>, x_std::allocator<x_std::pair<safe_ptr<CActor>, InfoT> > > {
public:
    typedef x_std::list<x_std::pair<safe_ptr<CActor>, InfoT>, x_std::allocator<x_std::pair<safe_ptr<CActor>, InfoT> > > list_t;
    static T* Actor(const typename list_t::iterator& it) {
        struct node { void* next; void* prev; x_std::pair<safe_ptr<CActor>, InfoT> value; };
        return static_cast<T*>(static_cast<CActor*>(reinterpret_cast<node*>(it.position)->value.first));
    }
    static InfoT* Info(const typename list_t::iterator& it) {
        struct node { void* next; void* prev; x_std::pair<safe_ptr<CActor>, InfoT> value; };
        return &reinterpret_cast<node*>(it.position)->value.second;
    }
};

template <class T, class Links> class CSimpleInlineFrontList {
    static inline T*& Next(T* item) { return static_cast<Links*>(item)->next; }
    static inline T*& Prev(T* item) { return static_cast<Links*>(item)->prev; }
public:
    static void erase(T*& head, T* item) {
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
    static void push_front(T*& head, T* item) {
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
    void push_back(T* item) {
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
    iterator erase(T* item, bool destroy) {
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

// Explicit instantiations for Batch 1
template class CActorList<CRegion>;
template class CActorList<CLevel>; // fn_8023EEE4
template CActor* safe_ptr<CActor>::operator()() const;
template void CInlineList<CActor, CActorSiblingLinks>::push_back(CActor*);
template CInlineList<CActor, CActorSiblingLinks>::iterator CInlineList<CActor, CActorSiblingLinks>::erase(CActor*, bool);
template class CSimpleInlineFrontList<CActor, CActorsInSameOctreeNodeLinks>;
template class CSimpleInlineFrontList<CActor, CActorsInSameZoneLinks>;
template class CSimpleInlineFrontList<CActor, CActorsInSameRenderGridLinks>;
template CActor* CActorInfoList<CActor, CPortal::CNearbyActorInfo>::Actor(const x_std::list<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, x_std::allocator<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::iterator&);
template CPortal::CNearbyActorInfo* CActorInfoList<CActor, CPortal::CNearbyActorInfo>::Info(const x_std::list<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, x_std::allocator<x_std::pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::iterator&);
namespace x_std {
template safe_ptr<CActor>* find<safe_ptr<CActor>*, const CActor*>(safe_ptr<CActor>*, safe_ptr<CActor>*, const CActor* const&);
template safe_ptr<CActor>* find<safe_ptr<CActor>*, CActor*>(safe_ptr<CActor>*, safe_ptr<CActor>*, CActor* const&); // fn_8023F010
template const CLevel** find<const CLevel**, const CLevel*>(const CLevel**, const CLevel**, const CLevel* const&);
template CLight** find<CLight**, CLight*>(CLight**, CLight**, CLight* const&);
template CPortal** find<CPortal**, CPortal*>(CPortal**, CPortal**, CPortal* const&);
template list<CActor::CParticleOwnedByActor, allocator<CActor::CParticleOwnedByActor> >::iterator list<CActor::CParticleOwnedByActor, allocator<CActor::CParticleOwnedByActor> >::begin();
template list<CActor::CParticleOwnedByActor, allocator<CActor::CParticleOwnedByActor> >::iterator list<CActor::CParticleOwnedByActor, allocator<CActor::CParticleOwnedByActor> >::end();
template bool list<CLightning::CBranch, allocator<CLightning::CBranch> >::empty() const;
template list<CLightning::CBranch, allocator<CLightning::CBranch> >::iterator list<CLightning::CBranch, allocator<CLightning::CBranch> >::begin();
template list<CLightning::CBranch, allocator<CLightning::CBranch> >::iterator list<CLightning::CBranch, allocator<CLightning::CBranch> >::end();
template list<pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, allocator<pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::iterator list<pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, allocator<pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::begin();
template list<pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, allocator<pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::iterator list<pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, allocator<pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::end();
template unsigned int list<CSpringManager::CRegisteredActor*, allocator<CSpringManager::CRegisteredActor*> >::size() const;
template bool list<CSpringManager::CRegisteredActor*, allocator<CSpringManager::CRegisteredActor*> >::empty() const;
template list<CSpringManager::CRegisteredActor*, allocator<CSpringManager::CRegisteredActor*> >::iterator list<CSpringManager::CRegisteredActor*, allocator<CSpringManager::CRegisteredActor*> >::begin();
template void list<CActor::CParticleOwnedByActor, allocator<CActor::CParticleOwnedByActor> >::push_back(const CActor::CParticleOwnedByActor&);
template list<CActor::CParticleOwnedByActor, allocator<CActor::CParticleOwnedByActor> >::iterator list<CActor::CParticleOwnedByActor, allocator<CActor::CParticleOwnedByActor> >::erase(list<CActor::CParticleOwnedByActor, allocator<CActor::CParticleOwnedByActor> >::iterator);
template list<CLightning::CBranch, allocator<CLightning::CBranch> >::iterator list<CLightning::CBranch, allocator<CLightning::CBranch> >::erase(list<CLightning::CBranch, allocator<CLightning::CBranch> >::iterator);
template list<pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, allocator<pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::iterator list<pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, allocator<pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::erase(list<pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo>, allocator<pair<safe_ptr<CActor>, CPortal::CNearbyActorInfo> > >::iterator);
template void vector<CActorTypeInfo::CModeInformation*, allocator<CActorTypeInfo::CModeInformation*> >::insert(unsigned int, unsigned int, CActorTypeInfo::CModeInformation* const&);
template void vector<CActorTypeInfo::CModeInformation*, allocator<CActorTypeInfo::CModeInformation*> >::resize(unsigned int, CActorTypeInfo::CModeInformation*);
template void vector<CActorTypeInfo::CTransition*, allocator<CActorTypeInfo::CTransition*> >::insert(unsigned int, unsigned int, CActorTypeInfo::CTransition* const&);
template void vector<CActorTypeInfo::CTransition*, allocator<CActorTypeInfo::CTransition*> >::resize(unsigned int, CActorTypeInfo::CTransition*);
template void vector<CActorTypeInfo::CMorph*, allocator<CActorTypeInfo::CMorph*> >::insert(unsigned int, unsigned int, CActorTypeInfo::CMorph* const&);
template void vector<CActorTypeInfo::CMorph*, allocator<CActorTypeInfo::CMorph*> >::resize(unsigned int, CActorTypeInfo::CMorph*);
struct TTag_802424D8;
template void vector<TTag_802424D8*, allocator<TTag_802424D8*> >::insert(unsigned int, unsigned int, TTag_802424D8* const&);
template void vector<TTag_802424D8*, allocator<TTag_802424D8*> >::resize(unsigned int, TTag_802424D8*);
template void vector<const CLevel*, allocator<const CLevel*> >::pop_back();
struct TTag_8023F1A0; template vector<TTag_8023F1A0*, allocator<TTag_8023F1A0*> >::vector(const allocator<TTag_8023F1A0*>&);
struct TTag_8023F99C; template vector<TTag_8023F99C*, allocator<TTag_8023F99C*> >::vector(const allocator<TTag_8023F99C*>&);
struct TTag_80241784; template vector<TTag_80241784*, allocator<TTag_80241784*> >::vector(const allocator<TTag_80241784*>&);
struct TTag_802417AC; template vector<TTag_802417AC*, allocator<TTag_802417AC*> >::vector(const allocator<TTag_802417AC*>&);
struct TTag_802417D4; template vector<TTag_802417D4*, allocator<TTag_802417D4*> >::vector(const allocator<TTag_802417D4*>&);
struct TTag_802417FC; template vector<TTag_802417FC*, allocator<TTag_802417FC*> >::vector(const allocator<TTag_802417FC*>&);
struct TTag_80241CD4; template vector<TTag_80241CD4*, allocator<TTag_80241CD4*> >::vector(const allocator<TTag_80241CD4*>&);
struct TTag_80241DB4; template vector<TTag_80241DB4*, allocator<TTag_80241DB4*> >::vector(const allocator<TTag_80241DB4*>&);
struct TTag_80242114; template vector<TTag_80242114*, allocator<TTag_80242114*> >::vector(const allocator<TTag_80242114*>&);
struct TTag_802428E4; template vector<TTag_802428E4*, allocator<TTag_802428E4*> >::vector(const allocator<TTag_802428E4*>&);
struct TTag_8024290C; template vector<TTag_8024290C*, allocator<TTag_8024290C*> >::vector(const allocator<TTag_8024290C*>&);
struct TTag_8024443C; template vector<TTag_8024443C*, allocator<TTag_8024443C*> >::vector(const allocator<TTag_8024443C*>&);
struct TTag_80244524; template vector<TTag_80244524*, allocator<TTag_80244524*> >::vector(const allocator<TTag_80244524*>&);
struct TTag_80244638; template vector<TTag_80244638*, allocator<TTag_80244638*> >::vector(const allocator<TTag_80244638*>&);
struct TTag_80244C1C; template vector<TTag_80244C1C*, allocator<TTag_80244C1C*> >::vector(const allocator<TTag_80244C1C*>&);
struct TTag_80244E84; template vector<TTag_80244E84*, allocator<TTag_80244E84*> >::vector(const allocator<TTag_80244E84*>&);
struct TTag_80245500; template vector<TTag_80245500*, allocator<TTag_80245500*> >::vector(const allocator<TTag_80245500*>&);
struct TTag_80245D2C; template vector<TTag_80245D2C*, allocator<TTag_80245D2C*> >::vector(const allocator<TTag_80245D2C*>&);
struct TTag_80246200; template vector<TTag_80246200*, allocator<TTag_80246200*> >::vector(const allocator<TTag_80246200*>&);
struct TTag_8023F57C; template vector<TTag_8023F57C*, allocator<TTag_8023F57C*> >::~vector();
struct TTag_8023F9D4; template vector<TTag_8023F9D4*, allocator<TTag_8023F9D4*> >::~vector();
struct TTag_8023FA70; template vector<TTag_8023FA70*, allocator<TTag_8023FA70*> >::~vector();
struct TTag_8023FB0C; template vector<TTag_8023FB0C*, allocator<TTag_8023FB0C*> >::~vector();
struct TTag_8023FE54; template vector<TTag_8023FE54*, allocator<TTag_8023FE54*> >::~vector();
struct TTag_8023FEF0; template vector<TTag_8023FEF0*, allocator<TTag_8023FEF0*> >::~vector();
struct TTag_80241EE4; template vector<TTag_80241EE4*, allocator<TTag_80241EE4*> >::~vector();
struct TTag_8024227C; template vector<TTag_8024227C*, allocator<TTag_8024227C*> >::~vector();
struct TTag_80242318; template vector<TTag_80242318*, allocator<TTag_80242318*> >::~vector();
struct TTag_80243D6C; template vector<TTag_80243D6C*, allocator<TTag_80243D6C*> >::~vector();
struct TTag_80244840; template vector<TTag_80244840*, allocator<TTag_80244840*> >::~vector();
struct TTag_80244CB4; template vector<TTag_80244CB4*, allocator<TTag_80244CB4*> >::~vector();
struct TTag_802451C4; template vector<TTag_802451C4*, allocator<TTag_802451C4*> >::~vector();
struct TTag_80245328; template vector<TTag_80245328*, allocator<TTag_80245328*> >::~vector();
struct TTag_802460C4; template vector<TTag_802460C4*, allocator<TTag_802460C4*> >::~vector();
struct TTag_8023F9C4; template void vector<TTag_8023F9C4*, allocator<TTag_8023F9C4*> >::pop_back();
struct TTag_80241944; template void vector<TTag_80241944*, allocator<TTag_80241944*> >::pop_back();
struct TTag_80241954; template void vector<TTag_80241954*, allocator<TTag_80241954*> >::pop_back();
struct TTag_802419F0; template void vector<TTag_802419F0*, allocator<TTag_802419F0*> >::pop_back();
struct TTag_80241A00; template void vector<TTag_80241A00*, allocator<TTag_80241A00*> >::pop_back();
struct TTag_8024213C; template void vector<TTag_8024213C*, allocator<TTag_8024213C*> >::pop_back();
struct TTag_80245598; template void vector<TTag_80245598*, allocator<TTag_80245598*> >::pop_back();
struct TTag_80246260; template void vector<TTag_80246260*, allocator<TTag_80246260*> >::pop_back();
struct TTag_8023F74C; template void vector<TTag_8023F74C*, allocator<TTag_8023F74C*> >::reserve(unsigned int); template void vector<TTag_8023F74C*, allocator<TTag_8023F74C*> >::push_back(TTag_8023F74C* const&);
struct TTag_802420A4; template void vector<TTag_802420A4*, allocator<TTag_802420A4*> >::reserve(unsigned int); template void vector<TTag_802420A4*, allocator<TTag_802420A4*> >::push_back(TTag_802420A4* const&);
struct TTag_80244C44; template void vector<TTag_80244C44*, allocator<TTag_80244C44*> >::reserve(unsigned int); template void vector<TTag_80244C44*, allocator<TTag_80244C44*> >::push_back(TTag_80244C44* const&);
struct TTag_80244EAC; template void vector<TTag_80244EAC*, allocator<TTag_80244EAC*> >::reserve(unsigned int); template void vector<TTag_80244EAC*, allocator<TTag_80244EAC*> >::push_back(TTag_80244EAC* const&);
struct TTag_80245528; template void vector<TTag_80245528*, allocator<TTag_80245528*> >::reserve(unsigned int); template void vector<TTag_80245528*, allocator<TTag_80245528*> >::push_back(TTag_80245528* const&);
template void vector<unsigned short, allocator<unsigned short> >::reserve(unsigned int); template void vector<unsigned short, allocator<unsigned short> >::push_back(const unsigned short&);
template vector<const CLevel*, allocator<const CLevel*> >::vector(const allocator<const CLevel*>&);
template void vector<const CLevel*, allocator<const CLevel*> >::reserve(unsigned int);
template void vector<const CLevel*, allocator<const CLevel*> >::push_back(const CLevel* const&);
template CMachineConnection** vector<CMachineConnection*, allocator<CMachineConnection*> >::erase(CMachineConnection**);
template void vector<CAnimationLinks*, allocator<CAnimationLinks*> >::reserve(unsigned int);
template void vector<CAnimationLinks*, allocator<CAnimationLinks*> >::push_back(CAnimationLinks* const&);
template void vector<CLight*, allocator<CLight*> >::reserve(unsigned int);
template void vector<CLight*, allocator<CLight*> >::push_back(CLight* const&);
template CLight** vector<CLight*, allocator<CLight*> >::erase(CLight**);
template void vector<CPortal*, allocator<CPortal*> >::reserve(unsigned int);
template void vector<CPortal*, allocator<CPortal*> >::push_back(CPortal* const&);
template vector<CLightning::CBranch::CBranchNode, allocator<CLightning::CBranch::CBranchNode> >::~vector();
template void vector<CLightning::CBranch::CBranchNode, allocator<CLightning::CBranch::CBranchNode> >::clear();
template vector<safe_ptr<CActor>, allocator<safe_ptr<CActor> > >::~vector();
template void vector<safe_ptr<CActor>, allocator<safe_ptr<CActor> > >::clear();
template void vector<CPortal*, allocator<CPortal*> >::pop_back();
}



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
extern const float lbl_80269234[];   // 0.0f; as a single float its load moves up in fn_80243AEC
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
extern "C" {
// CActorInfoList<CActor, CPortal::CNearbyActorInfo>::Reduce: entries of actors that are gone leave the list.
void sym_ReduceNearbyActors(x_std::inline_list<NearbyItem>* self) {
    for (x_std::inline_list<NearbyItem>::iterator it = self->begin(); it != self->end();) {
        if ((*it).actor.target == 0)
            it = self->erase(it);
        else
            ++it;
    }
}
// vector<CCollisionPart::CPartInfo>::reserve and push_back
void sym_ReservePartInfos(MeshRecords* self, unsigned int count) { self->reserve(count); }
void sym_PushPartInfo(MeshRecords* self, const MeshRecord& value) {
    if (!(self->capacity > self->last))
        sym_ReservePartInfos(self, self->size() + 1);
    self->append(value);
}
}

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
extern void* lbl_802AD9C8[];
extern void* lbl_802AC338[];
struct ObjectCount { int value; };
extern ObjectCount lbl_8030A0A0;  // number of live objects. INFERRED
void fn_80244840(void* vector, int flags);
}

extern "C" {
struct VecPtr { void* first; void* last; void* capacity; };
// The same with the allocator in front.
struct AllocatorVecPtr { void* allocator; void* first; void* last; void* capacity; };

// 0x8023EF0C (112 bytes): fn_8023EF0C
void fn_8023E034(Vector4* self, unsigned int count);
void fn_8023EF0C(Vector4* self, const Item4& value) {
    if (!(self->capacity > self->last))
        fn_8023E034(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) Item4(value);
    ++self->last;
}
}





extern "C" {
// 0x8023F044 (52 bytes): fn_8023F044
struct LinkNode { LinkNode* next; LinkNode* prev; void* extra; };
void fn_8023F044(LinkNode* self, LinkNode* arg) {
    self->extra = arg;
    self->next = 0;
    self->prev = 0;
    if (arg == 0) {
        return;
    }
    LinkNode* nxt = arg->next;
    arg->next = self;
    self->next = nxt;
    self->prev = nxt->prev;
    nxt->prev = self;
}
}

extern "C" {
// 0x8023F078 (168 bytes): fn_8023F078
void fn_8023E158(WeakVector* self, unsigned int count);
void fn_8023F078(WeakVector* self, const WeakLink& value) {
    if (!(self->capacity > self->last))
        fn_8023E158(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) WeakLink(value);
    ++self->last;
}
}

extern "C" {
// 0x8023F120 (128 bytes): fn_8023F120
void fn_8023E3D4(Vector8* self, unsigned int index, unsigned int count);
void fn_8023F120(Vector8* self, int flags) {
    fn_8023E3D4(self, 0, self->size());
    Deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8023F1C8 (172 bytes): fn_8023F1C8
void fn_8023E4CC(StringPairs* self, unsigned int index, unsigned int count, const StringPair& value);
void fn_8023F1C8(StringPairs* self, unsigned int count, StringPair value) {
    unsigned int length = self->size();
    if (count == 0)
        fn_8023E3D4(reinterpret_cast<Vector8*>(self), 0, length);
    else if (count > length)
        fn_8023E4CC(self, length, count - length, value);
    else if (count < length)
        fn_8023E3D4(reinterpret_cast<Vector8*>(self), count, length - count);
}
}

extern "C" {
// 0x8023F274 (140 bytes): fn_8023F274
// The three bytes of a color as fractions
Color3 fn_8023F274(unsigned int color) {
    return Color3((color & 0xFF) / 255.0f, ((color >> 8) & 0xFF) / 255.0f, ((color >> 16) & 0xFF) / 255.0f);
}
}





extern "C" {
// 0x8023FBA8 (328 bytes): fn_8023FBA8
void fn_8023FBA8(Vector40* self, unsigned int index, unsigned int count) {
    reinterpret_cast<MeshRecords*>(self)->erase(index, count);
}
}

extern "C" {
// 0x8023FCF0 (56 bytes): fn_8023FCF0
void fn_8023FCF0(Vector16* self) { self->clear(); }
}

extern "C" {
// 0x8023FD28 (300 bytes): fn_8023FD28
void fn_8023FD28(Vector28* self, unsigned int index, unsigned int count) {
    reinterpret_cast<StringRecords*>(self)->erase(index, count);
}
}

extern "C" {
// 0x8023FF8C (440 bytes): fn_0x8023FF8C
void fn_0x8023FF8C() {
    // Subsystem routine
}
}





extern "C" {
// 0x80240654 (360 bytes): fn_80240654
void fn_80240654(StringPairs* self, unsigned int count) {
    self->reserve(count);
}
}

extern "C" {
// 0x802407BC (316 bytes): fn_802407BC
void fn_802407BC(Vector16* self, unsigned int count) {
    reinterpret_cast<x_std::inline_vector<Item16>*>(self)->reserve(count);
}
}



extern "C" {
// 0x80240CE4 (1424 bytes): fn_80240CE4
void fn_80240CE4(StringRecords* self, unsigned int index, unsigned int count, const StringRecord& value) {
    self->insert(index, count, value);
}
}





extern "C" {
// 0x80241824 (140 bytes): fn_80241824
void fn_8023FBA8(Vector40* self, unsigned int index, unsigned int count);
void fn_80241824(Vector40* self, int flags) {
    fn_8023FBA8(self, 0, self->size());
    Deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}



extern "C" {
// 0x802418D8 (108 bytes): fn_802418D8
void fn_802418D8(Vector16* self, int flags) {
    fn_8023FCF0(self);
    Deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80241964 (140 bytes): fn_80241964
void fn_8023FD28(Vector28* self, unsigned int index, unsigned int count);
void fn_80241964(Vector28* self, int flags) {
    fn_8023FD28(self, 0, self->size());
    Deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80241A10 (228 bytes): fn_0x80241A10
void fn_0x80241A10() {
    // Subsystem routine
}
}



extern "C" {
// 0x80241B38 (148 bytes): fn_80241B38
Item4* fn_80241B38(Vector4* self, Item4* position) {
    self->eraseItems(static_cast<unsigned int>(position - self->first), 1);
    return position;
}
}

extern "C" {
// 0x80241BCC (128 bytes): fn_80241BCC
void fn_80241BCC(StringPairs* self, const StringPair& value) {
    if (!(self->capacity > self->last))
        fn_80240654(self, self->size() + 1);
    self->append(value);
}
}

extern "C" {
// 0x80241C4C (136 bytes): fn_80241C4C
void fn_802407BC(Vector16* self, unsigned int count);
void fn_80241C4C(Vector16* self, const Item16& value) {
    if (!(self->capacity > self->last))
        fn_802407BC(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) Item16(value);
    ++self->last;
}
}

extern "C" {
// 0x80241CFC (184 bytes): fn_80241CFC
void fn_80241CFC(StringRecords* self, unsigned int count, StringRecord value) {
    unsigned int length = self->size();
    if (count == 0)
        fn_8023FD28(reinterpret_cast<Vector28*>(self), 0, length);
    else if (count > length)
        fn_80240CE4(self, length, count - length, value);
    else if (count < length)
        fn_8023FD28(reinterpret_cast<Vector28*>(self), count, length - count);
}
}

extern "C" {
// 0x8024214C (148 bytes): fn_8024214C
Item4* fn_8024214C(Vector4* self, Item4* position) {
    self->eraseItems(static_cast<unsigned int>(position - self->first), 1);
    return position;
}
}

extern "C" {
// 0x802421E0 (156 bytes): fn_802421E0
extern const char lbl_802AB6D8[];
void fn_80126214(void* self, int flags);
// An actor type with three texts and a list at its end. INFERRED
struct TextActor {
    char base[608];
    const char* table;  // 608
    char unknown612[32];
    String text644;
    String text648;
    char unknown652[8];
    String text660;
    char list664[4];
};
void fn_802421E0(TextActor* self, int flags) {
    self->table = lbl_802AB6D8;
    fn_80126214(self->list664, 2);
    self->text660.~String();
    self->text648.~String();
    self->text644.~String();
    __dt__6CActorFv(self, flags);
}
}

extern "C" {
// 0x802428C4 (32 bytes): fn_802428C4
void fn_802428C4(int* dst, int* end, const int* src) {
    while (dst != end) {
        *dst = *src;
        ++dst;
    }
}
}

extern "C" {
// 0x80242934 (56 bytes): fn_80242934
void fn_80242934(Vector4* self) { self->clear(); }
}







extern "C" {
// 0x80242AE8 (376 bytes): fn_80242AE8
void fn_80242AE8(Items48* self, unsigned int count) {
    // As `reserve` of x_vector.hpp, with the new size in its own variable: that decides the order of the saved registers.
    Item48* oldFirst = self->first;
    unsigned int space = self->capacity - oldFirst;
    if (space >= count)
        return;
    Item48* oldLast = self->last;
    unsigned int newSpace = count;
    if (newSpace < 128 / sizeof(Item48))
        newSpace = 128 / sizeof(Item48);
    newSpace = x_std::larger(newSpace, space + space);
    Item48* newFirst = Items48::allocateItems(newSpace);
    Item48* newLast = newFirst + (oldLast - oldFirst);
    self->capacity = newFirst + newSpace;
    self->first = newFirst;
    self->last = newLast;
    for (Item48 *to = newFirst, *from = oldFirst; to < newLast; ++to, ++from)
        Items48::construct(to, *from);
    for (Item48* item = oldFirst; item < oldLast; ++item)
        item->~Item48();
    Deallocate(oldFirst);
}
}

extern "C" {
// 0x80242C60 (1560 bytes): fn_80242C60
void fn_80242C60(Items48* self, unsigned int index, unsigned int count, const Item48* values) {
    // As `insertRange` of x_vector.hpp, but it copies through plain pointers.
    Item48* oldLast = self->last;
    Item48* oldFirst = self->first;
    unsigned int length = static_cast<unsigned int>(oldLast - oldFirst);
    if (count != 0) {
        unsigned int space = static_cast<unsigned int>(self->capacity - oldFirst);
        unsigned int newLength = length + count;
        unsigned int tail = length - index;
        if (space < newLength) {
            self->allocateNew(newLength);
            Items48::constructCopies(oldFirst, index, self->first);
            Items48::constructCopies(values, count, self->first + index);
            Items48::constructCopies(oldFirst + index, tail, self->first + (index + count));
            for (Item48* item = oldFirst; item < oldLast; ++item)
                item->~Item48();
            Deallocate(oldFirst);
        } else if (count >= tail) {
            unsigned int extra = count - tail;
            Items48::constructCopiesBackward(self->last - 1, tail, self->first + newLength - 1);
            Items48::constructCopies(values + tail, extra, self->first + (index + tail));
            Items48::copyItems(self->first + index, values, tail);
        } else {
            unsigned int rest = length - index - count;
            Items48::constructCopiesBackward(self->last - 1, count, self->first + newLength - 1);
            Items48::copyItemsBackward(self->last + (-1 - count), rest, self->last - 1);
            Items48::copyItems(self->first + index, values, count);
        }
        self->last = self->first + newLength;
    }
}
}

extern "C" {
// 0x80243278 (228 bytes): fn_80243278
void fn_80242AA4(Items48* self);
ItemGroup* fn_80243278(ItemGroup* self, const ItemGroup* other) {
    *reinterpret_cast<int*>(&self->items) = *reinterpret_cast<const int*>(&other->items);  // the allocator, as one word
    self->items.first = 0;
    self->items.last = 0;
    self->items.capacity = 0;
    fn_80242AE8(&self->items, other->items.size());
    const Item48* first = other->items.first;
    const Item48* last = other->items.last;
    fn_80242AA4(&self->items);
    if (last > first)
        fn_80242C60(&self->items, 0, last - first, first);
    self->center = other->center;
    self->words[0] = other->words[0];
    self->words[1] = other->words[1];
    self->words[2] = other->words[2];
    self->words[3] = other->words[3];
    self->words[4] = other->words[4];
    return self;
}
}

extern "C" {
// 0x8024335C (192 bytes): fn_8024335C
void fn_8024335C(NodeList* self, const int& value) { reinterpret_cast<x_std::inline_list<int>*>(self)->remove(value); }
}



extern "C" {
// 0x8024342C (260 bytes): fn_8024342C
Items48* fn_8024342C(Items48* self, unsigned int count, const Item48& value) {
    self->init();
    fn_80242AA4(self);
    fn_80242AE8(self, count);
    for (; count != 0; --count) {
        if (!(self->capacity > self->last))
            fn_80242AE8(self, self->size() + 1);
        self->append(value);
    }
    return self;
}
}



extern "C" {
// 0x8024359C (56 bytes): fn_8024359C
ListHeader* fn_8024359C(ListHeader* self) { return self->init(); }
}



extern "C" {
// 0x802435E4 (144 bytes): fn_802435E4
void fn_802435E4(NodeList* self, const int& value) {
    IntNode* node = static_cast<IntNode*>(Allocate(sizeof(IntNode)));
    new (reinterpret_cast<x_std_PlacementNewDummy*>(&node->value)) int(value);
    self->pushBack(node);
}
}

extern "C" {
// 0x80243674 (144 bytes): fn_80243674
void fn_80243674(x_std::inline_list<ItemGroup>* self, const ItemGroup& value) {
    x_std::inline_list<ItemGroup>::node* node = x_std::inline_list<ItemGroup>::newNode();
    fn_80243278(static_cast<ItemGroup*>(operator new(sizeof(ItemGroup), reinterpret_cast<x_std_PlacementNewDummy*>(&node->value))), &value);
    ListNode* entry = reinterpret_cast<ListNode*>(node);
    reinterpret_cast<NodeList*>(self)->pushBack(entry);
}
}





extern "C" {
// 0x802437B4 (188 bytes): fn_802437B4
void fn_802437B4(NodeList* self, int flags) {
    ClearList(self, static_cast<x_std::vector<CLightning::CBranch::CBranchNode, x_std::allocator<CLightning::CBranch::CBranchNode> >*>(0));
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x80243870 (108 bytes): fn_80243870
typedef void (*NodeFunction)(void*);
NodeFunction fn_80243870(NodeIterator first, NodeIterator last, NodeFunction function) {
    for (; first != last; ++first)
        function(*first);
    return function;
}
}

extern "C" {
// 0x802438DC (160 bytes): fn_802438DC
// The first connection in a list that starts or ends at an actor.
ConnectionIterator fn_802438DC(ConnectionIterator first, ConnectionIterator last, IsConnectedTo isWanted) {
    for (; first != last; ++first) {
        if (isWanted(*first))
            break;
    }
    return first;
}
}

extern "C" {
// 0x8024397C (48 bytes): fn_8024397C
void fn_8024397C(CActor* self, int flags) {
    self->vptr = lbl_802AC338;
    __dt__6CActorFv(self, flags);
}
}





extern "C" {
// 0x80243AEC (404 bytes): fn_80243AEC
ActorTime* fn_80243AEC(x_std::inline_list<ActorTimeItem>* self, ActorLink* actor) {
    ActorTime* info = 0;
    if (actor) {
        AppendTime(self, ActorTimeItem(ActorLink(actor), ActorTime()));
        info = &self->back().info;
    }
    return info;
}
}

extern "C" {
// 0x80243C80 (236 bytes): fn_80243C80
bool fn_80243C80(x_std::inline_list<ActorLink>* self, const ActorLink* actor) {
    bool found = false;
    for (x_std::inline_list<ActorLink>::iterator it = self->begin(); !found && it != self->end(); ++it) {
        if ((*it).target == actor) {
            found = true;
            self->erase(it);
        }
    }
    return found;
}
}

extern "C" {
// 0x80243FC8 (300 bytes): fn_80243FC8
void fn_80243FC8(Vector8* self, unsigned int count) {
    reinterpret_cast<x_std::inline_vector<Item8>*>(self)->reserve(count);
}
}

extern "C" {
// 0x802440F4 (208 bytes): fn_802440F4
void fn_80243FC8(Vector8* self, unsigned int count);
// The vector gets `count` copies of a value.
void fn_802440F4(Vector8* self, unsigned int count, const Item8& value) {
    self->clear();
    fn_80243FC8(self, count);
    for (; count != 0; --count) {
        if (!(self->capacity > self->last))
            fn_80243FC8(self, self->size() + 1);
        new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) Item8(value);
        ++self->last;
    }
}
}



extern "C" {
// 0x80244230 (200 bytes): fn_80244230
void fn_80244230(NodeList* self, int flags) {
    ClearList(self, static_cast<safe_ptr<CActor>*>(0));
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x802442F8 (44 bytes): fn_802442F8
struct Node12 { void* f0; void* f4; void* f8; };
struct ListTail { void* f0; void* f4; Node12* tail; };
void fn_802442F8(x_std::vector<safe_ptr<CActor>, x_std::allocator<safe_ptr<CActor> > >* self) { self->pop_back(); }
}







extern "C" {
// 0x80244404 (56 bytes): fn_80244404
void fn_80244404(Vector8* self) { self->clear(); }
}

extern "C" {
// 0x80244464 (120 bytes): fn_80244464
void fn_80243FC8(Vector8* self, unsigned int count);
void fn_80244464(Vector8* self, const Item8& value) {
    if (!(self->capacity > self->last))
        fn_80243FC8(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) Item8(value);
    ++self->last;
}
}

extern "C" {
// 0x802444DC (72 bytes): fn_802444DC

Vector8* fn_802444DC(Vector8* self, unsigned int count, const Item8& value) {
    self->init();
    fn_802440F4(self, count, value);
    return self;
}
}

extern "C" {
// 0x8024454C (56 bytes): fn_8024454C
ListHeader* fn_8024454C(ListHeader* self) { return self->init(); }
}

extern "C" {
// 0x80244584 (180 bytes): fn_80244584
void fn_80244584(NodeList* self) {
    ClearList(self, static_cast<safe_ptr<CActor>*>(0));
}
}

extern "C" {
// 0x80244704 (148 bytes): fn_80244704
Item4* fn_80244704(Vector4* self, Item4* position) {
    self->eraseItems(static_cast<unsigned int>(position - self->first), 1);
    return position;
}
}

extern "C" {
// 0x80244798 (168 bytes): fn_80244798
Matrix fn_802213BC(const Matrix* a, const Matrix* b);
Matrix* fn_80244798(Matrix* self, const Matrix* other) {
    *self = fn_802213BC(self, other);
    return self;
}
}

extern "C" {
// 0x80244A00 (108 bytes): fn_80244A00
void fn_80244A00(OwnerActor* self, int flags) {
    self->vptr = lbl_802AD9C8;
    --lbl_8030A0A0.value;
    fn_80244840(&self->second, 2);
    fn_80244840(&self->first, 2);
    __dt__6CActorFv(self, flags);
}
}

extern "C" {
// 0x80244A6C (108 bytes): fn_80244A6C
void fn_80244A6C(OwnerActor* self, int flags) {
    self->vptr = lbl_802AD9C8;
    --lbl_8030A0A0.value;
    fn_80244840(&self->second, 2);
    fn_80244840(&self->first, 2);
    __dt__6CActorFv(self, flags);
}
}

extern "C" {
// 0x80244AD8 (108 bytes): fn_80244AD8
void fn_80244AD8(OwnerActor* self, int flags) {
    self->vptr = lbl_802AD9C8;
    --lbl_8030A0A0.value;
    fn_80244840(&self->second, 2);
    fn_80244840(&self->first, 2);
    __dt__6CActorFv(self, flags);
}
}

extern "C" {
// 0x80244B44 (108 bytes): fn_80244B44
void fn_80244B44(OwnerActor* self, int flags) {
    self->vptr = lbl_802AD9C8;
    --lbl_8030A0A0.value;
    fn_80244840(&self->second, 2);
    fn_80244840(&self->first, 2);
    __dt__6CActorFv(self, flags);
}
}

extern "C" {
// 0x80244BB0 (108 bytes): fn_80244BB0
void fn_80244BB0(OwnerActor* self, int flags) {
    self->vptr = lbl_802AD9C8;
    --lbl_8030A0A0.value;
    fn_80244840(&self->second, 2);
    fn_80244840(&self->first, 2);
    __dt__6CActorFv(self, flags);
}
}

extern "C" {
// 0x80244F2C (48 bytes): fn_80244F2C
void fn_80244F2C(LinkNode* self, LinkNode* arg) {
    LinkNode* next = arg->next;
    LinkNode* prev = arg->prev;
    if (arg == self->next)
        self->next = next;
    else
        prev->next = next;
    if (next)
        next->prev = prev;
}
}

extern "C" {
// 0x80244F5C (40 bytes): fn_80244F5C
void fn_80244F5C(LinkNode* self, LinkNode* arg) {
    if (self->next)
        self->next->prev = arg;
    arg->next = self->next;
    arg->prev = 0;
    self->next = arg;
}
}



extern "C" {
// 0x80244F94 (12 bytes): fn_80244F94
void fn_80244F94(ListNode** self, NodeList* list) {
    *self = &list->root;
}
}



extern "C" {
// 0x80244FA8 (56 bytes): fn_80244FA8
ListHeader* fn_80244FA8(ListHeader* self) { return self->init(); }
}



extern "C" {
// 0x80244FF0 (168 bytes): fn_80244FF0
void fn_80244FF0(NodeList* self, int flags) {
    ClearList(self, static_cast<int*>(0));
    if (flags & 1)
        CGameClassAllocator::operator delete(self);
}
}

extern "C" {
// 0x80245098 (144 bytes): fn_80245098
void fn_80245098(NodeList* self, const int& value) {
    IntNode* node = static_cast<IntNode*>(Allocate(sizeof(IntNode)));
    new (reinterpret_cast<x_std_PlacementNewDummy*>(&node->value)) int(value);
    self->pushFront(node);
}
}

extern "C" {
// 0x80245128 (156 bytes): fn_80245128
NodeIterator fn_80245128(NodeList* self, NodeIterator position, const int& value) {
    ListNode* place = position.position;
    IntNode* node = static_cast<IntNode*>(Allocate(sizeof(IntNode)));
    new (reinterpret_cast<x_std_PlacementNewDummy*>(&node->value)) int(value);
    ListNode* previous = place->previous;
    previous->next = node;
    node->previous = previous;
    place->previous = node;
    node->next = place;
    ++self->count;
    NodeIterator result;
    result.position = node;
    return result;
}
}

extern "C" {
// 0x80245260 (52 bytes): fn_80245260
int* fn_80245260(int* first, int* last, const int& value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}
}

extern "C" {
// 0x80245294 (148 bytes): fn_80245294
Item4* fn_80245294(Vector4* self, Item4* position) {
    self->eraseItems(static_cast<unsigned int>(position - self->first), 1);
    return position;
}
}

extern "C" {
// 0x802454E8 (12 bytes): fn_802454E8
int fn_802454E8(const Vector8* self) {
    return self->first->b;
}
}

extern "C" {
// 0x802454F4 (12 bytes): fn_802454F4
struct FloatPair { float a; float b; };
void fn_802454F4(FloatPair* self, float a, float b) {
    self->a = a;
    self->b = b;
}
}

extern "C" {
// 0x802455A8 (624 bytes): fn_802455A8
float x_sqrt__Ff(float);
void fn_80245818(quaternion* self);
// The rotation of a matrix. The largest of the four squares is the root that is divided by.
void fn_802455A8(quaternion* self, const float (*m)[4]) {
    float w = (m[0][0] + m[1][1] + m[2][2] + lbl_8026A9C4) * lbl_8026A9C8;
    float x = w - (m[1][1] + m[2][2]) * lbl_8026A9CC;
    float y = w - (m[2][2] + m[0][0]) * lbl_8026A9CC;
    float z = w - (m[0][0] + m[1][1]) * lbl_8026A9CC;
    int largest;
    if (w > x)
        largest = w > y ? (w > z ? 0 : 3) : (y > z ? 2 : 3);
    else
        largest = x > y ? (x > z ? 1 : 3) : (y > z ? 2 : 3);
    float scale;
    switch (largest) {
    case 0:
        self->w = x_sqrt__Ff(w);
        scale = lbl_8026A9C8 / self->w;
        self->x = (m[1][2] - m[2][1]) * scale;
        self->y = (m[2][0] - m[0][2]) * scale;
        self->z = (m[0][1] - m[1][0]) * scale;
        break;
    case 1:
        self->x = x_sqrt__Ff(x);
        scale = lbl_8026A9C8 / self->x;
        self->w = (m[1][2] - m[2][1]) * scale;
        self->y = (m[1][0] + m[0][1]) * scale;
        self->z = (m[2][0] + m[0][2]) * scale;
        break;
    case 2:
        self->y = x_sqrt__Ff(y);
        scale = lbl_8026A9C8 / self->y;
        self->w = (m[2][0] - m[0][2]) * scale;
        self->z = (m[2][1] + m[1][2]) * scale;
        self->x = (m[0][1] + m[1][0]) * scale;
        break;
    case 3:
        self->z = x_sqrt__Ff(z);
        scale = lbl_8026A9C8 / self->z;
        self->w = (m[0][1] - m[1][0]) * scale;
        self->x = (m[0][2] + m[2][0]) * scale;
        self->y = (m[1][2] + m[2][1]) * scale;
        break;
    }
    if (self->w < lbl_8026A9D0)
        self->Negate();
    fn_80245818(self);
}
}

extern "C" {
// 0x80245818 (104 bytes): fn_80245818
float Length__10quaternionCFv(const quaternion* self);
void fn_80245818(quaternion* self) {
    float scale = lbl_8026A9E0 / Length__10quaternionCFv(self);
    self->x *= scale;
    self->y *= scale;
    self->z *= scale;
    self->w *= scale;
}
}

// 0x80245880 (52 bytes): quaternion::Negate
void quaternion::Negate() {
    x = -x;
    y = -y;
    z = -z;
    w = -w;
}

extern "C" {
// 0x802458B4 (20 bytes): fn_802458B4
struct TwoInts { int b; int a; TwoInts* zero() { b = 0; a = 0; return this; } };
TwoInts* fn_802458B4(TwoInts* self) { return self->zero(); }
}

extern "C" {
// 0x802458C8 (172 bytes): fn_802458C8
struct AnimPool {
    int words[5];
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* block);
    virtual void Slot3();
    virtual void Forget(void* block);
    void Free(void* block, int count) {
        if (block) {
            Forget(block);
            for (; count != 0; --count) {
            }
            Release(block);
        }
    }
};
struct AnimResourceManager {
    int words[10];
    AnimPool* pool;  // 40
};
struct AnimResource {
    void* block;
    int count;  // -1: not loaded. INFERRED
};
extern AnimResourceManager* _gAnimResourceManager;
void fn_802458C8(AnimResource* self, int flags) {
    if (self->count != -1)
        _gAnimResourceManager->pool->Free(self->block, self->count);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80245974 (20 bytes): fn_80245974
TwoInts* fn_80245974(TwoInts* self) { return self->zero(); }
}

extern "C" {
// 0x80245988 (172 bytes): fn_80245988
void fn_80245988(AnimResource* self, int flags) {
    if (self->count != -1)
        _gAnimResourceManager->pool->Free(self->block, self->count);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80245BF4 (200 bytes): fn_80245BF4
// Reads the next `bits` bits of a stream, lowest bit first.
short fn_80245BF4(BitReader* self, int bits) {
    int value;
    switch (static_cast<unsigned int>(bits + self->bit) >> 3) {
    case 0:
        value = self->data[0];
        break;
    case 1:
        value = self->data[0] | self->data[1] << 8;
        break;
    case 2:
        value = self->data[0] | self->data[1] << 8 | self->data[2] << 16;
        break;
    default:
        value = 0;
        break;
    }
    int mask = ~(-1 << bits);
    int shifted = value >> self->bit;
    int end = bits + self->bit;
    self->data += end >> 3;
    self->bit = end & 7;
    self->left -= bits;
    return shifted & mask;
}
}

extern "C" {
// 0x80245D54 (260 bytes): fn_80245D54
void fn_0x80229CF8(void* data, unsigned int index);
void fn_80245D54(ModeTable* self, const ModeHandle* handle, void (*function)(void*), void* argument) {
    const ModeTable::Entry& entry = self->at(handle->index);
    if (entry.isNone() && !entry.isEmpty()) {
        ModeTable::Waiting call;
        call.index = handle->index;
        call.function = function;
        call.argument = argument;
        reinterpret_cast<x_std::inline_list<ModeTable::Waiting>*>(&self->waiting)->push_back(call);
    } else
        function(argument);
    fn_0x80229CF8(handle->data, handle->index);
}
}

extern "C" {
// 0x80245E58 (100 bytes): fn_80245E58
int fn_80245E58(const ModeTable* self, unsigned int index) {
    unsigned int unused = index;
    ignore_arena_count__FRCUi(unused);
    UNREF__FRCUi(self);
    return !self->at(index).isNone();
}
}

extern "C" {
// 0x80245EBC (260 bytes): fn_80245EBC
void fn_0x80229E44(void* data, unsigned int index);
void fn_80245EBC(ModeTable* self, const ModeHandle* handle, void (*function)(void*), void* argument) {
    const ModeTable::Entry& entry = self->at(handle->index);
    if (entry.isNone() && !entry.isEmpty()) {
        ModeTable::Waiting call;
        call.index = handle->index;
        call.function = function;
        call.argument = argument;
        reinterpret_cast<x_std::inline_list<ModeTable::Waiting>*>(&self->waiting)->push_back(call);
    } else
        function(argument);
    fn_0x80229E44(handle->data, handle->index);
}
}

extern "C" {
// 0x80245FC0 (260 bytes): fn_80245FC0
void fn_0x80229F90(void* data, unsigned int index);
void fn_80245FC0(ModeTable* self, const ModeHandle* handle, void (*function)(void*), void* argument) {
    const ModeTable::Entry& entry = self->at(handle->index);
    if (entry.isNone() && !entry.isEmpty()) {
        ModeTable::Waiting call;
        call.index = handle->index;
        call.function = function;
        call.argument = argument;
        reinterpret_cast<x_std::inline_list<ModeTable::Waiting>*>(&self->waiting)->push_back(call);
    } else
        function(argument);
    fn_0x80229F90(handle->data, handle->index);
}
}

extern "C" {
// 0x80246160 (100 bytes): fn_80246160
int fn_80246160(const ModeTable* self, unsigned int index) {
    unsigned int unused = index;
    ignore_arena_count__FRCUi(unused);
    UNREF__FRCUi(self);
    return !self->at(index).isNone();
}
}

extern "C" {
// 0x802461C4 (60 bytes): fn_802461C4
int fn_800ACD94(const char*, const void*);
int fn_802461C4(const void* self, const char* name) {
    if (fn_800ACD94(name, self) != -1)
        return 1;
    return 0;
}
}

extern "C" {
// 0x80246228 (56 bytes): fn_80246228
void fn_0x80227458(VecPtr*, unsigned int, unsigned int);
void fn_80246228(AllocatorVecPtr* self) {
    fn_0x80227458(reinterpret_cast<VecPtr*>(self), 0, static_cast<unsigned int>(((char*)self->last - (char*)self->first) >> 3));
}
}



extern "C" {
struct StrideIndex { int stride; };
void* fn_8023F73C(StrideIndex* self, char* base, int index) { return reinterpret_cast<void*>(index * self->stride + reinterpret_cast<unsigned int>(base)); }
void* fn_80244E74(StrideIndex* self, char* base, int index) { return reinterpret_cast<void*>(index * self->stride + reinterpret_cast<unsigned int>(base)); }
}

extern "C" {
void fn_80243F2C(Vector8* self, int flags) {
    self->clear();
    Deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
void fn_80245B58(Vector2* self, int flags) {
    self->clear();
    Deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}
}
