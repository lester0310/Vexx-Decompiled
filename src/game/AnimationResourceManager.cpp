// Vexx (GJXP51) - animation_resource_manager
// Range: 0x800A9EDC - 0x800AA664. CAnimationResourceManager.
#include "game/swoosh_tail_types.hpp"

// No code of the game reads these
extern "C" {
extern const char lbl_802661D0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802661FC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80266218[] = "Filename not saved in release builds.";
extern const char lbl_80266240[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";
}

struct CSkeletonStream { int words[22]; };
struct VAGMEM;
void GCNFreeSPUMemory(VAGMEM*);

extern "C" {
void* __nw__FUi(unsigned int);
void* __nwa__FUi(unsigned int);
void __builtin_vec_delete(void*);
CSkeletonStream* __ct__Q24Anim15CSkeletonStreamFv(CSkeletonStream*);
void __dt__Q24Anim15CSkeletonStreamFv(CSkeletonStream*, int);
void Load__Q24Anim15CSkeletonStreamFR3Iff(CSkeletonStream*, Iff*);
void LoadHeaderInformation__Q24Anim15CSkeletonStreamFR3Iff(CSkeletonStream*, Iff*);
int SetData__Q24Anim15CSkeletonStreamFPv(CSkeletonStream*, char* data);
void fn_801439DC(const void* from, char* to, int size, int);
void* fn_80143708(int, int, const char*, int);
void fn_80239928(void*, CMemoryManager*, int, void (*)(const char*, int, int));
void __dt__42TResourceManager_Q24Anim15CSkeletonStream_Fv(void*, int);
void RegisterAnimationResource__21CResourceCacheManagerFUi();
extern CMemoryManager* gResourceMemoryHeap;
extern char __vt__Q225CAnimationResourceManager21CAnimationPAKFileData[];         // virtual table of CAnimationPAKFileData
extern char __vt__12CPAKFileData[];         // and of its base class
extern char __vt__25CAnimationResourceManager[];         // virtual table of CAnimationResourceManager
}

class CAnimationResourceManager : public CResourceManager {
public:
    char* buffer;                   // 76
};

// Contents of an animation PAK file: the sample data and the streams that refer to it.
class CPAKFileData {
public:
    char* data;
    int size;                       // 4
    unsigned int argument;          // 8
    unsigned int hash;              // 12
    int users;                      // 16
    CPAKFileData(unsigned int argument_, unsigned int hash_)
        : data(0), size(0), argument(argument_), hash(hash_), users(1) {}
    virtual ~CPAKFileData();        // 20: table of virtual functions
    virtual bool AllocateMemory(unsigned int size) = 0;
    virtual void FreeMemory() = 0;
};
class CAnimationPAKFileData : public CPAKFileData {
public:
    CSkeletonStream* animations;    // 24
    CAnimationPAKFileData(unsigned int argument_, unsigned int hash_)
        : CPAKFileData(argument_, hash_), animations(0) {}
    virtual ~CAnimationPAKFileData();
    virtual bool AllocateMemory(unsigned int size);
    virtual void FreeMemory();
};
struct PakWords {
    int words[5];
    void* table;                    // 20
};
extern "C" {
CAnimationResourceManager *_gAnimResourceManager = 0;
void SetLoadedStatus__42TResourceManager_Q24Anim15CSkeletonStream_FUiUiUi(CAnimationResourceManager*, unsigned int index, void* handle, int bytes);
void _RegisterPAKResource__42TResourceManager_Q24Anim15CSkeletonStream_FUiPQ24Anim15CSkeletonStreamP12CPAKFileData(CAnimationResourceManager*, unsigned int hash, CSkeletonStream*, CAnimationPAKFileData*);

// 0x800A9EDC (336 bytes): AsyncCallback__25CAnimationResourceManagerFPCvUiPv
void AsyncCallback__25CAnimationResourceManagerFPCvUiPv(const char* data, int size, int index) {
    CMemoryManager* memory = _gAnimResourceManager->memory;
    memory->BeginCount();
    void* handle = memory->Allocate(sizeof(CSkeletonStream));
    CSkeletonStream* stream = static_cast<CSkeletonStream*>(memory->LookUp(handle));
    Iff iff(0);
    stream = __ct__Q24Anim15CSkeletonStreamFv(stream);
    if (size)
        open__3IffFPCcPCv(&iff, "Animation File", data);
    else
        open__3IffFPCci(&iff, data, 1);
    Load__Q24Anim15CSkeletonStreamFR3Iff(stream, &iff);
    close__3IffFv(&iff);
    int bytes = memory->EndCount();
    SetLoadedStatus__42TResourceManager_Q24Anim15CSkeletonStream_FUiUiUi(_gAnimResourceManager, index, handle, bytes);
}

int AllocateAnimations__Q225CAnimationResourceManager21CAnimationPAKFileDataFUi(CAnimationPAKFileData* self, int count);

// 0x800AA02C (608 bytes): LoadAndParsePAKFile__25CAnimationResourceManagerFPcUiUi
CAnimationPAKFileData* LoadAndParsePAKFile__25CAnimationResourceManagerFPcUiUi(CAnimationResourceManager* self, const char* path, unsigned int argument,
                                   unsigned int hash) {
    CAnimationPAKFileData* pak = 0;
    const char* mode = "rb";
    void* file = _STDIO_Open(path, mode);
    if (file) {
        unsigned int headerSize;
        unsigned int count;
        _STDIO_Read(file, &headerSize, 4);
        _STDIO_Read(file, &count, 4);
        int size = _STDIO_FileLength(file) - headerSize;
        pak = new CAnimationPAKFileData(argument, hash);
        pak->AllocateMemory(size);
        AllocateAnimations__Q225CAnimationResourceManager21CAnimationPAKFileDataFUi(pak, count);
        unsigned int* header = static_cast<unsigned int*>(__nwa__FUi(headerSize));
        _STDIO_Read(file, header, headerSize - 8);
        char* data = static_cast<char*>(__nwa__FUi(size));
        _STDIO_Read(file, data, size);
        fn_801439DC(data, pak->data, (size + 31) & ~31, 0);
        if (data)
            __builtin_vec_delete(data);
        _STDIO_Close(file);
        const unsigned int* entry = header;
        const char* stream = reinterpret_cast<const char*>(header + count);
        CSkeletonStream* animations = pak->animations;
        char* samples = pak->data;
        for (unsigned int i = 0; i < count; ++i) {
            unsigned int name = *entry++;
            Iff iff(0);
            open__3IffFPCcPCv(&iff, "AnimPAK", stream);
            LoadHeaderInformation__Q24Anim15CSkeletonStreamFR3Iff(&animations[i], &iff);
            int used = SetData__Q24Anim15CSkeletonStreamFPv(&animations[i], samples);
            _RegisterPAKResource__42TResourceManager_Q24Anim15CSkeletonStream_FUiPQ24Anim15CSkeletonStreamP12CPAKFileData(self, name, &animations[i], pak);
            samples += used;
            stream += fileLength__3IffFv(&iff);
        }
        if (header)
            __builtin_vec_delete(header);
    }
    return pak;
}

void FreeMemory__Q225CAnimationResourceManager21CAnimationPAKFileDataFv(CAnimationPAKFileData* self);

// 0x800AA28C (88 bytes): __dt__Q225CAnimationResourceManager21CAnimationPAKFileDataFv
void __dt__Q225CAnimationResourceManager21CAnimationPAKFileDataFv(CAnimationPAKFileData* self, int flags) {
    reinterpret_cast<PakWords*>(self)->table = __vt__Q225CAnimationResourceManager21CAnimationPAKFileData;
    FreeMemory__Q225CAnimationResourceManager21CAnimationPAKFileDataFv(self);
    reinterpret_cast<PakWords*>(self)->table = __vt__12CPAKFileData;
    if (flags & 1)
        __builtin_delete(self);
}

CAnimationResourceManager* __ct__25CAnimationResourceManagerFR14CMemoryManager(void* self, CMemoryManager* memory);

// 0x800AA2E4 (76 bytes): Install__25CAnimationResourceManagerFv
void Install__25CAnimationResourceManagerFv() {
    CAnimationResourceManager** slot = &_gAnimResourceManager;
    CAnimationResourceManager* manager = __ct__25CAnimationResourceManagerFR14CMemoryManager(__nw__FUi(80), gResourceMemoryHeap);
    *slot = manager;
    manager->release = RegisterAnimationResource__21CResourceCacheManagerFUi;
}

// 0x800AA330 (88 bytes): Remove__25CAnimationResourceManagerFv
void fn_800AA330() {
    delete _gAnimResourceManager;
    _gAnimResourceManager = 0;
}

struct AnimationManagerWords {
    int words[18];
    void* table;                    // 72
    void* buffer;                   // 76
};

// 0x800AA388 (88 bytes): __ct__25CAnimationResourceManagerFR14CMemoryManager
CAnimationResourceManager* __ct__25CAnimationResourceManagerFR14CMemoryManager(void* storage, CMemoryManager* memory) {
    AnimationManagerWords* self = static_cast<AnimationManagerWords*>(storage);
    fn_80239928(self, memory, 1000, AsyncCallback__25CAnimationResourceManagerFPCvUiPv);
    self->table = __vt__25CAnimationResourceManager;
    self->buffer = __nwa__FUi(40960);
    return reinterpret_cast<CAnimationResourceManager*>(self);
}

// 0x800AA3E0 (84 bytes): __dt__25CAnimationResourceManagerFv
void __dt__25CAnimationResourceManagerFv(AnimationManagerWords* self, int flags) {
    self->table = __vt__25CAnimationResourceManager;
    if (self->buffer)
        __builtin_vec_delete(self->buffer);
    __dt__42TResourceManager_Q24Anim15CSkeletonStream_Fv(self, flags);
}

// 0x800AA434 (188 bytes): load one animation file, through the buffer when it fits
void fn_800AA434(CAnimationResourceManager* self, int index, const char* path) {
    int size = 0;
    void* file = _STDIO_Open(path, "rb");
    int length = _STDIO_FileLength(file);
    const char* data = path;
    if (length <= 40960) {
        data = self->buffer;
        size = _STDIO_Read(file, data, length);
    }
    _STDIO_Close(file);
    AsyncCallback__25CAnimationResourceManagerFPCvUiPv(data, size, index);
}

// 0x800AA4F0 (104 bytes): AllocateMemory__Q225CAnimationResourceManager21CAnimationPAKFileDataFUi
int AllocateMemory__Q225CAnimationResourceManager21CAnimationPAKFileDataFUi(CAnimationPAKFileData* self, int size) {
    if (self->data == 0)
        self->data = static_cast<char*>(fn_80143708((size + 31) & ~31, 0, "", 0));
    return self->data != 0;
}

// 0x800AA558 (144 bytes): FreeMemory__Q225CAnimationResourceManager21CAnimationPAKFileDataFv
void FreeMemory__Q225CAnimationResourceManager21CAnimationPAKFileDataFv(CAnimationPAKFileData* self) {
    if (self->data) {
        GCNFreeSPUMemory(reinterpret_cast<VAGMEM*>(self->data));
        self->data = 0;
    }
    if (self->animations) {
        CSkeletonStream* animation = self->animations + reinterpret_cast<int*>(self->animations)[-2];
        while (self->animations != animation) {
            --animation;
            __dt__Q24Anim15CSkeletonStreamFv(animation, 0);
        }
        __builtin_vec_delete(reinterpret_cast<char*>(self->animations) - 8);
        self->animations = 0;
    }
}

// 0x800AA5E8 (124 bytes): AllocateAnimations__Q225CAnimationResourceManager21CAnimationPAKFileDataFUi
int AllocateAnimations__Q225CAnimationResourceManager21CAnimationPAKFileDataFUi(CAnimationPAKFileData* self, int count) {
    char* block = static_cast<char*>(__nwa__FUi(count * sizeof(CSkeletonStream) + 8)) + 8;
    reinterpret_cast<int*>(block)[-2] = count;
    CSkeletonStream* animation = reinterpret_cast<CSkeletonStream*>(block);
    int left = count;
    while (left--) {
        __ct__Q24Anim15CSkeletonStreamFv(animation);
        ++animation;
    }
    self->animations = reinterpret_cast<CSkeletonStream*>(block);
    return self->animations != 0;
}
}

// No code of the game reads these
extern "C" {
extern const char lbl_802662B8[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_802662E0[] = "rb";
}
