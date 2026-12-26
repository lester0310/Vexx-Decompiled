#ifndef GAME_RESOURCE_TABLE_HPP
#define GAME_RESOURCE_TABLE_HPP

// Resource tables and the counted handles into them.
#include "game/x_vector.hpp"
#include "game/x_list.hpp"
#include "game/x_text.hpp"

extern "C" {
void ignore_arena_count__FRCUi(const unsigned int&);
void UNREF__FRCUi(const void*);
}

enum {
    kResourceFailed = 0xFFFD,
    kResourceNone = 0xFFFE,
    kResourceUnloaded = 0xFFFF
};

struct ResourcePak {
    int word0;
    int size;                       // 4
    int word8;
    unsigned int hash;              // 12: crc32 of the path
    int users;                      // 16
    int Size() const { return size; }
    virtual ~ResourcePak();
};
struct ResourceLoader {
    int words[5];
    virtual void Slot1();           // 20: table of virtual functions
    virtual void Slot2();
    virtual void Release(unsigned int state);
    virtual void Slot4();
    virtual void* Resolve(unsigned int state);
};

struct ResourceEntry {
    int references;
    unsigned int state;             // 4: a pointer, or 0xFFFD to 0xFFFF
    int word8;
    unsigned int hash;              // 12: crc32 of the name
    ResourcePak* pak;               // 16
    bool IsPending() const { return !(state - kResourceFailed > 2); }
    bool Is(unsigned int value) const { return state == value; }
};

struct ResourceRequest {
    unsigned int index;
    void (*callback)(void*);
    void* data;
};

struct ResourceTable {
    x_std::vector<ResourceEntry> entries;
    x_std::list<ResourcePak*> paks;         // 16
    int pakBytes;                           // 36
    ResourceLoader* loader;                 // 40
    int words44[2];
    x_std::list<ResourceRequest> requests;  // 52

    virtual void Slot1();                   // 72: table of virtual functions
    virtual void Dispose(unsigned int index);
    virtual ResourcePak* OpenPak(const char* path, int argument, unsigned int hash);
    virtual void* Data(unsigned int index);
    virtual void Unload(unsigned int index);
    virtual void Load(unsigned int index, const char* source);

    ResourceEntry* EntryAt(unsigned int index) { return entries.first + index; }
    ResourceEntry& At(unsigned int index) { return *EntryAt(index); }
    void Check(unsigned int index) const {
        ignore_arena_count__FRCUi(index);
        UNREF__FRCUi(this);
    }
    ResourceEntry& Entry(unsigned int index) {
        Check(index);
        return entries.first[index];
    }
    void AddReference(unsigned int index) { ++Entry(index).references; }
    void Release(unsigned int index) {
        if (--Entry(index).references == 0)
            Unload(index);
    }
};

// Counted index of a table entry. Retail holds one copy of these two calls per resource type.
typedef void (*ResourceCount)(ResourceTable*, unsigned int);
template <ResourceCount add, ResourceCount release> struct ResourceHandle {
    unsigned int index;
    ResourceTable* table;
    ResourceHandle(unsigned int index_, ResourceTable* table_) : index(index_), table(table_) { table->AddReference(index); }
    ResourceHandle(const ResourceHandle& other) : index(other.index), table(other.table) { add(table, index); }
    ~ResourceHandle() { release(table, index); }
    ResourceHandle& operator=(const ResourceHandle& other) {
        if (&other != this) {
            table->Release(index);
            table = other.table;
            index = other.index;
            table->AddReference(index);
        }
        return *this;
    }
};

struct Pair { int first, second; };

extern "C" {
void AddReference__27TResourceManager_8x_bitmap_FUi(ResourceTable*, unsigned int);
void DelReference__27TResourceManager_8x_bitmap_FUi(ResourceTable*, unsigned int);
void AddReference__38TResourceManager_18CGeometryResources_FUi(ResourceTable*, unsigned int);
void DelReference__38TResourceManager_18CGeometryResources_FUi(ResourceTable*, unsigned int);
void AddReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(ResourceTable*, unsigned int);
void DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(ResourceTable*, unsigned int);
void AddReference__40TResourceManager_Q25Morph12CMorphStream_FUi(ResourceTable*, unsigned int);
void DelReference__40TResourceManager_Q25Morph12CMorphStream_FUi(ResourceTable*, unsigned int);
}
typedef ResourceHandle<AddReference__27TResourceManager_8x_bitmap_FUi, DelReference__27TResourceManager_8x_bitmap_FUi> HandleA;
typedef ResourceHandle<AddReference__38TResourceManager_18CGeometryResources_FUi, DelReference__38TResourceManager_18CGeometryResources_FUi> HandleB;
typedef ResourceHandle<AddReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi, DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi> HandleC;
typedef ResourceHandle<AddReference__40TResourceManager_Q25Morph12CMorphStream_FUi, DelReference__40TResourceManager_Q25Morph12CMorphStream_FUi> HandleD;

