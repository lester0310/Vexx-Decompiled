// Vexx (GJXP51) - geometry_resource_manager
// Range: 0x800AA664 - 0x800AADB0. CGeometryResourceManager.
#pragma implementation "geometry_resource_manager.hpp"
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
struct ArgsAllocator {
    ArgsAllocator() {}
};
struct ArgsList {
    int words[5];
    ArgsList(const ArgsAllocator& allocator = ArgsAllocator()) __asm__("__ct__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FRCQ25x_std49allocator_Q224CGeometryResourceManager9CArgsLink_");
    ~ArgsList();
    void clear() __asm__("clear__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv");
};
// INFERRED: the purpose. The PS2 build calls the items CMemoryKeyLink; nothing adds one here.
struct KeyList {
    int words[5];
    KeyList(const ArgsAllocator& allocator = ArgsAllocator()) __asm__("__ct__Q25x_std116list_Q224CGeometryResourceManager14CMemoryKeyLink_Q25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink__FRCQ25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink_");
    ~KeyList();
    void clear() __asm__("clear__Q25x_std116list_Q224CGeometryResourceManager14CMemoryKeyLink_Q25x_std55allocator_Q224CGeometryResourceManager14CMemoryKeyLink__Fv");
};
struct ArgsIterator {
    ArgsNode* node;
    bool operator==(const ArgsIterator& other) const { return node == other.node; }
};
struct ArgsIndex {
    unsigned int value;
    ArgsIndex(unsigned int value_) : value(value_) {}
};

#include "game/geometry_resource_manager.hpp"
template class TResourceManager<CMeshResource>;  // for its class table

extern "C" {
char* DataFileName__5CGameCFPCc(Game*, const char*);
ResourceEntry* GetResourceEntry__38TResourceManagerCFUi(const CGeometryResourceManager*, unsigned int index);
void* LoadResource__11CMeshLoaderFP3IffiScPUi(Iff*, int, signed char, int*);
CMeshResource* __ct__18CGeometryResourcesFv(void*);
void SetReadyCallback__13CMeshResourceFPFUiUiUi_vUiUiUi(CMesh*, void (*)(unsigned int, void*, int), unsigned int, void*, int);
HandleB ReserveResource__38TResourceManager_18CGeometryResources_FPCc(CGeometryResourceManager*, const char*);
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
}

extern "C" {
int _FindArgs__24CGeometryResourceManagerFUiRQ224CGeometryResourceManager9CArgsLink(CGeometryResourceManager* self, unsigned int index, CArgsLink& args);
CArgsLink* __ct__Q224CGeometryResourceManager9CArgsLinkFUiiSc(CArgsLink* self, unsigned int index, int argument, signed char flag);
CArgsLink* __ct__Q224CGeometryResourceManager9CArgsLinkFv(CArgsLink* self);
CMesh* LoadMesh__24CGeometryResourceManagerFP3IffiSc(Iff* iff, int argument, signed char flag);
void MeshIsLoaded__24CGeometryResourceManagerFUiPvi(unsigned int index, void* handle, int bytes);
}

