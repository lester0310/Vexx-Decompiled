// Vexx (GJXP51) - Span Area 3: engine_actor_list_clear_bridge
// Address: 0x8023EAEC - 0x8023EEA0 (size 0x3B4)
// Functions: 10 functions

struct ActorLinkNode {
    ActorLinkNode* next;
    ActorLinkNode* previous;
    void* owner;
};

extern "C" void __builtin_delete(void*);
extern "C" void __builtin_vec_delete(void*);
extern "C" void __dl__19CGameClassAllocatorPv(void*);

namespace x_std {
extern void (*x_std_deallocator_function)(void*);
}

struct ParticleLink {
    ParticleLink* next;
    ParticleLink* previous;
};

struct ParticleAllocator { };

// x_std::list layout: an allocator, then a root holding its own allocator
// copy and the sentinel links. Constructing root from root.allocator_4 is
// what emits the retail one-byte lbz/stb copy through the this+4 base.
struct ParticleList {
    ParticleAllocator allocator_0;
    struct RootStorage {
        ParticleAllocator allocator_4;
        ParticleLink links;
        RootStorage(ParticleAllocator allocator) : allocator_4(allocator) {
            links.next = 0;
            links.previous = 0;
        }
    } root;
    unsigned int count;
    ParticleList(const ParticleAllocator&) : root(root.allocator_4) {
        root.links.next = &root.links;
        root.links.previous = &root.links;
        count = 0;
    }
};

struct ParticleListPlacement;
inline void* operator new(unsigned int, ParticleListPlacement* where) {
    return where;
}

struct UpdateInfo { void* function; void* context; };
struct UpdateVector {
    char allocator[4];
    UpdateInfo* first;
    UpdateInfo* last;
    UpdateInfo* capacity;
    void reserve(unsigned int size);
    void insert(unsigned int index, unsigned int count, const UpdateInfo& value);
    UpdateInfo* erase(UpdateInfo* from, UpdateInfo* to);
};

// x_std::vector::erase(first, last): the tail-move loop stores through
// UpdateInfo*, so CSE must reload `last` before computing the new end.
inline UpdateInfo* UpdateVector::erase(UpdateInfo* from, UpdateInfo* to) {
    unsigned int index = from - first;
    unsigned int count = to - from;
    unsigned int size = last - first;
    if (index < size) {
        unsigned int tail = size - index;
        if (index + count > size)
            count = tail;
        UpdateInfo* dst = first + index;
        UpdateInfo* src = first + index + count;
        unsigned int moves = tail - count;
        for (; moves != 0; --moves)
            *dst++ = *src++;
        UpdateInfo* p = last - count;
        last = p;
        unsigned int remaining = count;
        for (; remaining != 0; --remaining) {
            p->~UpdateInfo();
            ++p;
        }
    }
    return from;
}
extern "C" void* __nw__FUiP23x_std_PlacementNewDummy(unsigned int, void*);

static inline int nonzero_unsigned(unsigned value, int zero) {
    return value > zero;
}

static inline void clear_particles(ParticleList* list) {
    while (list->count != 0) {
        ParticleLink* node = list->root.links.next;
        if (node != &list->root.links) {
            ParticleLink* next = node->next;
            ParticleLink* previous = node->previous;
            next->previous = previous;
            previous->next = next;
            --list->count;
            if (x_std::x_std_deallocator_function)
                x_std::x_std_deallocator_function(node);
            else if (node)
                __builtin_vec_delete(node);
        }
    }
}

extern "C" {
// 0x8023EAEC (72 bytes): __dt__22safe_ptr_base_6CActor_Fv
void __dt__22safe_ptr_base_6CActor_Fv(ActorLinkNode* self, int deleteFlags) {
    ActorLinkNode* node = self->next;
    while (node != self) {
        node->owner = 0;
        node = node->next;
    }
    if (deleteFlags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x8023EB34 (40 bytes): fn_0x8023EB34
UpdateVector* fn_0x8023EB34(UpdateVector* self) {
    self->capacity = 0;
    volatile char allocator = *(volatile char*)self;
    *(void* volatile*)((char*)self + 4) = 0;
    *(void* volatile*)((char*)self + 8) = 0;
    return self;
}
}

extern "C" {
// 0x8023EB5C (56 bytes): fn_0x8023EB5C
ParticleList* fn_0x8023EB5C(ParticleList* self) {
    return new ((ParticleListPlacement*)self) ParticleList(self->allocator_0);
}
}

extern "C" {
// 0x8023EB94 (148 bytes): fn_0x8023EB94
void fn_0x8023EB94(ParticleList* self) {
    clear_particles(self);
}
}

extern "C" {
// 0x8023EC28 (168 bytes): __dt__Q25x_std92list_Q26CActor21CParticleOwnedByActor_Q25x_std43allocator_Q26CActor21CParticleOwnedByActor__Fv
void __dt__Q25x_std92list_Q26CActor21CParticleOwnedByActor_Q25x_std43allocator_Q26CActor21CParticleOwnedByActor__Fv(ParticleList* self, int flags) {
    clear_particles(self);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}
}

extern "C" {
// 0x8023ECD0 (192 bytes): clear__41CInlineList_6CActor_18CActorSiblingLinks_Fb
void clear__41CInlineList_6CActor_18CActorSiblingLinks_Fb(char* self, int destroyActors) {
    if (destroyActors) {
        while (*(int*)(self + 8) != 0) {
            char* actor = *(char**)self;
            char* link = actor ? actor + 32 : 0;
            char* next = *(char**)link;
            if (!next) {
                *(char**)self = 0;
                *(char**)(self + 4) = 0;
            } else {
                *(char**)self = next;
                *(char**)(next + 36) = 0;
            }
            --*(int*)(self + 8);
            if (actor) {
                char* table = *(char**)(actor + 608);
                char* adjusted = actor + *(short*)(table + 728);
                (*(void (**)(void*, int))(table + 732))(adjusted, 3);
            }
        }
    } else {
        *(char**)self = 0;
        *(char**)(self + 4) = 0;
        *(int*)(self + 8) = 0;
    }
}
}

extern "C" {
// 0x8023ED90 (16 bytes): fn_0x8023ED90
void fn_0x8023ED90(void*** self) {
    --self[2];
}
}

extern "C" {
// 0x8023EDA0 (56 bytes): clear__Q25x_std66vector_16CRechargingCause_Q25x_std29allocator_16CRechargingCause__Fv
void clear__Q25x_std66vector_16CRechargingCause_Q25x_std29allocator_16CRechargingCause__Fv(UpdateVector* self) {
    self->erase(self->first, self->last);
}
}

extern "C" {
// 0x8023EDD8 (120 bytes): fn_0x8023EDD8
void fn_0x8023EDD8(UpdateVector* self, const UpdateInfo* value) {
    if (self->capacity <= self->last)
        self->reserve((self->last - self->first) + 1);
    UpdateInfo* slot = (UpdateInfo*)__nw__FUiP23x_std_PlacementNewDummy(sizeof(UpdateInfo), self->last);
    *slot = *value;
    ++self->last;
}
}

extern "C" {
// 0x8023EE50 (80 bytes): fn_0x8023EE50
UpdateInfo* fn_0x8023EE50(UpdateVector* self, UpdateInfo* position, const UpdateInfo* value) {
    unsigned int index = position - self->first;
    self->insert(index, 1, *value);
    return self->first + index;
}
}

