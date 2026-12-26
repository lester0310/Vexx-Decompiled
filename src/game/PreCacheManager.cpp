// CPreCacheManager: loads the resources that the .pcl lists of a level name (0x80053C28 - 0x80056184).
// INFERRED: the file name, from the class.
// Class and method names are from the retail symbols; most member names are guesses from their use.
#include "game/text_file_parser.hpp"

class AudioInstance;
class CActorTypeInfo;
class CEffectSys;
class CLevel;

int x_strlen(const char* text) __asm__("x_strlen__FPCc");
int x_strcmp(const char* a, const char* b) __asm__("x_strcmp__FPCcT0");
char* x_strchr(const char* text, char c) __asm__("x_strchr__FPCcc");
int x_atoi(const char* text) __asm__("x_atoi__FPCc");
void x_printf(const char* format, ...) __asm__("x_printf__FPCce");
unsigned int x_crc32(const char* data, unsigned int length, unsigned int start) __asm__("x_crc32__FPCUcUiUi");
int x_TotalMemoryFree() __asm__("x_TotalMemoryFree__Fv");
int x_TotalAllocatedBlocks() __asm__("x_TotalAllocatedBlocks__Fv");
void* Allocate(unsigned int size, const char* file, int line) __asm__("x_fn_malloc_top__FiPCci");
void Free(void* memory) __asm__("x_free__FPv");

extern const unsigned int npos__Q25x_std6string;

namespace x_std {
string operator+(const string& left, const char* right) __asm__("__pl__5x_stdFRCQ25x_std6stringPCc");
inline bool operator==(const string& a, const string& b) { return a.size() == b.size() && a.compare(b) == 0; }

template <class T> class allocator {
public:
    allocator() {}
};

// The members are separate functions in another part of the original file.
template <class Allocator> struct vector_allocator {
    Allocator alloc;
    int : 0;    // the copy moves a whole word
};

template <class T, class Allocator = allocator<T> > class vector : public vector_allocator<Allocator> {
public:
    T* first;
    T* last;
    T* limit;

    vector(const Allocator& allocator = Allocator());
    vector(const vector& other) : vector_allocator<Allocator>(other), first(0), last(0), limit(0) {
        reserve(other.size());
        assign(other.first, other.last);
    }
    ~vector();
    void reserve(unsigned int count);
    void clear();
    void insert(unsigned int index, unsigned int count, const T* values);
    void push_back(const T& value);
    void pop_back();
    void assign(const T* from, const T* to) {
        clear();
        if (to > from)
            insert(0, to - from, from);
    }

    unsigned int size() const { return last - first; }
    bool empty() const { return last <= first; }
    T& back() { return last[-1]; }
    T& operator[](unsigned int index) { return first[index]; }
    const T& operator[](unsigned int index) const { return first[index]; }
};

template <> void vector<int>::assign(const int* from, const int* to);

class strings : public vector<string*> {
public:
    strings(const strings& other);
    ~strings();
    void clear();
    void insert(int index, string* text) __asm__("insert__Q25x_std7stringsFiPQ25x_std6string");
    void insert(int index, const char* text) { insert(index, new string(text)); }
    void erase(int index, int count) __asm__("erase__Q25x_std7stringsFii");
    void push_back(string* text);
    void push_back(const char* text) { push_back(new string(text)); }
};
}

// A resource in use; it goes back to its manager at the end.
template <class Manager> class CResourceHandle {
    void* resource;
    Manager* manager;

public:
    CResourceHandle(const CResourceHandle& other);
    ~CResourceHandle() { manager->Release(resource); }
};

class CTextureResourceManager {
public:
    typedef CResourceHandle<CTextureResourceManager> Handle;

    Handle Get(const char* name) __asm__("LoadResource__27TResourceManager_8x_bitmap_FPCc");
    void Release(void* resource) __asm__("DelReference__27TResourceManager_8x_bitmap_FUi");
    unsigned int LoadPak(const char* name, CLevel* level) __asm__("LoadResourcePakFile__27TResourceManager_8x_bitmap_FPcUi");
    void UnloadPak(unsigned int pak) __asm__("UnLoadResourcePakFile__27TResourceManager_8x_bitmap_FUi");
};

class CMeshResourceManager {
public:
    typedef CResourceHandle<CMeshResourceManager> Handle;

    Handle Get(const char* name, int, int, int) __asm__("LoadResources__24CGeometryResourceManagerFPCciScb");
    void Release(void* resource) __asm__("DelReference__38TResourceManager_18CGeometryResources_FUi");
};

class CAnimResourceManager {
public:
    typedef CResourceHandle<CAnimResourceManager> Handle;

