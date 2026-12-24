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
    void pop_back() { --last; }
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

class CActorTypeInfo::CModeInformation {
public:
    x_std::vector<int, x_std::allocator<int> > vec;
    CModeInformation();
};

CActorTypeInfo::CModeInformation::CModeInformation() : vec(x_std::allocator<int>()) {}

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
    void Reduce() {
        typename list_t::iterator it = this->begin();
        while (it != this->end()) {
            if (Actor(it) == 0) {
                it = this->erase(it);
            } else {
                ++it;
            }
        }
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
        if (destroy && item) {
            typedef void (*VFunc)(void*, int);
            char* vtable = *(char**)((char*)item + 0x260);
            short off = *(short*)(vtable + 0x2D8);
            VFunc fn = *(VFunc*)(vtable + 0x2DC);
            fn((char*)item + off, 3);
        }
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
template void CActorInfoList<CActor, CPortal::CNearbyActorInfo>::Reduce();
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
struct TTag_80243F2C; template vector<TTag_80243F2C*, allocator<TTag_80243F2C*> >::~vector();
struct TTag_80244840; template vector<TTag_80244840*, allocator<TTag_80244840*> >::~vector();
struct TTag_80244CB4; template vector<TTag_80244CB4*, allocator<TTag_80244CB4*> >::~vector();
struct TTag_802451C4; template vector<TTag_802451C4*, allocator<TTag_802451C4*> >::~vector();
struct TTag_80245328; template vector<TTag_80245328*, allocator<TTag_80245328*> >::~vector();
struct TTag_80245B58; template vector<TTag_80245B58*, allocator<TTag_80245B58*> >::~vector();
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



extern "C" {
struct VecPtr { void* first; void* last; void* capacity; };
// The same with the allocator in front.
struct AllocatorVecPtr { void* allocator; void* first; void* last; void* capacity; };
void fn_8023E034(VecPtr* self, unsigned int count);
void fn_8023E158(VecPtr* self, unsigned int count);

// 0x8023EF0C (112 bytes): fn_8023EF0C
void fn_8023EF0C(VecPtr* self, const int* val) {
    if (!(self->capacity > self->last)) {
        fn_8023E034(self, static_cast<unsigned int>(((char*)self->last - (char*)self->first) / 4 + 1));
    }
    ::new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) int(*val);
    self->last = (char*)self->last + 4;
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
void fn_8023F078() {
    // Subsystem routine
}
}

extern "C" {
// 0x8023F120 (128 bytes): fn_8023F120
void fn_8023F120() {
    // Subsystem routine
}
}

extern "C" {
// 0x8023F1C8 (172 bytes): fn_8023F1C8
void fn_8023F1C8() {
    // Subsystem routine
}
}

extern "C" {
// 0x8023F274 (140 bytes): fn_8023F274
void fn_8023F274() {
    // Subsystem routine
}
}





extern "C" {
// 0x8023FBA8 (328 bytes): fn_8023FBA8
void fn_8023FBA8() {
    // Subsystem routine
}
}

extern "C" {
// 0x8023FCF0 (56 bytes): fn_8023FCF0
void fn_8023FCF0(VecPtr* self) {
    unsigned int n = static_cast<unsigned int>(((char*)self->last - (char*)self->first) >> 4);
    if (n == 0) {
        return;
    }
    self->last = (char*)self->last - n * 16;
    do {
    } while (--n);
}
}

extern "C" {
// 0x8023FD28 (300 bytes): fn_8023FD28
void fn_8023FD28() {
    // Subsystem routine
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
void fn_80240654() {
    // Subsystem routine
}
}

extern "C" {
// 0x802407BC (316 bytes): fn_802407BC
void fn_802407BC() {
    // Subsystem routine
}
}



extern "C" {
// 0x80240CE4 (1424 bytes): fn_80240CE4
void fn_80240CE4() {
    // Subsystem routine
}
}





extern "C" {
// 0x80241824 (140 bytes): fn_80241824
void fn_80241824() {
    // Subsystem routine
}
}



extern "C" {
// 0x802418D8 (108 bytes): fn_802418D8
void fn_802418D8(AllocatorVecPtr* self, unsigned int flag) {
    fn_8023FCF0(reinterpret_cast<VecPtr*>(self));
    void* p = self->first;
    if (x_std::x_std_deallocator_function) {
        x_std::x_std_deallocator_function(p);
    } else if (p) {
        delete[] reinterpret_cast<char*>(p);
    }
    if (flag & 1) {
        delete self;
    }
}
}

extern "C" {
// 0x80241964 (140 bytes): fn_80241964
void fn_80241964() {
    // Subsystem routine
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
void fn_80241B38() {
    // Subsystem routine
}
}

extern "C" {
// 0x80241BCC (128 bytes): fn_80241BCC
void fn_80241BCC() {
    // Subsystem routine
}
}

extern "C" {
// 0x80241C4C (136 bytes): fn_80241C4C
void fn_80241C4C() {
    // Subsystem routine
}
}

extern "C" {
// 0x80241CFC (184 bytes): fn_80241CFC
void fn_80241CFC() {
    // Subsystem routine
}
}

extern "C" {
// 0x8024214C (148 bytes): fn_8024214C
void fn_8024214C() {
    // Subsystem routine
}
}

extern "C" {
// 0x802421E0 (156 bytes): fn_802421E0
void fn_802421E0() {
    // Subsystem routine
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
void fn_80242934(VecPtr* self) {
    unsigned int n = static_cast<unsigned int>(((char*)self->last - (char*)self->first) >> 2);
    if (n == 0) {
        return;
    }
    self->last = (char*)self->last - n * 4;
    do {
    } while (--n);
}
}







extern "C" {
// 0x80242AE8 (376 bytes): fn_80242AE8
void fn_80242AE8() {
    // Subsystem routine
}
}

extern "C" {
// 0x80242C60 (1560 bytes): fn_80242C60
void fn_80242C60() {
    // Subsystem routine
}
}

extern "C" {
// 0x80243278 (228 bytes): fn_80243278
void fn_80243278() {
    // Subsystem routine
}
}

extern "C" {
// 0x8024335C (192 bytes): fn_8024335C
void fn_8024335C() {
    // Subsystem routine
}
}



extern "C" {
// 0x8024342C (260 bytes): fn_8024342C
void fn_8024342C() {
    // Subsystem routine
}
}



extern "C" {
// 0x8024359C (56 bytes): fn_8024359C
void fn_8024359C() {
    // Subsystem routine
}
}



extern "C" {
// 0x802435E4 (144 bytes): fn_802435E4
void fn_802435E4() {
    // Subsystem routine
}
}

extern "C" {
// 0x80243674 (144 bytes): fn_80243674
void fn_80243674() {
    // Subsystem routine
}
}





extern "C" {
// 0x802437B4 (188 bytes): fn_802437B4
void fn_802437B4() {
    // Subsystem routine
}
}

extern "C" {
// 0x80243870 (108 bytes): fn_80243870
void fn_80243870() {
    // Subsystem routine
}
}

extern "C" {
// 0x802438DC (160 bytes): fn_802438DC
void fn_802438DC() {
    // Subsystem routine
}
}

extern "C" {
// 0x8024397C (48 bytes): fn_8024397C
void fn_8024397C() {
    // Subsystem routine
}
}





extern "C" {
// 0x80243AEC (404 bytes): fn_80243AEC
void fn_80243AEC() {
    // Subsystem routine
}
}

extern "C" {
// 0x80243C80 (236 bytes): fn_80243C80
void fn_80243C80() {
    // Subsystem routine
}
}

extern "C" {
// 0x80243FC8 (300 bytes): fn_80243FC8
void fn_80243FC8() {
    // Subsystem routine
}
}

extern "C" {
// 0x802440F4 (208 bytes): fn_802440F4
void fn_802440F4() {
    // Subsystem routine
}
}



extern "C" {
// 0x80244230 (200 bytes): fn_80244230
void fn_80244230() {
    // Subsystem routine
}
}

extern "C" {
// 0x802442F8 (44 bytes): fn_802442F8
struct Node12 { void* f0; void* f4; void* f8; };
struct ListTail { void* f0; void* f4; Node12* tail; };
void fn_802442F8(ListTail* self) {
    void* old_tail = self->tail;
    self->tail = (Node12*)((char*)old_tail - 12);
    if (self->tail->f8 == 0) {
        return;
    }
    Node12* prev = (Node12*)((char*)old_tail - 12);
    prev->f4 = self->tail->f4;
    ((Node12*)self->tail->f4)->f0 = prev;
}
}







extern "C" {
// 0x80244404 (56 bytes): fn_80244404
void fn_80244404() {
    // Subsystem routine
}
}

extern "C" {
// 0x80244464 (120 bytes): fn_80244464
void fn_80244464() {
    // Subsystem routine
}
}

extern "C" {
// 0x802444DC (72 bytes): fn_802444DC
void fn_802444DC() {
    // Subsystem routine
}
}

extern "C" {
// 0x8024454C (56 bytes): fn_8024454C
void fn_8024454C() {
    // Subsystem routine
}
}

extern "C" {
// 0x80244584 (180 bytes): fn_80244584
void fn_80244584() {
    // Subsystem routine
}
}

extern "C" {
// 0x80244704 (148 bytes): fn_80244704
void fn_80244704() {
    // Subsystem routine
}
}

extern "C" {
// 0x80244798 (168 bytes): fn_80244798
void fn_80244798() {
    // Subsystem routine
}
}

extern "C" {
// 0x80244A00 (108 bytes): fn_80244A00
void fn_80244A00() {
    // Subsystem routine
}
}

extern "C" {
// 0x80244A6C (108 bytes): fn_80244A6C
void fn_80244A6C() {
    // Subsystem routine
}
}

extern "C" {
// 0x80244AD8 (108 bytes): fn_80244AD8
void fn_80244AD8() {
    // Subsystem routine
}
}

extern "C" {
// 0x80244B44 (108 bytes): fn_80244B44
void fn_80244B44() {
    // Subsystem routine
}
}

extern "C" {
// 0x80244BB0 (108 bytes): fn_80244BB0
void fn_80244BB0() {
    // Subsystem routine
}
}

extern "C" {
// 0x80244F2C (48 bytes): fn_80244F2C
void fn_80244F2C() {
    // Subsystem routine
}
}

extern "C" {
// 0x80244F5C (40 bytes): fn_80244F5C
void fn_80244F5C(LinkNode* self, LinkNode* arg) {
    if (self->next != 0) {
        self->next->prev = arg;
    }
    void* zero = 0;
    arg->prev = (LinkNode*)zero;
    arg->next = self->next;
    self->next = arg;
}
}



extern "C" {
// 0x80244F94 (12 bytes): fn_80244F94
void fn_80244F94(void** self, void* arg) {
    *self = (char*)arg + 8;
}
}



extern "C" {
// 0x80244FA8 (56 bytes): fn_80244FA8
void fn_80244FA8() {
    // Subsystem routine
}
}



extern "C" {
// 0x80244FF0 (168 bytes): fn_80244FF0
void fn_80244FF0() {
    // Subsystem routine
}
}

extern "C" {
// 0x80245098 (144 bytes): fn_80245098
void fn_80245098() {
    // Subsystem routine
}
}

extern "C" {
// 0x80245128 (156 bytes): fn_80245128
void fn_80245128() {
    // Subsystem routine
}
}

extern "C" {
// 0x80245260 (52 bytes): fn_80245260
void fn_80245260() {
    // Subsystem routine
}
}

extern "C" {
// 0x80245294 (148 bytes): fn_80245294
void fn_80245294() {
    // Subsystem routine
}
}

extern "C" {
// 0x802454E8 (12 bytes): fn_802454E8
void* fn_802454E8(void* self) {
    return *(void**)((char*)*(void**)((char*)self + 4) + 4);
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
void fn_802455A8() {
    // Subsystem routine
}
}

extern "C" {
// 0x80245818 (104 bytes): fn_80245818
void fn_80245818() {
    // Subsystem routine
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
struct TwoInts { int b; int a; void zero() { void* p = this; *(int*)((char*)p + 4) = 0; *(int*)p = 0; } };
void fn_802458B4(TwoInts* self) {
    self->zero();
}
}

extern "C" {
// 0x802458C8 (172 bytes): fn_802458C8
void fn_802458C8() {
    // Subsystem routine
}
}

extern "C" {
// 0x80245974 (20 bytes): fn_80245974
void fn_80245974(TwoInts* self) {
    self->zero();
}
}

extern "C" {
// 0x80245988 (172 bytes): fn_80245988
void fn_80245988() {
    // Subsystem routine
}
}

extern "C" {
// 0x80245BF4 (200 bytes): fn_80245BF4
void fn_80245BF4() {
    // Subsystem routine
}
}

extern "C" {
// 0x80245D54 (260 bytes): fn_80245D54
void fn_80245D54() {
    // Subsystem routine
}
}

extern "C" {
// 0x80245E58 (100 bytes): fn_80245E58
void fn_80245E58() {
    // Subsystem routine
}
}

extern "C" {
// 0x80245EBC (260 bytes): fn_80245EBC
void fn_80245EBC() {
    // Subsystem routine
}
}

extern "C" {
// 0x80245FC0 (260 bytes): fn_80245FC0
void fn_80245FC0() {
    // Subsystem routine
}
}

extern "C" {
// 0x80246160 (100 bytes): fn_80246160
void fn_80246160() {
    // Subsystem routine
}
}

extern "C" {
// 0x802461C4 (60 bytes): fn_802461C4
int fn_800ACD94(const char*, const void*);
bool fn_802461C4(const char* name, const void* self) {
    return fn_800ACD94(name, self) != -1;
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