struct SharedBuffer {
    int size;
    int words4[17];
    const char* data;               // 72
};
struct LoadBuffer;
struct ResourceReceiver {
    int words[11];
    void (*receive)(const char*, int, void*);  // 44
};
extern "C" {
extern LoadBuffer* s_pFrameStore;
void FrameStore_Create__Fv();
extern void* (*_STDIO_Open)(const char*, const char*);
extern int (*_STDIO_FileLength)(void*);
extern int (*_STDIO_Read)(void*, const void*, int);
extern void (*_STDIO_Close)(void*);
// Strings shared with resource_pak_manager, which owns them.
extern const char lbl_8025B0D4[];   // "rb"
extern const char lbl_8025B0D8[];   // allocation tag
}
struct LoadBuffer {
    SharedBuffer* buffer;
    static inline LoadBuffer* Get() {
        if (!s_pFrameStore)
            FrameStore_Create__Fv();
        return s_pFrameStore;
    }
    static inline const char* Data() {
        SharedBuffer* buffer = Get()->buffer;
        if (!buffer)
            return 0;
        return buffer->data;
    }
    static inline int Size() {
        LoadBuffer* self = Get();
        return self->buffer ? self->buffer->size : 0;
    }
};

struct NamedLists;
extern "C" void __ct__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FRCQ25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__(NamedLists*, const NamedLists&);
extern "C" void __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv(void*, int);
extern "C" void __dt__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__Fv(x_std::vector<Pair>*, int);
extern "C" void* x_fn_malloc_top__FiPCci(unsigned int, const char*, int);
extern "C" void x_free__FPv(void*);

// A name with two vectors.
struct NamedLists {
    int words[4];
    Text name;                      // 16
    int first[4];                   // 20
    int second[4];                  // 36, a vector of pairs
    NamedLists(const NamedLists& other) { __ct__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FRCQ25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__(this, other); }
    ~NamedLists() {
        __dt__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__Fv(reinterpret_cast<x_std::vector<Pair>*>(second), 2);
        __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv(first, 2);
        name.Free();
    }
};
// The same vector, with its storage from the game heap.
struct NamedListsVector : x_std::vector<NamedLists> {
    // Frees a block and clears the pointer to it.
    static inline void releaseStorage(NamedLists* block) {
        if (block)
            x_free__FPv(block);
        block = 0;
    }
    void reserve(unsigned int count) {
        NamedLists* oldFirst = first;
        unsigned int space = static_cast<unsigned int>(capacity - oldFirst);
        if (space >= count)
            return;
        NamedLists* oldLast = last;
        if (count < 128 / sizeof(NamedLists))
            count = 128 / sizeof(NamedLists);
        unsigned int doubled = space + space;
        if (count < doubled)
            count = doubled;
        NamedLists* newFirst = static_cast<NamedLists*>(x_fn_malloc_top__FiPCci(count * sizeof(NamedLists), lbl_8025B0D8, 0));
        NamedLists* newLast = newFirst + (oldLast - oldFirst);
        capacity = newFirst + count;
        first = newFirst;
        last = newLast;
        for (NamedLists *to = newFirst, *from = oldFirst; to < newLast; ++to, ++from)
            ::new (reinterpret_cast<x_std_PlacementNewDummy*>(to)) NamedLists(*from);
        for (NamedLists* item = oldFirst; item < oldLast; ++item)
            item->~NamedLists();
        releaseStorage(oldFirst);
    }
};
struct NameText;
extern "C" void __ct__Q25x_std6stringFRCQ25x_std6string(NameText*, const NameText&);
extern "C" NameText* __as__Q25x_std6stringFRCQ25x_std6string(NameText*, const NameText&);
struct NameText {
    int word;
    NameText(const NameText& other) { __ct__Q25x_std6stringFRCQ25x_std6string(this, other); }
    ~NameText() { reinterpret_cast<Text*>(this)->Free(); }
    NameText& operator=(const NameText& other) { return *__as__Q25x_std6stringFRCQ25x_std6string(this, other); }
};

extern "C" {
int ResourceSystem_FindFilename__FPCcRCQ25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__(const char*, const ResourceTable*);
int ResourceSystem_FindEmptySlot__FRCQ25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__(ResourceTable*);
unsigned int x_strlen__FPCc(const char*);
unsigned int x_crc32__FPCUcUiUi(const char*, unsigned int, unsigned int);
void reserve__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__FUi(x_std::vector<ResourceEntry>*, unsigned int);
}