    Handle Get(const char* name) __asm__("LoadResource__42TResourceManager_Q24Anim15CSkeletonStream_FPCc");
    void Release(void* resource) __asm__("DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi");
    unsigned int LoadPak(const char* name, CLevel* level) __asm__("LoadResourcePakFile__42TResourceManager_Q24Anim15CSkeletonStream_FPcUi");
    void UnloadPak(unsigned int pak) __asm__("UnLoadResourcePakFile__42TResourceManager_Q24Anim15CSkeletonStream_FUi");
};

class CSkeletonResourceManager {
public:
    typedef CResourceHandle<CSkeletonResourceManager> Handle;

    Handle Get(const char* name) __asm__("LoadResource__40TResourceManager_Q25Morph12CMorphStream_FPCc");
    void Release(void* resource) __asm__("DelReference__40TResourceManager_Q25Morph12CMorphStream_FUi");
};

class CResourceCacheManager {
public:
    void FlushAnyResourcesNotInThePreCacheLists(CLevel* level)
        __asm__("FlushAnyResourcesNotInThePreCacheLists__21CResourceCacheManagerFP6CLevel");
};

// A file of files: an entry says where one starts and how long it is.
class CTreeFile {
public:
    struct Entry {
        int offset, size, field8, field12;
    };

    x_std::string name;
    x_std::vector<Entry> entries;   // 4
    const char* base;               // 20

    CTreeFile(const void* data);
    int FindFileByName(const char* name) const __asm__("FindFileByName__9CTreeFileCFPCc");
    const Entry& GetEntry(int index) const { return entries[index]; }
};

class CTreeFileManager {
public:
    void MountTree(const char* name, int, int, int) __asm__("MountTree__16CTreeFileManagerFPCcbUi");
    void UnmountTree(const char* name) __asm__("UnmountTree__16CTreeFileManagerFPCc");
    void SetFileExistsBehavior(bool searchTrees) __asm__("SetFileExistsBehavior__16CTreeFileManagerFb");
};

class CSoundManager {
public:
    AudioInstance* LoadAudioObject(int number, int) __asm__("LoadAudioObject__13CSoundManagerFi");
};

class CActorTypeInfo {
public:
    void AddReference(const CLevel* level) const __asm__("AddReference__14CActorTypeInfoCFPC6CLevel");
};

class CActorTypeList {
public:
    CActorTypeInfo* FindType(const char* name) const __asm__("FindType__14CActorTypeListCFPCc");
    CActorTypeInfo* AddTypeInfoFromFile(const char* name) __asm__("AddTypeInfoFromFile__14CActorTypeListFPCc");
};

class CGame {
public:
    char field0[200];
    CTreeFileManager* treeFiles;        // 200
    int field204;
    CSoundManager* sounds;              // 208
    char field212[8];
    CActorTypeList* actorTypes;         // 220
    char field224[36];

    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void KeepAlive();           // 80, INFERRED name

    void GetDataFileName(const char* name, char* path) const __asm__("GetDataFileName__5CGameCFPCcPc");
    const char* DataFileName(const char* name) const __asm__("DataFileName__5CGameCFPCc");
    void LogWarning(const char* format, ...) __asm__("LogWarning__5CGameFPCce");
};

class CDebugIF {
public:
    void Print(int channel, const char* format, ...) __asm__("Print__7CDebugIFiPCce");
};

class CLoadParticle {
public:
    int field0;
    const CTreeFile* tree;              // 4

    int LoadPartDef(CEffectSys& effects, const x_std::string& file, x_std::string& name)
        __asm__("LoadPartDef__13CLoadParticleFR10CEffectSysRQ25x_std6stringRQ25x_std6string");
    int LoadEmitDef(CEffectSys& effects, const x_std::string& file, x_std::string& name) __asm__("LoadEmitDef__13CLoadParticleFR10CEffectSysRQ25x_std6stringRQ25x_std6string");
    int LoadEffect(CEffectSys& effects, const x_std::string& file, x_std::string& name) __asm__("LoadEffect__13CLoadParticleFR10CEffectSysRQ25x_std6stringRQ25x_std6string");
    int LoadPartDef(CEffectSys& effects, char* text, int length, x_std::string& name)
        __asm__("LoadPartDef__13CLoadParticleFR10CEffectSysPciRQ25x_std6string");
    int LoadEmitDef(CEffectSys& effects, char* text, int length, x_std::string& name) __asm__("LoadEmitDef__13CLoadParticleFR10CEffectSysPciRQ25x_std6string");
    int LoadEffect(CEffectSys& effects, char* text, int length, x_std::string& name) __asm__("LoadEffect__13CLoadParticleFR10CEffectSysPciRQ25x_std6string");
};

struct CParticleContainer {
    int field0, field4;
    CEffectSys* effects;                // 8
    CLoadParticle* loader;              // 12
};

