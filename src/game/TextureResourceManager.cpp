// CTextureResourceManager (0x800ACF5C-0x800AD6C0): loads textures from files and from PAK files.
// A sister of animation_resource_manager.cpp. Method names follow the PS2 release; field names are guesses.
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

extern "C" {
void* __nw__FUi(unsigned int);
void* __nwa__FUi(unsigned int);
void __builtin_vec_delete(void*);
void Reset__8x_bitmapFv(x_bitmap*);
void* x_memcpy_pointer(void* to, const void* from, int size);
void Load__8x_bitmapFPv(x_bitmap*, x_bitmap*);
void fn_80134578(x_bitmap*, char* pixels);
void VRAM_Register__FR8x_bitmap(x_bitmap*);  // makes the texture known to the graphics chip
void VRAM_UnRegister__FR8x_bitmap(x_bitmap*);
x_bitmap* LookUp__27TResourceManager_8x_bitmap_FUi();
void* fn_8012D2A4(void*, int size, int, int, int);
CMemoryManager* fn_800AB3D4(void*, CMemoryManager*, void*, int size);
void __ct__27TResourceManager_8x_bitmap_FR14CMemoryManagerUiPFPCvUiPv_v(void*, CMemoryManager*, int, void (*)(const void*, int, int));
void __dt__27TResourceManager_8x_bitmap_Fv(void*, int);
void RegisterTextureResource__21CResourceCacheManagerFUi();
extern CMemoryManager* gResourceMemoryHeap;
extern char __vt__Q223CTextureResourceManager19CTexturePAKFileData[];  // virtual table of CTexturePAKFileData
extern char __vt__12CPAKFileData[];  // and of its base class
extern char __vt__23CTextureResourceManager[];  // virtual table of CTextureResourceManager
CResourceManager* _gTextureResourceManager = 0;
CMemoryManager* lbl_802A629C = 0;  // the memory for textures
void* lbl_802A62A0 = 0;            // and the part of it in the main memory. INFERRED
extern char* m_EmptyData__Q25x_std6string;
void Delete__Q25x_std6stringFv(void*);
void SetLoadedStatus__27TResourceManager_8x_bitmap_FUiUiUi(CResourceManager*, unsigned int index, void* handle, int bytes);
void fn_0x802230F0(void*, int);
}
void Unused(const int& value) __asm__("UNREF__FRCi");

class CPAKFileData {
public:
    char* data;
    int size;               // 4
    unsigned int argument;  // 8
    unsigned int hash;      // 12
    int users;              // 16
    CPAKFileData(unsigned int argument_, unsigned int hash_) : data(0), size(0), argument(argument_), hash(hash_), users(1) {}
    virtual ~CPAKFileData();  // 20: table of virtual functions
    virtual int AllocateMemory(unsigned int size) = 0;
    virtual void FreeMemory() = 0;
};
class CTexturePAKFileData : public CPAKFileData {
public:
    CTexturePAKFileData(unsigned int argument_, unsigned int hash_) : CPAKFileData(argument_, hash_) {}
    virtual ~CTexturePAKFileData();
    virtual int AllocateMemory(unsigned int size);
    virtual void FreeMemory();
};
struct PakWords {
    int words[5];
    void* table;  // 20
};
struct ManagerWords {
    int words[18];
    void* table;  // 72
};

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
    ~TreeEntries() { fn_0x802230F0(this, 2); }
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

