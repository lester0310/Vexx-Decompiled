// CRenderParticleTable: sorts the sprites and models of a particle system and draws the models (0x800A49EC - 0x800A57D0).
// INFERRED: the file name, from the class.
#include "game/swoosh_particles_types.hpp"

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
        return !(position == other.position);
    }
};

float x_sqrt(float value);

extern "C" {
void resize__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FUiQ220CRenderParticleTable14IndexTableType(x_std::vector<IndexEntry>* self, unsigned int count, const IndexEntry& value);
void clear__Q25x_std30list_i_Q25x_std12allocator_i__Fv(IntList* self);
ListIterator begin__Q25x_std30list_i_Q25x_std12allocator_i__Fv(IntList* self);
ListIterator end__Q25x_std30list_i_Q25x_std12allocator_i__Fv(IntList* self);
void __ct__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__FRCQ25x_std28allocator_15CRenderParticle_(x_std::vector<RenderEntry>* self, const x_std::allocator& source);
void __ct__Q25x_std30list_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_(IntList* self, const x_std::allocator& source);
void __ct__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FRCQ25x_std51allocator_Q220CRenderParticleTable14IndexTableType_(x_std::vector<IndexEntry>* self, const x_std::allocator& source);
void __dt__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__Fv(x_std::vector<RenderEntry>* self, int flags);
void __dt__Q25x_std30list_i_Q25x_std12allocator_i__Fv(IntList* self, int flags);
void __dt__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__Fv(x_std::vector<IndexEntry>* self, int flags);
void resize__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__FUi15CRenderParticle(x_std::vector<RenderEntry>* self, unsigned int count, const RenderEntry& value);
void reserve__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FUi(x_std::vector<IndexEntry>* self, unsigned int count);
void __as__11CStringHashFPCc(StringHash* self, const char* text);
GeometryIterator find__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FRC11CStringHash(void* self, const StringHash& key);
GeometryIterator end__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__Fv(void* self);
void SetGlobalRenderFlags__5CGameFUi(CGame* self, unsigned int flags);
void ENG_SetGlobalAlpha__Ff(float alpha);
void __builtin_delete(void* memory);
void x_free__FPv(void* memory);
void* x_fn_malloc__FiPCci(int size, const char* name, int line);
void x_qsort__FPCviiPFPCvPCv_i(void* items, unsigned int count, int size, int (*compare)(const void*, const void*));
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80265A28[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80265A54[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80265A70[] = "Filename not saved in release builds.";
extern const char lbl_80265A98[] = "";
SortEntry* SearchForAlternateHashPosition(CRenderParticleTable* self, SortEntry* place);

int RenderTableQSortCompareFunction__FPCvPCv(const void* left, const void* right);
void FreeSortArray__20CRenderParticleTableFv(CRenderParticleTable* self);
void CreateSortArray__20CRenderParticleTableFi(CRenderParticleTable* self, int count);

// Clear
void Clear__20CRenderParticleTableFv(CRenderParticleTable* self) {
    IndexEntry* item;
    IndexEntry* last;
    CParticleSystem* system = self->system;
    if (system) {
        if (self->index.size() < system->loader->textures.size()) {
            IndexEntry empty = {0, 0};
            resize__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FUiQ220CRenderParticleTable14IndexTableType(&self->index, system->loader->textures.size() + 10, empty);
            item = &self->index[0];
            last = &self->index[self->index.size() - 1];
            for (; item <= last; ++item)
                item->head = 0;
        }
    }
    if (self->firstIndex <= self->lastIndex) {
        item = &self->index[self->firstIndex];
        last = &self->index[self->lastIndex];
        for (; item <= last; ++item)
            item->head = 0;
    }
    self->count = 0;
    clear__Q25x_std30list_i_Q25x_std12allocator_i__Fv(&self->models);
    self->sortEnd = self->sortArray;
    self->firstIndex = 1000000;
    self->lastIndex = -1;
}

void AttachEntry(CRenderParticleTable* self, int entry, int bucket) {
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

void HashSort(CRenderParticleTable* self, const vector3& view) {
    RenderEntry* entry = &self->entries[0];
    RenderEntry* end = entry + self->count;
    SortEntry* last = self->sortArray + self->sortCount;
    for (; entry < end; ++entry) {
        if (entry->flags & 16)
            continue;
        float nearest = self->nearest;
        float scale = self->scale;
        float square = DistanceSquared(view, entry->particle->GetPosition());
        int bucket = static_cast<int>((x_sqrt(square) - nearest) * scale);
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
void QuickSort__20CRenderParticleTableFRC7vector3(CRenderParticleTable* self, const vector3& view) {
    SortEntry* place = self->sortArray;
    RenderEntry* entry = &self->entries[0];
    RenderEntry* end = entry + self->count;
    for (; entry < end; ++entry) {
        if (entry->flags & 16)
            continue;
        place->entry = entry;
        vector3 away = view - entry->particle->GetPosition();
        place->distance = away.LengthSquared();
        ++place;
    }
    self->sortEnd = place;
    x_qsort__FPCviiPFPCvPCv_i(self->sortArray, self->SortedCount(), sizeof(SortEntry), RenderTableQSortCompareFunction__FPCvPCv);
}

// QuickSortWithinTexture
void QuickSortWithinTexture__20CRenderParticleTableFRC7vector3(CRenderParticleTable* self, const vector3& view) {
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
            vector3 away = view - entry->particle->GetPosition();
            place->distance = away.LengthSquared();
            ++place;
        }
        self->sortEnd = place;
        x_qsort__FPCviiPFPCvPCv_i(self->sortArray, self->SortedCount(), sizeof(SortEntry), RenderTableQSortCompareFunction__FPCvPCv);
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
void QuickSortWithinTextureAndBlendMode__20CRenderParticleTableFRC7vector3(CRenderParticleTable* self, const vector3& view) {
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
                vector3 away = view - entry->particle->GetPosition();
                place->distance = away.LengthSquared();
                ++place;
            }
            if (entry) {
                entry = entry->next;
                if (entry)
                    mode = entry->flags & 7;
            }
            self->sortEnd = place;
            x_qsort__FPCviiPFPCvPCv_i(self->sortArray, self->SortedCount(), sizeof(SortEntry), RenderTableQSortCompareFunction__FPCvPCv);
            RenderEntry* sorted = self->sortArray->entry;
            if (previous)
                previous->next = sorted;
            else
                item->head = sorted;
            for (place = self->sortArray + 1; place < self->sortEnd; ++place) {
                RenderEntry* next = place->entry;
                sorted->next = next;
                sorted = next;
            }
            sorted->next = 0;
            previous = sorted;
        }
    }
}

int Render3DLoad__20CRenderParticleTableFR15CRenderParticleRP9CGeometry(CRenderParticleTable* self, RenderEntry& entry, Geometry*& geometry);
void Render3DDisplay__20CRenderParticleTableFR15CRenderParticleP9CGeometry(CRenderParticleTable* self, RenderEntry& entry, Geometry* geometry);

// Short accessors of the original classes (INFERRED names). The number of instructions in the loop of Render3DParticles, before the
// optimizer removes the copies of these calls, decides how the compiler schedules it.
inline RenderEntry& EntryOf(CRenderParticleTable* table, int index) { return table->entries[index]; }
inline CParticle* ParticleOf(RenderEntry& entry) { return entry.particle; }
inline CPartDef* DefinitionOf(CParticle* particle) { return particle->definition; }
inline Geometry* GeometryOf(CPartDef* definition) { return definition->geometry; }
inline void SetGeometry(CPartDef* definition, Geometry* geometry) { definition->geometry = geometry; }

// Render3DParticles
void Render3DParticles__20CRenderParticleTableFv(CRenderParticleTable* self) {
    ListIterator it;
    it = begin__Q25x_std30list_i_Q25x_std12allocator_i__Fv(&self->models);
    for (; it != end__Q25x_std30list_i_Q25x_std12allocator_i__Fv(&self->models); ++it) {
        RenderEntry& entry = EntryOf(self, *it);
        Geometry* geometry = GeometryOf(DefinitionOf(ParticleOf(entry)));
        if (!geometry) {
            Render3DLoad__20CRenderParticleTableFR15CRenderParticleRP9CGeometry(self, entry, geometry);
            if (geometry)
                SetGeometry(DefinitionOf(ParticleOf(entry)), geometry);
        }
        if (geometry)
            Render3DDisplay__20CRenderParticleTableFR15CRenderParticleP9CGeometry(self, entry, geometry);
    }
}

// Render3DLoad
int Render3DLoad__20CRenderParticleTableFR15CRenderParticleRP9CGeometry(CRenderParticleTable* self, RenderEntry& entry, Geometry*& geometry) {
    void* geometries = &self->system->loader->geometries;
    StringHash key;
    __as__11CStringHashFPCc(&key, entry.particle->definition->geometryName);
    GeometryIterator it = find__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__FRC11CStringHash(geometries, key);
    if (end__Q213x_std_private237x_tree_11CStringHash_Q25x_std32pair_C11CStringHash_P9CGeometry__Q35x_std93map_11CStringHash_P9CGeometry_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__5x_Kfn_Q25x_std19less_11CStringHash__Q25x_std22allocator_P9CGeometry__Fv(geometries) != it) {
        geometry = it.position->geometry;
        return 1;
    }
    geometry = 0;
    return 0;
}

// Render3DDisplay
void Render3DDisplay__20CRenderParticleTableFR15CRenderParticleP9CGeometry(CRenderParticleTable*, RenderEntry& entry, Geometry* geometry) {
    unsigned int flags = _g_Game->renderFlags;
    float globalAlpha = _g_Game->alpha;
    float alpha = entry.rgba[3] == 255 ? 1.0f : static_cast<float>(entry.rgba[3]) * (1.0f / 255.0f);
    bool tinted = entry.rgba[0] != 255 || entry.rgba[1] != 255 || entry.rgba[2] != 255;
    SetGlobalRenderFlags__5CGameFUi(_g_Game, 0x3000);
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
    SetGlobalRenderFlags__5CGameFUi(_g_Game, flags);
    if (alpha != 1.0f) {
        _g_Game->alpha = globalAlpha;
        ENG_SetGlobalAlpha__Ff(globalAlpha);
    }
    if (tinted)
        _g_Game->color = color;
}

// String of the inline functions that wait for a resource.
extern const char lbl_80265AB4[] = "Blocking on an async load for CRC=%x.\n";

CRenderParticleTable* RenderParticleTable_ctor(CRenderParticleTable* self) {
    __ct__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__FRCQ25x_std28allocator_15CRenderParticle_(&self->entries, x_std::allocator());
    __ct__Q25x_std30list_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_(&self->models, x_std::allocator());
    __ct__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FRCQ25x_std51allocator_Q220CRenderParticleTable14IndexTableType_(&self->index, x_std::allocator());
    self->system = 0;
    self->sortArray = 0;
    self->scale = -1.0f;
    self->firstIndex = 1000000;
    self->lastIndex = -1;
    return self;
}

void __dt__20CRenderParticleTableFv(CRenderParticleTable* self, int flags) {
    FreeSortArray__20CRenderParticleTableFv(self);
    __dt__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__Fv(&self->index, 2);
    __dt__Q25x_std30list_i_Q25x_std12allocator_i__Fv(&self->models, 2);
    __dt__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__Fv(&self->entries, 2);
    if (flags & 1)
        __builtin_delete(self);
}

// Initialise
void Initialise__20CRenderParticleTableFP15CParticleSystemi(CRenderParticleTable* self, CParticleSystem* system, int count) {
    Clear__20CRenderParticleTableFv(self);
    RenderEntry blank;
    resize__Q25x_std64vector_15CRenderParticle_Q25x_std28allocator_15CRenderParticle__FUi15CRenderParticle(&self->entries, count, blank);
    reserve__Q25x_std110vector_Q220CRenderParticleTable14IndexTableType_Q25x_std51allocator_Q220CRenderParticleTable14IndexTableType__FUi(&self->index, 128);
    FreeSortArray__20CRenderParticleTableFv(self);
    CreateSortArray__20CRenderParticleTableFi(self, count);
    self->system = system;
    self->scale = -1.0f;
}

// FreeSortArray
void FreeSortArray__20CRenderParticleTableFv(CRenderParticleTable* self) {
    if (self->sortArray)
        x_free__FPv(self->sortArray);
    self->sortArray = 0;
    self->sortEnd = 0;
}

// CreateSortArray
void CreateSortArray__20CRenderParticleTableFi(CRenderParticleTable* self, int count) {
    int size = count * sizeof(SortEntry);
    SortEntry* items = static_cast<SortEntry*>(x_fn_malloc__FiPCci(size, lbl_80265A98, 0));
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
void SortParticleRenderTable__20CRenderParticleTableFRC7vector3i(CRenderParticleTable* self, const vector3& view, int method) {
    if (!self->sortArray || self->firstIndex > self->lastIndex)
        return;
    switch (method) {
    case 0:
        HashSort(self, view);
        break;
    case 1:
        QuickSort__20CRenderParticleTableFRC7vector3(self, view);
        break;
    case 2:
        QuickSortWithinTexture__20CRenderParticleTableFRC7vector3(self, view);
        break;
    case 3:
        QuickSortWithinTextureAndBlendMode__20CRenderParticleTableFRC7vector3(self, view);
        break;
    }
}

int RenderTableQSortCompareFunction__FPCvPCv(const void* left, const void* right) {
    float a = static_cast<const SortEntry*>(left)->distance;
    float b = static_cast<const SortEntry*>(right)->distance;
    if (a < b)
        return 1;
    if (a > b)
        return -1;
    return 0;
}

// Constants that no function here reads: they belong to a function that the original linker removed. The second turns a signed integer into a float.
extern const float lbl_80265AE4 = 0.0f;
extern const double lbl_80265AE8 = 4503601774854144.0;
}
