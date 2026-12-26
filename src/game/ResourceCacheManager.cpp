// CResourceCacheManager (0x800ABF2C-0x800ACF5C): keeps resources that nobody uses in memory until the space is needed.
// INFERRED: the file name, from the class.
// Method names follow the PS2 release where it has them; field names are guesses.
#include "game/swoosh_tail_types.hpp"

// Counted reference to a resource. Retail holds one copy of the two calls per type of resource.
template <ResourceCount add, ResourceCount release> struct CachedHandle {
    unsigned int index;
    ResourceTable* table;
    CachedHandle(unsigned int index_, ResourceTable* table_) : index(index_), table(table_) { add(table, index); }
    ~CachedHandle() { release(table, index); }
};
typedef CachedHandle<AddReference__27TResourceManager_8x_bitmap_FUi, DelReference__27TResourceManager_8x_bitmap_FUi> TextureHandle;
typedef CachedHandle<AddReference__38TResourceManager_18CGeometryResources_FUi, DelReference__38TResourceManager_18CGeometryResources_FUi> MeshHandle;
typedef CachedHandle<AddReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi, DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi> AnimHandle;

struct EmptyAllocator {
    EmptyAllocator() {}
};
template <class Handle> struct HandleVector;
extern "C" {
void __ct__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FRCQ25x_std39allocator_26TResourceHandle_8x_bitmap__(HandleVector<TextureHandle>*, const EmptyAllocator&);
void __ct__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FRCQ25x_std50allocator_37TResourceHandle_18CGeometryResources__(HandleVector<MeshHandle>*, const EmptyAllocator&);
void __ct__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRCQ25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream__(HandleVector<AnimHandle>*, const EmptyAllocator&);
void __dt__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___Fv(HandleVector<TextureHandle>*, int);
void __dt__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___Fv(HandleVector<MeshHandle>*, int);
void __dt__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___Fv(HandleVector<AnimHandle>*, int);
void push_back__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FRC26TResourceHandle_8x_bitmap_(HandleVector<TextureHandle>*, const TextureHandle&);
void push_back__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FRC37TResourceHandle_18CGeometryResources_(HandleVector<MeshHandle>*, const MeshHandle&);
void push_back__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRC41TResourceHandle_Q24Anim15CSkeletonStream_(HandleVector<AnimHandle>*, const AnimHandle&);
void pop_back__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___Fv(HandleVector<TextureHandle>*);
void pop_back__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___Fv(HandleVector<MeshHandle>*);
void pop_back__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___Fv(HandleVector<AnimHandle>*);
void erase__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FP26TResourceHandle_8x_bitmap_(HandleVector<TextureHandle>*, TextureHandle*);
void erase__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FP37TResourceHandle_18CGeometryResources_(HandleVector<MeshHandle>*, MeshHandle*);
void EraseAnim(HandleVector<AnimHandle>*, AnimHandle*);
const ResourceEntry& GetTextureEntry(const ResourceTable*, unsigned int);
const ResourceEntry& GetMeshEntry(const ResourceTable*, unsigned int);
const ResourceEntry& GetAnimEntry(const ResourceTable*, unsigned int);
}
inline void Construct(HandleVector<TextureHandle>* v, const EmptyAllocator& a) { __ct__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FRCQ25x_std39allocator_26TResourceHandle_8x_bitmap__(v, a); }
inline void Construct(HandleVector<MeshHandle>* v, const EmptyAllocator& a) { __ct__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FRCQ25x_std50allocator_37TResourceHandle_18CGeometryResources__(v, a); }
inline void Construct(HandleVector<AnimHandle>* v, const EmptyAllocator& a) { __ct__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRCQ25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream__(v, a); }
inline void Destroy(HandleVector<TextureHandle>* v) { __dt__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___Fv(v, 2); }
inline void Destroy(HandleVector<MeshHandle>* v) { __dt__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___Fv(v, 2); }
inline void Destroy(HandleVector<AnimHandle>* v) { __dt__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___Fv(v, 2); }
inline void PopBack(HandleVector<TextureHandle>* v) { pop_back__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___Fv(v); }
inline void PopBack(HandleVector<MeshHandle>* v) { pop_back__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___Fv(v); }
inline void PopBack(HandleVector<AnimHandle>* v) { pop_back__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___Fv(v); }

