// CRenderParticleTable: sorts the sprites and models of a particle system and draws the models (0x800A49EC - 0x800A57D0).
#include "game/swoosh_particles_types.hpp"

struct CGame {
    char bytes0[184];
    unsigned int renderFlags;       // 184
    float alpha;                    // 188
    unsigned int color;             // 192
};
extern CGame* _g_Game;

struct StringHash {
    unsigned int value;
    StringHash() {}
};
struct GeometryNode {
    int links[4];
    Geometry* geometry;             // 16
};
struct GeometryIterator {
    GeometryNode* position;
    void* owner;
    GeometryIterator(const GeometryIterator& other) : position(other.position), owner(other.owner) {}
    bool operator!=(const GeometryIterator& other) const {
        bool different = true;
        if (position == other.position)
            different = false;
        return different;
    }
};

float x_sqrt(float value);

extern "C" {
void fn_802377EC(x_std::vector<IndexEntry>* self, unsigned int count, const IndexEntry& value);
void fn_80237904(IntList* self);
ListIterator fn_80237998(IntList* self, ...);
ListIterator fn_802379A8(IntList* self, ...);
void fn_802379B4(x_std::vector<RenderEntry>* self, const x_std::allocator& source);
void fn_80237A48(IntList* self, const x_std::allocator& source);
void fn_80237B28(x_std::vector<IndexEntry>* self, const x_std::allocator& source);
void fn_802379DC(x_std::vector<RenderEntry>* self, int flags);
void fn_80237A80(IntList* self, int flags);
void fn_80236C20(x_std::vector<IndexEntry>* self, int flags);
void fn_802372A8(x_std::vector<RenderEntry>* self, unsigned int count, const RenderEntry& value);
void fn_80237330(x_std::vector<IndexEntry>* self, unsigned int count);
void __as__11CStringHashFPCc(StringHash* self, const char* text);
GeometryIterator fn_802363E4(void* self, const StringHash& key);
GeometryIterator fn_80236290(void* self);
void fn_80042504(CGame* self, unsigned int flags);
void ENG_SetGlobalAlpha__Ff(float alpha);
void __builtin_delete(void* memory);
void __dt__8CPosTypeFv(void* memory);
void* fn_801386E4(int size, const char* name, int line);
void fn_80138964(void* items, unsigned int count, int size, int (*compare)(const void*, const void*));
extern const char lbl_80265A98[];
extern const float lbl_80265ADC, lbl_80265AE0;
SortEntry* SearchForAlternateHashPosition(RenderParticleTable* self, SortEntry* place);

int fn_800A57A8(const void* left, const void* right);
void fn_800A5668(RenderParticleTable* self);
void fn_800A56AC(RenderParticleTable* self, int count);

// Clear
void fn_800A49EC(RenderParticleTable* self) {
    ParticleSystem* system = self->system;
    if (system) {
        if (self->index.size() < system->loader->textures.size()) {
            fn_802377EC(&self->index, system->loader->textures.size() + 10, IndexEntry(0, 0));
            IndexEntry* item = &self->index[0];
            IndexEntry* last = &self->index[self->index.size() - 1];
            for (; item <= last; ++item)
                item->head = 0;
        }
    }
    if (self->firstIndex <= self->lastIndex) {
        IndexEntry* last = &self->index[self->lastIndex];
        IndexEntry* item = &self->index[self->firstIndex];
        for (; item <= last; ++item)
            item->head = 0;
    }
    self->count = 0;
    fn_80237904(&self->models);
    self->sortEnd = self->sortArray;
    self->firstIndex = 1000000;
    self->lastIndex = -1;
}

void AttachEntry(RenderParticleTable* self, int entry, int bucket) {
    IndexEntry& slot = self->index[bucket];
    if (!slot.head) {
        slot.head = &self->entries[entry];
        slot.tail = &self->entries[entry];
        self->entries[entry].next = 0;
        if (bucket < self->firstIndex)
            self->firstIndex = bucket;
        if (bucket > self->lastIndex)
            self->lastIndex = bucket;
    } else {
        int mode = self->entries[entry].flags & 7;
        if (!mode) {
            self->entries[entry].next = slot.head;
            slot.head = &self->entries[entry];
        } else if (mode >= (slot.tail->flags & 7)) {
            slot.tail->next = &self->entries[entry];
            slot.tail = &self->entries[entry];
            self->entries[entry].next = 0;
        } else {
            RenderEntry* previous = 0;
            for (RenderEntry* item = slot.head; (item->flags & 7) < mode; item = item->next) {
                previous = item;
                if (!previous->next)
                    break;
            }
            if (previous) {
                self->entries[entry].next = previous->next;
                previous->next = &self->entries[entry];
                if (!previous->next)
                    slot.tail = &self->entries[entry];
            } else {
                self->entries[entry].next = slot.head;
                slot.head = &self->entries[entry];
            }
        }
    }
}

void HashSort(RenderParticleTable* self, const Vector3& view) {
    RenderEntry* entry = &self->entries[0];
    RenderEntry* end = entry + self->count;
    SortEntry* last = self->sortArray + self->sortCount;
    for (; entry < end; ++entry) {
        if (entry->flags & 16)
            continue;
        Vector3 away = view - entry->particle->GetPosition();
        int bucket = static_cast<int>((x_sqrt(away.LengthSquared()) - self->nearest) * self->scale);
        SortEntry* place = self->sortArray + bucket;
        if (place < last && place >= self->sortArray) {
            if (place->entry)
                place = SearchForAlternateHashPosition(self, place);
            if (place)
                place->entry = entry;
        }
    }
    self->sortEnd = self->sortArray + self->sortCount;
}

// QuickSort
void fn_800A4DD8(RenderParticleTable* self, const Vector3& view) {
    SortEntry* place = self->sortArray;
    RenderEntry* entry = &self->entries[0];
    RenderEntry* end = entry + self->count;
    for (; entry < end; ++entry) {
        if (entry->flags & 16)
            continue;
        place->entry = entry;
        Vector3 away = view - entry->particle->GetPosition();
        place->distance = away.LengthSquared();
        ++place;
    }
    self->sortEnd = place;
    fn_80138964(self->sortArray, self->sortEnd - self->sortArray, sizeof(SortEntry), fn_800A57A8);
}

// QuickSortWithinTexture
void fn_800A4EC4(RenderParticleTable* self, const Vector3& view) {
    if (!self->count)
        return;
    IndexEntry* item = &self->index[self->firstIndex];
    IndexEntry* last = &self->index[self->lastIndex];
    for (; item <= last; ++item) {
        if (item->head == item->tail)
            continue;
        SortEntry* place = self->sortArray;
        RenderEntry* entry = item->head;
        for (; entry; entry = entry->next) {
            place->entry = entry;
            Vector3 away = view - entry->particle->GetPosition();
            place->distance = away.LengthSquared();
            ++place;
        }
        self->sortEnd = place;
        fn_80138964(self->sortArray, self->sortEnd - self->sortArray, sizeof(SortEntry), fn_800A57A8);
        entry = self->sortArray->entry;
        item->head = entry;
        for (place = self->sortArray + 1; place < self->sortEnd; ++place) {
            entry->next = place->entry;
            entry = place->entry;
        }
        entry->next = 0;
    }
}

// QuickSortWithinTextureAndBlendMode
void fn_800A5030(RenderParticleTable* self, const Vector3& view) {
    if (!self->count)
        return;
    IndexEntry* item = &self->index[self->firstIndex];
    IndexEntry* last = &self->index[self->lastIndex];
    for (; item <= last; ++item) {
        if (!item->head || item->head == item->tail)
            continue;
        RenderEntry* entry = item->head;
        RenderEntry* previous = 0;
        int mode = entry->flags & 7;
        while (entry) {
            SortEntry* place = self->sortArray;
            for (; entry && (entry->flags & 7) == mode; entry = entry->next) {
                place->entry = entry;
                Vector3 away = view - entry->particle->GetPosition();
                place->distance = away.LengthSquared();
                ++place;
            }
            if (entry) {
                entry = entry->next;
                if (entry)
                    mode = entry->flags & 7;
            }
            self->sortEnd = place;
            fn_80138964(self->sortArray, self->sortEnd - self->sortArray, sizeof(SortEntry), fn_800A57A8);
            RenderEntry* sorted = self->sortArray->entry;
            if (previous)
                previous->next = sorted;
            else
                item->head = sorted;
            for (place = self->sortArray + 1; place < self->sortEnd; ++place) {
                sorted->next = place->entry;
                sorted = place->entry;
            }
            sorted->next = 0;
            previous = sorted;
        }
    }
}

int fn_800A5310(RenderParticleTable* self, RenderEntry& entry, Geometry*& geometry);
void fn_800A53B0(RenderParticleTable* self, RenderEntry& entry, Geometry* geometry);

// Render3DParticles
void fn_800A5220(RenderParticleTable* self) {
    for (ListIterator it = fn_80237998(&self->models); it != fn_802379A8(&self->models); ++it) {
        RenderEntry& entry = self->entries[*it];
        Geometry* geometry = entry.particle->definition->geometry;
        if (!geometry) {
            fn_800A5310(self, entry, geometry);
            if (geometry)
                entry.particle->definition->geometry = geometry;
        }
        if (geometry)
            fn_800A53B0(self, entry, geometry);
    }
}

// Render3DLoad
int fn_800A5310(RenderParticleTable* self, RenderEntry& entry, Geometry*& geometry) {
    void* geometries = &self->system->loader->geometries;
    StringHash key;
    __as__11CStringHashFPCc(&key, entry.particle->definition->geometryName);
    GeometryIterator it = fn_802363E4(geometries, key);
    if (!(it != fn_80236290(geometries))) {
        geometry = 0;
        return 0;
    }
    geometry = it.position->geometry;
    return 1;
}

// Render3DDisplay
void fn_800A53B0(RenderParticleTable*, RenderEntry& entry, Geometry* geometry) {
    unsigned int flags = _g_Game->renderFlags;
    float globalAlpha = _g_Game->alpha;
    float alpha = entry.rgba[3] == 255 ? 1.0f : static_cast<float>(entry.rgba[3]) * (1.0f / 255.0f);
    bool tinted = entry.rgba[0] != 255 || entry.rgba[1] != 255 || entry.rgba[2] != 255;
    fn_80042504(_g_Game, 0x3000);
    if (alpha != 1.0f) {
        float mixed = alpha * globalAlpha;
        _g_Game->alpha = mixed;
        ENG_SetGlobalAlpha__Ff(mixed);
    }
    unsigned int color;
    if (tinted) {
        color = _g_Game->color;
        _g_Game->color = entry.color;
    }
    VirtualSlot& slot = geometry->table->slots[4];
    reinterpret_cast<void (*)(void*, Matrix4&, float)>(slot.function)(
        reinterpret_cast<char*>(geometry) + slot.adjust, entry.matrix, 0.0f);
    fn_80042504(_g_Game, flags);
    if (alpha != 1.0f) {
        _g_Game->alpha = globalAlpha;
        ENG_SetGlobalAlpha__Ff(globalAlpha);
    }
    if (tinted)
        _g_Game->color = color;
}

RenderParticleTable* RenderParticleTable_ctor(RenderParticleTable* self) {
    fn_802379B4(&self->entries, x_std::allocator());
    fn_80237A48(&self->models, x_std::allocator());
    fn_80237B28(&self->index, x_std::allocator());
    self->system = 0;
    self->sortArray = 0;
    self->scale = lbl_80265ADC;
    self->firstIndex = 1000000;
    self->lastIndex = -1;
    return self;
}

void fn_800A5584(RenderParticleTable* self, int flags) {
    fn_800A5668(self);
    fn_80236C20(&self->index, 2);
    fn_80237A80(&self->models, 2);
    fn_802379DC(&self->entries, 2);
    if (flags & 1)
        __builtin_delete(self);
}

// Initialise
void fn_800A55E8(RenderParticleTable* self, ParticleSystem* system, int count) {
    fn_800A49EC(self);
    fn_802372A8(&self->entries, count, RenderEntry());
    fn_80237330(&self->index, 128);
    fn_800A5668(self);
    fn_800A56AC(self, count);
    self->system = system;
    self->scale = lbl_80265AE0;
}

// FreeSortArray
void fn_800A5668(RenderParticleTable* self) {
    if (self->sortArray)
        __dt__8CPosTypeFv(self->sortArray);
    self->sortArray = 0;
    self->sortEnd = 0;
}

// CreateSortArray
void fn_800A56AC(RenderParticleTable* self, int count) {
    int size = count * sizeof(SortEntry);
    SortEntry* items = static_cast<SortEntry*>(fn_801386E4(size, lbl_80265A98, 0));
    self->sortArray = items;
    if (items) {
        self->sortCount = count;
        SortEntry* end = items + count;
        for (; items < end; ++items)
            items->entry = 0;
        self->sortEnd = self->sortArray;
    }
}

// SortParticleRenderTable
void fn_800A5728(RenderParticleTable* self, const Vector3& view, int method) {
    if (!self->sortArray || self->firstIndex > self->lastIndex)
        return;
    switch (method) {
    case 0:
        HashSort(self, view);
        break;
    case 1:
        fn_800A4DD8(self, view);
        break;
    case 2:
        fn_800A4EC4(self, view);
        break;
    case 3:
        fn_800A5030(self, view);
        break;
    }
}

int fn_800A57A8(const void* left, const void* right) {
    float a = static_cast<const SortEntry*>(left)->distance;
    float b = static_cast<const SortEntry*>(right)->distance;
    if (a < b)
        return 1;
    if (a > b)
        return -1;
    return 0;
}
}
