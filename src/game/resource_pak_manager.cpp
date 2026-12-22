// Vexx (GJXP51) - resource packs, handles and vector members
#include "game/resource_table.hpp"

struct Item392 { int words[98]; };

// Weak pointer to an actor, linked into the list at the start of that actor.
struct ActorLink {
    ActorLink* previous;
    ActorLink* next;
    ActorLink* target;
    ActorLink(const ActorLink& other) : previous(0), next(0), target(other.target) {
        ActorLink* anchor = target;
        if (anchor) {
            ActorLink* before = anchor->previous;
            anchor->previous = this;
            previous = before;
            next = before->next;
            before->next = this;
        }
    }
};
struct ActorRecord {
    int word0;
    ActorLink actor;                // 4
    int word16, word20;
};
struct ActorOwner {
    int word0, word4;
    int actor[4];                   // 8
    int word24, word28;
};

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
            self->pakBytes -= pak->size; \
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
            self->At(index).pak = 0; \
            self->At(index).state = kResourceFailed; \
        } \
    } \
}

extern "C" {
extern void (*lbl_802A6758)();
void fn_80225534(x_std::vector<ActorRecord>*, unsigned int);
void x_printf__FPCce(const char*, ...);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void fn_80134084(void*, int);
void fn_800FA55C(void*, int);
void fn_800F90F4(void*, int);
void fn_800ACD74(const char*, char*);
void fn_80221800(ResourceTable*, unsigned int);
void fn_80221BA0(ResourceTable*, unsigned int);
void fn_80224860(x_std::vector<int>*, unsigned int);
void fn_0x8022473C(x_std::vector<int>*, unsigned int);
void __builtin_delete(void*);

int* fn_8022617C(int* first, int* last, const int& value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}

void fn_802261B0(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        fn_80224860(self, self->size() + 1);
    self->append(value);
}

void fn_80226220(x_std::vector<ActorRecord>* self, const ActorRecord& value) {
    if (self->capacity <= self->last)
        fn_80225534(self, self->size() + 1);
    self->append(value);
}

int* fn_802262E4(int* first, int* last, const int& value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}

void fn_0x80226318(x_std::vector<int>* self, const int& value) {
    if (self->capacity <= self->last)
        fn_0x8022473C(self, self->size() + 1);
    self->append(value);
}

void fn_80226388(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void fn_80226424(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void fn_0x80226548(x_std::vector<int>* self, unsigned int index, unsigned int count, const int& value) {
    self->insert(index, count, value);
}

void fn_0x80226890(x_std::vector<int>* self, unsigned int count, int value) {
    unsigned int length = self->size();
    if (count == 0)
        self->erase(0, length);
    else if (count > length)
        fn_0x80226548(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

x_std::vector<int>* fn_80226934(x_std::vector<int>* self) { return self->init(); }

void fn_8022695C(x_std::vector<int>* self) { self->pop_back(); }

void fn_8022696C(x_std::vector<Item392>* self) { self->clear(); }

void CDebugI_PrintToScreen_802269B0(void*, const char*, ...) {}

bool fn_802269FC(const int* self, int mask) {
    if (*self & mask)
        return true;
    return false;
}

x_std::vector<int>* fn_80226A14(x_std::vector<int>* self) { return self->init(); }

void fn_80226A3C(x_std::vector<Item392>* self, int flags) {
    fn_8022696C(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fn_80226AA8(ActorOwner* self) {
    self->word0 = 0;
    self->word4 = 0;
    link__t8safe_ptr1Z6CActorP6CActor(self->actor, 0);
    self->word24 = 0;
    self->word28 = 0;
}

// 0x80226AF0: waits until an entry is loaded
void fn_80226AF0(ResourceTable* self, unsigned int index) {
    const ResourceEntry& first = self->At(index);
    if (first.Is(kResourceFailed))
        return;
    if (first.Is(kResourceUnloaded))
        x_printf__FPCce("Blocking on an async load for CRC=%x.\n", first.hash);
    while (self->Entry(index).IsPending()) {
        const ResourceEntry& current = self->At(index);
        if (!current.Is(kResourceUnloaded)) {
            ResourceEntry entry = current;
            return;
        }
        lbl_802A6758();
    }
}

DEFINE_RESOURCE_UNLOAD(fn_80226BF0, fn_80226AF0, fn_80134084)

void fn_0x80226DE0(x_std::vector<HandleA>* self, unsigned int index, unsigned int count) { self->erase(index, count); }

DEFINE_RESOURCE_UNLOAD(fn_80226F2C, fn_80221BA0, fn_800FA55C)

void fn_0x8022711C(x_std::vector<HandleB>* self, unsigned int index, unsigned int count) { self->erase(index, count); }

DEFINE_RESOURCE_UNLOAD(fn_80227268, fn_80221800, fn_800F90F4)

void fn_0x80227458(x_std::vector<HandleC>* self, unsigned int index, unsigned int count) { self->erase(index, count); }

void fn_0x802275A4(x_std::vector<int>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void fn_80227640(x_std::vector<int>* self, unsigned int index, unsigned int count, const int* values) {
    self->insertRange(index, count, values);
}

void fn_802279AC(x_std::vector<int>* self, const int* first, const int* last) {
    self->clear();
    if (last > first)
        fn_80227640(self, 0, last - first, first);
}

void fn_80227A18(x_std::vector<NameText>* self) { self->clear(); }

void fn_80227A94(x_std::vector<NameText>* self, unsigned int index, unsigned int count, const NameText* values) {
    self->insertRange(index, count, values);
}

void fn_80227E2C(x_std::vector<NamedLists>* self) { self->clear(); }

void fn_80227ECC(x_std::list<ResourcePak*>* self, ResourcePak* const& value) { self->remove(value); }

void fn_0x80227F8C(ResourceTable* self, ResourcePak* pak) {
    bool found = false;
    for (x_std::list<ResourcePak*>::iterator it = self->paks.begin(); it != self->paks.end(); ++it) {
        if (*it != pak)
            continue;
        found = true;
        break;
    }
    if (found && --pak->users == 0) {
        for (unsigned int i = 0; i < self->entries.size(); ++i) {
            if (self->At(i).pak == pak)
                self->Release(i);
        }
        fn_80227ECC(&self->paks, pak);
    }
}

void fn_0x802280EC(ResourceTable* self, ResourcePak* pak) {
    bool found = false;
    for (x_std::list<ResourcePak*>::iterator it = self->paks.begin(); it != self->paks.end(); ++it) {
        if (*it != pak)
            continue;
        found = true;
        break;
    }
    if (found && --pak->users == 0) {
        for (unsigned int i = 0; i < self->entries.size(); ++i) {
            if (self->At(i).pak == pak)
                self->Release(i);
        }
        fn_80227ECC(&self->paks, pak);
    }
}

ResourcePak* fn_8022824C(ResourceTable* self, const char* name, int argument) {
    char path[1024];
    fn_800ACD74(name, path);
    unsigned int hash = x_crc32__FPCUcUiUi(path, x_strlen__FPCc(path), 0);
    ResourcePak* pak = 0;
    for (x_std::list<ResourcePak*>::iterator it = self->paks.begin(); it != self->paks.end(); ++it) {
        if ((*it)->hash == hash) {
            pak = *it;
            break;
        }
    }
    if (pak) {
        ++pak->users;
    } else {
        pak = self->OpenPak(path, argument, hash);
        self->paks.push_back(pak);
        self->pakBytes += pak->size;
    }
    return pak;
}

ResourcePak* fn_802283B8(ResourceTable* self, const char* name, int argument) {
    char path[1024];
    fn_800ACD74(name, path);
    unsigned int hash = x_crc32__FPCUcUiUi(path, x_strlen__FPCc(path), 0);
    ResourcePak* pak = 0;
    for (x_std::list<ResourcePak*>::iterator it = self->paks.begin(); it != self->paks.end(); ++it) {
        if ((*it)->hash == hash) {
            pak = *it;
            break;
        }
    }
    if (pak) {
        ++pak->users;
    } else {
        pak = self->OpenPak(path, argument, hash);
        self->paks.push_back(pak);
        self->pakBytes += pak->size;
    }
    return pak;
}

void fn_0x80228524(x_std::vector<int>* self, unsigned int count) { self->reserve(count); }

void fn_80228648(x_std::vector<ResourceEntry>* self, unsigned int count) { self->reserve(count); }

DEFINE_RESOURCE_TYPE(HandleA, fn_80228798, fn_8022897C, fn_80228A98)

void fn_80228B6C(x_std::vector<HandleA>* self, unsigned int count) { self->reserve(count); }

void fn_80228CAC(x_std::vector<HandleB>* self, unsigned int count) { self->reserve(count); }

DEFINE_RESOURCE_TYPE(HandleC, fn_80228DEC, fn_80228FD0, fn_802290EC)

void fn_802291C0(x_std::vector<HandleC>* self, unsigned int count) { self->reserve(count); }
}