// The part of x_std::vector that this file uses.
template <class Handle> struct HandleVector {
    int memory;
    Handle* first;
    Handle* last;
    Handle* limit;
    HandleVector(const EmptyAllocator& allocator = EmptyAllocator()) { Construct(this, allocator); }
    ~HandleVector() { Destroy(this); }
    unsigned int size() const { return last - first; }
    Handle* end() { return last; }
    Handle* begin() { return first; }
    Handle& operator[](unsigned int i) { return first[i]; }
    void clear() {
        while (!empty())
            PopBack(this);
    }
    int empty() const {
        return !(last > first);
    }
};

class CResourceCacheManager {
public:
    int enabled;
    int size;                              // 4
    HandleVector<TextureHandle> textures;  // 8
    HandleVector<MeshHandle> meshes;       // 24
    HandleVector<AnimHandle> animations;   // 40
    CResourceCacheManager() {}
};

class CPreCacheManager;
#include "game/vector3_fields.hpp"
#include "game/level.hpp"

// No code of the game reads these
extern "C" {
extern const char lbl_802666A8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802666D4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802666F0[] = "Filename not saved in release builds.";
extern const char lbl_80266718[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";
}
// The memory of the game with its counters. INFERRED
struct MainMemory {
    int words0[5];
    void* table;             // 20
    int words24[6];
    unsigned int reserved;   // 48
    int words52[2];
    unsigned int used;       // 60
};

extern "C" {
void* __nw__FUi(unsigned int);
int DoesFileExistInAPreCacheList__16CPreCacheManagerFUi(CPreCacheManager*, unsigned int hash);
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
void CleanFileName__16CTreeFileManagerFPCcPc(const char*, char*);
void __ct__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___FRCQ25x_std13allocator_Ui_(void*, const EmptyAllocator&);
void x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(void*);
int MoveOldBlocks__16CMemoryHierarchyFi(CMemoryManager*, int);
CMemoryManager* gResourceMemoryHeap;
CResourceCacheManager* _gResourceCacheManager;
// INFERRED: a buffer for texts. No code reads it
char lbl_803097FC[1028];
extern ResourceTable* _gTextureResourceManager;
extern ResourceTable* gGeometryResourceManager;  // manager of the meshes
extern ResourceTable* _gAnimResourceManager;
extern CMemoryManager* lbl_802A629C;  // the memory for textures
extern CMemoryManager* lbl_802A62A0;
extern char __vt__14CMemoryManager[];
extern char __vt__15CMainHeapMemMgr[];
extern char lbl_80309C01[];           // the debug output
}
void Unused(const CMemoryManager& value) __asm__("UNREF__FRC14CMemoryManager");
void Unused(const int& value) __asm__("UNREF__FRCPv");
void Unused(const unsigned int& value) __asm__("ignore_arena_count__FRCUi");
inline unsigned int MemoryInUse() {
    const MainMemory* memory = reinterpret_cast<const MainMemory*>(gResourceMemoryHeap);
    return memory->reserved - memory->used;
}

// Is this resource in a list of the level?
inline int IsPreCached(CLevel* level, const ResourceEntry& entry) {
    return DoesFileExistInAPreCacheList__16CPreCacheManagerFUi(level->m_preCache, entry.hash);
}

extern "C" {
// Called when the last user of a texture is gone.
void RegisterTextureResource__21CResourceCacheManagerFUi(unsigned int index) {
    if (_gResourceCacheManager->enabled) {
        TextureHandle handle(index, _gTextureResourceManager);
        for (unsigned int i = 0; i < _gResourceCacheManager->textures.size(); i++)
            if (_gResourceCacheManager->textures[i].index == index)
                return;
        push_back__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FRC26TResourceHandle_8x_bitmap_(&_gResourceCacheManager->textures, handle);
    }
}

// The same for a mesh.
void RegisterGeometryResource__21CResourceCacheManagerFUi(unsigned int index) {
    if (_gResourceCacheManager->enabled) {
        MeshHandle handle(index, gGeometryResourceManager);
        for (unsigned int i = 0; i < _gResourceCacheManager->meshes.size(); i++)
            if (_gResourceCacheManager->meshes[i].index == index)
                return;
        push_back__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FRC37TResourceHandle_18CGeometryResources_(&_gResourceCacheManager->meshes, handle);
    }
}

// The same for an animation.
void RegisterAnimationResource__21CResourceCacheManagerFUi(unsigned int index) {
    if (_gResourceCacheManager->enabled) {
        AnimHandle handle(index, _gAnimResourceManager);
        for (unsigned int i = 0; i < _gResourceCacheManager->animations.size(); i++)
            if (_gResourceCacheManager->animations[i].index == index)
                return;
        push_back__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRC41TResourceHandle_Q24Anim15CSkeletonStream_(&_gResourceCacheManager->animations, handle);
    }
}

void FlushAnyResourcesNotInThePreCacheLists__21CResourceCacheManagerFP6CLevel(CResourceCacheManager* self, CLevel* level) {
    int flushed = 0;
    unsigned int i;
    int total = _gResourceCacheManager->animations.size() + _gResourceCacheManager->meshes.size() + _gResourceCacheManager->textures.size();
    for (i = 0; i < _gResourceCacheManager->animations.size(); i++) {
        ResourceEntry entry = GetAnimEntry(_gAnimResourceManager, self->animations[i].index);
        if (!IsPreCached(level, entry)) {
            EraseAnim(&self->animations, self->animations.begin() + i);
            flushed++;
            i--;
        }
    }
    for (i = 0; i < _gResourceCacheManager->meshes.size(); i++) {
        ResourceEntry entry = GetMeshEntry(gGeometryResourceManager, self->meshes[i].index);
        if (!IsPreCached(level, entry)) {
            erase__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FP37TResourceHandle_18CGeometryResources_(&self->meshes, self->meshes.begin() + i);
            flushed++;
            i--;
        }
    }
    for (i = 0; i < _gResourceCacheManager->textures.size(); i++) {
        ResourceEntry entry = GetTextureEntry(_gTextureResourceManager, self->textures[i].index);
        if (!IsPreCached(level, entry)) {
            erase__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FP26TResourceHandle_8x_bitmap_(&self->textures, self->textures.begin() + i);
            flushed++;
            i--;
        }
    }
    Print__7CDebugIFiPCce(lbl_80309C01, 0, "Total Resources Before Flush = %d\n", total);
    Print__7CDebugIFiPCce(lbl_80309C01, 0, "Flushed resources = %d\n", flushed);
}

void ReleaseAllResources__21CResourceCacheManagerFv(CResourceCacheManager* self);
void FreeSomeResourcesCallback__21CResourceCacheManagerFR14CMemoryManagerPvUi(const CMemoryManager& memory, int line, unsigned int size);
int FreeFirstBigEnoughResource__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used);
int FreeFirstBigEnoughTextureResource__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used);
int FreeFirstBigEnoughGeometryResource__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used);
int FreeFirstBigEnoughAnimationResource__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used);
int FreeUnreferencedResourcesUntilDone__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used);
int FreeUnreferencedTextureResourcesUntilDone__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used);
int FreeUnreferencedGeometryResourcesUntilDone__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used);
int FreeUnreferencedAnimationResourcesUntilDone__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used);
}

