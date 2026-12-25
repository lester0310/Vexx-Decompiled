// Vexx (GJXP51) - material_list
// Address: 0x801275B8 - 0x80127848, 5 functions.

extern "C" {
void reserve__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FUi(void*, void*);
void reserve__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FUi(void*, void*);
extern void* __nw__FUi(unsigned int);
extern void __builtin_delete(void*);
extern const char lbl_8026F0F8[];
extern float lbl_8026F100;
extern int find__Q25x_std7stringsCFPCci(void*, const char*, int);
extern void push_back__Q25x_std7stringsFPQ25x_std6string(void*, void*);
extern void push_back__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FRCQ213CMaterialList15CImplementation(void*, void*);

struct MaterialSlot {
    float value;
    int id;
    int unused;
    int next;
};

struct MaterialSlots {
    int pad;
    MaterialSlot* first;
    MaterialSlot* last;
    MaterialSlot* limit;

    int Count() const { return last - first; }
    MaterialSlot& operator[](int i) { return first[i]; }
};

struct MaterialNameTable {
    char names[16];
    MaterialSlots slots;
};
extern void* construct_string(void*, const char*) __asm__("__ct__Q25x_std6stringFPCc");

// 0x801275B8 (284 bytes): AddMaterial__13CMaterialListFPCci — CMaterialList::Add: default empty
// name to lbl_8026F0F8, link duplicate chain via +12, push name and entry,
// return new index.
int AddMaterial__13CMaterialListFPCci(void* self, const char* name, int arg3) {
    MaterialNameTable* table = (MaterialNameTable*)self;
    const char* str;
    if (name != 0 && name[0] != 0) {
        str = name;
    } else {
        str = lbl_8026F0F8;
    }
    MaterialSlot entry;
    entry.value = lbl_8026F100;
    entry.id = arg3;
    entry.unused = 0;
    entry.next = -1;
    int idx = find__Q25x_std7stringsCFPCci(self, str, 0);
    if (idx != -1) {
        while (table->slots[idx].next != -1) {
            idx = table->slots[idx].next;
        }
        table->slots[idx].next = table->slots.Count();
    }
    push_back__Q25x_std7stringsFPQ25x_std6string(self, construct_string(__nw__FUi(4), str));
    push_back__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FRCQ213CMaterialList15CImplementation(&table->slots, &entry);
    return table->slots.Count() - 1;
}
extern void __ct__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCQ25x_std27allocator_PQ25x_std6string_(void*, void*);
extern void __ct__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FRCQ25x_std45allocator_Q213CMaterialList15CImplementation_(void*, void*);

// 0x801276D4 (64 bytes): CMaterialList::__ct — same two-call shape as
// CActorInstanceValues::__ct (__ct__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCQ25x_std27allocator_PQ25x_std6string_ at +0, __ct__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FRCQ25x_std45allocator_Q213CMaterialList15CImplementation_ at +0x10,
// stack allocator refs at r1+8/r1+9); returns this.
void* safe_material_list_ctor(void* self) {
    char a;
    char b;
    __ct__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCQ25x_std27allocator_PQ25x_std6string_(self, &a);
    __ct__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FRCQ25x_std45allocator_Q213CMaterialList15CImplementation_((char*)self + 0x10, &b);
    return self;
}
 extern void __dt__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__Fv(void*, int);
 extern void __dt__Q25x_std7stringsFv(void*, int);

// 0x80127714 (84 bytes): __dt__13CMaterialListFv — tear down sub-objects, delete if flag&1.
void __dt__13CMaterialListFv(void* self, int flag) {
    __dt__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__Fv((char*)self + 16, 2);
    __dt__Q25x_std7stringsFv(self, 2);
    if (flag & 1) {
        __builtin_delete(self);
    }
}

// 0x80127768 (60 bytes): fn_80127768 — two-call wrapper: reserve__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FUi(this,
// arg2) then reserve__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FUi(this+0x10, arg2). Same stmw r29-r31 shape as
// Reserve__20CActorInstanceValuesFii.
void fn_80127768(void* self, void* arg2) {
    reserve__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FUi(self, arg2);
    reserve__Q25x_std98vector_Q213CMaterialList15CImplementation_Q25x_std45allocator_Q213CMaterialList15CImplementation__FUi((char*)self + 0x10, arg2);
}
extern void* _g_pMaterialManager;
extern void safe_delete_material(void*, void*);
extern void clear__Q25x_std7stringsFv(void*);
extern void fn_80248EF4(void*);

struct MaterialEntries {
    int pad;
    char* first;
    char* last;

    int Count() const { return (last - first) >> 4; }
    char* Begin() const { return first; }
};

// 0x801277A4 (164 bytes): DeleteAllMaterials__13CMaterialListFv — delete all materials in vector at +16
// if _g_pMaterialManager != 0, then clear strings and vector.
void DeleteAllMaterials__13CMaterialListFv(void* self) {
    if (_g_pMaterialManager != 0) {
        unsigned int i;
        for (i = 0; i < (unsigned int)((MaterialEntries*)((char*)self + 16))->Count(); i++) {
            char* entry = ((MaterialEntries*)((char*)self + 16))->Begin() + i * 16;
            safe_delete_material(_g_pMaterialManager, *(void**)(entry + 4));
        }
    }
    clear__Q25x_std7stringsFv(self);
    fn_80248EF4((char*)self + 16);
}
}
