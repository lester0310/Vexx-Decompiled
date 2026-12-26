#ifndef GAME_STL_CONTAINERS_HPP
#define GAME_STL_CONTAINERS_HPP

// Types and declarations shared by the units cut from stl_containers_debug_tail.
#include "game/resource_table.hpp"

extern "C" void DVDClose(void*);
extern "C" void __builtin_delete(void*);
extern "C" void _DT_safe_ptr_CActor(void*, int);

// Object owned by a list item.
struct Holder {
    int words[2];
    int member[1];                  // 8
    ~Holder() { DVDClose(member); }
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
void clear__Q25x_std66vector_16CLookAheadBuffer_Q25x_std29allocator_16CLookAheadBuffer__Fv(x_std::vector<ResourceEntry>*);
void clear__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__Fv(x_std::vector<Item16>*);
void reserve__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FUi(x_std::vector<ActorRecord>*, unsigned int);
void __builtin_delete(void*);
void reserve__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FUi(x_std::vector<int>*, unsigned int);
void reserve__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__FUi(x_std::vector<FlaggedName>*, unsigned int);
void reserve__Q25x_std50vector_P8CHistory_Q25x_std21allocator_P8CHistory__FUi(x_std::vector<int>*, unsigned int);
void reserve__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__FUi(x_std::vector<int>*, unsigned int);
void clear__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__Fv(x_std::vector<FlaggedName>*);
void erase__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__FUiUi(x_std::vector<LinkRecord>*, unsigned int, unsigned int);
void reserve__Q25x_std66vector_16CLookAheadBuffer_Q25x_std29allocator_16CLookAheadBuffer__FUi(x_std::vector<ResourceEntry>*, unsigned int);
void WaitForCompletion__40TResourceManager_Q25Morph12CMorphStream_FUi(ResourceTable*, unsigned int);
}

#endif