struct CacheMemoryBase {
    int words0[5];
    void* table;  // 20
    CacheMemoryBase() {
        table = __vt__14CMemoryManager;
        __ct__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___FRCQ25x_std13allocator_Ui_(this, EmptyAllocator());
        x_clear__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(this);
    }
};
struct CacheMemory : CacheMemoryBase {
    void (*release)(const CMemoryManager&, int, unsigned int);  // 24
    int word28;
    CacheMemory(void (*release_)(const CMemoryManager&, int, unsigned int), int word28_ = 0) {
        table = __vt__15CMainHeapMemMgr;
        release = release_;
        word28 = word28_;
    }
};

extern "C" {
// Install
void Install__21CResourceCacheManagerFii(int enabled, int size) {
    _gResourceCacheManager = new CResourceCacheManager;
    _gResourceCacheManager->enabled = enabled;
    _gResourceCacheManager->size = size;
    gResourceMemoryHeap = reinterpret_cast<CMemoryManager*>(new CacheMemory(FreeSomeResourcesCallback__21CResourceCacheManagerFR14CMemoryManagerPvUi));
}

// Remove
void Remove__21CResourceCacheManagerFv() {
    ReleaseAllResources__21CResourceCacheManagerFv(_gResourceCacheManager);
    delete _gResourceCacheManager;
    delete gResourceMemoryHeap;
}

// Forgets all resources.
void ReleaseAllResources__21CResourceCacheManagerFv(CResourceCacheManager* self) {
    while (self->textures.end() > self->textures.begin())
        PopBack(&self->textures);
    while (self->meshes.end() > self->meshes.begin())
        PopBack(&self->meshes);
    while (self->animations.end() > self->animations.begin())
        PopBack(&self->animations);
}

// Drops textures until enough bytes are free.
inline unsigned int FreeTextures(unsigned int size) {
    unsigned int freed = 0;
    do {
        int bytes = MoveOldBlocks__16CMemoryHierarchyFi(lbl_802A629C, 0);
        freed += bytes;
        if (bytes == 0)
            break;
    } while (freed < size);
    return freed;
}

// The memory manager calls this when it has no room for a block.
void FreeSomeResourcesCallback__21CResourceCacheManagerFR14CMemoryManagerPvUi(const CMemoryManager& memory, int line, unsigned int size) {
    Unused(memory);
    Unused(line);
    Unused(size);
    unsigned int used = MemoryInUse();
    unsigned int freed = FreeTextures(size);
    if (freed < size)
        if (!FreeFirstBigEnoughResource__21CResourceCacheManagerFUiUi(_gResourceCacheManager, size, used))
            FreeUnreferencedResourcesUntilDone__21CResourceCacheManagerFUiUi(_gResourceCacheManager, size, used);
}

// Drops one resource that is large enough.
int FreeFirstBigEnoughResource__21CResourceCacheManagerFUiUi(CResourceCacheManager*, unsigned int size, unsigned int used) {
    if (FreeFirstBigEnoughTextureResource__21CResourceCacheManagerFUiUi(_gResourceCacheManager, size, used))
        return 1;
    else if (FreeFirstBigEnoughGeometryResource__21CResourceCacheManagerFUiUi(_gResourceCacheManager, size, used))
        return 1;
    else if (FreeFirstBigEnoughAnimationResource__21CResourceCacheManagerFUiUi(_gResourceCacheManager, size, used))
        return 1;
    else
        return 0;
}

int FreeFirstBigEnoughTextureResource__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used) {
    for (unsigned int i = 0; i < self->textures.size(); i++) {
        TextureHandle& handle = self->textures[i];
        if (_gTextureResourceManager->At(handle.index).references == 1)
            if (GetTextureEntry(handle.table, handle.index).word8 + used > size) {
                erase__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FP26TResourceHandle_8x_bitmap_(&self->textures, self->textures.begin() + i);
                return 1;
            }
    }
    return 0;
}

