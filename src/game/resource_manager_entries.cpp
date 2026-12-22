// Vexx (GJXP51) - resource table entries and handles
#include "game/resource_table.hpp"
#include "game/x_text.hpp"


struct Pair { int first, second; };

extern "C" {
void fn_80229C24(ResourceTable*, unsigned int);
void fn_0x80229BAC(ResourceTable*, unsigned int);
void fn_80229D70(ResourceTable*, unsigned int);
void fn_0x80229CF8(ResourceTable*, unsigned int);
void fn_80229EBC(ResourceTable*, unsigned int);
void fn_0x80229E44(ResourceTable*, unsigned int);
void fn_8022A008(ResourceTable*, unsigned int);
void fn_0x80229F90(ResourceTable*, unsigned int);
}
typedef ResourceHandle<fn_80229C24, fn_0x80229BAC> HandleA;
typedef ResourceHandle<fn_80229D70, fn_0x80229CF8> HandleB;
typedef ResourceHandle<fn_80229EBC, fn_0x80229E44> HandleC;
typedef ResourceHandle<fn_8022A008, fn_0x80229F90> HandleD;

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
extern LoadBuffer* lbl_802A7E40;
void fn_801F6D08();
extern void* (*_STDIO_Open)(const char*, const char*);
extern int (*_STDIO_FileLength)(void*);
extern int (*lbl_802A6738)(void*, const void*, int);
extern void (*_STDIO_Close)(void*);
// Strings shared with resource_pak_manager, which owns them.
extern const char lbl_8025B0D4[];   // "rb"
extern const char lbl_8025B0D8[];   // allocation tag
}
struct LoadBuffer {
    SharedBuffer* buffer;
    static inline LoadBuffer* Get() {
        if (!lbl_802A7E40)
            fn_801F6D08();
        return lbl_802A7E40;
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
extern "C" void fn_80055960(NamedLists*, const NamedLists&);
extern "C" void fn_0x802235C0(void*, int);
extern "C" void fn_0x8022A26C(x_std::vector<Pair>*, int);
extern "C" void* fn_80138710(unsigned int, const char*, int);
extern "C" void __dt__8CPosTypeFv(void*);

// A name with two vectors.
struct NamedLists {
    int words[4];
    Text name;                      // 16
    int first[4];                   // 20
    int second[4];                  // 36, a vector of pairs
    NamedLists(const NamedLists& other) { fn_80055960(this, other); }
    ~NamedLists() {
        fn_0x8022A26C(reinterpret_cast<x_std::vector<Pair>*>(second), 2);
        fn_0x802235C0(first, 2);
        name.Free();
    }
};
// The same vector, with its storage from the game heap.
struct NamedListsVector : x_std::vector<NamedLists> {
    // Frees a block and clears the pointer to it.
    static inline void releaseStorage(NamedLists* block) {
        if (block)
            __dt__8CPosTypeFv(block);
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
        NamedLists* newFirst = static_cast<NamedLists*>(fn_80138710(count * sizeof(NamedLists), lbl_8025B0D8, 0));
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
struct NameText {
    int word;
    NameText(const NameText& other) { __ct__Q25x_std6stringFRCQ25x_std6string(this, other); }
    ~NameText() { reinterpret_cast<Text*>(this)->Free(); }
};

extern "C" {
void fn_0x80228524(x_std::vector<int>*, unsigned int);
void fn_80229938(x_std::vector<NameText>*, unsigned int);
void fn_0x80229814(x_std::vector<int>*, unsigned int);
void fn_80228B6C(x_std::vector<HandleA>*, unsigned int);
void fn_80228CAC(x_std::vector<HandleB>*, unsigned int);
void fn_802291C0(x_std::vector<HandleC>*, unsigned int);
void fn_802296D4(x_std::vector<HandleD>*, unsigned int);
void fn_0x80226DE0(x_std::vector<HandleA>*, unsigned int, unsigned int);
void fn_0x8022711C(x_std::vector<HandleB>*, unsigned int, unsigned int);
void fn_0x80227458(x_std::vector<HandleC>*, unsigned int, unsigned int);
void fn_0x80223F20(x_std::vector<HandleD>*, unsigned int, unsigned int);
void fn_80227A18(x_std::vector<Pair>*);
int fn_800ACD94(const char*, const ResourceTable*);
int fn_800ACE48(ResourceTable*);
unsigned int x_strlen__FPCc(const char*);
unsigned int x_crc32__FPCUcUiUi(const char*, unsigned int, unsigned int);
void fn_80228648(x_std::vector<ResourceEntry>*, unsigned int);
void* fn_80138710(unsigned int, const char*, int);
void __dt__8CPosTypeFv(void*);
void fn_80227E2C(NamedListsVector*);
void fn_80055960(NamedLists*, const NamedLists&);
void fn_0x802235C0(void*, int);
void fn_0x8022A26C(x_std::vector<Pair>*, int);
void __builtin_delete(void*);

// 0x80229300: handle of a named entry; a name that is new gets a slot of its own
HandleD fn_80229300(ResourceTable* table, const char* name) {
    int found = fn_800ACD94(name, table);
    if (found != -1)
        return HandleD(found, table);
    int slot = fn_800ACE48(table);
    ResourceEntry local;
    ResourceEntry& entry = local;
    entry.references = 0;
    entry.state = kResourceNone;
    entry.word8 = 0;
    entry.hash = x_crc32__FPCUcUiUi(name, x_strlen__FPCc(name), 0);
    entry.loaded = 0;
    if (slot == -1) {
        if (table->entries.capacity <= table->entries.last)
            fn_80228648(&table->entries, table->entries.size() + 1);
        table->entries.append(entry);
        return HandleD(table->entries.size() - 1, table);
    }
    ResourceEntry& target = table->entries.first[slot];
    target = entry;
    return HandleD(slot, table);
}

// 0x802294E4: reads a file into the shared buffer when it fits, then hands it to the receiver
void fn_802294E4(ResourceReceiver* self, void* data, const char* name) {
    int read = 0;
    void* file = _STDIO_Open(name, lbl_8025B0D4);
    int length = _STDIO_FileLength(file);
    const char* buffer = LoadBuffer::Data();
    if (LoadBuffer::Size() - 0x4000 >= length)
        read = lbl_802A6738(file, buffer, length);
    else
        buffer = name;
    _STDIO_Close(file);
    self->receive(buffer, read, data);
}

// 0x80229600: handle of a named resource; an unloaded entry is loaded from the source
HandleD fn_80229600(ResourceTable* table, const char* source) {
    HandleD handle = fn_80229300(table, source);
    unsigned int index = handle.index;
    ResourceEntry& entry = table->Entry(index);
    if (entry.state != kResourceUnloaded && entry.IsPending()) {
        entry.state = kResourceUnloaded;
        table->Load(index, source);
    }
    return handle;
}

void fn_802296D4(x_std::vector<HandleD>* self, unsigned int count) { self->reserve(count); }

void fn_0x80229814(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void fn_80229938(x_std::vector<NameText>* self, unsigned int count) { self->reserve(count); }

void fn_0x80229A78(NamedListsVector* self, unsigned int count) { self->reserve(count); }

int fn_80229BA0(int** self) { return (*self)[-2]; }

void fn_0x80229BAC(ResourceTable* self, unsigned int index) { self->Release(index); }

void fn_80229C24(ResourceTable* self, unsigned int index) { self->AddReference(index); }

void fn_0x80229C78(x_std::vector<HandleA>* self, int flags) {
    fn_0x80226DE0(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_0x80229CF8(ResourceTable* self, unsigned int index) { self->Release(index); }

void fn_80229D70(ResourceTable* self, unsigned int index) { self->AddReference(index); }

void fn_0x80229DC4(x_std::vector<HandleB>* self, int flags) {
    fn_0x8022711C(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_0x80229E44(ResourceTable* self, unsigned int index) { self->Release(index); }

void fn_80229EBC(ResourceTable* self, unsigned int index) { self->AddReference(index); }

void fn_0x80229F10(x_std::vector<HandleC>* self, int flags) {
    fn_0x80227458(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_0x80229F90(ResourceTable* self, unsigned int index) { self->Release(index); }

void fn_8022A008(ResourceTable* self, unsigned int index) { self->AddReference(index); }

void fn_0x8022A05C(x_std::vector<HandleD>* self, int flags) {
    fn_0x80223F20(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_8022A0DC(NamedListsVector* self, int flags) {
    fn_80227E2C(self);
    if (self->first)
        __dt__8CPosTypeFv(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_0x8022A12C(x_std::vector<int>* self) { self->pop_back(); }

x_std::vector<int>* fn_8022A13C(x_std::vector<int>* self) { return self->init(); }

void fn_0x8022A164(NamedListsVector* self) { self->pop_back(); }

ResourceEntry* GetResourceEntry__38TResourceManagerCFUi(const ResourceTable* self, unsigned int index) { return &self->entries.first[index]; }

ResourceEntry* GetResourceEntry__42TResourceManagerCFUi(const ResourceTable* self, unsigned int index) { return &self->entries.first[index]; }

ResourceEntry* GetResourceEntry__27TResourceManagerCFUi(const ResourceTable* self, unsigned int index) { return &self->entries.first[index]; }

void fn_0x8022A1FC(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        fn_0x80228524(self, self->size() + 1);
    self->append(value);
}

void fn_0x8022A26C(x_std::vector<Pair>* self, int flags) {
    fn_80227A18(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

x_std::vector<int>* fn_0x8022A2D8(x_std::vector<int>* self) { return self->init(); }

void fn_0x8022A300(NamedListsVector* self, const NamedLists& value) {
    if (self->capacity <= self->last)
        fn_0x80229A78(self, self->size() + 1);
    self->append(value);
}

void fn_0x8022A37C(x_std::vector<NameText>* self, const NameText& value) {
    if (self->capacity <= self->last)
        fn_80229938(self, self->size() + 1);
    self->append(value);
}

void fn_0x8022A3EC(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        fn_0x80229814(self, self->size() + 1);
    self->append(value);
}

x_std::vector<int>* fn_0x8022A45C(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* fn_0x8022A484(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* fn_0x8022A4AC(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* fn_0x8022A4D4(x_std::vector<int>* self) { return self->init(); }

x_std::vector<int>* fn_0x8022A4FC(x_std::vector<int>* self) { return self->init(); }

void fn_0x8022A524(x_std::vector<HandleA>* self) { self->pop_back(); }

void fn_0x8022A558(x_std::vector<HandleB>* self) { self->pop_back(); }

void fn_0x8022A58C(x_std::vector<HandleC>* self) { self->pop_back(); }

void fn_0x8022A5C0(x_std::vector<HandleD>* self) { self->pop_back(); }

void fn_0x8022A5F4(x_std::vector<int>* self) { self->pop_back(); }

void fn_8022A604(x_std::vector<HandleA>* self, const HandleA& value) {
    if (self->capacity <= self->last)
        fn_80228B6C(self, self->size() + 1);
    self->append(value);
}

void fn_8022A68C(x_std::vector<HandleB>* self, const HandleB& value) {
    if (self->capacity <= self->last)
        fn_80228CAC(self, self->size() + 1);
    self->append(value);
}

void fn_8022A714(x_std::vector<HandleC>* self, const HandleC& value) {
    if (self->capacity <= self->last)
        fn_802291C0(self, self->size() + 1);
    self->append(value);
}

void fn_8022A79C(x_std::vector<HandleD>* self, const HandleD& value) {
    if (self->capacity <= self->last)
        fn_802296D4(self, self->size() + 1);
    self->append(value);
}

void fn_0x8022A824(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void fn_8022A8C0(x_std::vector<Pair>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void fn_8022A95C(x_std::vector<Pair>* self, unsigned int count) { self->reserve(count); }

void fn_0x8022AA88(x_std::vector<int>* self, unsigned int index, unsigned int count, const int& value) {
    self->insert(index, count, value);
}

void fn_0x8022ADD0(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void fn_0x8022AEF4(x_std::vector<int>* self) { self->pop_back(); }
}
