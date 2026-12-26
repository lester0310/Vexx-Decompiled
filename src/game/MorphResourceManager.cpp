// CMorphResourceManager (0x800ABAD4-0x800ABF2C): loads morph files. The sister of animation_resource_manager.cpp.
// Method names follow that class in the PS2 release; field names are guesses.
#include "game/swoosh_tail_types.hpp"

struct VAGMEM;
void GCNFreeSPUMemory(VAGMEM*);

extern "C" {
void fn_8023BEDC(int* part);
void fn_8023BEE8(int* part);
}
struct MorphPart {
    int value;
    MorphPart() { fn_8023BEDC(&value); }
};
struct MorphPart2 {
    int value;
    MorphPart2() { fn_8023BEE8(&value); }
};

inline void* operator new(unsigned int, void* place) { return place; }

class CMorph {
public:
    short field0;
    short field2;
    float field4;
    int field8;
    int field12;
    int field16;
    int field20;
    int field24;
    MorphPart field28;
    MorphPart2 field32;
    float field36;
    short field40;
    short field42;
    int field44;
    int field48;

    CMorph()
        : field0(0), field2(0), field4(0.0f), field8(0), field12(0), field16(0), field20(0), field24(0), field36(0.0f), field40(0), field42(0),
          field44(0), field48(0) {}
    virtual ~CMorph();  // 52: table of virtual functions
    void Load(Iff* file) __asm__("Load__Q25Morph12CMorphStreamFR3Iff");
};

extern "C" {
void* __nw__FUi(unsigned int);
void* fn_80143708(int, int, const char*, int);
void __ct__40TResourceManager_Q25Morph12CMorphStream_FR14CMemoryManagerUiPFPCvUiPv_v(void*, CMemoryManager*, int, void (*)(const char*, int, int));
void __dt__40TResourceManager_Q25Morph12CMorphStream_Fv(void*, int);
extern CMemoryManager* gResourceMemoryHeap;
extern char __vt__Q221CMorphResourceManager17CMorphPAKFileData[];  // virtual table of CMorphPAKFileData
extern char __vt__12CPAKFileData[];  // and of its base class
extern char __vt__21CMorphResourceManager[];  // virtual table of CMorphResourceManager
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CResourceManager *gMorphResourceManager __attribute__((aligned(8))) = 0;  // the only CMorphResourceManager
void SetLoadedStatus__40TResourceManager_Q25Morph12CMorphStream_FUiUiUi(CResourceManager*, unsigned int index, void* handle, int bytes);
}
void Unused(char* const& value) __asm__("UNREF__FRCPc");
void Unused(const unsigned int& value) __asm__("ignore_arena_count__FRCUi");

// Contents of a morph PAK file.
struct CMorphPAKFileData {
    char* data;
    int words4[4];
    void* table;     // 20
    CMorph* morphs;  // 24
};
struct ManagerWords {
    int words[18];
    void* table;     // 72
};

extern "C" {
void FreeMemory__Q221CMorphResourceManager17CMorphPAKFileDataFv(CMorphPAKFileData* self);
CResourceManager* __ct__21CMorphResourceManagerFR14CMemoryManager(void* self, CMemoryManager* memory);

// AsyncCallback
void AsyncCallback__21CMorphResourceManagerFPCvUiPv(const char* data, int size, int index) {
    CMemoryManager* memory = gMorphResourceManager->memory;
    memory->BeginCount();
    void* handle = memory->Allocate(sizeof(CMorph));
    CMorph* morph = static_cast<CMorph*>(memory->LookUp(handle));
    Iff iff(0);
    morph = new (morph) CMorph;
    if (size)
        open__3IffFPCcPCv(&iff, "Morph File", data);
    else
        open__3IffFPCci(&iff, data, 1);
    morph->Load(&iff);
    close__3IffFv(&iff);
    int bytes = memory->EndCount();
    SetLoadedStatus__40TResourceManager_Q25Morph12CMorphStream_FUiUiUi(gMorphResourceManager, index, handle, bytes);
}

// Destructor of CMorphPAKFileData
// Name INFERRED (not recovered): describes what the code does.
void __dt__Q221CMorphResourceManager17CMorphPAKFileDataFv(CMorphPAKFileData* self, int flags) {
    self->table = __vt__Q221CMorphResourceManager17CMorphPAKFileData;
    FreeMemory__Q221CMorphResourceManager17CMorphPAKFileDataFv(self);
    self->table = __vt__12CPAKFileData;
    if (flags & 1)
        __builtin_delete(self);
}

// Install
void Install__21CMorphResourceManagerFv() {
    CResourceManager** slot = &gMorphResourceManager;
    *slot = __ct__21CMorphResourceManagerFR14CMemoryManager(__nw__FUi(76), gResourceMemoryHeap);
}

// Remove
void fn_800ABD10() {
    delete gMorphResourceManager;
    gMorphResourceManager = 0;
}

// Constructor
CResourceManager* __ct__21CMorphResourceManagerFR14CMemoryManager(void* storage, CMemoryManager* memory) {
    ManagerWords* self = static_cast<ManagerWords*>(storage);
    __ct__40TResourceManager_Q25Morph12CMorphStream_FR14CMemoryManagerUiPFPCvUiPv_v(self, memory, 1000, AsyncCallback__21CMorphResourceManagerFPCvUiPv);
    self->table = __vt__21CMorphResourceManager;
    return reinterpret_cast<CResourceManager*>(self);
}

// Destructor
void __dt__21CMorphResourceManagerFv(ManagerWords* self, int flags) {
    self->table = __vt__21CMorphResourceManager;
    __dt__40TResourceManager_Q25Morph12CMorphStream_Fv(self, flags);
}

// Morphs are not read from PAK files.
int LoadAndParsePAKFile__21CMorphResourceManagerFPcUiUi(void*, char* path, unsigned int argument, unsigned int hash) {
    Unused(path);
    Unused(argument);
    Unused(hash);
    return 0;
}

// AllocateMemory of CMorphPAKFileData
// Name INFERRED (not recovered): describes what the code does.
int AllocateMemory__Q221CMorphResourceManager17CMorphPAKFileDataFUi(CMorphPAKFileData* self, int size) {
    if (self->data == 0)
        self->data = static_cast<char*>(fn_80143708((size + 31) & ~31, 0, "", 0));
    return self->data != 0;
}

// FreeMemory of CMorphPAKFileData
// Name INFERRED (not recovered): describes what the code does.
void FreeMemory__Q221CMorphResourceManager17CMorphPAKFileDataFv(CMorphPAKFileData* self) {
    if (self->data) {
        GCNFreeSPUMemory(reinterpret_cast<VAGMEM*>(self->data));
        self->data = 0;
    }
    if (self->morphs) {
        delete[] self->morphs;
        self->morphs = 0;
    }
}
}

// No code of the game reads these
extern "C" {
extern const char lbl_80266678[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_802666A0[] = "rb";
extern const float lbl_802666A4 = 0.0f;
}