// The screen that shows while a level loads. INFERRED
class CLoadingScreen {
public:
    char field0[608];

#define SLOTS(n) virtual void Slot##n##0(); virtual void Slot##n##1(); virtual void Slot##n##2(); virtual void Slot##n##3(); \
    virtual void Slot##n##4(); virtual void Slot##n##5(); virtual void Slot##n##6(); virtual void Slot##n##7();
    SLOTS(1) SLOTS(2) SLOTS(3) SLOTS(4) SLOTS(5) SLOTS(6)
#undef SLOTS
    virtual void Start();               // 392
};

#include "game/vector3_fields.hpp"
#include "game/level.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8025A8A8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025A8D4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8025A8F0[] = "Filename not saved in release builds.";
}

extern "C" {
extern CGame* _g_Game;
extern CTextureResourceManager* _gTextureResourceManager;
extern CAnimResourceManager* _gAnimResourceManager;
extern CMeshResourceManager* gGeometryResourceManager;
extern CSkeletonResourceManager* gMorphResourceManager;
extern CResourceCacheManager* _gResourceCacheManager;
extern void* lbl_802A629C;
extern CDebugIF lbl_80309C00;
extern CDebugIF lbl_80309C01;
extern void* (*_STDIO_Open)(const char* name, const char* mode);
extern int (*_STDIO_FileLength)(void* file);
extern void (*_STDIO_Read)(void* file, void* data, int length);
extern void (*_STDIO_Close)(void* file);
extern int (*_STDIO_FileExists)(const char* name);
extern void (*_STDIO_Synchronize)();
void MoveOldBlocks__16CMemoryHierarchyFi(void* self, int);
AudioInstance* AAA_GetDefaultAudioInstance(int number);
int AAA_IsNotPrecacheCandidate(int number);
void AAA_FreeAudioObject(AudioInstance* sound);
extern const char lbl_8025A918[] = "";
// Nothing reads this one: it belongs to a function that the original linker removed.
extern const char lbl_8025A91C[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";
}

inline int FileExists(const char* name) { return _STDIO_FileExists(name); }

enum EResourceType {
    kTexture,
    kMesh,
    kAnim,
    kParticle,
    kEmitter,
    kEffect,
    kActorType,
    kSkeleton = 8,
    kUnknown,
    kResourceTypes = 9
};
enum { kMaxLists = 24 };

// One line of a list: a file, a sound, or a file of particles with the names in it.
struct CPreCacheEntry {
    int isPak;
    int isSound;
    int isTemporary;                    // 8
    int isInCommonList;                 // 12
    x_std::string file;                 // 16
    x_std::vector<int> temporary;       // 20: a flag for each name
    x_std::vector<x_std::string> names; // 36

    CPreCacheEntry() {}
    CPreCacheEntry(const CPreCacheEntry& other);
};

class CPreCacheManager {
    x_std::vector<CTextureResourceManager::Handle> textures;
    x_std::vector<CMeshResourceManager::Handle> meshes;             // 16
    x_std::vector<CAnimResourceManager::Handle> anims;              // 32
    x_std::vector<CSkeletonResourceManager::Handle> skeletons;      // 48
    x_std::vector<AudioInstance*> sounds;                           // 64
    x_std::vector<unsigned int> texturePaks;                        // 80
    x_std::vector<unsigned int> animPaks;                           // 96
    CLevel* level;                                                  // 112
    x_std::vector<CPreCacheEntry>* lists;                           // 116
    int listCount;                                                  // 120
    int memoryUsed[kResourceTypes];                                 // 124
    int loaded[kResourceTypes];                                     // 160

public:
    CPreCacheManager(CLevel* level);
    ~CPreCacheManager();
    void LoadPreCacheFiles(const x_std::strings& files);
    void LoadSoundResource(const x_std::string& name);
    void LoadPartDef(x_std::string& file);
    void LoadEmitDef(x_std::string& file);
    void LoadEffect(x_std::string& file);
    void LoadParticlePak(const x_std::string& file, const x_std::vector<x_std::string>& names);
    static EResourceType GetResourceTypeFromFileName(const x_std::string& name);
    int ParseInputPCL(const x_std::string& name);
    int ParseInputPCL(CPlainTextFileParser& parser);
    void ReleasePreCacheHandles();
    void FreeSoundResources();
    void LoadTexture(const x_std::string& name);
    void LoadMesh(const x_std::string& name);
    void LoadAnim(const x_std::string& name);
    void LoadSkeleton(const x_std::string& name);
    void LoadActorType(const x_std::string& name);
    x_std::string GetParticleName(x_std::string& file);
    int DoesFileExistInAPreCacheList(unsigned int hash);
};

// 0x80053C28 (380 bytes): __dt__16CPreCacheManagerFv
CPreCacheManager::~CPreCacheManager() {
    delete[] lists;
    while (!texturePaks.empty()) {
        _gTextureResourceManager->UnloadPak(texturePaks.back());
        texturePaks.pop_back();
    }
    while (!animPaks.empty()) {
        _gAnimResourceManager->UnloadPak(animPaks.back());
        animPaks.pop_back();
    }
    ReleasePreCacheHandles();
}

// 0x80053DA4 (3176 bytes): LoadPreCacheFiles__16CPreCacheManagerFRCQ25x_std7strings
void CPreCacheManager::LoadPreCacheFiles(const x_std::strings& files_) {
    x_std::strings files(files_);
    delete[] lists;
    lists = new x_std::vector<CPreCacheEntry>[kMaxLists];
    for (int type = 0; type < kResourceTypes; ++type) {
        memoryUsed[type] = 0;
        loaded[type] = 0;
    }
    bool hasCommonList = false;
    lbl_80309C00.Print(0, "************************\n");
    lbl_80309C00.Print(0, "Start pre cache.\n");
    lbl_80309C00.Print(0, "************************\n");
    listCount = 0;
    files.insert(0, "y:\\commontree.pcl");
    for (int i = 0; i < int(files.size()); ++i) {
        if (!ParseInputPCL(x_std::string(files[i]->data))) {
            if (i != 0) {
                _g_Game->LogWarning("Could Not Load All Pre-Cache Files. Pre-Cache aborted. ");
                delete[] lists;
                lists = 0;
                return;
            }
        } else if (i == 0) {
            hasCommonList = true;
        }
        if (listCount >= kMaxLists) {
            _g_Game->LogWarning("Too many pre-cache lists MAX = %d. ", kMaxLists);
            delete[] lists;
            lists = 0;
            return;
        }
    }
    if (hasCommonList) {
        // What the common list loads stays in memory, so the other lists skip it.
        for (int list = 1; list < listCount; ++list) {
            for (unsigned int i = 0; i < lists[list].size(); ++i) {
                for (unsigned int common = 0; common < lists[0].size(); ++common) {
                    if (lists[list][i].file == lists[0][common].file) {
                        lists[list][i].isInCommonList = 1;
                        break;
                    }
                }
            }
        }
    } else {
        files.erase(0, 1);
    }
    if (files.size() != 0)
        _gResourceCacheManager->FlushAnyResourcesNotInThePreCacheLists(level);

    bool hasTextures = false;
    bool hasStarted = false;
    for (int list = 0; list < listCount; ++list) {
        x_std::string treeName(*files[list]);
        treeName = treeName.substr(0, treeName.find(".", 0)) + "0.tre";
        char treePath[256];
        _g_Game->GetDataFileName(treeName.data, treePath);
        bool isMounted = false;
        if (FileExists(treePath)) {
            isMounted = true;
            _g_Game->treeFiles->MountTree(treePath, 0, 0, 0);
            _g_Game->treeFiles->SetFileExistsBehavior(false);
        }
        for (unsigned int i = 0; i < lists[list].size(); ++i) {
            if (!lists[list][i].isInCommonList) {
                char path[256];
                _g_Game->GetDataFileName(lists[list][i].file.data, path);
                x_std::string name(path);
                EResourceType type = GetResourceTypeFromFileName(name);
                lbl_80309C01.Print(0, "Pre-Cache %s\n", path);
                if (lists[list][i].isSound) {
                    LoadSoundResource(x_std::string(lists[list][i].file.data));
                } else if (!FileExists(path)) {
                    lbl_80309C00.Print(0, "Skipping missing resource %s.\n", path);
                    continue;
                } else if (lists[list][i].isPak) {
                    switch (type) {
                    case kTexture:
                        hasTextures = true;
                        texturePaks.push_back(_gTextureResourceManager->LoadPak(path, level));
                        ++loaded[kTexture];
                        break;
                    case kParticle:
                        LoadParticlePak(name, lists[list][i].names);
                        break;
                    case kAnim:
                        animPaks.push_back(_gAnimResourceManager->LoadPak(path, level));
                        ++loaded[kAnim];
                        break;
                    case kEmitter:
                    case kEffect:
                    default:
                        lbl_80309C01.Print(5, "Unknown Pre-Cache PAK file type [%s] ", name.data);
                        break;
                    }
                } else {
                    if (hasTextures && type != kTexture && !hasStarted) {
                        hasStarted = true;
                        reinterpret_cast<CLoadingScreen*>(level->m_worldActor)->Start();
                    }
                    switch (type) {
                    case kTexture:
                        LoadTexture(name);
                        hasTextures = true;
                        break;
                    case kMesh:
                        LoadMesh(name);
                        break;
                    case kAnim:
                        LoadAnim(name);
                        break;
                    case kSkeleton:
                        LoadSkeleton(name);
                        break;
                    case kParticle:
                        LoadPartDef(name);
                        break;
                    case kEmitter:
                        LoadEmitDef(name);
                        break;
                    case kEffect:
                        LoadEffect(name);
                        break;
                    case kActorType:
                        LoadActorType(name);
                        break;
                    default:
                        lbl_80309C01.Print(5, "Unknown Pre-Cache file type [%s] ", name.data);
                        break;
                    }
                }
            }
            _g_Game->KeepAlive();
            MoveOldBlocks__16CMemoryHierarchyFi(lbl_802A629C, 1);
            _STDIO_Synchronize();
        }
        _g_Game->treeFiles->SetFileExistsBehavior(true);
        if (isMounted && FileExists(treePath))
            _g_Game->treeFiles->UnmountTree(treePath);
        while (!lists[list].empty())
            lists[list].pop_back();
    }

    x_printf("**************************************************\n");
    x_printf("** Textures  Memory Used in PreCache   = %d  Count %d \n", memoryUsed[kTexture], loaded[kTexture]);
    x_printf("**************************************************\n");
    x_printf("** Geometry  Memory Used in PreCache   = %d  Count %d \n", memoryUsed[kMesh], loaded[kMesh]);
    x_printf("**************************************************\n");
    x_printf("** Animation Memory Used in PreCache   = %d  Count %d \n", memoryUsed[kAnim], loaded[kAnim]);
    x_printf("**************************************************\n");
    x_printf("** Particles Memory Used in PreCache   = %d  Count %d \n", memoryUsed[kParticle], loaded[kParticle]);
    x_printf("**************************************************\n");
    x_printf("** Emiiters  Memory Used in PreCache   = %d  Count %d \n", memoryUsed[kEmitter], loaded[kEmitter]);
    x_printf("**************************************************\n");
    x_printf("** Effects   Memory Used in PreCache   = %d  Count %d \n", memoryUsed[kEffect], loaded[kEffect]);
    x_printf("**************************************************\n");
    x_printf("** Actors    Memory Used in PreCache   = %d  Count %d \n", memoryUsed[kActorType], loaded[kActorType]);
    x_printf("**************************************************\n");
    x_printf("** Sound     Memory Used in PreCache   = %d  Count %d \n", memoryUsed[7], loaded[7]);
    x_printf("**************************************************\n");
    int memoryFree = x_TotalMemoryFree();
    x_printf("** Total Memory Free: %d   Num Current Allocs: %d\n", memoryFree, x_TotalAllocatedBlocks());
    x_printf("**************************************************\n");
    lbl_80309C00.Print(0, "************************\n");
    lbl_80309C00.Print(0, "End pre cache.\n");
    lbl_80309C00.Print(0, "************************\n");
    x_printf("Memory Free Before Deleting: %d\n", x_TotalMemoryFree());
    delete[] lists;
    lists = 0;
    x_printf("Memory Free After Deleting: %d\n", x_TotalMemoryFree());
}

// 0x80054A0C (308 bytes): LoadSoundResource__16CPreCacheManagerFRCQ25x_std6string
void CPreCacheManager::LoadSoundResource(const x_std::string& name) {
    int end = name.find("*sound", 0);
    if (end != -1) {
        x_std::string text = name.substr(0, end - 1);
        int number = x_atoi(text.data);
        AudioInstance* sound = AAA_GetDefaultAudioInstance(number);
        if (!sound) {
            sound = _g_Game->sounds->LoadAudioObject(number, 1);
            if (AAA_IsNotPrecacheCandidate(number))
                AAA_FreeAudioObject(sound);
            else
                sounds.push_back(sound);
        } else {
            _g_Game->LogWarning("Already loaded sound pre-cache entry.[%s] ", name.data);
        }
    } else {
        _g_Game->LogWarning("Bad sound pre-cache entry.[%s] ", name.data);
    }
    _STDIO_Synchronize();
    ++loaded[7];
}

// INFERRED (approved exception, see AGENTS.md): LoadPreCacheFiles prints "Memory Used in PreCache" for each type, but no code in the retail
// game adds to memoryUsed. The three loaders below keep a trace of a use of a member that left no instructions: probably this sum, with a
// memory counter that is empty in the release build. The name and the exact expression are guesses. It adds 0, so a port can drop it.
inline int MemoryNow() { return 0; }

// 0x80054B40 (180 bytes): LoadParticleResource__16CPreCacheManagerFRQ25x_std6string
void CPreCacheManager::LoadPartDef(x_std::string& file) {
    CEffectSys* effects = level->m_particles->effects;
    x_std::string name = GetParticleName(file);
    if (!level->m_particles->loader->LoadPartDef(*effects, file, name))
        _g_Game->LogWarning("PRE-Cache: cant load particle PARTICLE definition [%s] for [%s]", file.data, name.data);
    memoryUsed[kParticle] += MemoryNow();
    ++loaded[kParticle];
}

// 0x80054BF4 (180 bytes): LoadEmmiterResource__16CPreCacheManagerFRQ25x_std6string
void CPreCacheManager::LoadEmitDef(x_std::string& file) {
    CEffectSys* effects = level->m_particles->effects;
    x_std::string name = GetParticleName(file);
    if (!level->m_particles->loader->LoadEmitDef(*effects, file, name))
        _g_Game->LogWarning("PRE-Cache: cant load particle EMMITER definition [%s] for [%s]", file.data, name.data);
    memoryUsed[kEmitter] += MemoryNow();
    ++loaded[kEmitter];
}

// 0x80054CA8 (180 bytes): LoadEffectResource__16CPreCacheManagerFRQ25x_std6string
void CPreCacheManager::LoadEffect(x_std::string& file) {
    CEffectSys* effects = level->m_particles->effects;
    x_std::string name = GetParticleName(file);
    if (!level->m_particles->loader->LoadEffect(*effects, file, name))
        _g_Game->LogWarning("PRE-Cache: cant load particle EFFECT definition [%s] for [%s]", file.data, name.data);
    memoryUsed[kEffect] += MemoryNow();
    ++loaded[kEffect];
}

// 0x80054D5C (864 bytes): LoadParticlePakFile__16CPreCacheManagerFRQ25x_std6stringRQ25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__
void CPreCacheManager::LoadParticlePak(const x_std::string& file, const x_std::vector<x_std::string>& names) {
    void* stream = _STDIO_Open(file.data, "rb");
    if (stream) {
        int length = _STDIO_FileLength(stream);
        char* data = static_cast<char*>(Allocate(length, &lbl_8025A918[0], 0));
        _STDIO_Read(stream, data, length);
        _STDIO_Close(stream);
        {
            CTreeFile tree(data);
            CEffectSys* effects = level->m_particles->effects;
            CLoadParticle* loader = level->m_particles->loader;
            x_std::string name;
            x_std::string definition;
            loader->tree = &tree;
            for (unsigned int i = 0; i < names.size(); ++i) {
                char path[256];
                name = names[i];
                definition = GetParticleName(name);
                _g_Game->GetDataFileName(name.data, path);
                int index = tree.FindFileByName(path);
                if (index >= 0) {
                    CTreeFile::Entry entry;
                    CTreeFile::Entry& found = entry;
                    found = tree.GetEntry(index);
                    char* text = reinterpret_cast<char*>(entry.offset + reinterpret_cast<int>(data));
                    int textLength = entry.size;
                    switch (GetResourceTypeFromFileName(name)) {
                    case kParticle:
                        if (!loader->LoadPartDef(*effects, text, textLength, definition))
                            _g_Game->LogWarning("PRE-Cache: PAK file loader couldn't load particle PARTICLE definition [%s] from [%s]", definition.data, file.data);
                        break;
                    case kEmitter:
                        if (!loader->LoadEmitDef(*effects, text, textLength, definition))
                            _g_Game->LogWarning("PRE-Cache: PAK file loader couldn't load particle EMMITER definition [%s] from [%s]", definition.data, file.data);
                        break;
                    case kEffect:
                        if (!loader->LoadEffect(*effects, text, textLength, definition))
                            _g_Game->LogWarning("PRE-Cache: PAK file loader couldn't load particle EFFECT definition [%s] from [%s]", definition.data, file.data);
                        break;
                    default:
                        lbl_80309C00.Print(0, "Couldn't figure out the type of particle [%s] is in PAK file [%s] ", name.data, file.data);
                        break;
                    }
                } else {
                    _g_Game->LogWarning("Unable to find particle file [%s] in particle PAK file [%s]!", name.data, file.data);
                }
            }
            loader->tree = 0;
        }
        Free(data);
    }
}

#pragma implementation
#pragma interface

// 0x80055960 (264 bytes): __ct__Q25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__FRCQ25x_std60vector_Q25x_std6string_Q25x_std26allocator_Q25x_std6string__
inline CPreCacheEntry::CPreCacheEntry(const CPreCacheEntry& other)
    : isPak(other.isPak), isSound(other.isSound), isTemporary(other.isTemporary), isInCommonList(other.isInCommonList),
      file(other.file), temporary(other.temporary), names(other.names) {}

// 0x80055A68 (140 bytes): __ct__16CPreCacheManagerFP6CLevel
inline CPreCacheManager::CPreCacheManager(CLevel* level_) : level(level_), lists(0) {}

// 0x80055AF4 (220 bytes): ReleasePreCacheHandles__16CPreCacheManagerFv
inline void CPreCacheManager::ReleasePreCacheHandles() {
    while (!textures.empty())
        textures.pop_back();
    while (!meshes.empty())
        meshes.pop_back();
    while (!anims.empty())
        anims.pop_back();
    while (!skeletons.empty())
        skeletons.pop_back();
    FreeSoundResources();
}

// 0x80055BD0 (168 bytes): FreeSoundResources__16CPreCacheManagerFv
inline void CPreCacheManager::FreeSoundResources() {
    for (unsigned int i = 0; i < sounds.size(); ++i)
        AAA_FreeAudioObject(sounds[i]);
    while (!sounds.empty())
        sounds.pop_back();
}

// 0x80055C78 (96 bytes): LoadTextureResource__16CPreCacheManagerFRCQ25x_std6string
inline void CPreCacheManager::LoadTexture(const x_std::string& name) {
    CTextureResourceManager::Handle handle = _gTextureResourceManager->Get(name.data);
    textures.push_back(handle);
    ++loaded[kTexture];
}

// 0x80055CD8 (108 bytes): LoadGeometryResource__16CPreCacheManagerFRCQ25x_std6string
inline void CPreCacheManager::LoadMesh(const x_std::string& name) {
    CMeshResourceManager::Handle handle = gGeometryResourceManager->Get(name.data, 0, 0, 0);
    meshes.push_back(handle);
    ++loaded[kMesh];
}

// 0x80055D44 (96 bytes): LoadAnimationResource__16CPreCacheManagerFRCQ25x_std6string
inline void CPreCacheManager::LoadAnim(const x_std::string& name) {
    CAnimResourceManager::Handle handle = _gAnimResourceManager->Get(name.data);
    anims.push_back(handle);
    ++loaded[kAnim];
}

// 0x80055DA4 (96 bytes): LoadMorphResource__16CPreCacheManagerFRCQ25x_std6string
inline void CPreCacheManager::LoadSkeleton(const x_std::string& name) {
    CSkeletonResourceManager::Handle handle = gMorphResourceManager->Get(name.data);
    skeletons.push_back(handle);
    ++loaded[kSkeleton];
}

// 0x80055E04 (144 bytes): LoadActorResource__16CPreCacheManagerFRCQ25x_std6string
inline void CPreCacheManager::LoadActorType(const x_std::string& name) {
    if (!_g_Game->actorTypes->FindType(name.data)) {
        CActorTypeInfo* info = _g_Game->actorTypes->AddTypeInfoFromFile(name.data);
        if (!info)
            _g_Game->LogWarning("PRE-Cache: Cant load actor type for [%s]", name.data);
        else
            info->AddReference(level);
    }
    ++loaded[kActorType];
}

// 0x80055E94 (176 bytes): GetParticleName__16CPreCacheManagerFRQ25x_std6string
inline x_std::string CPreCacheManager::GetParticleName(x_std::string& file) {
    x_std::string name = file.substr(file.find("\\particle\\", 0) + 10, npos__Q25x_std6string);
    name.CutAt(name.find(".", 0));
    return name;
}

// 0x800550BC (472 bytes): GetResourceTypeFromFileName__16CPreCacheManagerFRCQ25x_std6string
EResourceType CPreCacheManager::GetResourceTypeFromFileName(const x_std::string& name) {
    unsigned int dot = name.find(".", 0);
    if (dot != npos__Q25x_std6string) {
        const char* extension = name.data + dot + 1;
        if (!x_strcmp(extension, "tgax") || !x_strcmp(extension, "bmpx") || !x_strcmp(extension, "tpk"))
            return kTexture;
        if (!x_strcmp(extension, "mtf") || !x_strcmp(extension, "atf"))
            return kMesh;
        if (!x_strcmp(extension, "anm") || !x_strcmp(extension, "amc") || !x_strcmp(extension, "apk"))
            return kAnim;
        if (!x_strcmp(extension, "msf"))
            return kSkeleton;
        if (!x_strcmp(extension, "parx") || !x_strcmp(extension, "ppk"))
            return kParticle;
        if (!x_strcmp(extension, "emi"))
            return kEmitter;
        if (!x_strcmp(extension, "eff"))
            return kEffect;
        if (!x_strcmp(extension, "atr"))
            return kActorType;
    }
    return kUnknown;
}

// 0x80055294 (224 bytes): ParseInputPCL__16CPreCacheManagerFRCQ25x_std6string
int CPreCacheManager::ParseInputPCL(const x_std::string& name) {
    const x_std::string& path = x_std::string(_g_Game->DataFileName(name.data));
    CPlainTextFileParser parser(path.data);
    if (parser.HasFile())
        return ParseInputPCL(parser);
    return 0;
}

// 0x80055374 (1516 bytes): ParseInputPCL__16CPreCacheManagerFR20CPlainTextFileParser
int CPreCacheManager::ParseInputPCL(CPlainTextFileParser& parser) {
    parser.GetNext();
    if (parser == "PF") {
        while (parser.GetNext()) {
            if (parser == "PR") {
                int isTemporary = 0;
                x_std::string file(parser.Token().name);
                file.ToLower();
                parser.GetNext();
                if (parser == "ST")
                    isTemporary = !x_strcmp(parser.Token().name, "T");
                if (file.find("data\\levels\\", 0) != npos__Q25x_std6string && file.find(".mtf", 0) != npos__Q25x_std6string) {
                    lbl_80309C01.Print(0, "Ignoreing pre-cache item for level mtf");
                } else {
                    CPreCacheEntry entry;
                    entry.isInCommonList = 0;
                    entry.isSound = 0;
                    entry.isPak = 0;
                    entry.file = file;
                    entry.isTemporary = isTemporary;
                    lists[listCount].push_back(entry);
                }
            }
            if (parser == "SITEM") {
                int isTemporary = 0;
                x_std::string file(parser.Token().name);
                file.ToLower();
                parser.GetNext();
                if (parser == "ST")
                    isTemporary = !x_strcmp(parser.Token().name, "T");
                CPreCacheEntry entry;
                entry.isInCommonList = 0;
                entry.isPak = 0;
                entry.isSound = 1;
                entry.file = file;
                entry.isTemporary = isTemporary;
                lists[listCount].push_back(entry);
            }
            if (parser == "PRSL") {
                CPreCacheEntry entry;
                entry.isPak = 1;
                entry.isInCommonList = 0;
                entry.isSound = 0;
                entry.file = parser.Token().name;
                entry.isTemporary = 0;
                int count = parser.Token().count;
                for (int i = 0; i < count; ++i) {
                    parser.GetNext();
                    if (parser == "SI") {
                        x_std::string file(parser.Token().name);
                        file.ToLower();
                        parser.GetNext();
                        int isTemporary = 0;
                        if (parser == "ST") {
                            if (!x_strcmp(parser.Token().name, "T"))
                                isTemporary = 1;
                            else
                                isTemporary = 0;
                        }
                        entry.names.push_back(file);
                        entry.temporary.push_back(isTemporary);
                    } else {
                        x_printf("Bad Token Count in %s \n", parser.Token().name);
                        return 0;
                    }
                }
                lists[listCount].push_back(entry);
            }
        }
    }
    ++listCount;
    return 1;
}

// The inline functions after this point belong to this file: normal functions in the order of their definitions.
// 0x80055F44 (280 bytes): DoesFileExistInAPreCacheList__16CPreCacheManagerFUi
inline int CPreCacheManager::DoesFileExistInAPreCacheList(unsigned int hash) {
    if (lists) {
        for (int list = 0; list < listCount; ++list) {
            for (unsigned int i = 0; i < lists[list].size(); ++i) {
                char path[256];
                _g_Game->GetDataFileName(lists[list][i].file.data, path);
                if (x_crc32(path, x_strlen(path), 0) == hash)
                    return 1;
            }
        }
    }
    return 0;
}

extern "C" {
// 0x8005605C (296 bytes): ExpandChoices__FRQ25x_std7stringsPCc
// Makes one text for each choice: "a<b><c>" gives "ab" and "ac".
// Name INFERRED (not recovered): describes what the code does.
inline int ExpandChoices__FRQ25x_std7stringsPCc(x_std::strings& list, const char* text) {
    list.clear();
    const char* choice = x_strchr(text, '<');
    while (choice) {
        char buffer[100];
        char* out = buffer;
        bool inOther = false;
        bool inChoice = false;
        for (const char* in = text; *in; ++in) {
            if (inChoice) {
                if (*in == '>')
                    inChoice = false;
                else
                    *out++ = *in;
            } else if (inOther) {
                if (*in == '>')
                    inOther = false;
            } else if (in == choice) {
                inChoice = true;
            } else if (*in == '<') {
                inOther = true;
            } else {
                *out++ = *in;
            }
        }
        *out = 0;
        list.push_back(buffer);
        choice = x_strchr(choice + 1, '<');
    }
    return list.size() != 0;
}
}

extern "C" {
// Constants that no code reads: a debug message of a shared header, and two of functions that the original linker removed.
extern const char lbl_8025B0AC[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_8025B0D4[] = "rb";
extern const float lbl_8025B0D8 = 0.0f;
}