extern "C" {
void _RegisterPAKResource__27TResourceManager_8x_bitmap_FUiP8x_bitmapP12CPAKFileData(CResourceManager*, unsigned int hash, x_bitmap*, CPAKFileData*);

// Loads one texture file.
void fn_800ACF5C(CResourceManager* self, int index, const char* path) {
    void* file = _STDIO_Open(path, "rb");
    int size = _STDIO_FileLength(file);
    CMemoryManager* memory = self->memory;
    memory->BeginCount();
    void* handle = memory->Allocate(size);
    x_bitmap* bitmap = static_cast<x_bitmap*>(memory->LookUp(handle));
    Reset__8x_bitmapFv(bitmap);
    _STDIO_Read(file, bitmap, size);
    Load__8x_bitmapFPv(bitmap, bitmap);
    VRAM_Register__FR8x_bitmap(bitmap);
    int bytes = memory->EndCount();
    SetLoadedStatus__27TResourceManager_8x_bitmap_FUiUiUi(self, index, handle, bytes);
    _STDIO_Close(file);
}

// LoadAndParsePAKFile
CPAKFileData* LoadAndParsePAKFile__23CTextureResourceManagerFPcUiUi(CResourceManager* self, const char* path, unsigned int argument, unsigned int hash) {
    CPAKFileData* pak = 0;
    const char* mode = "rb";
    void* file = _STDIO_Open(path, mode);
    if (file) {
        int size = _STDIO_FileLength(file);
        pak = new CTexturePAKFileData(argument, hash);
        Unused(pak->AllocateMemory(size));
        _STDIO_Read(file, pak->data, size);
        _STDIO_Close(file);
        CTreeFile tree(pak->data);
        unsigned int count = tree.Entries().size();
        for (unsigned int i = 0; i < count; i++) {
            TreeEntry entry = tree.Entries()[i];
            x_bitmap* bitmap = reinterpret_cast<x_bitmap*>(entry.offset + reinterpret_cast<unsigned int>(pak->data));
            int length = bitmap->size;
            Load__8x_bitmapFPv(bitmap, bitmap);
            int used = length + 32;
            char* pixels = reinterpret_cast<char*>(bitmap);
            int padding = reinterpret_cast<int>(pixels + used);
            padding &= 15;
            if (padding)
                padding = 16 - padding;
            fn_80134578(bitmap, reinterpret_cast<char*>(bitmap) + (padding + 32));
            bitmap->flags |= kInPak;
            VRAM_Register__FR8x_bitmap(bitmap);
            _RegisterPAKResource__27TResourceManager_8x_bitmap_FUiP8x_bitmapP12CPAKFileData(self, entry.hash, bitmap, pak);
        }
    }
    return pak;
}

void FreeMemory__Q223CTextureResourceManager19CTexturePAKFileDataFv(CPAKFileData* self);

// Destructor of CTexturePAKFileData
void __dt__Q223CTextureResourceManager19CTexturePAKFileDataFv(CPAKFileData* self, int flags) {
    reinterpret_cast<PakWords*>(self)->table = __vt__Q223CTextureResourceManager19CTexturePAKFileData;
    FreeMemory__Q223CTextureResourceManager19CTexturePAKFileDataFv(self);
    reinterpret_cast<PakWords*>(self)->table = __vt__12CPAKFileData;
    if (flags & 1)
        __builtin_delete(self);
}

CResourceManager* __ct__23CTextureResourceManagerFR14CMemoryManager(void* self, CMemoryManager* memory);

void fn_800AD304() { lbl_802A629C->Slot56(); }

// Install
void Install__23CTextureResourceManagerFv() {
    CResourceManager** slot = &_gTextureResourceManager;
    lbl_802A62A0 = fn_8012D2A4(__nw__FUi(68), 0x700000, 0, 0, 0);
    lbl_802A629C = fn_800AB3D4(__nw__FUi(68), gResourceMemoryHeap, lbl_802A62A0, 0x6C0000);
    CResourceManager* manager = __ct__23CTextureResourceManagerFR14CMemoryManager(__nw__FUi(76), lbl_802A629C);
    *slot = manager;
    manager->release = RegisterTextureResource__21CResourceCacheManagerFUi;
}

// AsyncCallback
void AsyncCallback__23CTextureResourceManagerFPCvUiPv(const void* data, int size, int index) {
    CMemoryManager* memory = _gTextureResourceManager->memory;
    memory->BeginCount();
    void* handle = memory->Allocate(size);
    x_bitmap* bitmap = static_cast<x_bitmap*>(memory->LookUp(handle));
    Reset__8x_bitmapFv(bitmap);
    x_memcpy_pointer(bitmap, data, size);
    Load__8x_bitmapFPv(bitmap, bitmap);
    VRAM_Register__FR8x_bitmap(bitmap);
    int bytes = memory->EndCount();
    SetLoadedStatus__27TResourceManager_8x_bitmap_FUiUiUi(_gTextureResourceManager, index, handle, bytes);
}

// Constructor
CResourceManager* __ct__23CTextureResourceManagerFR14CMemoryManager(void* storage, CMemoryManager* memory) {
    ManagerWords* self = static_cast<ManagerWords*>(storage);
    __ct__27TResourceManager_8x_bitmap_FR14CMemoryManagerUiPFPCvUiPv_v(self, memory, 2000, AsyncCallback__23CTextureResourceManagerFPCvUiPv);
    self->table = __vt__23CTextureResourceManager;
    return reinterpret_cast<CResourceManager*>(self);
}

// Destructor
void __dt__23CTextureResourceManagerFv(ManagerWords* self, int flags) {
    self->table = __vt__23CTextureResourceManager;
    __dt__27TResourceManager_8x_bitmap_Fv(self, flags);
}

// Takes one texture away from the graphics chip.
void HandleObjectDeletion__23CTextureResourceManagerFUi(CResourceManager* self, int index) {
    VRAM_UnRegister__FR8x_bitmap(static_cast<x_bitmap*>(self->memory->LookUp(reinterpret_cast<void*>(self->entries[index].state))));
}

// AllocateMemory of CTexturePAKFileData
int AllocateMemory__Q223CTextureResourceManager19CTexturePAKFileDataFUi(CPAKFileData* self, int size) {
    if (self->data == 0) {
        self->data = static_cast<char*>(__nwa__FUi(size));
        self->size = size;
    }
    return self->data != 0;
}

// FreeMemory of CTexturePAKFileData
void FreeMemory__Q223CTextureResourceManager19CTexturePAKFileDataFv(CPAKFileData* self) {
    if (self->data) {
        __builtin_vec_delete(self->data);
        self->data = 0;
        self->size = 0;
    }
}

// The next functions are the methods of a small class that x_files calls for textures. INFERRED
x_bitmap* LookUp__23CTextureResourceManagerFUi() {
    x_bitmap* bitmap = LookUp__27TResourceManager_8x_bitmap_FUi();
    if (!(bitmap->flags & kInPak))
        Load__8x_bitmapFPv(bitmap, bitmap);
    return bitmap;
}

void fn_800AD684() {}

void fn_800AD688(void* self, int flags) {
    if (flags & 1)
        __builtin_delete(self);
}

void fn_800AD6B0() {}
void fn_800AD6B4() {}
void fn_800AD6B8() {}
void fn_800AD6BC() {}
}