int FreeFirstBigEnoughGeometryResource__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used) {
    for (unsigned int i = 0; i < self->meshes.size(); i++) {
        MeshHandle& handle = self->meshes[i];
        if (gGeometryResourceManager->At(handle.index).references == 1)
            if (GetMeshEntry(handle.table, handle.index).word8 + used > size) {
                erase__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FP37TResourceHandle_18CGeometryResources_(&self->meshes, self->meshes.begin() + i);
                return 1;
            }
    }
    return 0;
}

int FreeFirstBigEnoughAnimationResource__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used) {
    for (unsigned int i = 0; i < self->animations.size(); i++) {
        AnimHandle& handle = self->animations[i];
        if (_gAnimResourceManager->At(handle.index).references == 1)
            if (GetAnimEntry(handle.table, handle.index).word8 + used > size) {
                EraseAnim(&self->animations, self->animations.begin() + i);
                return 1;
            }
    }
    return 0;
}

// Drops resources until there is room.
int FreeUnreferencedResourcesUntilDone__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used) {
    if (FreeUnreferencedTextureResourcesUntilDone__21CResourceCacheManagerFUiUi(self, size, used))
        return 1;
    if (FreeUnreferencedGeometryResourcesUntilDone__21CResourceCacheManagerFUiUi(self, size, used))
        return 1;
    if (FreeUnreferencedAnimationResourcesUntilDone__21CResourceCacheManagerFUiUi(self, size, used))
        return 1;
    return 0;
}

