// Vexx (GJXP51) - geometry_resource_manager
// Range: 0x800AA664 - 0x800AADB0. CGeometryResourceManager.
#include "game/swoosh_tail_types.hpp"

// No code of the game reads these
extern "C" {
extern const char lbl_802662E4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80266310[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026632C[] = "Filename not saved in release builds.";
extern const char lbl_80266354[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";
}

struct Game;
class CGeometryResourceManager;
struct ListHeader;
struct CMesh;

class CCollisionOctree {
public:
    int words[33];
    CCollisionOctree();
    void Load(Iff*);
};
class CSplittingPlanes {
public:
    static CSplittingPlanes* Load(Iff*);
};

// What a geometry resource holds. Each part has its own form in the file.
struct CMeshResource {
    CMesh* mesh;
    CCollisionOctree* collision;    // 4
    CSplittingPlanes* planes;       // 8
};

// Load arguments of an entry, kept until its file has arrived.
struct CArgsLink {
    unsigned int index;
    int argument;                   // 4
    signed char flag;               // 8
};
struct ArgsNode {
    ArgsNode* next;
    ArgsNode* previous;
    CArgsLink args;                 // 8
};
struct ArgsList {
    int words[5];
};
struct ArgsIterator {
    ArgsNode* node;
    bool operator==(const ArgsIterator& other) const { return node == other.node; }
};
struct ArgsIndex {
    unsigned int value;
    ArgsIndex(unsigned int value_) : value(value_) {}
};

extern "C" {
void* __nw__FUi(unsigned int);
char* DataFileName__5CGameCFPCc(Game*, const char*);
ResourceEntry* GetResourceEntry__38TResourceManagerCFUi(const CGeometryResourceManager*, unsigned int index);
void* LoadResource__11CMeshLoaderFP3IffiScPUi(Iff*, int, signed char, int*);
CMeshResource* __ct__18CGeometryResourcesFv(void*);
void SetReadyCallback__13CMeshResourceFPFUiUiUi_vUiUiUi(CMesh*, void (*)(unsigned int, void*, int), unsigned int, void*, int);
void __ct__38TResourceManager_18CGeometryResources_FR14CMemoryManagerUiPFPCvUiPv_v(CGeometryResourceManager*, CMemoryManager*, int, void (*)(const char*, int, unsigned int));
void __dt__38TResourceManager_18CGeometryResources_Fv(CGeometryResourceManager*, int);
HandleB ReserveResource__38TResourceManager_18CGeometryResources_FPCc(CGeometryResourceManager*, const char*);
void SetLoadedStatus__38TResourceManager_18CGeometryResources_FUiUiUi(CGeometryResourceManager*, unsigned int index, void* handle, int bytes);
void __ct__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FRCQ25x_std49allocator_Q224CGeometryResourceManager9CArgsLink_(ArgsList*, const char&);
void clear__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(ArgsList*);
void __dt__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(ArgsList*, int);
void __ct__Q25x_std116list_Q224CGeometryResourceManager14CMemoryKeyLink_Q25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink__FRCQ25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink_(ArgsList*, const char&);
void clear__Q25x_std116list_Q224CGeometryResourceManager14CMemoryKeyLink_Q25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink__Fv(ArgsList*);
void __dt__Q25x_std116list_Q224CGeometryResourceManager14CMemoryKeyLink_Q25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink__Fv(ArgsList*, int);
void Preload__38TResourceManager_18CGeometryResources_FUiPCcb(CGeometryResourceManager*, unsigned int index, const char* path, int async);
ArgsIterator begin__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(ArgsList*);
ArgsIterator end__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(ArgsList*);
ArgsIterator find_if_Q35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator_10SearchArgs___5x_stdFQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iteratorQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator10SearchArgs(ArgsIterator first, ArgsIterator last, ArgsIndex index);
void push_back__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FRCQ224CGeometryResourceManager9CArgsLink(ArgsList*, const CArgsLink&);
ArgsIterator erase__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator(ArgsList*, ArgsIterator);
void RegisterGeometryResource__21CResourceCacheManagerFUi();
extern Game* _g_Game;
extern CMemoryManager* gResourceMemoryHeap;
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CGeometryResourceManager *gGeometryResourceManager __attribute__((aligned(8))) = 0;
extern CMemoryManager* m_MemoryManager__11CMeshLoader;
extern char __vt__24CGeometryResourceManager[];         // virtual table of CGeometryResourceManager
}

class CGeometryResourceManager : public CResourceManager {
public:
    ArgsList arguments;             // 76
    ArgsList pending;               // 96
    static void AsyncCallback(const char* data, int size, unsigned int index);
};

extern "C" {
int _FindArgs__24CGeometryResourceManagerFUiRQ224CGeometryResourceManager9CArgsLink(CGeometryResourceManager* self, unsigned int index, CArgsLink& args);
CArgsLink* __ct__Q224CGeometryResourceManager9CArgsLinkFUiiSc(CArgsLink* self, unsigned int index, int argument, signed char flag);
CArgsLink* __ct__Q224CGeometryResourceManager9CArgsLinkFv(CArgsLink* self);
CMesh* LoadMesh__24CGeometryResourceManagerFP3IffiSc(Iff* iff, int argument, signed char flag);
void fn_800AA970(unsigned int index, void* handle, int bytes);
}

// 0x800AA664 (604 bytes): AsyncCallback__24CGeometryResourceManagerFPCvUiPv
void CGeometryResourceManager::AsyncCallback(const char* data, int size, unsigned int index) {
    CMemoryManager* memory = gGeometryResourceManager->memory;
    memory->BeginCount();
    void* handle = memory->Allocate(sizeof(CMeshResource));
    void* storage = memory->LookUp(handle);
    Iff iff(0);
    CMeshResource* resource = __ct__18CGeometryResourcesFv(storage);
    if (size)
        open__3IffFPCcPCv(&iff, "NewGeometry", data);
    else
        open__3IffFPCci(&iff, data, 1);
    if (seekForm__3IffFPCci(&iff, "FILE", 0)) {
        if (seekForm__3IffFPCci(&iff, "MESH", 0)) {
            CArgsLink args;
            __ct__Q224CGeometryResourceManager9CArgsLinkFv(&args);
            _FindArgs__24CGeometryResourceManagerFUiRQ224CGeometryResourceManager9CArgsLink(gGeometryResourceManager, index, args);
            resource->mesh = LoadMesh__24CGeometryResourceManagerFP3IffiSc(&iff, args.argument, args.flag);
            exitForm__3IffPointer(&iff);
        }
        if (seekForm__3IffFPCci(&iff, "COLL", 0)) {
            resource->collision = new CCollisionOctree;
            resource->collision->Load(&iff);
            exitForm__3IffPointer(&iff);
        }
        if (seekForm__3IffFPCci(&iff, "SPLN", 0)) {
            resource->planes = CSplittingPlanes::Load(&iff);
            exitForm__3IffPointer(&iff);
        }
        exitForm__3IffPointer(&iff);
    }
    close__3IffFv(&iff);
    int bytes = memory->EndCount();
    if (resource->mesh == 0)
        SetLoadedStatus__38TResourceManager_18CGeometryResources_FUiUiUi(gGeometryResourceManager, index, handle, bytes);
    else
        SetReadyCallback__13CMeshResourceFPFUiUiUi_vUiUiUi(resource->mesh, fn_800AA970, index, handle, bytes);
}

struct GeometryManagerWords {
    int words[18];
    void* table;                    // 72
    ArgsList arguments;             // 76
    ArgsList pending;               // 96
};

extern "C" {
CGeometryResourceManager* __ct__24CGeometryResourceManagerFR14CMemoryManager(void* storage, CMemoryManager* memory);

// 0x800AA8C0 (88 bytes): Install__24CGeometryResourceManagerFv
void Install__24CGeometryResourceManagerFv() {
    CGeometryResourceManager** slot = &gGeometryResourceManager;
    CGeometryResourceManager* manager = __ct__24CGeometryResourceManagerFR14CMemoryManager(__nw__FUi(116), gResourceMemoryHeap);
    CMemoryManager* memory = manager->memory;
    *slot = manager;
    m_MemoryManager__11CMeshLoader = memory;
    manager->release = RegisterGeometryResource__21CResourceCacheManagerFUi;
}

// 0x800AA918 (88 bytes): Remove__24CGeometryResourceManagerFv
void fn_800AA918() {
    delete gGeometryResourceManager;
    gGeometryResourceManager = 0;
}

// 0x800AA970 (60 bytes): the mesh of an entry is ready
void fn_800AA970(unsigned int index, void* handle, int bytes) {
    SetLoadedStatus__38TResourceManager_18CGeometryResources_FUiUiUi(gGeometryResourceManager, index, handle, bytes);
}

// 0x800AA9AC (120 bytes): __ct__24CGeometryResourceManagerFR14CMemoryManager
CGeometryResourceManager* __ct__24CGeometryResourceManagerFR14CMemoryManager(void* storage, CMemoryManager* memory) {
    GeometryManagerWords* self = static_cast<GeometryManagerWords*>(storage);
    __ct__38TResourceManager_18CGeometryResources_FR14CMemoryManagerUiPFPCvUiPv_v(reinterpret_cast<CGeometryResourceManager*>(self), memory, 1000,
                CGeometryResourceManager::AsyncCallback);
    char allocator1;
    char allocator2;
    self->table = __vt__24CGeometryResourceManager;
    __ct__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FRCQ25x_std49allocator_Q224CGeometryResourceManager9CArgsLink_(&self->arguments, allocator1);
    __ct__Q25x_std116list_Q224CGeometryResourceManager14CMemoryKeyLink_Q25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink__FRCQ25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink_(&self->pending, allocator2);
    clear__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(&self->arguments);
    clear__Q25x_std116list_Q224CGeometryResourceManager14CMemoryKeyLink_Q25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink__Fv(&self->pending);
    return reinterpret_cast<CGeometryResourceManager*>(self);
}

// 0x800AAA24 (92 bytes): __dt__24CGeometryResourceManagerFv
void __dt__24CGeometryResourceManagerFv(GeometryManagerWords* self, int flags) {
    self->table = __vt__24CGeometryResourceManager;
    __dt__Q25x_std116list_Q224CGeometryResourceManager14CMemoryKeyLink_Q25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink__Fv(&self->pending, 2);
    __dt__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(&self->arguments, 2);
    __dt__38TResourceManager_18CGeometryResources_Fv(reinterpret_cast<CGeometryResourceManager*>(self), flags);
}

void _PreserveArgs__24CGeometryResourceManagerFUiiSc(CGeometryResourceManager* self, unsigned int index, int argument, signed char flag);

// 0x800AAA80 (292 bytes): LoadResources__24CGeometryResourceManagerFPCciScb
HandleB LoadResources__24CGeometryResourceManagerFPCciScb(CGeometryResourceManager* self, const char* name, int argument, signed char flag, bool async) {
    HandleB handle = ReserveResource__38TResourceManager_18CGeometryResources_FPCc(self, DataFileName__5CGameCFPCc(_g_Game, name));
    unsigned int index = handle.index;
    if (GetResourceEntry__38TResourceManagerCFUi(self, index)->Is(kResourceNone)) {
        _PreserveArgs__24CGeometryResourceManagerFUiiSc(self, index, argument, flag);
        if (argument) {
            self->entries[index].state = kResourceUnloaded;
            CGeometryResourceManager::AsyncCallback(DataFileName__5CGameCFPCc(_g_Game, name), 0, index);
        } else {
            Preload__38TResourceManager_18CGeometryResources_FUiPCcb(self, index, DataFileName__5CGameCFPCc(_g_Game, name), async);
        }
    }
    return handle;
}

// 0x800AABA4 (184 bytes): _PreserveArgs__24CGeometryResourceManagerFUiiSc
void _PreserveArgs__24CGeometryResourceManagerFUiiSc(CGeometryResourceManager* self, unsigned int index, int argument, signed char flag) {
    ArgsIterator found = find_if_Q35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator_10SearchArgs___5x_stdFQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iteratorQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator10SearchArgs(begin__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(&self->arguments), end__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(&self->arguments), index);
    if (found == end__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(&self->arguments)) {
        CArgsLink args;
        __ct__Q224CGeometryResourceManager9CArgsLinkFUiiSc(&args, index, argument, flag);
        push_back__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FRCQ224CGeometryResourceManager9CArgsLink(&self->arguments, args);
    }
}

// 0x800AAC5C (216 bytes): _FindArgs__24CGeometryResourceManagerFUiRQ224CGeometryResourceManager9CArgsLink
int _FindArgs__24CGeometryResourceManagerFUiRQ224CGeometryResourceManager9CArgsLink(CGeometryResourceManager* self, unsigned int index, CArgsLink& args) {
    ArgsIterator found = find_if_Q35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator_10SearchArgs___5x_stdFQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iteratorQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator10SearchArgs(begin__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(&self->arguments), end__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(&self->arguments), index);
    if (found == end__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(&self->arguments))
        return 0;
    args = found.node->args;
    erase__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator(&self->arguments, found);
    return 1;
}

// 0x800AAD34 (20 bytes): __ct__Q224CGeometryResourceManager9CArgsLinkFUiiSc
CArgsLink* __ct__Q224CGeometryResourceManager9CArgsLinkFUiiSc(CArgsLink* self, unsigned int index, int argument, signed char flag) {
    self->index = index;
    self->argument = argument;
    self->flag = flag;
    return self;
}

// 0x800AAD48 (20 bytes): __ct__Q224CGeometryResourceManager9CArgsLinkFv
CArgsLink* __ct__Q224CGeometryResourceManager9CArgsLinkFv(CArgsLink* self) {
    self->index = 0;
    self->flag = 0;
    return self;
}

// 0x800AAD5C (84 bytes): LoadMesh__24CGeometryResourceManagerFP3IffiSc
CMesh* LoadMesh__24CGeometryResourceManagerFP3IffiSc(Iff* iff, int argument, signed char flag) {
    int bytes = 0;
    void* handle = LoadResource__11CMeshLoaderFP3IffiScPUi(iff, argument, flag, &bytes);
    return static_cast<CMesh*>(gGeometryResourceManager->memory->LookUp(handle));
}
}

// Texts of inline functions of the resource managers: a debug message, and the mode for fopen that engine_quaternion_spline_trees.cpp reads here.
extern "C" {
extern const char lbl_802663D8[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80266400 = 4.4763912e+30f;
}
