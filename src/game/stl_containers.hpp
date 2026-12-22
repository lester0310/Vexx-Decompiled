#ifndef GAME_STL_CONTAINERS_HPP
#define GAME_STL_CONTAINERS_HPP

// Types and declarations shared by the units cut from stl_containers_debug_tail.
#include "game/resource_table.hpp"

extern "C" void fn_800219BC(void*);
extern "C" void __builtin_delete(void*);
extern "C" void _DT_safe_ptr_CActor(void*, int);

// Object owned by a list item.
struct Holder {
    int words[2];
    int member[1];                  // 8
    ~Holder() { fn_800219BC(member); }
};
template <class T> struct Owned {
    T* object;
    ~Owned() {
        T* owned = object;
        if (owned) {
            owned->~T();
            __builtin_delete(owned);
        }
    }
};
struct NameObject {
    Text name;
    ~NameObject() { name.Free(); }
};
struct NameValue {
    Text name;
    ~NameValue() { name.Free(); }
};
struct FlaggedName {
    NameText name;
    char flag4, flag5;
};

// Weak pointer to an actor, linked into the list at the start of that actor.
struct ActorLink {
    ActorLink* previous;
    ActorLink* next;
    ActorLink* target;
    void Link() {
        ActorLink* anchor = target;
        if (anchor) {
            ActorLink* before = anchor->previous;
            anchor->previous = this;
            previous = before;
            next = before->next;
            before->next = this;
        }
    }
    void Unlink() {
        if (target) {
            ActorLink* before = previous;
            ActorLink* after = next;
            before->next = after;
            after->previous = before;
        }
    }
    ActorLink(ActorLink* actor) : previous(0), next(0), target(actor) { Link(); }
    ActorLink(const ActorLink& other) : previous(0), next(0), target(other.target) { Link(); }
    ~ActorLink() { Unlink(); }
    ActorLink& operator=(const ActorLink& other) {
        Unlink();
        target = other.target;
        Link();
        return *this;
    }
};
struct LinkRecord {
    ActorLink actor;
    int word12;
};
// Counted handle with its reference counting inline.
struct InlineHandle {
    unsigned int index;
    ResourceTable* table;
    InlineHandle(const InlineHandle& other) : index(other.index), table(other.table) { table->AddReference(index); }
    ~InlineHandle() { table->Release(index); }
    InlineHandle& operator=(const InlineHandle& other) {
        if (&other != this) {
            table->Release(index);
            table = other.table;
            index = other.index;
            table->AddReference(index);
        }
        return *this;
    }
};
// The same link with its destructor out of line.
struct SharedLink {
    ActorLink* previous;
    ActorLink* next;
    ActorLink* target;
    ActorLink& Link() { return *reinterpret_cast<ActorLink*>(this); }
    SharedLink(const SharedLink& other) : previous(0), next(0), target(other.target) { Link().Link(); }
    ~SharedLink() { _DT_safe_ptr_CActor(this, 2); }
    SharedLink& operator=(const SharedLink& other) {
        Link() = *reinterpret_cast<const ActorLink*>(&other);
        return *this;
    }
};
struct ActorRecord {
    int word0;
    SharedLink actor;               // 4
    int word16, word20;
};
struct Item16 { int words[4]; };
// Item that hands its first word over when it is copied.
struct Transfer {
    mutable int owned;
    int words[7];
    Transfer(const Transfer& other) : owned(other.Take()) {
        for_words(other);
    }
    int Take() const {
        int value = owned;
        owned = 0;
        return value;
    }
    void for_words(const Transfer& other) {
        words[0] = other.words[0];
        words[1] = other.words[1];
        words[2] = other.words[2];
        words[3] = other.words[3];
        words[4] = other.words[4];
        words[5] = other.words[5];
        words[6] = other.words[6];
    }
};
struct Row { float x, y, z, w; };
struct Vec3 { float x, y, z; };
struct State {
    int words[8];
    State* next;                    // 32
};
struct VirtualObject {
    int words[4];
    virtual ~VirtualObject();       // 16: table of virtual functions
};
struct VirtualHolder {
    VirtualObject* object;
    int words[3];
    int owned;                      // 16
};
struct Resource52 {
    int words[13];
    virtual ~Resource52();          // 52: table of virtual functions
};
inline void destroyResource52(void* data, int) { static_cast<Resource52*>(data)->~Resource52(); }

// Storage of a list header, for construction in place.
class InPlace;
inline void* operator new(unsigned int, InPlace* place) { return place; }
struct ListAnchor {
    x_std::allocator alloc;
    void* next;
    void* previous;
    ListAnchor(const x_std::allocator& source) : alloc(source), next(0), previous(0) {}
};
struct ListHeader {
    int word0;
    ListAnchor anchor;              // 4
    unsigned int count;             // 16
    ListHeader(const x_std::allocator& source) : anchor(source) {
        anchor.next = &anchor.next;
        anchor.previous = &anchor.next;
        count = 0;
    }
    ListHeader* init() { return new (reinterpret_cast<InPlace*>(this)) ListHeader(anchor.alloc); }
};

// Data of an entry: loose resources come from the loader, packed ones are in the entry itself.
#define DEFINE_RESOURCE_DATA(data, wait) \
void* data(ResourceTable* self, unsigned int index) { \
    const ResourceEntry& entry = self->Entry(index); \
    if (entry.Is(kResourceFailed)) \
        return 0; \
    if (entry.pak) \
        return reinterpret_cast<void*>(entry.state); \
    if (entry.Is(kResourceNone)) \
        return 0; \
    if (entry.IsPending()) \
        wait(self, index); \
    return self->loader->Resolve(self->At(index).state); \
}

extern "C" {
extern const char lbl_802592AC[];
void __dl__19CGameClassAllocatorPv(void*);
void fn_80222D0C(x_std::vector<ResourceEntry>*);
void fn_0x80222D50(x_std::vector<Item16>*);
void fn_80225534(x_std::vector<ActorRecord>*, unsigned int);
void __builtin_delete(void*);
void fn_8022240C(x_std::vector<int>*, unsigned int);
void fn_80222530(x_std::vector<FlaggedName>*, unsigned int);
void fn_80223AE4(x_std::vector<int>*, unsigned int);
void fn_802220E4(x_std::vector<int>*, unsigned int);
void fn_802222A4(x_std::vector<FlaggedName>*);
void fn_80222320(x_std::vector<LinkRecord>*, unsigned int, unsigned int);
void fn_80222D88(x_std::vector<ResourceEntry>*, unsigned int);
void fn_802219D0(ResourceTable*, unsigned int);
}

#endif