int FreeUnreferencedTextureResourcesUntilDone__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used) {
    for (unsigned int i = 0; i < self->textures.size(); i++) {
        if (_gTextureResourceManager->At(self->textures[i].index).references == 1) {
            erase__Q25x_std86vector_26TResourceHandle_8x_bitmap__Q25x_std39allocator_26TResourceHandle_8x_bitmap___FP26TResourceHandle_8x_bitmap_(&self->textures, self->textures.begin() + i);
            i--;
            if (MemoryInUse() - used > size)
                return 1;
        }
    }
    return 0;
}

int FreeUnreferencedGeometryResourcesUntilDone__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used) {
    for (unsigned int i = 0; i < self->meshes.size(); i++) {
        if (gGeometryResourceManager->At(_gResourceCacheManager->meshes[i].index).references == 1) {
            erase__Q25x_std108vector_37TResourceHandle_18CGeometryResources__Q25x_std50allocator_37TResourceHandle_18CGeometryResources___FP37TResourceHandle_18CGeometryResources_(&self->meshes, self->meshes.begin() + i);
            i--;
            if (MemoryInUse() - used > size)
                return 1;
        }
    }
    return 0;
}

int FreeUnreferencedAnimationResourcesUntilDone__21CResourceCacheManagerFUiUi(CResourceCacheManager* self, unsigned int size, unsigned int used) {
    for (unsigned int i = 0; i < _gResourceCacheManager->animations.size(); i++) {
        if (_gAnimResourceManager->At(self->animations[i].index).references == 1) {
            EraseAnim(&self->animations, self->animations.begin() + i);
            i--;
            if (MemoryInUse() - used > size)
                return 1;
        }
    }
    return 0;
}

void ResourceSystem_CleanFileName__FPCcPc(const char* path, char* name) { CleanFileName__16CTreeFileManagerFPCcPc(path, name); }

// Index of the entry with this name, or -1.
int ResourceSystem_FindFilename__FPCcRCQ25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__(const char* path, const ResourceTable* table) {
    char clean[1024];
    char* name = clean;
    CleanFileName__16CTreeFileManagerFPCcPc(path, name);
    unsigned int hash = x_crc32__FPCUcUiUi(name, x_strlen__FPCc(name), 0);
    for (int i = 0; i < static_cast<int>(table->entries.size()); i++) {
        const ResourceEntry& entry = table->entries.first[i];
        if (entry.state != kResourceFailed && entry.hash == hash)
            return i;
    }
    return -1;
}

// Index of an entry that is free, or -1.
int ResourceSystem_FindEmptySlot__FRCQ25x_std84vector_25CReferenceCountedResource_Q25x_std38allocator_25CReferenceCountedResource__(ResourceTable* table) {
    for (int i = 0; i < static_cast<int>(table->entries.size()); i++)
        if (table->entries.first[i].state == kResourceFailed)
            return i;
    return -1;
}

// Remove of CTextureResourceManager
void Remove__23CTextureResourceManagerFv() {
    delete reinterpret_cast<CResourceManager*>(_gTextureResourceManager);
    _gTextureResourceManager = 0;
    delete lbl_802A629C;
    lbl_802A629C = 0;
    delete lbl_802A62A0;
    lbl_802A62A0 = 0;
}
}
