// Vexx (GJXP51) - animation_resource_manager
// Range: 0x800A9EDC - 0x800AA664. CAnimationResourceManager.
#pragma implementation "animation_resource_manager.hpp"
#pragma implementation "resource_manager.hpp"
#include "game/swoosh_tail_types.hpp"

// No code of the game reads these
extern "C" {
extern const char lbl_802661D0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802661FC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80266218[] = "Filename not saved in release builds.";
extern const char lbl_80266240[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";
}

inline void* operator new(unsigned int, x_std_PlacementNewDummy* place) { return place; }

struct CSkeletonStream {
    int m_words[22];
    CSkeletonStream();
    ~CSkeletonStream();
    void Load(Iff& file);
    void LoadHeaderInformation(Iff& file);
    int SetData(void* samples);
};
struct VAGMEM;
void GCNFreeSPUMemory(VAGMEM*);

#include "game/animation_resource_manager.hpp"

// INFERRED: nothing reads it. Retail has it here, perhaps of a source file that is otherwise gone.
static int lbl_802A6270[2] __attribute__((aligned(8))) = {2, 0};
template class TResourceManager<CSkeletonStream>;  // for its class table

extern "C" {
void GCNCopyToSPUMemory__FPvPvUii(const void* from, char* to, int size, int);
void* GCNAllocateSPUMemory__Fii(int, int, const char*, int);
void RegisterAnimationResource__21CResourceCacheManagerFUi();
extern CMemoryManager* gResourceMemoryHeap;
CAnimationResourceManager *_gAnimResourceManager = 0;
}

// 0x800A9EDC (336 bytes)
void CAnimationResourceManager::AsyncCallback(const void* data, unsigned int size, void* index) {
    CMemoryManager* memory = _gAnimResourceManager->m_memory;
    memory->BeginCount();
    void* handle = memory->Allocate(sizeof(CSkeletonStream));
    void* storage = memory->LookUp(handle);
    Iff iff(0);
    CSkeletonStream* stream = new (static_cast<x_std_PlacementNewDummy*>(storage)) CSkeletonStream;
    if (size)
        open__3IffFPCcPCv(&iff, "Animation File", data);
    else
        open__3IffFPCci(&iff, static_cast<const char*>(data), 1);
    stream->Load(iff);
    close__3IffFv(&iff);
    int bytes = memory->EndCount();
    _gAnimResourceManager->SetLoadedStatus(reinterpret_cast<unsigned int>(index), reinterpret_cast<unsigned int>(handle), bytes);
}

// 0x800AA02C (608 bytes)
CPAKFileData* CAnimationResourceManager::LoadAndParsePAKFile(char* path, unsigned int argument, unsigned int hash) {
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
        pak->AllocateAnimations(count);
        unsigned int* header = reinterpret_cast<unsigned int*>(new char[headerSize]);
        _STDIO_Read(file, header, headerSize - 8);
        char* data = new char[size];
        _STDIO_Read(file, data, size);
        GCNCopyToSPUMemory__FPvPvUii(data, pak->m_data, (size + 31) & ~31, 0);
        delete[] data;
        _STDIO_Close(file);
        const unsigned int* entry = header;
        const char* stream = reinterpret_cast<const char*>(header + count);
        CSkeletonStream* animations = pak->m_animations;
        char* samples = pak->m_data;
        for (unsigned int i = 0; i < count; ++i) {
            unsigned int name = *entry++;
            Iff iff(0);
            open__3IffFPCcPCv(&iff, "AnimPAK", stream);
            animations[i].LoadHeaderInformation(iff);
            int used = animations[i].SetData(samples);
            _RegisterPAKResource(name, &animations[i], pak);
            samples += used;
            stream += fileLength__3IffFv(&iff);
        }
        delete[] reinterpret_cast<char*>(header);
    }
    return pak;
}

// 0x800AA28C (88 bytes)
CAnimationResourceManager::CAnimationPAKFileData::~CAnimationPAKFileData() { FreeMemory(); }

// 0x800AA2E4 (76 bytes)
void CAnimationResourceManager::Install() {
    _gAnimResourceManager = new CAnimationResourceManager(*gResourceMemoryHeap);
    _gAnimResourceManager->m_release = RegisterAnimationResource__21CResourceCacheManagerFUi;
}

// 0x800AA330 (88 bytes)
void CAnimationResourceManager::Remove() {
    delete _gAnimResourceManager;
    _gAnimResourceManager = 0;
}

// 0x800AA388 (88 bytes)
CAnimationResourceManager::CAnimationResourceManager(CMemoryManager& memory) : TResourceManager<CSkeletonStream>(memory, 1000, AsyncCallback) {
    m_buffer = new char[kBufferSize];
}

// 0x800AA3E0 (84 bytes)
CAnimationResourceManager::~CAnimationResourceManager() { delete[] m_buffer; }

// 0x800AA434 (188 bytes): loads one animation file, through the buffer when it fits
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CAnimationResourceManager::Load(unsigned int index, const char* path) {
    int size = 0;
    void* file = _STDIO_Open(path, "rb");
    int length = _STDIO_FileLength(file);
    const char* data = path;
    if (length <= kBufferSize) {
        data = m_buffer;
        size = _STDIO_Read(file, data, length);
    }
    _STDIO_Close(file);
    AsyncCallback(data, size, reinterpret_cast<void*>(index));
}

// 0x800AA4F0 (104 bytes)
bool CAnimationResourceManager::CAnimationPAKFileData::AllocateMemory(unsigned int size) {
    if (m_data == 0)
        m_data = static_cast<char*>(GCNAllocateSPUMemory__Fii((size + 31) & ~31, 0, "", 0));
    return m_data != 0;
}

// 0x800AA558 (144 bytes)
void CAnimationResourceManager::CAnimationPAKFileData::FreeMemory() {
    if (m_data) {
        GCNFreeSPUMemory(reinterpret_cast<VAGMEM*>(m_data));
        m_data = 0;
    }
    if (m_animations) {
        delete[] m_animations;
        m_animations = 0;
    }
}

// 0x800AA5E8 (124 bytes)
int CAnimationResourceManager::CAnimationPAKFileData::AllocateAnimations(unsigned int count) {
    m_animations = new CSkeletonStream[count];
    return m_animations != 0;
}

// No code of the game reads these
extern "C" {
extern const char lbl_802662B8[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_802662E0[] = "rb";
}
