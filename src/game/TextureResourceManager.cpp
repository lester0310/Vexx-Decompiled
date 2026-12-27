// CTextureResourceManager (0x800ACF5C-0x800AD6C0): loads textures from files and from PAK files.
// A sister of animation_resource_manager.cpp. Method names follow the PS2 release; field names are guesses.
#pragma implementation "texture_resource_manager.hpp"
#include "game/swoosh_tail_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802667AC[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_802667D4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80266800[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026681C[] = "Filename not saved in release builds.";
}

// No code of the game reads these
extern "C" {
extern const char lbl_80266844[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80266870[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026688C[] = "Filename not saved in release builds.";
extern const char lbl_802668B4[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";
}

struct x_bitmap {
    int word0;
    int size;                // 4
    int words8[4];
    short short24;
    unsigned short flags;    // 26
};
enum { kInPak = 256 };       // x_bitmap::flags: the pixels belong to a PAK file

#include "game/texture_resource_manager.hpp"

// INFERRED: nothing reads it. Retail has it here, perhaps of a source file that is otherwise gone.
static int lbl_802A6290[2] __attribute__((aligned(8))) = {0, 0};
template class TResourceManager<x_bitmap>;  // for its class table

extern "C" {
void* __nw__FUi(unsigned int);
void Reset__8x_bitmapFv(x_bitmap*);
void* x_memcpy_pointer(void* to, const void* from, int size);
void Load__8x_bitmapFPv(x_bitmap*, x_bitmap*);
void SetPixelPointer__8x_bitmapFPv(x_bitmap*, char* pixels);
void VRAM_Register__FR8x_bitmap(x_bitmap*);  // makes the texture known to the graphics chip
void VRAM_UnRegister__FR8x_bitmap(x_bitmap*);
void* __ct__27CAuxDefraggingMemoryManagerFiPFR14CMemoryManagerPvUi_vPvi(void*, int size, int, int, int);
CMemoryManager* __ct__16CMemoryHierarchyFP14CMemoryManagerP14CMemoryManageri(void*, CMemoryManager*, void*, int size);
void RegisterTextureResource__21CResourceCacheManagerFUi();
extern CMemoryManager* gResourceMemoryHeap;
CTextureResourceManager* _gTextureResourceManager = 0;
CMemoryManager* lbl_802A629C = 0;  // the memory for textures
void* lbl_802A62A0 = 0;            // and the part of it in the main memory. INFERRED
extern char* m_EmptyData__Q25x_std6string;
void Delete__Q25x_std6stringFv(void*);
void __dt__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__Fv(void*, int);
}
void Unused(const int& value) __asm__("UNREF__FRCi");

struct TreeEntry {
    unsigned int offset;
    int word4;
    unsigned int hash;  // 8
    int word12;
};
struct TreeEntries {
    int memory;
    TreeEntry* first;
    TreeEntry* last;
    TreeEntry* limit;
    ~TreeEntries() { __dt__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__Fv(this, 2); }
    unsigned int size() const { return last - first; }
    TreeEntry& operator[](unsigned int i) { return first[i]; }
};
struct TreeName {
    char* text;
    ~TreeName() {
        if (text != m_EmptyData__Q25x_std6string)
            Delete__Q25x_std6stringFv(this);
    }
};
class CTreeFile {
public:
    TreeName name;
    TreeEntries entries;  // 4
    CTreeFile(const void* data);
    TreeEntries& Entries() { return entries; }
};

// Loads one texture file.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CTextureResourceManager::Load(unsigned int index, const char* path) {
    void* file = _STDIO_Open(path, "rb");
    int size = _STDIO_FileLength(file);
    CMemoryManager* memory = m_memory;
    memory->BeginCount();
    void* handle = memory->Allocate(size);
    x_bitmap* bitmap = static_cast<x_bitmap*>(memory->LookUp(handle));
    Reset__8x_bitmapFv(bitmap);
    _STDIO_Read(file, bitmap, size);
    Load__8x_bitmapFPv(bitmap, bitmap);
    VRAM_Register__FR8x_bitmap(bitmap);
    int bytes = memory->EndCount();
    SetLoadedStatus(index, reinterpret_cast<unsigned int>(handle), bytes);
    _STDIO_Close(file);
}

CPAKFileData* CTextureResourceManager::LoadAndParsePAKFile(char* path, unsigned int argument, unsigned int hash) {
    CPAKFileData* pak = 0;
    const char* mode = "rb";
    void* file = _STDIO_Open(path, mode);
    if (file) {
        int size = _STDIO_FileLength(file);
        pak = new CTexturePAKFileData(argument, hash);
        Unused(pak->AllocateMemory(size));
        _STDIO_Read(file, pak->m_data, size);
        _STDIO_Close(file);
        CTreeFile tree(pak->m_data);
        unsigned int count = tree.Entries().size();
        for (unsigned int i = 0; i < count; i++) {
            TreeEntry entry = tree.Entries()[i];
            x_bitmap* bitmap = reinterpret_cast<x_bitmap*>(entry.offset + reinterpret_cast<unsigned int>(pak->m_data));
            int length = bitmap->size;
            Load__8x_bitmapFPv(bitmap, bitmap);
            int used = length + 32;
            char* pixels = reinterpret_cast<char*>(bitmap);
            int padding = reinterpret_cast<int>(pixels + used);
            padding &= 15;
            if (padding)
                padding = 16 - padding;
            SetPixelPointer__8x_bitmapFPv(bitmap, reinterpret_cast<char*>(bitmap) + (padding + 32));
            bitmap->flags |= kInPak;
            VRAM_Register__FR8x_bitmap(bitmap);
            _RegisterPAKResource(entry.hash, bitmap, pak);
        }
    }
    return pak;
}

CTextureResourceManager::CTexturePAKFileData::~CTexturePAKFileData() { FreeMemory(); }

extern "C" {
// Name INFERRED (not recovered): describes what the code does.
void MoveBlocksToAuxMemory__Fv() { lbl_802A629C->Slot56(); }

}

void CTextureResourceManager::Install() {
    lbl_802A62A0 = __ct__27CAuxDefraggingMemoryManagerFiPFR14CMemoryManagerPvUi_vPvi(__nw__FUi(68), 0x700000, 0, 0, 0);
    lbl_802A629C = __ct__16CMemoryHierarchyFP14CMemoryManagerP14CMemoryManageri(__nw__FUi(68), gResourceMemoryHeap, lbl_802A62A0, 0x6C0000);
    _gTextureResourceManager = new CTextureResourceManager(*lbl_802A629C);
    _gTextureResourceManager->m_release = RegisterTextureResource__21CResourceCacheManagerFUi;
}

void CTextureResourceManager::AsyncCallback(const void* data, unsigned int size, void* index) {
    CMemoryManager* memory = _gTextureResourceManager->m_memory;
    memory->BeginCount();
    void* handle = memory->Allocate(size);
    x_bitmap* bitmap = static_cast<x_bitmap*>(memory->LookUp(handle));
    Reset__8x_bitmapFv(bitmap);
    x_memcpy_pointer(bitmap, data, size);
    Load__8x_bitmapFPv(bitmap, bitmap);
    VRAM_Register__FR8x_bitmap(bitmap);
    int bytes = memory->EndCount();
    _gTextureResourceManager->SetLoadedStatus(reinterpret_cast<unsigned int>(index), reinterpret_cast<unsigned int>(handle), bytes);
}

CTextureResourceManager::CTextureResourceManager(CMemoryManager& memory) : TResourceManager<x_bitmap>(memory, 2000, AsyncCallback) {}

CTextureResourceManager::~CTextureResourceManager() {}

// Takes one texture away from the graphics chip.
void CTextureResourceManager::HandleObjectDeletion(unsigned int index) {
    VRAM_UnRegister__FR8x_bitmap(static_cast<x_bitmap*>(m_memory->LookUp(reinterpret_cast<void*>(m_entries[index].state))));
}

bool CTextureResourceManager::CTexturePAKFileData::AllocateMemory(unsigned int size) {
    if (m_data == 0) {
        m_data = new char[size];
        m_size = size;
    }
    return m_data != 0;
}

void CTextureResourceManager::CTexturePAKFileData::FreeMemory() {
    if (m_data) {
        delete[] m_data;
        m_data = 0;
        m_size = 0;
    }
}

x_bitmap* CTextureResourceManager::LookUp(unsigned int index) {
    x_bitmap* bitmap = TResourceManager<x_bitmap>::LookUp(index);
    if (!(bitmap->flags & kInPak))
        Load__8x_bitmapFPv(bitmap, bitmap);
    return bitmap;
}

extern "C" {
// The next functions are the methods of a small class that x_files calls for textures. INFERRED
// Name INFERRED (not recovered): describes what the code does.
void __ct__14CMemoryMonitorFiiii() {}

// Name INFERRED (not recovered): describes what the code does.
void __dt__14CMemoryMonitorFv(void* self, int flags) {
    if (flags & 1)
        __builtin_delete(self);
}

// Name INFERRED (not recovered): describes what the code does.
void Render__14CMemoryMonitorFiiiii() {}
// Name INFERRED (not recovered): describes what the code does.
void Update__14CMemoryMonitorFii() {}
// Name INFERRED (not recovered): describes what the code does.
void SetFreeBlockFunctions__14CMemoryMonitorFPFPPvPiPi_vPFPvPPvPiPi_v() {}
// Name INFERRED (not recovered): describes what the code does.
void BeforeLevelPush__14CMemoryMonitorFi() {}
}
