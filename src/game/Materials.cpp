// Vexx (GJXP51) - CMaterialChanges and CMaterialList: the materials of a mesh
// Range: 0x8012757C - 0x80127848 (716 bytes, 6 functions). INFERRED: the file name, from the classes.
// Built with -mps-float. Owns .rodata 0x8026F080-0x8026F108, so the constants must stay literals.

struct MaterialChange {
    int m_material;
    int m_value;  // INFERRED
};
struct CMaterialChanges {
    int m_allocator;
    MaterialChange* m_first;
    MaterialChange* m_last;
};

// The names of a mesh: an x_std::strings
struct Names {
    int words[4];
};
// One material of a mesh. Materials with the same name make a chain.
struct MaterialSlot {
    float value;
    int id;
    int unused;
    int next;  // -1: the last one of the name
};
struct MaterialSlots {
    int m_allocator;
    MaterialSlot* m_first;
    MaterialSlot* m_last;
    MaterialSlot* m_limit;

    int Count() const { return m_last - m_first; }
    MaterialSlot& operator[](int i) { return m_first[i]; }
};
struct CMaterialList {
    Names m_names;
    MaterialSlots m_slots;  // 16
};
struct VectorAllocator {};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026F080[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026F0AC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026F0C8[] = "Filename not saved in release builds.";
extern const char lbl_8026F0F0[] = "noname";  // INFERRED: a named constant; the function has its own copy of the text

extern void* _g_pMaterialManager;
void* __nw__FUi(unsigned int);
void __builtin_delete(void*);
void* construct_string(void*, const char*) __asm__("__ct__Q25x_std6stringFPCc");
void safe_delete_material(void* manager, int material);
int find__Q25x_std7stringsCFPCci(const Names*, const char* name, int from);
void push_back__Q25x_std7stringsFPQ25x_std6string(Names*, void* name);
void clear__Q25x_std7stringsFv(Names*);
void __dt__Q25x_std7stringsFv(Names*, int);
void __ct__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCQ25x_std27allocator_PQ25x_std6string_(Names*, const VectorAllocator&);
void reserve__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FUi(Names*, unsigned int count);
void __ct__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FRCQ25x_std45allocator_Q213CMaterialList15CImplementation_(MaterialSlots*, const VectorAllocator&);
void __dt__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__Fv(MaterialSlots*, int);
void reserve__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FUi(MaterialSlots*, unsigned int count);
void push_back__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FRCQ213CMaterialList15CImplementation(MaterialSlots*, const MaterialSlot&);
void clear__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__Fv(MaterialSlots*);  // clear

// 0x8012757C (60 bytes): the change of a material, or 0
MaterialChange* Find__16CMaterialChangesFi(CMaterialChanges* self, int material) {
    MaterialChange* change = self->m_first;
    MaterialChange* found = 0;
    if (change != self->m_last) {
        do {
            if (change->m_material == material)
                found = change;
            ++change;
            if (found)
                break;
        } while (change != self->m_last);
    }
    return found;
}

// 0x801275B8 (284 bytes): adds a material and returns its number in the mesh.
int AddMaterial__13CMaterialListFPCci(CMaterialList* self, const char* name, int id) {
    const char* text;
    if (name != 0 && name[0] != 0)
        text = name;
    else
        text = "noname";
    MaterialSlot slot;
    slot.value = 1.0f;
    slot.id = id;
    slot.unused = 0;
    slot.next = -1;
    int i = find__Q25x_std7stringsCFPCci(&self->m_names, text, 0);
    if (i != -1) {
        while (self->m_slots[i].next != -1)
            i = self->m_slots[i].next;
        self->m_slots[i].next = self->m_slots.Count();
    }
    push_back__Q25x_std7stringsFPQ25x_std6string(&self->m_names, construct_string(__nw__FUi(4), text));
    push_back__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FRCQ213CMaterialList15CImplementation(&self->m_slots, slot);
    return self->m_slots.Count() - 1;
}

// 0x801276D4 (64 bytes)
CMaterialList* safe_material_list_ctor(CMaterialList* self) {
    VectorAllocator forNames;
    VectorAllocator forSlots;
    __ct__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCQ25x_std27allocator_PQ25x_std6string_(&self->m_names, forNames);
    __ct__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FRCQ25x_std45allocator_Q213CMaterialList15CImplementation_(&self->m_slots, forSlots);
    return self;
}

// 0x80127714 (84 bytes)
void __dt__13CMaterialListFv(CMaterialList* self, int mode) {
    __dt__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__Fv(&self->m_slots, 2);
    __dt__Q25x_std7stringsFv(&self->m_names, 2);
    if (mode & 1)
        __builtin_delete(self);
}

// 0x80127768 (60 bytes): makes room for a number of materials.
void Reserve__13CMaterialListFi(CMaterialList* self, unsigned int count) {
    reserve__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FUi(&self->m_names, count);
    reserve__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FUi(&self->m_slots, count);
}

// 0x801277A4 (164 bytes)
void DeleteAllMaterials__13CMaterialListFv(CMaterialList* self) {
    if (_g_pMaterialManager != 0) {
        for (unsigned int i = 0; i < (unsigned int)self->m_slots.Count(); i++)
            safe_delete_material(_g_pMaterialManager, self->m_slots[i].id);
    }
    clear__Q25x_std7stringsFv(&self->m_names);
    clear__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__Fv(&self->m_slots);
}

// A constant that only a function removed by the linker used. INFERRED: its type.
extern const float lbl_8026F104 = 0.0f;
}
