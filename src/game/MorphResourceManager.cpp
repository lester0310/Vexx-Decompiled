// CMorphResourceManager (0x800ABAD4-0x800ABF2C): loads morph files. The sister of animation_resource_manager.cpp.
// Method names follow that class in the PS2 release; field names are guesses.
#pragma implementation "morph_resource_manager.hpp"
#pragma implementation "morph_stream.hpp"
#include "game/swoosh_tail_types.hpp"

struct VAGMEM;
void GCNFreeSPUMemory(VAGMEM*);

extern "C" {
void __ct__11MorphPtr_i_Fv(int* part);
void __ct__12MorphPtr_Uc_Fv(int* part);
}
struct MorphPart {
    int value;
    MorphPart() { __ct__11MorphPtr_i_Fv(&value); }
};
struct MorphPart2 {
    int value;
    MorphPart2() { __ct__12MorphPtr_Uc_Fv(&value); }
};

inline void* operator new(unsigned int, void* place) { return place; }

#include "game/morph_stream.hpp"
#pragma interface
#include "game/morph_resource_manager.hpp"
template class TResourceManager<CMorph>;  // for its class table

extern "C" {
void* GCNAllocateSPUMemory__Fii(int, int, const char*, int);
extern CMemoryManager* gResourceMemoryHeap;
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CMorphResourceManager *gMorphResourceManager __attribute__((aligned(8))) = 0;
}
void Unused(char* const& value) __asm__("UNREF__FRCPc");
void Unused(const unsigned int& value) __asm__("ignore_arena_count__FRCUi");

void CMorphResourceManager::AsyncCallback(const void* data, unsigned int size, void* index) {
    CMemoryManager* memory = gMorphResourceManager->m_memory;
    memory->BeginCount();
    void* handle = memory->Allocate(sizeof(CMorph));
    CMorph* morph = static_cast<CMorph*>(memory->LookUp(handle));
    Iff iff(0);
    morph = new (morph) CMorph;
    if (size)
        open__3IffFPCcPCv(&iff, "Morph File", data);
    else
        open__3IffFPCci(&iff, static_cast<const char*>(data), 1);
    morph->Load(&iff);
    close__3IffFv(&iff);
    int bytes = memory->EndCount();
    gMorphResourceManager->SetLoadedStatus(reinterpret_cast<unsigned int>(index), reinterpret_cast<unsigned int>(handle), bytes);
}

// Name INFERRED (not recovered): describes what the code does.
CMorphResourceManager::CMorphPAKFileData::~CMorphPAKFileData() { FreeMemory(); }

void CMorphResourceManager::Install() { gMorphResourceManager = new CMorphResourceManager(*gResourceMemoryHeap); }

void CMorphResourceManager::Remove() {
    delete gMorphResourceManager;
    gMorphResourceManager = 0;
}

CMorphResourceManager::CMorphResourceManager(CMemoryManager& memory) : TResourceManager<CMorph>(memory, 1000, AsyncCallback) {}

CMorphResourceManager::~CMorphResourceManager() {}

// Morphs are not read from PAK files.
CPAKFileData* CMorphResourceManager::LoadAndParsePAKFile(char* path, unsigned int argument, unsigned int hash) {
    Unused(path);
    Unused(argument);
    Unused(hash);
    return 0;
}

// Name INFERRED (not recovered): describes what the code does.
bool CMorphResourceManager::CMorphPAKFileData::AllocateMemory(unsigned int size) {
    if (m_data == 0)
        m_data = static_cast<char*>(GCNAllocateSPUMemory__Fii((size + 31) & ~31, 0, "", 0));
    return m_data != 0;
}

// Name INFERRED (not recovered): describes what the code does.
void CMorphResourceManager::CMorphPAKFileData::FreeMemory() {
    if (m_data) {
        GCNFreeSPUMemory(reinterpret_cast<VAGMEM*>(m_data));
        m_data = 0;
    }
    if (m_morphs) {
        delete[] m_morphs;
        m_morphs = 0;
    }
}

// No code of the game reads these
extern "C" {
extern const char lbl_80266678[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_802666A0[] = "rb";
extern const float lbl_802666A4 = 0.0f;
}