// 0x800AA664 (604 bytes): AsyncCallback__24CGeometryResourceManagerFPCvUiPv
void CGeometryResourceManager::AsyncCallback(const void* data, unsigned int size, void* index) {
    CMemoryManager* memory = gGeometryResourceManager->m_memory;
    memory->BeginCount();
    void* handle = memory->Allocate(sizeof(CMeshResource));
    void* storage = memory->LookUp(handle);
    Iff iff(0);
    CMeshResource* resource = __ct__18CGeometryResourcesFv(storage);
    if (size)
        open__3IffFPCcPCv(&iff, "NewGeometry", data);
    else
        open__3IffFPCci(&iff, static_cast<const char*>(data), 1);
    if (seekForm__3IffFPCci(&iff, "FILE", 0)) {
        if (seekForm__3IffFPCci(&iff, "MESH", 0)) {
            CArgsLink args;
            __ct__Q224CGeometryResourceManager9CArgsLinkFv(&args);
            _FindArgs__24CGeometryResourceManagerFUiRQ224CGeometryResourceManager9CArgsLink(gGeometryResourceManager, reinterpret_cast<unsigned int>(index), args);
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
        gGeometryResourceManager->SetLoadedStatus(reinterpret_cast<unsigned int>(index), reinterpret_cast<unsigned int>(handle), bytes);
    else
        SetReadyCallback__13CMeshResourceFPFUiUiUi_vUiUiUi(resource->mesh, MeshIsLoaded__24CGeometryResourceManagerFUiPvi, reinterpret_cast<unsigned int>(index), handle, bytes);
}

// 0x800AA8C0 (88 bytes)
void CGeometryResourceManager::Install() {
    gGeometryResourceManager = new CGeometryResourceManager(*gResourceMemoryHeap);
    m_MemoryManager__11CMeshLoader = gGeometryResourceManager->m_memory;
    gGeometryResourceManager->m_release = RegisterGeometryResource__21CResourceCacheManagerFUi;
}

// 0x800AA918 (88 bytes)
void CGeometryResourceManager::Remove() {
    delete gGeometryResourceManager;
    gGeometryResourceManager = 0;
}

extern "C" {
// 0x800AA970 (60 bytes): the mesh of an entry is ready
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void MeshIsLoaded__24CGeometryResourceManagerFUiPvi(unsigned int index, void* handle, int bytes) {
    gGeometryResourceManager->SetLoadedStatus(index, reinterpret_cast<unsigned int>(handle), bytes);
}

}

// 0x800AA9AC (120 bytes)
CGeometryResourceManager::CGeometryResourceManager(CMemoryManager& memory) : TResourceManager<CMeshResource>(memory, 1000, AsyncCallback) {
    m_arguments.clear();
    m_memoryKeys.clear();
}

// 0x800AAA24 (92 bytes)
CGeometryResourceManager::~CGeometryResourceManager() {}

extern "C" {
void _PreserveArgs__24CGeometryResourceManagerFUiiSc(CGeometryResourceManager* self, unsigned int index, int argument, signed char flag);

// 0x800AAA80 (292 bytes): LoadResources__24CGeometryResourceManagerFPCciScb
HandleB LoadResources__24CGeometryResourceManagerFPCciScb(CGeometryResourceManager* self, const char* name, int argument, signed char flag, bool async) {
    HandleB handle = ReserveResource__38TResourceManager_18CGeometryResources_FPCc(self, DataFileName__5CGameCFPCc(_g_Game, name));
    unsigned int index = handle.index;
    if (GetResourceEntry__38TResourceManagerCFUi(self, index)->Is(kResourceNone)) {
        _PreserveArgs__24CGeometryResourceManagerFUiiSc(self, index, argument, flag);
        if (argument) {
            self->m_entries[index].state = kResourceUnloaded;
            CGeometryResourceManager::AsyncCallback(DataFileName__5CGameCFPCc(_g_Game, name), 0, reinterpret_cast<void*>(index));
        } else {
            Preload__38TResourceManager_18CGeometryResources_FUiPCcb(self, index, DataFileName__5CGameCFPCc(_g_Game, name), async);
        }
    }
    return handle;
}

// 0x800AABA4 (184 bytes): _PreserveArgs__24CGeometryResourceManagerFUiiSc
void _PreserveArgs__24CGeometryResourceManagerFUiiSc(CGeometryResourceManager* self, unsigned int index, int argument, signed char flag) {
    ArgsIterator found = find_if_Q35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator_10SearchArgs___5x_stdFQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iteratorQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator10SearchArgs(begin__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(&self->m_arguments), end__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(&self->m_arguments), index);
    if (found == end__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(&self->m_arguments)) {
        CArgsLink args;
        __ct__Q224CGeometryResourceManager9CArgsLinkFUiiSc(&args, index, argument, flag);
        push_back__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FRCQ224CGeometryResourceManager9CArgsLink(&self->m_arguments, args);
    }
}

// 0x800AAC5C (216 bytes): _FindArgs__24CGeometryResourceManagerFUiRQ224CGeometryResourceManager9CArgsLink
int _FindArgs__24CGeometryResourceManagerFUiRQ224CGeometryResourceManager9CArgsLink(CGeometryResourceManager* self, unsigned int index, CArgsLink& args) {
    ArgsIterator found = find_if_Q35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator_10SearchArgs___5x_stdFQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iteratorQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator10SearchArgs(begin__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(&self->m_arguments), end__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(&self->m_arguments), index);
    if (found == end__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__Fv(&self->m_arguments))
        return 0;
    args = found.node->args;
    erase__Q25x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__FQ35x_std104list_Q224CGeometryResourceManager9CArgsLink_Q25x_std49allocator_Q224CGeometryResourceManager9CArgsLink__8iterator(&self->m_arguments, found);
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
    return static_cast<CMesh*>(gGeometryResourceManager->m_memory->LookUp(handle));
}
}

// Texts of inline functions of the resource managers: a debug message, and the mode for fopen that engine_quaternion_spline_trees.cpp reads here.
extern "C" {
extern const char lbl_802663D8[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80266400 = 4.4763912e+30f;
}