// The three functions retail repeats for every resource type:
//   makeHandle: handle of a named entry; a name that is new gets a slot of its own
//   readFile:   reads a file into the shared buffer when it fits, then hands it to the receiver
//   loadHandle: handle of a named resource; an unloaded entry is loaded from the source
#define DEFINE_RESOURCE_TYPE(Handle, makeHandle, readFile, loadHandle) \
DEFINE_RESOURCE_NAMED(Handle, makeHandle) \
DEFINE_RESOURCE_READ(readFile, lbl_8025B0D4) \
DEFINE_RESOURCE_LOAD(Handle, makeHandle, loadHandle)

#define DEFINE_RESOURCE_NAMED(Handle, makeHandle) \
Handle makeHandle(ResourceTable* table, const char* name) { \
    int found = ResourceSystem_FindFilename__FPCcRCQ25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__(name, table); \
    if (found != -1) \
        return Handle(found, table); \
    int slot = ResourceSystem_FindEmptySlot__FRCQ25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__(table); \
    ResourceEntry local; \
    ResourceEntry& entry = local; \
    entry.references = 0; \
    entry.state = kResourceNone; \
    entry.word8 = 0; \
    entry.hash = x_crc32__FPCUcUiUi(name, x_strlen__FPCc(name), 0); \
    entry.pak = 0; \
    if (slot == -1) { \
        if (table->entries.capacity <= table->entries.last) \
            reserve__Q25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__FUi(&table->entries, table->entries.size() + 1); \
        table->entries.append(entry); \
        return Handle(table->entries.size() - 1, table); \
    } \
    ResourceEntry& target = table->entries.first[slot]; \
    target = entry; \
    return Handle(slot, table); \
}

#define DEFINE_RESOURCE_READ(readFile, mode) \
void readFile(ResourceReceiver* self, void* data, const char* name) { \
    int read = 0; \
    void* file = _STDIO_Open(name, mode); \
    int length = _STDIO_FileLength(file); \
    const char* buffer = LoadBuffer::Data(); \
    if (LoadBuffer::Size() - 0x4000 >= length) \
        read = _STDIO_Read(file, buffer, length); \
    else \
        buffer = name; \
    _STDIO_Close(file); \
    self->receive(buffer, read, data); \
}

#define DEFINE_RESOURCE_LOAD(Handle, makeHandle, loadHandle) \
Handle loadHandle(ResourceTable* table, const char* source) { \
    Handle handle = makeHandle(table, source); \
    unsigned int index = handle.index; \
    ResourceEntry& entry = table->Entry(index); \
    if (entry.state != kResourceUnloaded && entry.IsPending()) { \
        entry.state = kResourceUnloaded; \
        table->Load(index, source); \
    } \
    return handle; \
}

extern "C" {
extern void (*_STDIO_Synchronize)();
void x_printf__FPCce(const char*, ...);
}

// Waits until an entry is loaded.
#define DEFINE_RESOURCE_WAIT(wait, message) \
void wait(ResourceTable* self, unsigned int index) { \
    const ResourceEntry& first = self->At(index); \
    if (first.Is(kResourceFailed)) \
        return; \
    if (first.Is(kResourceUnloaded)) \
        x_printf__FPCce(message, first.hash); \
    while (self->Entry(index).IsPending()) { \
        const ResourceEntry& current = self->At(index); \
        if (!current.Is(kResourceUnloaded)) { \
            ResourceEntry entry = current; \
            return; \
        } \
        _STDIO_Synchronize(); \
    } \
}

// Releases an entry: the last user of a pack closes it, and a loose resource is destroyed.
#define DEFINE_RESOURCE_UNLOAD(unload, wait, destroy) \
void unload(ResourceTable* self, unsigned int index) { \
    ResourcePak* pak = self->Entry(index).pak; \
    if (pak) { \
        bool used = false; \
        self->Dispose(index); \
        for (unsigned int i = 0; i < self->entries.size(); ++i) { \
            if (self->At(i).pak == pak && self->At(i).references != 0) { \
                used = true; \
                break; \
            } \
        } \
        if (!used) { \
            self->pakBytes -= pak->Size(); \
            delete pak; \
        } \
    } else { \
        if (self->At(index).Is(kResourceUnloaded)) \
            wait(self, index); \
        unsigned int state = self->At(index).state; \
        if (!(state - kResourceFailed <= 2)) { \
            void* data = self->loader->Resolve(state); \
            self->Dispose(index); \
            destroy(data, 2); \
            self->loader->Release(state); \
        } \
    } \
    self->At(index).pak = 0; \
    self->At(index).state = kResourceFailed; \
}

#endif
