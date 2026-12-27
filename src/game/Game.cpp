// Vexx (GJXP51) - QuagMain and the CGame main loop
#pragma implementation "game_class.hpp"
// INFERRED: the file name, from the class.
// Range: 0x8003FAC8 - 0x8004448C (18884 bytes, 126 functions)
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" {
extern char* m_EmptyData__Q25x_std6string;
void Delete__Q25x_std6stringFv(void*);
}
namespace x_std {
struct string {
    char* name;
    string() : name(m_EmptyData__Q25x_std6string) {}
    string(const string&);
    string(const char*);
    string& operator=(const string&);
    string& operator+=(const string&);
    ~string() {
        if (name != m_EmptyData__Q25x_std6string)
            Delete__Q25x_std6stringFv(this);
    }
};
}
struct PendingLevelName {
    x_std::string file;
    unsigned char dead, allowOthers;
};
struct PendingLevelNames { void* spare; PendingLevelName* begin; PendingLevelName* end; };
// CGame::CLevelCreationInfo: the level to load next and how to push it.
struct LevelCreationInfo {
    x_std::string file;
    unsigned reload, updated, allowOthers, dead, portalTarget;
    unsigned swapWithPrevious, moveToBottom, showLoading, rendered;
    x_std::string start;
    unsigned flags;

    LevelCreationInfo() {
        reload = 1;
        updated = 1;
        allowOthers = 0;
        dead = 0;
        swapWithPrevious = 0;
        moveToBottom = 0;
        showLoading = 1;
        rendered = 0;
        portalTarget = 0;
        flags = 0;
    }
};
extern "C" {
void push_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCP6CLevel(void*, void*);
void platform_level_set_dead(void*, int);
void SetAllowsOthersToUpdate__6CLevelFi(void*, int);
}
extern "C" {
void MakeConnectionDetails__Q220CControllerLinkCause8CDetailsFUi(void*);
}
extern "C" {
int x_strcmp__FPCcT0(const char*, const char*);
void Update__13CSoundManagerFP5CGameP6CLevel(void*, void*, void*);
}
extern "C" {
char** erase__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FPP6CLevel(void*, char**);
void DeleteLevel__5CGameFP6CLevel(void*, void*, int, int, int);
}
extern "C" {
void __as__Q25x_std6stringFRCQ25x_std6string(void*, const void*);
unsigned int find_last_of__Q25x_std6stringCFPCcUi(void*, const char*, unsigned int);
void erase__Q25x_std6stringFUiUi(void*, unsigned int, unsigned int);
void x_format__Q25x_std6stringFPCce(void*, const char*, ...);
extern const unsigned int npos__Q25x_std6string;
extern const char text_802596D0[] __asm__("lbl_802596D0");
extern const char text_802596D4[] __asm__("lbl_802596D4");
}
struct RecoveryNamePair { char* first; char* second; };
struct RecoveryNameList { void* pad; RecoveryNamePair* begin; RecoveryNamePair* end; };
struct RecoveryLevelArray { void* spare; char** begin; char** end; int size() const { return end - begin; } char** slot(unsigned i) {return begin+i;} char* at(int i) const { char** p=begin+i; return *p; } };
struct RecoveryGameLevels { char pad[8]; RecoveryLevelArray active; inline RecoveryLevelArray* levels() { return &active; } };
struct RecoveryGamePending { char pad[24]; RecoveryLevelArray pending; inline RecoveryLevelArray* levels() { return &pending; } };
extern "C" {
int __ct__14CMemoryMonitorFiiii(void*, int, int, int, int);
int __dt__14CMemoryMonitorFv(void*, int);
}
extern "C" {
int HistoryItemValue__5CGameFUi(char*, void*);
int Set__10CHistoriesFUiiii(void*, void*, int);
int Add__10CHistoriesFUii(void*, void*, int);
void TriggerHistoryLinksInLevels__5CGameFUiiP6CLevel(char*, void*, int, int);
}
extern "C" {
int x_strlen__FPCc(const char*);
int compare__Q25x_std6stringCFPCc(void*, const char*);
void x_to_lower__Q25x_std6stringFv(void*);
extern const char text_80259668[] __asm__("lbl_80259668");
extern const char lbl_80259344[];
}
extern "C" {
extern const char lbl_80259618[];
char* platform_initial_game_filename(void*, void*);
int x_printf__FPCce(const char*, ...);
}
extern "C" {
extern float lbl_80259B80;
struct TimeSettings { int field0; float timeScale; int field8; };
extern TimeSettings Time__13DebugSettings;
}
extern "C" {
void* __ct__10CHistoriesFPCc(void*, char*);
void __dt__10CHistoriesFv(void*, int);
}
extern "C" {
void platform_level_standby(void*, int);
void TriggerLinks__6CLevelFsP6CActorPCv(void*, int, int, void*);
}
class CRenderer {};  // has no fields
extern "C" {
CRenderer lbl_803038D8;  // the renderer of the game. INFERRED: the type, from the functions that get its address
// The full path that DataFileName returned last. In the original it is a static variable of that function (FullName).
char platform_full_name[288];
}
extern "C" {
void* platform_navlink_ctor(void*);
}
extern "C" {
void* __ct__Q25x_std6stringFPCc(void*, const char*);
}
extern "C" {
int NormalizePath__5CGameFRQ25x_std6string(char**);
}
struct RecoveredSafePointer { void* p; operator bool() const { return p != 0; } };
extern "C" {
void Reset__10CHistoriesFi(void*);
int Value__10CHistoriesFUi(void*, void*);
int TotalSavedItems__10CHistoriesFv(void*);
}
extern "C" {
char* x_data__Q25x_std6stringFv(void*);
void x_resize__Q25x_std6stringFUi(void*, unsigned int);
}
extern "C" {
void ENG_GetResolution__FRiRi(int&, int&);
void CompactAllGroups__11CTextGroupsFv(void*);
void LoadAllGroups__11CTextGroupsFv(void*);
}
extern "C" {
extern const char text_80259694[] __asm__("lbl_80259694");
}
extern "C" {
void* __ct__6CLevelFPCc(void*, void*);
}
extern "C" {
void* __ct__6CDeityFPCcPCc(void*, const char*, const char*);
}
extern "C" {
void* __as__Q25x_std6stringFPCc(void*, const char*);
}
extern "C" {
void* __nw__19CGameClassAllocatorUi(unsigned int);
}
extern "C" {
void* __nw__FUi(unsigned int);
}
extern "C" {
void* __ct__5CPathFv(void*);
}
extern "C" {
void* __ct__9CPathNodeFv(void*);
}
extern "C" {
void* __ct__8CNavNodeFv(void*);
}
extern "C" {
void* __ct__8CNavDataFv(void*);
}
extern "C" {
void* __ct__9CMaterialFPCc(void*, void*);
}
extern "C" {
void* __nw__17CActorModeDetailsFUi(unsigned int);
}
extern "C" {
void* __ct__17CActorModeDetailsFv(void*);
}
extern "C" {
void HandleFirstChanceGameInitialization__Fv();
}
extern "C" {
void CreatePredefinedCause__10CLinkCauseFPCc(void*);
void CreatePredefinedEvent__10CLinkEventFPCc(void*);
void CreatePredefinedConditional__16CLinkConditionalFPCc(void*);
void SetStandby__6CLevelFi(void*, int);
void clear__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__Fv(void*);
}

#include "game/game_class.hpp"

class CActor {
public:
    void HandleSpawnedParticle(void*);
};

class CPortalManager {
public:
    void Initialize();
};

extern "C" {
void ShowSplashScreen__Fv();
void ENG_PageFlip__Fv();
void ENG_BeginRenderMode__Fv();
void ENG_EndRenderMode__Fv();
// 0x8003FAC8 (696 bytes): QuagMain__FiPPc
void ENG_Activate__Fiiii(int, int, int, int);
struct HostLayout { char prefix[16]; int locale; };
struct AudioLayout { char prefix[20]; void* vtable; };
struct MaterialLayout {
    char prefix[8];
    char* current;
    char reserved[12608];
    void* vtable;
};
struct FogLayout { char prefix[68]; void* vtable; };
struct ActorLayout {
    char prefix[552];
    int active;
    char reserved[52];
    void* vtable;
};
struct FingeredLevelLayout { char prefix[228]; const char* fileName; };
struct StringHeader { unsigned length, capacity; };
struct StringIndex { void* spare; int* begin; int* end; };
struct StringGroupLayout { void* header; StringIndex index; };
struct GameLayout {
    void* current;
    void* system;
    char active[16], pending[16];
    char* root;
    LevelCreationInfo creation;
    char* filename;
    char* title;
    char names[16], listeners[16];
    unsigned delta;
    union { unsigned time; float elapsed; };
    union { unsigned scale; float levelTime; };
    unsigned state, rate;
    char* host;
    char* config;
    void* values;
    void* fonts;
    struct Timer { unsigned high, low; } timer;
    union { void* resource; RecoveredSafePointer histories; };
    float nearPlane;
    unsigned flags;
    float farPlane;
    unsigned char color[4];
    void* language;
    void* files;
    void* memory;
    void* sound;
    void* input;
    int locale;
    void* renderer;
    char enabled, paused, headless, unused;
    char* message;
    struct Counters { unsigned a, b, c; } counters;
    char pad[16];
    void* vtable;
};
struct LevelLayout {
    char prefix[44];
    char* filename;
    int id;
    char reserved[20];
    unsigned flags, flags2;
    char environment[316];
    float time;
    char reserved2[68];
    void* actors;
    char reserved3[312];
    int state;
    char tail[72];
    void* vtable;
};
struct GameConfigLayout {
    char prefix[8];
    int width, height;
    char reserved[12];
    int mode;
    char tail[76];
    void* vtable;
};
int g_isQuitting __attribute__((aligned(8))) = 0;  // ends the main loop. INFERRED: the name, and that it belongs to this file (0x802A4A10)
char* _g_Game __attribute__((aligned(8))) = 0;
extern void* _g_pMaterialManager;
extern char* lbl_802A629C;
extern char* lbl_802A62A0;
void __ct__4viewFv(void*);
void SetZLimits__4viewff(void*, float, float);
void SetViewport__4viewiiii(void*, int, int, int, int);
void BeginGameAllocators__Fv();
void platform_system_install();
void Install__13CInputManagerFv();
void platform_profiler_install();
void Install__21CResourceCacheManagerFii(int, int);
void Install__25CAnimationResourceManagerFv();
void Install__21CMorphResourceManagerFv();
void Install__23CTextureResourceManagerFv();
void Install__24CGeometryResourceManagerFv();
char* MakeGame();
void Install__15CPostProcessingFii(int, int);
void Install__5CFontFv();
void Install__21UncompressedAnimationFUiUi(unsigned, unsigned);
void x_GetHeapLimits__FPPvPPv(int*, int*);
void x_GetFirstFreeBlock__FPPvPiPi();
void x_GetNextFreeBlock__FPvPPvPiPi();
void SetFreeBlockFunctions__14CMemoryMonitorFPFPPvPiPi_vPFPvPPvPiPi_v(void*, void (*)(), void (*)());
void Update__14CMemoryMonitorFii(void*, int, int);
void Update__13CInputManagerFv();
void Update__7CSystemFv();
void DoUpdate__5CGameFv(char*);
void Render__14CMemoryMonitorFiiiii(void*, int, int, int, int, int);
void Render__5CFontFPC6CLeveli(void*, int);
void ENG_SetActiveView__FRC4view(void*);
int ENG_GetPageFlipCount();
void SetFrame__16CMemoryHierarchyFUi(void*, int);
void MoveOldBlocks__16CMemoryHierarchyFi(void*, int);
void platform_post_remove();
void Remove__5CFontFv();
void platform_profiler_remove();
void Remove__13CInputManagerFv();
void Remove__7CSystemFv();
void Remove__21CResourceCacheManagerFv();
void Remove__25CAnimationResourceManagerFv();
void Remove__21CMorphResourceManagerFv();
void Remove__23CTextureResourceManagerFv();
void Remove__24CGeometryResourceManagerFv();
void Remove__21UncompressedAnimationFv();
void ENG_Deactivate__Fv();
void __dt__4viewFv(void*, int);
int QuagMain__FiPPc(int, char**) {
    struct Slot { short offset, pad; void (*call)(void*); };
    struct IntSlot { short offset, pad; void (*call)(void*, int); };
    ENG_Activate__Fiiii(640, 480, 1, 0xc0000);
    ShowSplashScreen__Fv();
    unsigned view[110];
    __ct__4viewFv(view);
    int width, height;
    ENG_GetResolution__FRiRi(width, height);
    SetZLimits__4viewff(view, 0.25f, 10000.0f);
    SetViewport__4viewiiii(view, 0, 0, width, height);
    BeginGameAllocators__Fv();
    platform_system_install();
    Install__13CInputManagerFv();
    platform_profiler_install();
    Install__21CResourceCacheManagerFii(0, 0);
    Install__25CAnimationResourceManagerFv();
    Install__21CMorphResourceManagerFv();
    Install__23CTextureResourceManagerFv();
    Install__24CGeometryResourceManagerFv();
    _g_Game = MakeGame();
    Install__15CPostProcessingFii(width, height);
    IntSlot* init = (IntSlot*)((GameLayout*)_g_Game)->vtable;
    init[2].call(_g_Game + init[2].offset, 0);
    Slot* table = (Slot*)((AudioLayout*)lbl_802A62A0)->vtable;
    table[10].call(lbl_802A62A0 + table[10].offset);
    Install__5CFontFv();
    Install__21UncompressedAnimationFUiUi(32, 65536);
    int first, second;
    x_GetHeapLimits__FPPvPPv(&first, &second);
    SetFreeBlockFunctions__14CMemoryMonitorFPFPPvPiPi_vPFPvPPvPiPi_v(&lbl_803038D8, x_GetFirstFreeBlock__FPPvPiPi, x_GetNextFreeBlock__FPvPPvPiPi);
    Update__14CMemoryMonitorFii(&lbl_803038D8, 1, 0);
    while (!g_isQuitting) {
        Update__13CInputManagerFv();
        Update__7CSystemFv();
        DoUpdate__5CGameFv(_g_Game);
        Update__14CMemoryMonitorFii(&lbl_803038D8, 1, 0);
        ENG_BeginRenderMode__Fv();
        Slot* game = (Slot*)((GameLayout*)_g_Game)->vtable;
        game[4].call(_g_Game + game[4].offset);
        char* materials = (char*)_g_pMaterialManager;
        Slot* material = (Slot*)((MaterialLayout*)materials)->vtable;
        material[16].call(materials + material[16].offset);
        Render__14CMemoryMonitorFiiiii(&lbl_803038D8, 1, 99999, 99999, 99999, 99999);
        Render__5CFontFPC6CLeveli(0, 1);
        ENG_EndRenderMode__Fv();
        ENG_SetActiveView__FRC4view(view);
        ENG_PageFlip__Fv();
        SetFrame__16CMemoryHierarchyFUi(lbl_802A629C, ENG_GetPageFlipCount());
        MoveOldBlocks__16CMemoryHierarchyFi(lbl_802A629C, 0);
    }
    if (_g_Game) {
        IntSlot* destroy = (IntSlot*)((GameLayout*)_g_Game)->vtable;
        destroy[1].call(_g_Game + destroy[1].offset, 3);
    }
    _g_Game = 0;
    platform_post_remove();
    Remove__5CFontFv();
    platform_profiler_remove();
    Remove__13CInputManagerFv();
    Remove__7CSystemFv();
    Remove__21CResourceCacheManagerFv();
    Remove__25CAnimationResourceManagerFv();
    Remove__21CMorphResourceManagerFv();
    Remove__23CTextureResourceManagerFv();
    Remove__24CGeometryResourceManagerFv();
    Remove__21UncompressedAnimationFv();
    ENG_Deactivate__Fv();
    __dt__4viewFv(view, 2);
    return 0;
}
}

extern "C" {
// 0x8003FD80 (100 bytes): __sinit_Game_cpp
int __sinit_Game_cpp(int mode, unsigned int kind) { if (kind == 65535) { if (mode) return __ct__14CMemoryMonitorFiiii(&lbl_803038D8, 600, 3, -1, -1); else return __dt__14CMemoryMonitorFv(&lbl_803038D8, 2); } return mode; }
}

extern "C" {
// 0x8003FDE4 (32 bytes): InstallGameAllocator__Fv
// Name INFERRED (not recovered): describes what the code does.
void InstallGameAllocator__Fv() {
    HandleFirstChanceGameInitialization__Fv();
}
}

extern "C" {
// 0x8003FE04 (44 bytes): _GLOBAL__I_Game_cpp
int _GLOBAL__I_Game_cpp() { return __sinit_Game_cpp(1, 65535); }
}

extern "C" {
// 0x8003FE30 (44 bytes): _GLOBAL__D_Game_cpp
int _GLOBAL__D_Game_cpp() { return __sinit_Game_cpp(0, 65535); }
}

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802592AC[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_802592D4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80259300[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8025931C[] = "Filename not saved in release builds.";
extern const char lbl_80259344[] = "";
// Debug text of a memory manager header; the release build does not use it.
extern const char lbl_80259348[] = "***** Heap report requested, but not supported with Main Heap Memory Manager. *****\n";
}

extern "C" {
// 0x8003FE5C (872 bytes): __ct__5CGameFPCc
void __dt__14CActorTypeListFv(void*, int);
void __dt__13CSoundManagerFv(void*, int);
void __dt__18CMemoryUnitManagerFv(void*, int);
void __dt__16CTreeFileManagerFv(void*, int);
void __dt__11CTextGroupsFv(void*, int);
void __dt__6CFontsFv(void*, int);
void __dt__20CActorInstanceValuesFv(void*, int);
void __dt__9CHostInfoFv(void*, int);
void __dt__19CIndexedStringGroupFv(void*, int);
extern char __vt__5CGame[];
extern char* m_EmptyData__Q25x_std6string;
void PopLevels__5CGameFv(RecoveryGameLevels*);
void RemoveDeadLevels__5CGameFv(RecoveryGameLevels*);
void pop_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__Fv(void*);
void ShutDown__13CSoundManagerFv(void*);
void Delete__Q25x_std6stringFv(void*);
void __builtin_delete(void*);
void __dt__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__Fv(void*, int);
void __dt__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__Fv(void*, int);
void __dt__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__Fv(void*, int);
void* __ct__9CHostInfoFv(void*);
void* __ct__16CGameControllersFv(void*);
void* __ct__11CTextGroupsFv(void*);
void* platform_fonts_ctor(void*);
void* __ct__19CIndexedStringGroupFv(void*);
void* platform_tree_files_ctor(void*);
void* __ct__18CMemoryUnitManagerFv(void*);
void* __ct__13CSoundManagerFv(void*);
void* __ct__14CActorTypeListFPCc(void*, int);
void* platform_actor_values_ctor(void*);
void __ct__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCQ25x_std19allocator_P6CLevel_(void*, void*);
void __ct__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__FRCQ25x_std34allocator_Q25CGame13CPendingLevel_(void*, void*);
void __ct__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__FRCQ25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad_(void*, void*);
LevelCreationInfo* __ct__Q25CGame18CLevelCreationInfoFv(LevelCreationInfo*);
void reserve__Q25x_std6stringFUi(void*, unsigned);
void reserve__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FUi(void*, int);
void reserve__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__FUi(void*, int);
void reserve__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__FUi(void*, int);
// Frees the current resource and takes ownership of the new one.
inline void resetResource(GameLayout* game, void* resource) {
    if (game->resource) __dt__10CHistoriesFv(game->resource, 3);
    game->resource = resource;
}
// The zero of the constructor. The compiler must not see its value: retail reads it from memory.
extern const unsigned s_zeroSeconds __asm__("lbl_802593A0") = 0;  // 0.0f
extern const unsigned lbl_802593A0;
// Layout inferred from the constructor and cleanup accesses.
GameLayout* __ct__5CGameFPCc(GameLayout* self, const char* title) {
    char allocators[4];
    self->vtable = __vt__5CGame;
    self->system = 0;
    __ct__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCQ25x_std19allocator_P6CLevel_(self->active, allocators);
    __ct__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCQ25x_std19allocator_P6CLevel_(self->pending, allocators + 1);
    new (&self->root) x_std::string;
    __ct__Q25CGame18CLevelCreationInfoFv(&self->creation);
    new (&self->filename) x_std::string;
    new (&self->title) x_std::string;
    __ct__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__FRCQ25x_std34allocator_Q25CGame13CPendingLevel_(self->names, allocators + 2);
    __ct__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__FRCQ25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad_(self->listeners, allocators + 3);
    self->host = 0;
    self->config = 0;
    void** valuesSlot = &self->values;
    self->values = 0;
    self->fonts = 0;
    self->resource = 0;
    self->language = 0;
    self->files = 0;
    self->memory = 0;
    self->sound = 0;
    self->input = 0;
    self->renderer = 0;
    new (&self->message) x_std::string;
    self->delta = lbl_802593A0;
    self->state = 0;
    __as__Q25x_std6stringFPCc(&self->root, lbl_80259344);
    self->time = lbl_802593A0;
    GameLayout::Timer timer = {0, 0};
    self->timer = timer;
    self->scale = lbl_802593A0;
    self->paused = 0;
    self->current = 0;
    resetResource(self, 0);
    self->rate = lbl_802593A0;
    self->headless = 0;
    self->farPlane = 1.0f;
    self->color[0] = 255;
    self->color[1] = 255;
    self->color[2] = 255;
    self->color[3] = 255;
    self->nearPlane = 75.0f;
    self->flags = 0x05035000;
    void* host = __ct__9CHostInfoFv(__nw__FUi(20));
    if (self->host) __dt__9CHostInfoFv(self->host, 3);
    self->host = (char*)host;
    void* input = __ct__16CGameControllersFv(__nw__FUi(28));
    __builtin_delete(self->input);
    self->input = input;
    __as__Q25x_std6stringFPCc(&self->title, title);
    void* language = __ct__11CTextGroupsFv(__nw__FUi(16));
    if (self->language) __dt__11CTextGroupsFv(self->language, 3);
    self->language = language;
    void* fonts = platform_fonts_ctor(__nw__FUi(16));
    if (self->fonts) __dt__6CFontsFv(self->fonts, 3);
    self->fonts = fonts;
    void* system = __ct__19CIndexedStringGroupFv(__nw__FUi(20));
    if (self->system) __dt__19CIndexedStringGroupFv(self->system, 3);
    self->system = system;
    void* files = platform_tree_files_ctor(__nw__FUi(112));
    if (self->files) __dt__16CTreeFileManagerFv(self->files, 3);
    self->files = files;
    void* memory = __ct__18CMemoryUnitManagerFv(__nw__FUi(300));
    if (self->memory) __dt__18CMemoryUnitManagerFv(self->memory, 3);
    self->memory = memory;
    void* sound = __ct__13CSoundManagerFv(__nw__FUi(12));
    if (self->sound) __dt__13CSoundManagerFv(self->sound, 3);
    self->sound = sound;
    self->enabled = 0;
    self->locale = ((HostLayout*)self->host)->locale;
    void* renderer = __ct__14CActorTypeListFPCc(__nw__FUi(28), 0);
    if (self->renderer) __dt__14CActorTypeListFv(self->renderer, 3);
    self->renderer = renderer;
    void* values = platform_actor_values_ctor(__nw__FUi(32));
    if (*valuesSlot) __dt__20CActorInstanceValuesFv(*valuesSlot, 3);
    *valuesSlot = values;
    self->counters.a = 0;
    self->counters.b = 0;
    self->counters.c = 0;
    reserve__Q25x_std6stringFUi(&self->filename, 500);
    reserve__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FUi(self->active, 10);
    reserve__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FUi(self->pending, 10);
    reserve__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__FUi(self->names, 10);
    reserve__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__FUi(self->listeners, 10);
    reserve__Q25x_std6stringFUi(&self->message, 100);
    return self;
}
}

extern "C" {
// 0x800401C4 (636 bytes): __dt__5CGameFv
inline void disposeString(char** str) {
    if (*str != m_EmptyData__Q25x_std6string) Delete__Q25x_std6stringFv(str);
}
inline void disposeCreationInfo(char* info) {
    disposeString(&((char**)info)[10]);
    disposeString((char**)info);
}
void __dt__5CGameFv(char* self, int flags) {
    ((GameLayout*)self)->vtable = __vt__5CGame;
    PopLevels__5CGameFv((RecoveryGameLevels*)self);
    RemoveDeadLevels__5CGameFv((RecoveryGameLevels*)self);
    RecoveryGamePending* game = (RecoveryGamePending*)self;
    while (game->levels()->end > game->levels()->begin) {
        char* level = game->levels()->end[-1];
        pop_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__Fv(game->levels());
        DeleteLevel__5CGameFP6CLevel(self, level, 0, 0, 0);
    }
    ShutDown__13CSoundManagerFv(((GameLayout*)self)->sound);
    char* empty = m_EmptyData__Q25x_std6string;
    ((GameLayout*)self)->files = 0;
    char** str = &((GameLayout*)self)->message;
    if (*str != empty) Delete__Q25x_std6stringFv(str);
    if (((GameLayout*)self)->renderer) __dt__14CActorTypeListFv(((GameLayout*)self)->renderer, 3);
    __builtin_delete(((GameLayout*)self)->input);
    if (((GameLayout*)self)->sound) __dt__13CSoundManagerFv(((GameLayout*)self)->sound, 3);
    if (((GameLayout*)self)->memory) __dt__18CMemoryUnitManagerFv(((GameLayout*)self)->memory, 3);
    if (((GameLayout*)self)->files) __dt__16CTreeFileManagerFv(((GameLayout*)self)->files, 3);
    if (((GameLayout*)self)->language) __dt__11CTextGroupsFv(((GameLayout*)self)->language, 3);
    if (((GameLayout*)self)->resource) __dt__10CHistoriesFv(((GameLayout*)self)->resource, 3);
    if (((GameLayout*)self)->fonts) __dt__6CFontsFv(((GameLayout*)self)->fonts, 3);
    if (((GameLayout*)self)->values) __dt__20CActorInstanceValuesFv(((GameLayout*)self)->values, 3);
    char* manager = ((GameLayout*)self)->config;
    if (manager) {
        struct Slot { short offset, pad; void (*call)(void*, int); };
        Slot* table = (Slot*)((GameConfigLayout*)manager)->vtable;
        table[1].call(manager + table[1].offset, 3);
    }
    if (((GameLayout*)self)->host) __dt__9CHostInfoFv(((GameLayout*)self)->host, 3);
    __dt__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__Fv(self + 116, 2);
    __dt__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__Fv(self + 100, 2);
    disposeString(&((GameLayout*)self)->title);
    disposeString(&((GameLayout*)self)->filename);
    disposeCreationInfo(self + 44);
    disposeString(&((GameLayout*)self)->root);
    __dt__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__Fv(self + 24, 2);
    __dt__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__Fv(self + 8, 2);
    if (((GameLayout*)self)->system) __dt__19CIndexedStringGroupFv(((GameLayout*)self)->system, 3);
    if (flags & 1) __builtin_delete(self);
}
}

extern "C" {
// 0x80040440 (412 bytes): PrepareStandbyLevel__5CGameFPCciiP6CActor
void* FindStandbyLevelByFileName__5CGameCFPCc(RecoveryGamePending*, const char*);
char* FindLevelByFileName__5CGameCFPCc(RecoveryGameLevels*, const char*);
void SetParentId__6CLevelFi(void*, int);
void Load__6CLevelFPCc(void*, const char*);
inline void notifyLevelActor(char* actor) {
    if (actor) {
        struct Slot { short offset, pad; void (*call)(void*, int, int, void*); };
        Slot* table = (Slot*)((ActorLayout*)actor)->vtable;
        int event = 64;
        table[13].call(actor + table[13].offset, 28, 0, &event);
    }
}
inline void sendStandby(char* level) {
    platform_level_standby(level, 1);
    int event = 128;
    TriggerLinks__6CLevelFsP6CActorPCv(level, 28, 0, &event);
}
char* PrepareStandbyLevel__5CGameFPCciiP6CActor(char* self, const char* name, int, int callbacks, char* actor, int flags) {
    char* level = (char*)FindStandbyLevelByFileName__5CGameCFPCc((RecoveryGamePending*)self, name);
    if (!level) {
        level = FindLevelByFileName__5CGameCFPCc((RecoveryGameLevels*)self, name);
        if (level) {
            sendStandby(level);
            notifyLevelActor(actor);
        }
    }
    if (!level) {
        struct Factory { short offset, pad; char* (*create)(void*, const char*); };
        struct Slot { short offset, pad; void (*call)(void*); };
        Factory* factory = (Factory*)((GameLayout*)self)->vtable;
        level = factory[20].create(self + factory[20].offset, name);
        SetParentId__6CLevelFi(level, flags);
        if (!((GameConfigLayout*)((GameLayout*)self)->config)->mode) {
            if (callbacks) {
                Slot* table = (Slot*)((GameLayout*)self)->vtable;
                table[9].call(self + table[9].offset);
            }
            Load__6CLevelFPCc(level, name);
            push_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCP6CLevel(self + 24, &level);
            if (callbacks) {
                Slot* table = (Slot*)((GameLayout*)self)->vtable;
                table[12].call(self + table[12].offset);
            }
            notifyLevelActor(actor);
        }
    }
    return level;
}
}

extern "C" {
// 0x800405DC (348 bytes): MoveLevelToStandby__5CGameFPCc
int x_stricmp__FPCcT0(const char*, const char*);
inline void tryStandby(char* level) {
    if (!level[849] && !level[850]) sendStandby(level);
}
struct ReverseLevel {
    char** cursor;
    ReverseLevel() : cursor(0) {}
    ReverseLevel(char** x) : cursor(x) {}
    char*& operator*() const { return cursor[-1]; }
    ReverseLevel& operator++() { --cursor; return *this; }
    bool operator!=(const ReverseLevel& x) const { return cursor != x.cursor; }
};
struct LevelList {
    void* spare;
    char** first;
    char** last;
    char** begin() { return first; }
    char** end() { return last; }
    ReverseLevel rbegin() { return ReverseLevel(end()); }
    ReverseLevel rend() { return ReverseLevel(begin()); }
};
struct GameLevels { char reserved[8]; LevelList list;  };
struct StandbyEvent { int code; ~StandbyEvent() {} };
int MoveLevelToStandby__5CGameFPCc(RecoveryGameLevels* object, const char* name) {
    GameLevels* self = (GameLevels*)object;
    StandbyEvent event;
    int found = 0;
    if (!name) {
        ReverseLevel it;
        for (it = self->list.rbegin(); !found && it != self->list.rend(); ++it) {
            char* level = *it;
            if (!level[849]) {
                if (!level[850]) {
                    platform_level_standby(level, 1);
                    event.code = 128;
                    TriggerLinks__6CLevelFsP6CActorPCv(level, 28, 0, &event);
                }
                found = 1;
            }
        }
    } else {
        char** it;
        for (it = self->list.begin(); !found && it != self->list.end(); ++it) {
            char* level = *it;
            if (!x_stricmp__FPCcT0(((LevelLayout*)level)->filename, name)) {
                tryStandby(level);
                found = 1;
            }
        }
    }
    return found;
}
}

extern "C" {
// 0x80040738 (312 bytes): PushLevelSoon__5CGameFPCcii
int IsLevelPushScheduled__5CGameFv(char*);
void LogWarning__5CGameFPCce(void*, ...);
inline void queueLevel(char* self, const LevelCreationInfo& info) {
    GameLayout* game = (GameLayout*)self;
    if (IsLevelPushScheduled__5CGameFv(self))
        LogWarning__5CGameFPCce(self, "Request to load level %s will override pending request %s", info.file.name, game->creation.file.name);
    game->creation = info;
}
void ChangeToDataFileName__5CGameCFRQ25x_std6string(void*, char**);
void PushLevelSoon__5CGameFPCcii(char* self, const char* file, int a, int b) {
    GameLayout* game = (GameLayout*)self;
    game->creation = LevelCreationInfo();
    LevelCreationInfo& creation = game->creation;
    char** name = &creation.file.name;
    __as__Q25x_std6stringFPCc(name, file);
    game->creation.dead = a;
    game->creation.allowOthers = b;
    ChangeToDataFileName__5CGameCFRQ25x_std6string(self, name);
}
}

extern "C" {
// 0x80040870 (1012 bytes): PushLevel__5CGameFRCQ25CGame18CLevelCreationInfo
void FlushMemory__5CGameFv(void*);
int x_TotalAllocatedBlocks__Fv();
void SetAllocatedBlocksBefore__6CLevelFi(void*, int);
char** find_PP6CLevel_P6CLevel___5x_stdFPP6CLevelPP6CLevelRCP6CLevel(char**, char**, char**);
void platform_level_set_rendered(void*, int);
void platform_level_moved(void*, int);
void platform_level_portal(void*, int);
void platform_level_reload(void*, int);
void SetUpdated__6CLevelFi(void*, int);
inline char* findPending(RecoveryGamePending* self, const char* name) {
    for (unsigned i = 0; i < (unsigned)self->levels()->size(); ++i) {
        char* level = self->levels()->at(i);
        if (!x_strcmp__FPCcT0(((LevelLayout*)level)->filename, name))
            return self->levels()->at(i);
    }
    return 0;
}
inline char* removePending(RecoveryGamePending* self, const char* name) {
    char* found = 0;
    char** it = self->levels()->begin;
    while (!found && it < self->levels()->end) {
        char* level = *it;
        if (!x_strcmp__FPCcT0(((LevelLayout*)level)->filename, name)) {
            it = erase__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FPP6CLevel(self->levels(), it);
            found = level;
        } else ++it;
    }
    return found;
}
inline x_std::string makePath(const LevelCreationInfo* info) { return info->file; }
char* PushLevel__5CGameFRCQ25CGame18CLevelCreationInfo(char* self, const LevelCreationInfo* info) {
    struct Slot { short offset, pad; void (*call)(void*); };
    struct Factory { short offset, pad; char* (*call)(void*, const char*); };
    struct Ready { short offset, pad; void (*call)(void*, void*, int); };
    RecoveryGameLevels* game = (RecoveryGameLevels*)self;
    RecoveryGamePending* pending = (RecoveryGamePending*)self;
    FlushMemory__5CGameFv(self);
    x_std::string copy = makePath(info);
    ChangeToDataFileName__5CGameCFRQ25x_std6string(self, &copy.name);
    char* level = findPending(pending, copy.name);
    int created = 0;
    int push = 1;
    if (!level) {
        level = FindLevelByFileName__5CGameCFPCc(game, copy.name);
        if (!level) {
            int blocks = x_TotalAllocatedBlocks__Fv();
            Factory* factory = (Factory*)((GameLayout*)self)->vtable;
            level = factory[20].call(self + factory[20].offset, copy.name);
            SetAllocatedBlocksBefore__6CLevelFi(level, blocks);
            SetParentId__6CLevelFi(level, info->flags);
            created = 1;
        } else {
            RecoveryLevelArray* active = game->levels();
            push = 0;
            char** it = find_PP6CLevel_P6CLevel___5x_stdFPP6CLevelPP6CLevelRCP6CLevel(active->begin, active->end, &level);
            if (it != active->end) {
                erase__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FPP6CLevel(active, it);
                push_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCP6CLevel(active, &level);
                if (info->rendered) platform_level_set_rendered(level, 1);
            }
        }
    } else {
        removePending(pending, copy.name);
        platform_level_moved(level, 1);
        if (info->rendered) platform_level_set_rendered(level, 1);
    }
    __as__Q25x_std6stringFPCc(level + 168, info->start.name);
    if (push) ((CGame*)self)->PushLevel(level, info->dead, info->allowOthers);
    platform_level_portal(level, info->portalTarget);
    platform_level_reload(level, info->reload);
    SetUpdated__6CLevelFi(level, info->updated);
    if (info->swapWithPrevious) {
        RecoveryLevelArray* v = game->levels();
        if (v->end[-1] == level && (unsigned)v->size() > 1) {
            int n = v->size();
            char** previous = v->slot(n - 2);
            char** last = v->slot(n - 1);
            char* temp = *last;
            *last = *previous;
            *previous = temp;
        }
    } else if (info->moveToBottom) {
        RecoveryLevelArray* v = game->levels();
        if (v->end[-1] == level) {
            char* last = v->end[-1];
            char** first = v->begin;
            v->end[-1] = *first;
            *first = last;
        }
    }
    if (created && level) {
        if (info->showLoading) {
            Slot* table = (Slot*)((GameLayout*)self)->vtable;
            table[9].call(self + table[9].offset);
            table = (Slot*)((GameLayout*)self)->vtable;
            table[10].call(self + table[10].offset);
        }
        if (((GameConfigLayout*)((GameLayout*)self)->config)->mode) {
            ((CActor*)self)->HandleSpawnedParticle(level);
        } else {
            Load__6CLevelFPCc(level, copy.name);
            Slot* table = (Slot*)((GameLayout*)self)->vtable;
            table[12].call(self + table[12].offset);
        }
    }
    if (!((GameConfigLayout*)((GameLayout*)self)->config)->mode) {
        Ready* table = (Ready*)((GameLayout*)self)->vtable;
        table[35].call(self + table[35].offset, level, !self[225]);
        self[225] = 1;
    }
    return level;
}
}

extern "C" {
// 0x80040C64 (1656 bytes): Load__5CGameFPCc
inline void copyPendingName(void* src, void* dst) {
    __as__Q25x_std6stringFRCQ25x_std6string(dst, src);
}

// Layout shared with the text group and collision octree readers.
struct GameFileParser {
    struct Method {
        short offset, pad;
        int (*call)(void*, const char*);
        int invoke(char* object, const char* keyword) const {
            return call(object + offset, keyword);
        }
    };
    Method* table;
    char state[2192];
    int* file;
    int tokenType;
    char value[1040];
    int line;
    char reserved[4];
    char key[2060];

    int* source() { return file; }
    int isKey(const char* keyword) {
        return table[11].invoke((char*)this, keyword);
    }
    int sameLine() const { return *file == line; }
    int open() const { return file != 0; }
    int finished() const { return !open() || tokenType == 5; }
};
void __ct__20CPlainTextFileParserFPCc(GameFileParser*, const char*);
void __dt__20CPlainTextFileParserFv(GameFileParser*, int);

void GetNext__20CPlainTextFileParserFv(GameFileParser*);
int Load__20CPlainTextFileParserFPCc(GameFileParser*, const char*, int);
int IsReady__20CPlainTextFileParserCFv(GameFileParser*);
const char* platform_text_filename(void*);
void Add__19CIndexedStringGroupFPCcUi(void*, const char*, unsigned);
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
void __apl__Q25x_std6stringFPCc(void*, const char*);
void insert__Q25x_std6stringFUiRCQ25x_std6stringUiUi(void*, unsigned, const void*, unsigned, unsigned);
void SetDataPath__5CGameFPCc(char*, const char*);
char* DataFileName__5CGameCFPCc(void*, const char*);
void ReportSeriousError__5CGameFPCce(void*, ...);
extern char lbl_80309C16[], lbl_80309C00[];
inline int driveLetter(int c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}
int Load__5CGameFPCc(void* object, const char* filename) {
    struct StartLevel { short offset, pad; const char* (*call)(void*); };
    GameLayout* game = (GameLayout*)object;
    char* self = (char*)object;
    GameFileParser parser;
    __ct__20CPlainTextFileParserFPCc(&parser, filename);
    int success;
    {
        int error = 0;
        x_std::string current(filename);
        StartLevel* table = (StartLevel*)game->vtable;
        const char* initial = table[16].call(self + table[16].offset);
        int useFile = initial == 0;
        if (initial) {
            Add__19CIndexedStringGroupFPCcUi(game->system, initial, 0);
            LevelCreationInfo info;
            __as__Q25x_std6stringFPCc(&info.file, initial);
            info.showLoading = 1;
            queueLevel(self, info);
        }
        if (parser.open()) {
            Print__7CDebugIFiPCce(lbl_80309C16, 0, "Loading game file '%s'\n", current.name);
            GetNext__20CPlainTextFileParserFv(&parser);
            while (!parser.finished() && !error) {
                if (parser.isKey("GoTo")) {
                    x_std::string directory;
                    const char* path = parser.value;
                    if (*path == '\\' || (driveLetter(*path) && path[1] == ':'))
                        __as__Q25x_std6stringFPCc(&directory, path);
                    else
                        __as__Q25x_std6stringFPCc(&directory, DataFileName__5CGameCFPCc(self, path));
                    x_std::string redirected;
                    redirected = directory;
                    if (((StringHeader*)redirected.name)[-1].length)
                        __apl__Q25x_std6stringFPCc(&redirected, "\\");
                    redirected += current;
                    SetDataPath__5CGameFPCc(self, directory.name);
                    if (!Load__20CPlainTextFileParserFPCc(&parser, redirected.name, 0))
                        Print__7CDebugIFiPCce(lbl_80309C16, 0, "Unable to redirect game - cannot find game file '%s'\n", redirected.name);
                    else {
                        Print__7CDebugIFiPCce(lbl_80309C16, 0, "Game loading redirected to directory '%s'\n", directory.name);
                        current = redirected;
                    }
                    GetNext__20CPlainTextFileParserFv(&parser);
                } else if (parser.isKey("DataPath")) {
                    x_std::string path(parser.value);
                    if (!driveLetter(*path.name) || path.name[1] != ':') {
                        unsigned split = find_last_of__Q25x_std6stringCFPCcUi(&current, "/\\", npos__Q25x_std6string);
                        if (split != npos__Q25x_std6string)
                            insert__Q25x_std6stringFUiRCQ25x_std6stringUiUi(&path, 0, &current, 0, split + 1);
                    }
                    SetDataPath__5CGameFPCc(self, path.name);
                    Print__7CDebugIFiPCce(lbl_80309C16, 0, "Changed data path to '%s'\n", game->root);
                    GetNext__20CPlainTextFileParserFv(&parser);
                } else if (parser.isKey("Level") && parser.sameLine()) {
                    if (useFile) {
                        Print__7CDebugIFiPCce(lbl_80309C16, 0, "----- Level '%s'\n", parser.value);
                        void* levels = game->system;
                        x_std::string name = ((CGame*)game)->MakeDataFileName(parser.value);
                        Add__19CIndexedStringGroupFPCcUi(levels, name.name, 0);
                    }
                    GetNext__20CPlainTextFileParserFv(&parser);
                } else if (parser.isKey("Level")) {
                    ReportSeriousError__5CGameFPCce(self, "Game.txt has wrong format - are you running in the correct directory?");
                    error = 1;
                } else {
                    Print__7CDebugIFiPCce(lbl_80309C00, 0, "** ERROR **: Unrecognized '%s' in game file '%s'\n", parser.key,
                        IsReady__20CPlainTextFileParserCFv(&parser) ? platform_text_filename(parser.source()) : lbl_80259344);
                    error = 1;
                    GetNext__20CPlainTextFileParserFv(&parser);
                }
            }
        } else {
            ReportSeriousError__5CGameFPCce(self, "Game.txt not found: '%s' - are you running in the correct directory?", current.name);
            error = 1;
        }
        success = !error;
    }
    __dt__20CPlainTextFileParserFv(&parser, 2);
    return success;
}
}

extern "C" {
// 0x800412DC (496 bytes): Begin__5CGameFP13CGameSettings
char* __ct__13CGameSettingsFv(void*);
void Reserve__20CActorInstanceValuesFii(void*, int, int);
void Clear__19CIndexedStringGroupFv(void*);
void FinishInitialization__16CMaterialManagerFv(void*);
void AddListedFonts__6CFontsFPCc(void*, const char*);
void InitializeHistory__5CGameFv(char*);
void AddListedGroups__11CTextGroupsFPCc(void*, const char*);
void MountTree__16CTreeFileManagerFPCcbUi(void*, const char*, int, int, int);
void InitializeHelperAppPath__13CSoundManagerFPCc(void*, const char*);
void Initialize__13CSoundManagerFPCc(void*, const char*);
void InitializePS2TreeFile__13CSoundManagerFPCc(void*, const char*);
void platform_memory_unit_initialize(void*, const char*);
char* DataFileName__5CGameCFPCc(void*, const char*);
extern int SubsystemControl__13DebugSettings[];  // options object, 2 fields
void Begin__5CGameFP13CGameSettings(char* self, char* config) {
    if (!config) config = __ct__13CGameSettingsFv(__nw__FUi(112));
    char* old = ((GameLayout*)self)->config;
    if (old) {
        struct Slot { short offset, pad; void (*call)(void*, int); };
        Slot* table = (Slot*)((GameConfigLayout*)old)->vtable;
        table[1].call(old + table[1].offset, 3);
    }
    ((GameLayout*)self)->config = config;
    Reserve__20CActorInstanceValuesFii(((GameLayout*)self)->values, ((GameConfigLayout*)config)->width, ((GameConfigLayout*)config)->height);
    Clear__19CIndexedStringGroupFv(((GameLayout*)self)->system);
    RecoveryGameLevels* game = (RecoveryGameLevels*)self;
    while (game->levels()->end > game->levels()->begin) ((CGame*)self)->PopLevel();
    struct Slot { short offset, pad; void (*call)(void*); };
    Slot* table = (Slot*)((GameLayout*)self)->vtable;
    table[13].call(self + table[13].offset);
    if (!self[226]) {
        FinishInitialization__16CMaterialManagerFv(_g_pMaterialManager);
        AddListedFonts__6CFontsFPCc(((GameLayout*)self)->fonts, "$/Data/Fonts/FontIndex.txt");
    }
    InitializeHistory__5CGameFv(self);
    AddListedGroups__11CTextGroupsFPCc(((GameLayout*)self)->language, "$/Data/Text/TextIndex.txt");
    LoadAllGroups__11CTextGroupsFv(((GameLayout*)self)->language);
    if (!self[226]) {
        if (!SubsystemControl__13DebugSettings[1]) {
            MountTree__16CTreeFileManagerFPCcbUi(((GameLayout*)self)->files, DataFileName__5CGameCFPCc(self, "$/data\\sound\\sound0.tre"), 0, 0, 0);
            InitializeHelperAppPath__13CSoundManagerFPCc(((GameLayout*)self)->sound, DataFileName__5CGameCFPCc(self, "$/data\\sound\\sound.ad6"));
            Initialize__13CSoundManagerFPCc(((GameLayout*)self)->sound, DataFileName__5CGameCFPCc(self, "data\\sound\\sound.ad6"));
            InitializePS2TreeFile__13CSoundManagerFPCc(((GameLayout*)self)->sound, DataFileName__5CGameCFPCc(self, "$/data\\sound\\sound0.tre"));
        }
        platform_memory_unit_initialize(((GameLayout*)self)->memory, DataFileName__5CGameCFPCc(self, "$/Data\\memcard\\memcard.mcf"));
    }
    if (((GameConfigLayout*)((GameLayout*)self)->config)->mode) ((CPortalManager*)self)->Initialize();
}
// The message of CGame::InitializeFileSystem. Retail has it here, in front of those of the next functions.
extern const char lbl_80259618[] = "Failed to load game.txt.\n";
}

extern "C" {
// 0x800414CC (236 bytes): MovePendingLevelsToStandby__5CGameFv
void StopSounds__6CLevelFv(void*);
int Flags__6CLevelCFv(void*);
void platform_level_set_rendered(void*, int);
void MovePendingLevelsToStandby__5CGameFv(RecoveryGameLevels* self) {
    char** it = self->levels()->begin;
    while (it != self->levels()->end) {
        char* level = *it;
        if (level[850]) {
            platform_level_standby(level, 0);
            it = erase__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FPP6CLevel(self->levels(), it);
            push_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCP6CLevel(((RecoveryGamePending*)self)->levels(), &level);
            StopSounds__6CLevelFv(level);
            if ((Flags__6CLevelCFv(level) & 2) &&
                !level[849] && !(((LevelLayout*)level)->flags & 2048)) {
                platform_level_set_rendered(level, 0);
                struct Slot { short offset, pad; void (*call)(void*, int); };
                Slot* table = (Slot*)((LevelLayout*)level)->vtable;
                table[1].call(level + table[1].offset, 0);
            }
        } else {
            ++it;
        }
    }
}
}

extern "C" {
// 0x800415B8 (264 bytes): RemoveDeadLevels__5CGameFv
void RemoveDeadLevels__5CGameFv(RecoveryGameLevels* self) {
    for (int i = self->levels()->size() - 1; i >= 0; --i) {
        char** it = self->levels()->begin + i;
        char* level = *it;
        if (level[849]) {
            erase__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FPP6CLevel(self->levels(), it);
            DeleteLevel__5CGameFP6CLevel(self, level, 1, 1, 1);
            GameLayout::Timer empty = {0, 0};
            ((GameLayout*)self)->timer = empty;
        }
    }
    RecoveryGamePending* game = (RecoveryGamePending*)self;
    for (int i = game->levels()->size() - 1; i >= 0; --i) {
        char** it = game->levels()->begin + i;
        char* level = *it;
        if (level[849]) {
            erase__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FPP6CLevel(game->levels(), it);
            DeleteLevel__5CGameFP6CLevel(self, level, 1, 1, 0);
        }
    }
}
}

extern "C" {
// 0x800416C0 (312 bytes): RemoveEmptyLevels__5CGameFv
void ENG_WaitForGraphicsSynch();
void RemoveReferences__14CActorTypeListFPC6CLevel(void*, void*);
void DeleteUnusedTypes__14CActorTypeListFv(void*);
void FlushMemory__5CGameFv(void*);
void FlushMaterialsMarkedAsKilled__16CMaterialManagerFi(void*, int);
void CleanupAfterLevelDeletion__13CSoundManagerFv(void*);
inline void releaseLevel(void* game, void* object, int materials, int flush, int sound) {
    char* self = (char*)game;
    char* level = (char*)object;
    ENG_WaitForGraphicsSynch();
    RemoveReferences__14CActorTypeListFPC6CLevel(((GameLayout*)self)->renderer, level);
    if (level) {
        struct Slot { short offset, pad; void (*call)(void*, int); };
        Slot* table = (Slot*)((LevelLayout*)level)->vtable;
        table[2].call(level + table[2].offset, 3);
    }
    DeleteUnusedTypes__14CActorTypeListFv(((GameLayout*)self)->renderer);
    FlushMemory__5CGameFv(self);
    if (materials) FlushMaterialsMarkedAsKilled__16CMaterialManagerFi(_g_pMaterialManager, 2);
    if (flush) {
        struct Slot { short offset, pad; void (*call)(void*); };
        char* manager = lbl_802A629C;
        Slot* table = (Slot*)((AudioLayout*)manager)->vtable;
        Slot* method = table + 7;
        method->call(manager + method->offset);
    }
    if (sound) CleanupAfterLevelDeletion__13CSoundManagerFv(((GameLayout*)self)->sound);
}
void CleanUp__6CLevelFv(void*);
int IsEmpty__6CLevelCFv(void*);
void RemoveEmptyLevels__5CGameFv(RecoveryGameLevels* self) {
    for (int i = self->levels()->size() - 1; i >= 0; --i) {
        char* level = self->levels()->at(i);
        CleanUp__6CLevelFv(level);
        if (IsEmpty__6CLevelCFv(level)) {
            int state = ((LevelLayout*)level)->state;
            int ready = 0;
            if (!state) ready = 1;
            else if (state == 11) ready = 1;
            if (ready) {
                erase__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FPP6CLevel(self->levels(), self->levels()->begin + i);
                releaseLevel(self, level, 1, 1, 0);
                GameLayout::Timer empty = {0, 0};
                ((GameLayout*)self)->timer = empty;
            }
        }
    }
}
}

extern "C" {
// 0x800417F8 (952 bytes): Update__5CGameFf
extern int Miscellaneous__13DebugSettings;
extern char m_joystick__13CInputManager[];
char* Player__6CLevelCFi(char*, int);
int JoystickIsActive__6CActorCFv(void*);
int* Joystick__6CActorFv(void*);
struct GameListeners;
void TriggerCausesForLevelsFinishedLoading__5CGameFv(GameListeners*);
void Tick__13CSoundManagerFv(void*);
void Update__16CGameControllersFf(void*, float);
int x_GetHeapState__Fv();
void BeforeLevelPush__14CMemoryMonitorFi(void*, int);
void Update__18CMemoryUnitManagerFv(void*);
void DoNotUpdate__6CLevelFv(void*);
void Update__14CActorTypeListFv(void*);
void UpdateNarrative__5CGameFv(void*);
inline char* currentLevel(RecoveryLevelArray* list) {
    int empty = list->end <= list->begin;
    return !empty ? list->end[-1] : 0;
}
inline int playerActive(char* player) {
    return ((ActorLayout*)player)->active && JoystickIsActive__6CActorCFv(player);
}
inline int inputPressed(int* input) {
    struct Device { char pad[32]; int flags; char rest[48]; };
    int pressed = 1;
    Device* devices = (Device*)m_joystick__13CInputManager;
    int* flags = &devices->flags;
    if (!(flags[input[1]*21] & 8)) pressed = 0;
    return pressed;
}
void __ct__Q25x_std6stringFRCQ25x_std6string(void*, const void*);
void Update__5CGameFf(char* self, float delta) {
    struct Slot { short offset, pad; void (*call)(void*); };
    struct Action { short offset, pad; void (*call)(void*, int); };
    struct Update { short offset, pad; void (*call)(void*, float); };
    RecoveryGameLevels* game = (RecoveryGameLevels*)self;
    if (Miscellaneous__13DebugSettings && currentLevel(game->levels()) && Player__6CLevelCFi(currentLevel(game->levels()), 0)
        && playerActive(Player__6CLevelCFi(currentLevel(game->levels()), 0))
        && inputPressed(Joystick__6CActorFv(Player__6CLevelCFi(currentLevel(game->levels()), 0)))) {
        Action* table = (Action*)((GameLayout*)self)->vtable;
        table[51].call(self + table[51].offset, 0);
    }
    RemoveEmptyLevels__5CGameFv(game);
    RemoveDeadLevels__5CGameFv(game);
    MovePendingLevelsToStandby__5CGameFv(game);
    TriggerCausesForLevelsFinishedLoading__5CGameFv((GameListeners*)self);
    int tick = 1;
    if (self[224] && !((GameConfigLayout*)((GameLayout*)self)->config)->mode) {
        Slot* table = (Slot*)((GameLayout*)self)->vtable;
        table[10].call(self + table[10].offset);
        tick = 1;
    }
    if (tick) {
            ((GameLayout*)self)->elapsed += delta;
            Tick__13CSoundManagerFv(((GameLayout*)self)->sound);
            Update__16CGameControllersFf(((GameLayout*)self)->input, delta);
        if (IsLevelPushScheduled__5CGameFv(self)) {
            BeforeLevelPush__14CMemoryMonitorFi(&lbl_803038D8, x_GetHeapState__Fv());
            LevelCreationInfo info(((GameLayout*)self)->creation);
            __as__Q25x_std6stringFPCc(&((GameLayout*)self)->creation.file, lbl_80259344);
            PushLevel__5CGameFRCQ25CGame18CLevelCreationInfo(self, &info);
        }
        Update__18CMemoryUnitManagerFv(((GameLayout*)self)->memory);
        int allow = 1;
        for (int i = game->levels()->size() - 1; i >= 0; --i) {
            char* level = game->levels()->at(i);
            int run = !level[850] && allow && level[844];
            if (run) {
                ((GameLayout*)self)->levelTime = ((LevelLayout*)level)->time + delta;
                Update* table = (Update*)((LevelLayout*)level)->vtable;
                table[6].call(level + table[6].offset, delta);
                ((GameLayout*)self)->levelTime = 0.0f;
            } else DoNotUpdate__6CLevelFv(level);
            allow = allow && level[846];
        }
        ++((GameLayout*)self)->state;
    }
    Update__14CActorTypeListFv(((GameLayout*)self)->renderer);
    UpdateNarrative__5CGameFv(self);
}
}

extern "C" {
// 0x80041BB0 (548 bytes): DoUpdate__5CGameFv
long long x_GetTimerTicks__Fv();
extern double g_sOneOverTimerTicksPerSecond;
extern void* g_pStreamingVideoManager;
extern void (*_STDIO_Synchronize)();
const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float*, const float*);
void Update__16CMaterialManagerFv(void*);
void VRAM_NewVramChain(void*, float);
void UpdateVideo__22CStreamingVideoManagerFv(void*);
int PrelistedLevelCount__5CGameCFv(void**);
char* PrelistedLevelName__5CGameCFi(void**, int);
void ReportSeriousError__5CGameFPCce(void*, ...);
void UpdateLevelLoad__6CLevelFv(void*);
void DoUpdate__5CGameFv(char* self) {
    struct Frame { char pad[132]; float delta; char gap[32]; long long last; };
    Frame* frame = (Frame*)self;
    struct Tick { short offset, pad; float (*call)(void*, float); };
    struct Change { short offset, pad; void (*call)(void*, int, int); };
    int previous = *(int*)((GameLayout*)self)->input;
    long long now = x_GetTimerTicks__Fv();
    long long elapsed = frame->last ? now - frame->last : 0;
    float seconds = elapsed * g_sOneOverTimerTicksPerSecond;
    float minimum = 0.0f;
    frame->delta = seconds;
    float speed = Time__13DebugSettings.timeScale;
    frame->last = now;
    frame->delta = seconds * speed;
    frame->delta = *max__H1Zf_5x_stdRCX01T1_RCX01(&frame->delta, &minimum);
    Tick* table = (Tick*)((GameLayout*)self)->vtable;
    frame->delta = table[38].call(self + table[38].offset, frame->delta);
    Update__16CMaterialManagerFv(_g_pMaterialManager);
    VRAM_NewVramChain(self, frame->delta);
    table = (Tick*)((GameLayout*)self)->vtable;
    table[3].call(self + table[3].offset, frame->delta);
    ((CGame*)self)->UpdateFakeJoystickInputs();
    int current = *(int*)((GameLayout*)self)->input;
    if (previous != current) {
        Change* changes = (Change*)((GameLayout*)self)->vtable;
        changes[36].call(self + changes[36].offset, previous, current);
    }
    if (g_pStreamingVideoManager) UpdateVideo__22CStreamingVideoManagerFv(g_pStreamingVideoManager);
    if (!((RecoveryGameLevels*)self)->levels()->size() && !IsLevelPushScheduled__5CGameFv(self)) {
        if (PrelistedLevelCount__5CGameCFv((void**)self) <= 0)
            ReportSeriousError__5CGameFPCce(self, "Game.txt did not list any levels.");
        else PushLevelSoon__5CGameFPCcii(self, PrelistedLevelName__5CGameCFi((void**)self, 0), 0, 0);
    }
    RecoveryGamePending* pending = (RecoveryGamePending*)self;
    for (unsigned i = 0; i < (unsigned)pending->levels()->size(); ++i)
        UpdateLevelLoad__6CLevelFv(pending->levels()->at(i));
    _STDIO_Synchronize();
}
}

extern "C" {
// 0x80041DD4 (548 bytes): TriggerCausesForLevelsFinishedLoading__5CGameFv
struct LevelListener {
    void* links[2];
    void* actor;
    char* level;
};
struct LevelListeners {
    void* spare;
    LevelListener* begin;
    LevelListener* end;
};
struct GameListeners {
    char pad[116];
    LevelListeners listeners;
    LevelListeners* list() { return &listeners; }
};
int WasJustLoaded__6CLevelFv(char*);
char* __rf__17safe_ptrCFv(void*);
LevelListener* erase__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__FPQ25CGame23CActorAwaitingLevelLoad(LevelListeners*, LevelListener*);
inline void notifyListeners(GameListeners* self, char* level) {
    if (WasJustLoaded__6CLevelFv(level)) {
        LevelListener* it = self->list()->begin;
        while (it != self->list()->end) {
            int remove;
            if (!it->actor) remove = 1;
            else {
                if (it->level == level) {
                    int event = 64;
                    char* actor = __rf__17safe_ptrCFv(it);
                    struct Slot { short offset, pad; void (*call)(void*, int, int, void*); };
                    Slot* table = (Slot*)((ActorLayout*)actor)->vtable;
                    table[13].call(actor + table[13].offset, 28, 0, &event);
                    remove = 1;
                } else remove = 0;
            }
            if (remove) it = erase__Q25x_std96vector_Q25CGame23CActorAwaitingLevelLoad_Q25x_std44allocator_Q25CGame23CActorAwaitingLevelLoad__FPQ25CGame23CActorAwaitingLevelLoad(self->list(), it);
            else ++it;
        }
    }
}
void TriggerCausesForLevelsFinishedLoading__5CGameFv(GameListeners* self) {
    RecoveryGamePending* pending = (RecoveryGamePending*)self;
    for (unsigned i = 0; i < (unsigned)pending->levels()->size(); ++i)
        notifyListeners(self, pending->levels()->at(i));
    RecoveryGameLevels* active = (RecoveryGameLevels*)self;
    for (unsigned i = 0; i < (unsigned)((RecoveryGameLevels*)self)->levels()->size(); ++i)
        notifyListeners(self, active->levels()->at(i));
}
}

extern "C" {
// 0x80041FF8 (344 bytes): RestartLevel__5CGameFPCc
void RestartLevel__5CGameFPCc(char* self, const char* name) {
    PopLevels__5CGameFv((RecoveryGameLevels*)self);
    LevelCreationInfo info;
    __as__Q25x_std6stringFPCc(&info.file, ((GameLayout*)self)->filename);
    __as__Q25x_std6stringFPCc(&info.start, name);
    queueLevel(self, info);
}
}

extern "C" {
// 0x80042150 (396 bytes): Render__5CGameFv
extern char* _g_pFogManager;
void ENG_FillZBufferArea__Fif(int, float);
void Render__5CFontFPC6CLeveli(void*, int);
void Render__5CGameFv(char* self) {
    struct Slot { short offset, pad; void (*call)(void*); };
    if (self[224]) {
        Slot* table = (Slot*)((GameLayout*)self)->vtable;
        table[11].call(self + table[11].offset);
    }
    RecoveryGameLevels* game = (RecoveryGameLevels*)self;
    int start = 0;
    int i = game->levels()->size() - 1;
    if (i >= 0) {
        do {
            char* level = game->levels()->at(i);
            start = i;
            --i;
            if (!level[847]) break;
        } while (i >= 0);
    }
    int first = 1;
    for (unsigned k = start; k < (unsigned)game->levels()->size(); ) {
        char* level = game->levels()->at(k);
        char* material = (char*)_g_pMaterialManager;
        *(char**)self = level;
        ((MaterialLayout*)material)->current = level;
        if (!first) ENG_FillZBufferArea__Fif(0, 1.0f);
        ((GameLayout*)self)->levelTime = ((LevelLayout*)level)->time;
        if (level[845]) {
            Slot* table = (Slot*)((LevelLayout*)level)->vtable;
            table[9].call(level + table[9].offset);
            Render__5CFontFPC6CLeveli(level, 0);
        }
        ++k;
        *(char**)self = 0;
        ((GameLayout*)self)->levelTime = 0.0f;
        first = 0;
    }
    char* fog = _g_pFogManager;
    if (fog) {
        Slot* table = (Slot*)((FogLayout*)fog)->vtable;
        table[3].call(fog + table[3].offset);
    }
}
}

extern "C" {
// 0x800422DC (552 bytes): GetDataFileName__5CGameCFPCcPc
int x_memcmp__FPCvT0i(const void*, const void*, int);
int x_strncmp__FPCcT0i(const char*, const char*, int);
void* x_memcpy_pointer(void*, const void*, int);
char* x_strcpy__FPcPCc(char*, const char*);
inline int inPathRange(int c, int low, int high) {
    int inRange = 0;
    if (c >= low) inRange = c <= high;
    return inRange;
}
void GetDataFileName__5CGameCFPCcPc(void* self, const char* name, char* output) {
    const char* root = ((GameLayout*)self)->root;
    const char* path = name;
    int length = ((const StringHeader*)root)[-1].length;
    int prepend = 1;
    if (driveLetter(*path) && name[1] == ':') {
        if ((length > 2 && root[length-1] == '.' && root[length-2] == '\\' &&
             !x_memcmp__FPCvT0i(root, name, length - 2)) ||
            (length > 0 && !x_strncmp__FPCcT0i(root, name, length))) {
            prepend = 0;
        } else path += 2;
    }
    if (*path == '\\' || *path == '/') ++path;
    if (*path == '$') {
        ++path;
        while (*path == '\\' || *path == '/') ++path;
    }
    if (prepend) {
        int suffix = x_strlen__FPCc(path);
        char* cursor = output;
        if (length > 0) {
            int trim = 0;
            if (root[length-1] == '.' && (length <= 1 || root[length-2] != '.')) trim = 1;
            x_memcpy_pointer(output, root, length);
            cursor += length;
            if (trim) --cursor;
            if (cursor == output || cursor[-1] != '\\') *cursor++ = '\\';
        }
        x_memcpy_pointer(cursor, path, suffix + 1);
    } else x_strcpy__FPcPCc(output, path);
    for (char* p = output; *p; ++p) {
        if (inPathRange(*p, 'A', 'Z')) *p += 'a' - 'A';
        else if (*p == '/') *p = '\\';
    }
}
}

extern "C" {
// 0x80042504 (256 bytes): SetGlobalRenderFlags__5CGameFUi
struct GameFlags { char pad[184]; unsigned state; };
void SetGlobalRenderFlags__5CGameFUi(GameFlags* self, unsigned flags) {
    if ((flags & 0x50000) == 0x50000) self->state = (self->state & ~0x30000u) | 0x50000;
    else if ((flags & 0x30000) == 0x30000) self->state = (self->state & ~0x50000u) | 0x30000;
    if ((flags & 0x30000000) == 0x30000000) self->state = (self->state & ~0x50000000u) | 0x30000000;
    else if ((flags & 0x50000000) == 0x50000000) self->state = (self->state & ~0x30000000u) | 0x50000000;
    if ((flags & 0x5000000) == 0x5000000) self->state = (self->state & ~0x3000000u) | 0x5000000;
    else if ((flags & 0x3000000) == 0x3000000) self->state = (self->state & ~0x5000000u) | 0x3000000;
    if ((flags & 0x5000) == 0x5000) self->state = (self->state & ~0x3000u) | 0x5000;
    else if ((flags & 0x3000) == 0x3000) self->state = (self->state & ~0x5000u) | 0x3000;
}
}

extern "C" {
// 0x80042604 (232 bytes): RemovePathLead__5CGameFPc
void* x_memcpy__FPvPCvi(void*, const void*, int);
int RemovePathLead__5CGameFPc(char** str) {
    int removed = 0;
    if (*(unsigned*)(*str - 8)) {
        char* p = x_data__Q25x_std6stringFv(str);
        char* start = p;
        if (*p && p[1] == ':') p += 2;
        if (*p == '$' && (p[1] == '\\' || p[1] == '/')) p += 2;
        while (*p == '/' || *p == '\\') ++p;
        int skip = p - start;
        if (skip > 0) x_memcpy__FPvPCvi(start, p, x_strlen__FPCc(p) + 1);
        removed = skip;
        x_resize__Q25x_std6stringFUi(str, *(unsigned*)(*str - 8) - removed);
    }
    return removed;
}
}

extern "C" {
// 0x800426EC (272 bytes): FindLevelByFileName__5CGameCFPCc
char* FindLevelByFileName__5CGameCFPCc(RecoveryGameLevels* self, const char* name) {
    char* found = 0;
    for (int i = self->levels()->size() - 1; !found && i >= 0; --i) {
        char* level = self->levels()->at(i);
        const char* file = ((LevelLayout*)level)->filename;
        if (!level[849] && !x_stricmp__FPCcT0(file, name)) found = level;
    }
    for (int i = ((RecoveryGamePending*)self)->levels()->size() - 1; !found && i >= 0; --i) {
        char* level = ((RecoveryGamePending*)self)->levels()->at(i);
        const char* file = ((LevelLayout*)level)->filename;
        if (!level[849] && !x_stricmp__FPCcT0(file, name)) found = level;
    }
    return found;
}
}

extern "C" {
// 0x800427FC (436 bytes): UsePendingLevel__5CGameFi
void __ct__Q25x_std6stringFRCQ25x_std6string(void*, const void*);
void pop_back__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__Fv(void*);
int UsePendingLevel__5CGameFi(char* self, unsigned flags) {
    int pending = ((CGame*)self)->HasPendingLevels();
    if (pending) {
        PendingLevelNames* names = (PendingLevelNames*)((GameLayout*)self)->names;
        PendingLevelName entry(names->end[-1]);
        pop_back__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__Fv(names);
        LevelCreationInfo info;
        info.file = entry.file;
        info.dead = entry.dead;
        info.allowOthers = entry.allowOthers;
        info.showLoading = flags;
        queueLevel(self, info);
    }
    return pending;
}
}

extern "C" {
// 0x800429B0 (152 bytes): HandleChangeInConnectedControllers__5CGameFUiUi
void HandleChangeInConnectedControllers__5CGameFUiUi(RecoveryGameLevels* self) { int event[2]; int* payload=event; unsigned i=0; MakeConnectionDetails__Q220CControllerLinkCause8CDetailsFUi(payload); for (; i<(unsigned)self->levels()->size(); ++i) { char* level=self->levels()->at(i); if (!level[849]) TriggerLinks__6CLevelFsP6CActorPCv(level,19,0,payload); } }
}

extern "C" {
// 0x80042A48 (8 bytes): AdjustMaterialType__5CGameCFUi
void* AdjustMaterialType__5CGameCFUi(void*, void* value) {
    return value;
}
}

extern "C" {
// 0x80042A50 (76 bytes): LogWarning__5CGameFPCce
void LogWarning__5CGameFPCce(void*, ...) {
}
}

extern "C" {
// 0x80042A9C (76 bytes): ReportSeriousError__5CGameFPCce
void ReportSeriousError__5CGameFPCce(void*, ...) {
}
}

extern "C" {
// 0x80042AE8 (76 bytes): NarrateLink__5CGameFP6CActorPCce
void NarrateLink__5CGameFP6CActorPCce(void*, ...) {
}
}

extern "C" {
// 0x80042B34 (8 bytes): LevelSelectFontName__5CGameCFv
int LevelSelectFontName__5CGameCFv() {
    return 0;
}
}

extern "C" {
// 0x80042B3C (8 bytes): DefaultSoundUpdateDistance__5CGameCFv
int DefaultSoundUpdateDistance__5CGameCFv() {
    return 0;
}
}

extern "C" {
// 0x80042B44 (152 bytes): FindStandbyLevelByFileName__5CGameCFPCc
void* FindStandbyLevelByFileName__5CGameCFPCc(RecoveryGamePending* self, const char* name) { for (unsigned i=0; i<(unsigned)self->levels()->size(); ++i) { char* level=self->levels()->at(i); if (x_strcmp__FPCcT0(((LevelLayout*)level)->filename,name)==0) return self->levels()->at(i); } return 0; }
}

extern "C" {
// 0x80042BDC (220 bytes): DeleteStandbyLevels__5CGameFUiUi
int DeleteStandbyLevels__5CGameFUiUi(RecoveryGamePending* self, int mask1, int mask2) { int found=0; char** it=self->levels()->begin; while (it<self->levels()->end) { char* level=*it; bool matches=(!mask1 || (((LevelLayout*)level)->flags&mask1)) && (!mask2 || (((LevelLayout*)level)->flags2&mask2)); if (matches) { it=erase__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FPP6CLevel(self->levels(),it); found=1; DeleteLevel__5CGameFP6CLevel(self,level,1,1,0); } else ++it; } return found; }
}

extern "C" {
// 0x80042CB8 (172 bytes): DeleteStandbyLevel__5CGameFPCc
int DeleteStandbyLevel__5CGameFPCc(RecoveryGamePending* self, const char* name) { int found=0; RecoveryLevelArray* v=self->levels(); char** it=v->begin; while (!found && it<self->levels()->end) { char* level=*it; if (x_strcmp__FPCcT0(((LevelLayout*)level)->filename,name)==0) { it=erase__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FPP6CLevel(self->levels(),it); found=1; DeleteLevel__5CGameFP6CLevel(self,level,1,1,0); } else ++it; } return found; }
}

extern "C" {
// 0x80042D64 (224 bytes): MoveLevelsToStandby__5CGameFUiUi
int MoveLevelsToStandby__5CGameFUiUi(RecoveryGameLevels* self, int mask1, int mask2) { int found=0; for (char** it=self->levels()->begin; it!=self->levels()->end; ++it) { char* level=*it; bool matches=(!level[849] && (!mask1 || (((LevelLayout*)level)->flags&mask1)) && (!mask2 || (((LevelLayout*)level)->flags2&mask2))); if (matches) { platform_level_standby(level,1); found=1; int event=128; TriggerLinks__6CLevelFsP6CActorPCv(level,28,0,&event); } } return found; }
}

// 0x80042E44 (104 bytes): CGame::MoveLevelToStandby
void CGame::MoveLevelToStandby(void* level) { char* p = (char*)level; if (!p[849] && !p[850]) { platform_level_standby(level, 1); int event = 128; TriggerLinks__6CLevelFsP6CActorPCv(level, 28, 0, &event); } }

extern "C" {
// 0x80042EAC (8 bytes): CancelLevelLoad__5CGameFPCc
int CancelLevelLoad__5CGameFPCc() {
    return 0;
}
}

extern "C" {
// 0x80042EB4 (72 bytes): __ct__Q25CGame18CLevelCreationInfoFv
LevelCreationInfo* __ct__Q25CGame18CLevelCreationInfoFv(LevelCreationInfo* info) { return new (info) LevelCreationInfo; }
}

extern "C" {
// 0x80042EFC (192 bytes): PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo
void PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo(char* self, const LevelCreationInfo* info) { queueLevel(self, *info); }
}

extern "C" {
// 0x80042FBC (36 bytes): SetPreviousLevelName__5CGameFPCc
void* SetPreviousLevelName__5CGameFPCc(char* p, const char* value) {
    return __as__Q25x_std6stringFPCc(p + 92, value);
}
}

// 0x80042FE0 (4 bytes): CActor::HandleSpawnedParticle
void CActor::HandleSpawnedParticle(void*) {
}

extern "C" {
// 0x80042FE4 (4 bytes): LoadDebugFrontEndLevel__5CGameFv
void LoadDebugFrontEndLevel__5CGameFv() {
}
}

// 0x80042FE8 (4 bytes): CPortalManager::Initialize
void CPortalManager::Initialize() {
}

// 0x80042FEC (92 bytes): CGame::InitializeFileSystem
void CGame::InitializeFileSystem() { char* self = (char*)this; while (!Load__5CGameFPCc(this, platform_initial_game_filename(((GameLayout*)self)->host, ((GameLayout*)self)->title))) x_printf__FPCce(lbl_80259618); }

extern "C" {
// 0x80043048 (204 bytes): DeleteLevel__5CGameFP6CLevel
void DeleteLevel__5CGameFP6CLevel(void* game, void* object, int materials, int flush, int sound) {
    releaseLevel(game, object, materials, flush, sound);
}
}

extern "C" {
// 0x80043114 (76 bytes): FlushMemory__5CGameFv
extern char* _g_GameAllocator;
void DeleteReserves__17CActorSpecialtiesFv();
void Flush__21UncompressedAnimationFv();
void FlushMemory__5CGameFv(void*) {
    struct Slot { short offset, pad; void (*call)(void*); };
    char* allocator = _g_GameAllocator;
    if (allocator) {
        Slot* table = *(Slot**)allocator;
        table[5].call(allocator + table[5].offset);
    }
    DeleteReserves__17CActorSpecialtiesFv();
    Flush__21UncompressedAnimationFv();
}
}

extern "C" {
extern "C" {
extern const char lbl_80259668[] = ".";
extern const char lbl_8025966C[] = "GetDataFileName(\"%s\") -> \"%s\"\n";
extern const char lbl_8025968C[] = "Portal";
extern const char lbl_80259694[] = "Jan 21 2003 16:53:50";
extern const char lbl_802596AC[] = "Data\\History\\history.txt";
extern const char lbl_802596C8[] = "!S";
extern const char lbl_802596CC[] = "!P";
extern const char lbl_802596D0[] = "\\/";
extern const char lbl_802596D4[] = "%3i. %s";
extern const char lbl_802596DC[] = "Blocking on an async load for CRC=%x.\n";
}

// 0x80043160 (76 bytes): AdjustedUpdateTime__5CGameCFf
float AdjustedUpdateTime__5CGameCFf(float x) { float upper = lbl_80259B80 * Time__13DebugSettings.timeScale; float lower = 0.0f; float result; if (x <= lower) result = lower; else if (x >= upper) result = upper; else result = x; return result; }
}

// 0x800431AC (4 bytes): CGame::UpdateFakeJoystickInputs
void CGame::UpdateFakeJoystickInputs() {
}

extern "C" {
// 0x800431B0 (4 bytes): VRAM_NewVramChain
void VRAM_NewVramChain(void*, float) {
}
}

extern "C" {
// 0x800431B4 (8 bytes): ShadowMaterial__5CGameCFi
int ShadowMaterial__5CGameCFi() {
    return -1;
}
}

extern "C" {
// 0x800431BC (8 bytes): ShadowMesh__5CGameCFi
int ShadowMesh__5CGameCFi() {
    return 0;
}
}

extern "C" {
// 0x800431C4 (136 bytes): SetDataPath__5CGameFPCc
inline int recovery_name_length(const char* name) { if (name) return x_strlen__FPCc(name); return 0; }
void SetDataPath__5CGameFPCc(char* self, const char* name) { if (recovery_name_length(name) <= 259) { void* str = self + 40; __as__Q25x_std6stringFPCc(str, name); if (!compare__Q25x_std6stringCFPCc(str, text_80259668)) __as__Q25x_std6stringFPCc(str, lbl_80259344); x_to_lower__Q25x_std6stringFv(str); } }
}

extern "C" {
// 0x8004324C (52 bytes): DataFileName__5CGameCFPCc
char* DataFileName__5CGameCFPCc(void* self, const char* name) { GetDataFileName__5CGameCFPCcPc(self, name, platform_full_name); return platform_full_name; }
}

extern "C" {
// 0x80043280 (72 bytes): MakeDataFileName__5CGameCFPCc
void* MakeDataFileName__5CGameCFPCc(void* result, void* self, const char* name) { char path[260]; GetDataFileName__5CGameCFPCcPc(self, name, path); __ct__Q25x_std6stringFPCc(result, path); return result; }
}

extern "C" {
// 0x800432C8 (100 bytes): ChangeToDataFileName__5CGameCFRQ25x_std6string
void ChangeToDataFileName__5CGameCFRQ25x_std6string(void* self, char** str) { char path[260]; if (*(int*)(*str - 8)) { if (**str == '$') { GetDataFileName__5CGameCFPCcPc(self, *str, path); __as__Q25x_std6stringFPCc(str, path); } else { NormalizePath__5CGameFRQ25x_std6string(str); } } }
}

// 0x8004332C (172 bytes): CGame::PushLevel
void* CGame::PushLevel(void* level, int dead, int others) { char* self=(char*)this; if (!level) { struct VSlot { short offset; short pad; void* (*call)(void*,int); }; VSlot* table=(VSlot*)((GameLayout*)self)->vtable; level=table[20].call(self+table[20].offset,0); } push_back__Q25x_std46vector_P6CLevel_Q25x_std19allocator_P6CLevel__FRCP6CLevel(self+8,&level); platform_level_set_dead(level,dead); SetAllowsOthersToUpdate__6CLevelFi(level,others); SetStandby__6CLevelFi(level,0); platform_level_standby(level,0); GameLayout::Timer empty={0,0}; ((GameLayout*)self)->timer=empty; return level; }

extern "C" {
// 0x800433D8 (4 bytes): HandleNewLevel__5CGameFR6CLeveli
void HandleNewLevel__5CGameFR6CLeveli() {
}
}

// 0x800433DC (60 bytes): CGame::PopLevel
void CGame::PopLevel() { void*** p = (void***)((GameLayout*)this)->active; if (p[2] > p[1]) SetStandby__6CLevelFi(p[2][-1], 1); }

extern "C" {
// 0x80043418 (120 bytes): PopLevels__5CGameFv
void PopLevels__5CGameFv(RecoveryGameLevels* self) { for (unsigned int i=0; i<(unsigned int)self->levels()->size(); ++i) SetStandby__6CLevelFi(self->levels()->at(i),1); }
}

extern "C" {
// 0x80043490 (44 bytes): RemoveLevel__5CGameFP6CLevel
void RemoveLevel__5CGameFP6CLevel(void*, void* p) { if (p) SetStandby__6CLevelFi(p, 1); }
}

extern "C" {
// 0x800434BC (132 bytes): RemoveLevelsExcept__5CGameFP6CLevel
void RemoveLevelsExcept__5CGameFP6CLevel(RecoveryGameLevels* self, void* skip) { for (unsigned int i=0; i<(unsigned int)self->levels()->size(); ++i) { char* p=self->levels()->at(i); if (p!=skip) SetStandby__6CLevelFi(p,1); } }
}

extern "C" {
// 0x80043540 (4 bytes): Print__5CGameCFPCcii
void Print__5CGameCFPCcii() {
}
}

extern "C" {
// 0x80043544 (36 bytes): CreateLinkCause__5CGameFPCc
void CreateLinkCause__5CGameFPCc(void*, void* p) { CreatePredefinedCause__10CLinkCauseFPCc(p); }
}

extern "C" {
// 0x80043568 (36 bytes): CreateLinkEvent__5CGameFPCc
void CreateLinkEvent__5CGameFPCc(void*, void* p) { CreatePredefinedEvent__10CLinkEventFPCc(p); }
}

extern "C" {
// 0x8004358C (36 bytes): CreateLinkConditional__5CGameFPCc
void CreateLinkConditional__5CGameFPCc(void*, void* p) { CreatePredefinedConditional__16CLinkConditionalFPCc(p); }
}

extern "C" {
// 0x800435B0 (4 bytes): GetLightingParameters__5CGameCFR19CLightingParameters
void GetLightingParameters__5CGameCFR19CLightingParameters() {
}
}

extern "C" {
// 0x800435B4 (56 bytes): CreateMaterial__5CGameFPCc
void* CreateMaterial__5CGameFPCc(void*, void* value) {
    return __ct__9CMaterialFPCc(__nw__19CGameClassAllocatorUi(48), value);
}
}

extern "C" {
// 0x800435EC (40 bytes): CreateActorModeDetails__5CGameCFv
void* CreateActorModeDetails__5CGameCFv() {
    return __ct__17CActorModeDetailsFv(__nw__17CActorModeDetailsFUi(20));
}
}

extern "C" {
// 0x80043614 (80 bytes): CreateLevel__5CGameFPCc
void* CreateLevel__5CGameFPCc(void*, void* a) {
    int n = x_TotalAllocatedBlocks__Fv(); void* p = __ct__6CLevelFPCc(__nw__FUi(864), a); SetAllocatedBlocksBefore__6CLevelFi(p, n); return p;
}
}

extern "C" {
// 0x80043664 (240 bytes): CreateActor__5CGameFP6CLevelPCcPCcPCc
struct ActorFactory {
    const char* type;
    void* (*create)(const char*, const char*, const char*);
};
extern const ActorFactory lbl_80259884[];
extern const char text_8025968C[] __asm__("lbl_8025968C");
const ActorFactory* FindCreationInfo__13ActorCreationFPCcPCQ213ActorCreation13CCreationInfoi(const char*, const ActorFactory*, int);
void* __ct__6CActorFPCcPCcPCc_800BA2D4(void*, const char*, const char*, const char*);
void* CreatePortalActor__14CPortalManagerFPCcPCcPCc(void*, const char*, const char*, const char*);
void* CreateActor__5CGameFP6CLevelPCcPCcPCc(void*, char* level, const char* name, const char* type, const char* args) {
    const ActorFactory* factory = type && *type
        ? FindCreationInfo__13ActorCreationFPCcPCQ213ActorCreation13CCreationInfoi(type, lbl_80259884, 26)
        : 0;
    void* actor;
    if (factory) {
        if (!factory->create)
            actor = __ct__6CActorFPCcPCcPCc_800BA2D4(__nw__FUi(616), name, type, args);
        else
            actor = factory->create(name, type, args);
    } else {
        actor = 0;
    }
    if (!actor && !x_stricmp__FPCcT0(type, text_8025968C))
        actor = CreatePortalActor__14CPortalManagerFPCcPCcPCc(((LevelLayout*)level)->actors, name, type, args);
    return actor;
}
}

extern "C" {
// 0x80043754 (120 bytes): NormalizePath__5CGameFRQ25x_std6string
int NormalizePath__5CGameFRQ25x_std6string(char** str) {
    if (*(int*)(*str - 8)) {
        char* p = x_data__Q25x_std6stringFv(str);
        while (*p) { if (*p == '/') *p = '\\'; ++p; }
        x_resize__Q25x_std6stringFUi(str, *(unsigned int*)(*str - 8));
    }
    return 0;
}
}

extern "C" {
// 0x800437CC (124 bytes): SimplifyPath__5CGameFRQ25x_std6string
void SimplifyPath__5CGameFRQ25x_std6string(char** str) {
    RemovePathLead__5CGameFPc(str);
    if (*(int*)(*str - 8)) {
        char* p = x_data__Q25x_std6stringFv(str);
        while (*p) { if (*p == '/') *p = '\\'; ++p; }
        x_resize__Q25x_std6stringFUi(str, *(unsigned int*)(*str - 8));
    }
}
}

extern "C" {
// 0x80043848 (12 bytes): Version__5CGameCFv
const char* Version__5CGameCFv() {
    return text_80259694;
}
}

// 0x80043854 (44 bytes): CGame::ScreenWidth
int CGame::ScreenWidth() { int width, height; ENG_GetResolution__FRiRi(width, height); return width; }

// 0x80043880 (44 bytes): CGame::ScreenHeight
int CGame::ScreenHeight() { int width, height; ENG_GetResolution__FRiRi(width, height); return height; }

extern "C" {
// 0x800438AC (196 bytes): TopmostLevel__5CGameCFUiii
void* TopmostLevel__5CGameCFUiii(char* self, int mask, int require1, int require2) { RecoveryLevelArray* levels = ((RecoveryGameLevels*)self)->levels(); int covered1 = 0, covered2 = 0; char* result = 0; for (int i=levels->size()-1; !result && i>=0; --i) { char* level=levels->at(i); if (!level[849] && (((LevelLayout*)level)->flags & mask) && (!require1 || (level[844] && !covered1)) && (!require2 || (level[845] && !covered2))) result=level; if (!level[846]) covered1=1; if (!level[847]) covered2=1; } return result; }
}

extern "C" {
// 0x80043970 (184 bytes): FindLevelById__5CGameFi
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void* FindLevelById__5CGameFi(char* self, int id) { RecoveryLevelArray* active = ((RecoveryGameLevels*)self)->levels(); char* result = 0; for (int i = ((RecoveryGameLevels*)self)->levels()->size() - 1; !result && i >= 0; --i) { char* level = ((RecoveryGameLevels*)self)->levels()->at(i); if (((LevelLayout*)level)->id == id) result = level; } RecoveryLevelArray* pending = ((RecoveryGamePending*)self)->levels(); for (int i = pending->size() - 1; !result && i >= 0; --i) { char* level = pending->at(i); if (((LevelLayout*)level)->id == id) result = level; } return result; }
}

extern "C" {
// 0x80043A28 (40 bytes): CreatePath__5CGameCFv
void* CreatePath__5CGameCFv() {
    return __ct__5CPathFv(__nw__19CGameClassAllocatorUi(72));
}
}

extern "C" {
// 0x80043A50 (40 bytes): CreatePathNode__5CGameCFv
void* CreatePathNode__5CGameCFv() {
    return __ct__9CPathNodeFv(__nw__19CGameClassAllocatorUi(172));
}
}

extern "C" {
// 0x80043A78 (40 bytes): CreateNavigationNode__5CGameCFv
void* CreateNavigationNode__5CGameCFv() {
    return __ct__8CNavNodeFv(__nw__19CGameClassAllocatorUi(112));
}
}

extern "C" {
// 0x80043AA0 (40 bytes): CreateNavigationLink__5CGameCFv
void* CreateNavigationLink__5CGameCFv() { return platform_navlink_ctor(__nw__19CGameClassAllocatorUi(36)); }
}

extern "C" {
// 0x80043AC8 (40 bytes): CreateNavigationData__5CGameCFv
void* CreateNavigationData__5CGameCFv() {
    return __ct__8CNavDataFv(__nw__FUi(92));
}
}

extern "C" {
// 0x80043AF0 (108 bytes): InitializeHistory__5CGameFv
void InitializeHistory__5CGameFv(char* self) { static const char* HISTORY_FILE_NAME = lbl_802596AC; GetDataFileName__5CGameCFPCcPc(self, HISTORY_FILE_NAME, platform_full_name); char* filename = platform_full_name; void* mem = __nw__FUi(20); void* value = __ct__10CHistoriesFPCc(mem, filename); void** slot = &((GameLayout*)self)->resource; if (*slot) __dt__10CHistoriesFv(*slot, 3); *slot = value; }
char* _g_GameAllocator = 0;
}

// 0x80043B5C (60 bytes): CGame::ResetHistories
void CGame::ResetHistories(int) { RecoveredSafePointer p = ((GameLayout*)this)->histories; if (p) Reset__10CHistoriesFi(p.p); }

extern "C" {
// 0x80043B98 (4 bytes): OnHistoryChanged__5CGameFv
void OnHistoryChanged__5CGameFv() {
}
}

extern "C" {
// 0x80043B9C (140 bytes): SetHistoryItem__5CGameFUiiiiiP6CLevel
void SetHistoryItem__5CGameFUiiiiiP6CLevel(char* self, void* name, int value, int, int, int enabled, int arg) { RecoveredSafePointer* manager = &((GameLayout*)self)->histories; if (*manager && name && Set__10CHistoriesFUiiii(manager->p, name, value) && enabled) TriggerHistoryLinksInLevels__5CGameFUiiP6CLevel(self, name, value, arg); }
}

extern "C" {
// 0x80043C28 (160 bytes): AddToHistoryItem__5CGameFUiiiP6CLevel
void AddToHistoryItem__5CGameFUiiiP6CLevel(char* self, void* name, int value, int enabled, int arg) { RecoveredSafePointer* manager = &((GameLayout*)self)->histories; if (*manager && name) { int result = HistoryItemValue__5CGameFUi(self, name) + value; if (Add__10CHistoriesFUii(manager->p, name, value) && enabled) TriggerHistoryLinksInLevels__5CGameFUiiP6CLevel(self, name, result, arg); } }
}

extern "C" {
// 0x80043CC8 (68 bytes): HistoryItemValue__5CGameFUi
int HistoryItemValue__5CGameFUi(char* self, void* a) { RecoveredSafePointer* p = &((GameLayout*)self)->histories; return *p ? Value__10CHistoriesFUi(p->p, a) : 0; }
}

extern "C" {
// 0x80043D0C (72 bytes): TotalSavedHistoryItems__5CGameFv
int TotalSavedHistoryItems__5CGameFv(char* self) { RecoveredSafePointer* p = &((GameLayout*)self)->histories; int result = 0; if (*p) result = TotalSavedItems__10CHistoriesFv(p->p); return result; }
}

extern "C" {
// 0x80043D54 (260 bytes): TriggerLinks__5CGameFsP6CActorPCv
int Flags__6CLevelCFv(void*);
void TriggerLinks__5CGameFsP6CActorPCv(RecoveryGameLevels* self, int event, int arg, void* data, int pending) {
    for (unsigned i = 0; i < (unsigned)self->levels()->size(); ++i) {
        char* level = self->levels()->at(i);
        if (!level[849]) TriggerLinks__6CLevelFsP6CActorPCv(level, event, arg, data);
    }
    if (pending) {
        RecoveryLevelArray* v = ((RecoveryGamePending*)self)->levels();
        for (char** it = v->begin; it != ((RecoveryGamePending*)self)->levels()->end; ++it) {
            char* level = *it;
            if (!level[849] && !(Flags__6CLevelCFv(level) & 2))
                TriggerLinks__6CLevelFsP6CActorPCv(level, event, arg, data);
        }
    }
}
}

extern "C" {
// 0x80043E58 (256 bytes): TriggerHistoryLinksInLevels__5CGameFUiiP6CLevel
void TriggerHistoryEvents__6CLevelFPCv(void*, void*);
void TriggerHistoryLinksInLevels__5CGameFUiiP6CLevel(char* self, void* name, int value, int target) {
    struct Event { void* name; int value; int flags; };
    Event event;
    Event* payload = &event;
    payload->name = name;
    payload->value = value;
    payload->flags = 0;
    if (!target) {
        for (unsigned i = 0; i < (unsigned)((RecoveryGameLevels*)self)->levels()->size(); ++i) {
            char* level = ((RecoveryGameLevels*)self)->levels()->at(i);
            if (!level[849]) TriggerHistoryEvents__6CLevelFPCv(level, &event);
        }
        RecoveryLevelArray* pending = ((RecoveryGamePending*)self)->levels();
        for (char** it = pending->begin; it != pending->end; ++it) {
            char* level = *it;
            if (!level[849] && !(Flags__6CLevelCFv(level) & 2))
                TriggerHistoryEvents__6CLevelFPCv(level, &event);
        }
    } else {
        TriggerHistoryEvents__6CLevelFPCv((void*)target, &event);
    }
}
}

extern "C" {
// 0x80043F58 (140 bytes): TriggerAllUniversalSoundLinks__5CGameFv
void TriggerAllUniversalSoundLinks__5CGameFv(RecoveryGameLevels* self) { for (unsigned int i=0; i<(unsigned int)self->levels()->size(); ++i) { char* level=self->levels()->at(i); if (!level[849]) Update__13CSoundManagerFP5CGameP6CLevel(((GameLayout*)self)->sound,self,level); } }
}

extern "C" {
// 0x80043FE4 (8 bytes): ShouldActorUpdate__5CGameFP6CLevelP6CActor
int ShouldActorUpdate__5CGameFP6CLevelP6CActor() {
    return 1;
}
}

extern "C" {
// 0x80043FEC (216 bytes): PushPendingLevel__5CGameFPCcii
void push_back__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__FRCQ25CGame13CPendingLevel(void*, void*);
inline void resolveFilename(void* self, const char* name, char* path) {
    GetDataFileName__5CGameCFPCcPc(self, name, path);
}
void PushPendingLevel__5CGameFPCcii(char* self, const char* name, int a, int b) {
    if (name && *name) {
        PendingLevelNames* names = (PendingLevelNames*)((GameLayout*)self)->names;
        {
            PendingLevelName empty;
            push_back__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__FRCQ25CGame13CPendingLevel(names, &empty);
        }
        PendingLevelName* entry = names->end - 1;
        __as__Q25x_std6stringFPCc(entry, name);
        entry->dead = a;
        entry->allowOthers = b;
        if (((const StringHeader*)entry->file.name)[-1].length) {
            if (*entry->file.name == '$') {
                char path[260];
                resolveFilename(self, entry->file.name, path);
                __as__Q25x_std6stringFPCc(entry, path);
            } else NormalizePath__5CGameFRQ25x_std6string(&entry->file.name);
        }
    }
}
}

extern "C" {
// 0x800440C4 (36 bytes): ClearPendingLevels__5CGameFv
void ClearPendingLevels__5CGameFv(char* p) { clear__Q25x_std76vector_Q25CGame13CPendingLevel_Q25x_std34allocator_Q25CGame13CPendingLevel__Fv(p + 100); }
}

// 0x800440E8 (28 bytes): CGame::HasPendingLevels
bool CGame::HasPendingLevels() { void** p = (void**)((GameLayout*)this)->names; return p[2] > p[1]; }

extern "C" {
// 0x80044104 (28 bytes): PrelistedLevelCount__5CGameCFv
int PrelistedLevelCount__5CGameCFv(void** p) { StringIndex* index = &((StringGroupLayout*)p[1])->index; return index->end - index->begin; }
}

extern "C" {
// 0x80044120 (44 bytes): PrelistedLevelName__5CGameCFi
char* PrelistedLevelName__5CGameCFi(void** self, int index) { char** q=(char**)self[1]; int* p=(int*)q[2]+index; int off=*p; return off ? q[0]+off : 0; }
}

extern "C" {
// 0x8004414C (4 bytes): AssignMemoryUnitData__5CGameFR15CMemoryUnitData
void AssignMemoryUnitData__5CGameFR15CMemoryUnitData() {
}
}

extern "C" {
// 0x80044150 (4 bytes): HandleSaveDataComplete__5CGameFR15CMemoryUnitData
void HandleSaveDataComplete__5CGameFR15CMemoryUnitData() {
}
}

extern "C" {
// 0x80044154 (4 bytes): HandleLoadDataComplete__5CGameFR15CMemoryUnitData
void HandleLoadDataComplete__5CGameFR15CMemoryUnitData() {
}
}

extern "C" {
// 0x80044158 (4 bytes): HandleLoadDataFailed__5CGameFR15CMemoryUnitData
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void HandleLoadDataFailed__5CGameFR15CMemoryUnitData() {
}
}

extern "C" {
// 0x8004415C (4 bytes): HandleDeleteDataComplete__5CGameFR15CMemoryUnitData
void HandleDeleteDataComplete__5CGameFR15CMemoryUnitData() {
}
}

extern "C" {
// 0x80044160 (4 bytes): HandleCheckAvailableSpaceComplete__5CGameFR15CMemoryUnitData
void HandleCheckAvailableSpaceComplete__5CGameFR15CMemoryUnitData() {
}
}

extern "C" {
// 0x80044164 (4 bytes): HandleFormatComplete__5CGameFR15CMemoryUnitData
void HandleFormatComplete__5CGameFR15CMemoryUnitData() {
}
}

extern "C" {
// 0x80044168 (4 bytes): HandleCheckFileExistComplete__5CGameFR15CMemoryUnitData
void HandleCheckFileExistComplete__5CGameFR15CMemoryUnitData() {
}
}

// 0x8004416C (12 bytes): CGame::InitializeLoadingScreen
void CGame::InitializeLoadingScreen() { ((GameLayout*)this)->enabled = 1; }

// 0x80044178 (4 bytes): CGame::UpdateLoadingScreen
void CGame::UpdateLoadingScreen() {
}

// 0x8004417C (4 bytes): CGame::RenderLoadingScreen
void CGame::RenderLoadingScreen() {
}

extern "C" {
// 0x80044180 (12 bytes): DestroyLoadingScreen__5CGameFv
void DestroyLoadingScreen__5CGameFv(char* p) {
    p[224] = 0;
}
}

// 0x8004418C (84 bytes): CGame::SetLanguage
void CGame::SetLanguage(int language) { char* p = (char*)this; if (((GameLayout*)p)->locale != language && language) { CompactAllGroups__11CTextGroupsFv(((GameLayout*)p)->language); ((GameLayout*)p)->locale = language; LoadAllGroups__11CTextGroupsFv(((GameLayout*)p)->language); } }

extern "C" {
// 0x800441E0 (8 bytes): StartupLevelFileName__5CGameCFv
int StartupLevelFileName__5CGameCFv() {
    return 0;
}
}

extern "C" {
// 0x800441E8 (4 bytes): UpdateNarrative__5CGameFv
void UpdateNarrative__5CGameFv(void*) {
}
}

extern "C" {
// 0x800441EC (176 bytes): PrepareLevelSelectionList__5CGameFRQ25x_std80vector_Q25CGame15CPrelistedLevel_Q25x_std36allocator_Q25CGame15CPrelistedLevel__
void PrepareLevelSelectionList__5CGameFRQ25x_std80vector_Q25CGame15CPrelistedLevel_Q25x_std36allocator_Q25CGame15CPrelistedLevel__(void*, RecoveryNameList* list) { unsigned int index=1; for (RecoveryNamePair* it=list->begin; it!=list->end; ++it, ++index) { char** name=&it->second; __as__Q25x_std6stringFRCQ25x_std6string(name,&it->first); unsigned int pos=find_last_of__Q25x_std6stringCFPCcUi(name,text_802596D0,npos__Q25x_std6string); if (pos!=npos__Q25x_std6string) erase__Q25x_std6stringFUiUi(name,0,pos+1); x_format__Q25x_std6stringFPCce(name,text_802596D4,index,it->second); } }
}

extern "C" {
// 0x8004429C (8 bytes): LevelDebugDisplayName__5CGameCFPCc
void* LevelDebugDisplayName__5CGameCFPCc(void*, void* value) {
    return value;
}
}

extern "C" {
// 0x800442A4 (8 bytes): FingeredLevelFileName__5CGameCFv
const char* FingeredLevelFileName__5CGameCFv(const FingeredLevelLayout* self) { return self->fileName; }

// 0x800442AC (36 bytes): SetFingeredLevelFileName__5CGameFPCc
void* SetFingeredLevelFileName__5CGameFPCc(char* p, const char* value) {
    return __as__Q25x_std6stringFPCc(p + 228, value);
}
}

extern "C" {
// 0x800442D0 (8 bytes): ReplacementFont__5CGameCFPCcPc
void* ReplacementFont__5CGameCFPCcPc(void*, void* value) {
    return value;
}
}

extern "C" {
// 0x800442D8 (24 bytes): IsLevelPushScheduled__5CGameFv
inline int recovery_string_empty(const char* data) { return ((const StringHeader*)data)[-1].length == 0; }
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int IsLevelPushScheduled__5CGameFv(char* self) { char* data = ((GameLayout*)self)->creation.file.name; return !recovery_string_empty(data); }
}

extern "C" {
// 0x800442F0 (64 bytes): CreateDeity__5CGameFPCcPCcPCc
void* CreateDeity__5CGameFPCcPCcPCc(void*, const char* a, const char* b) {
    return __ct__6CDeityFPCcPCc(__nw__FUi(736), a, b);
}
}

extern "C" {
// 0x80044330 (220 bytes): CleanLevels__5CGameFv
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CleanLevels__5CGameFv(RecoveryGameLevels* self) {
    for (int i = 0; i < self->levels()->size(); ++i) {
        char* level = self->levels()->at(i);
        unsigned flags = ((LevelLayout*)level)->flags;
        if (flags & 128) {
            if (level) SetStandby__6CLevelFi(level, 1);
        } else if ((flags & 768) && !level[849] && !level[850]) {
            platform_level_standby(level, 1);
            int event = 128;
            TriggerLinks__6CLevelFsP6CActorPCv(level, 28, 0, &event);
        }
    }
}
}

extern "C" {
// 0x8004440C (8 bytes): ParticleSystemMemory__5CGameFv
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int ParticleSystemMemory__5CGameFv() {
    return 0;
}
}

extern "C" {
// 0x80044414 (116 bytes): MakeDeity__FPCcPCcPCc
void* MakeDeity__FPCcPCcPCc(const char* a, const char* b, const char* c) {
    struct Slot { short offset, pad; void* (*call)(void*, const char*, const char*, const char*); };
    char* game = _g_Game;
    Slot* table = (Slot*)((GameLayout*)game)->vtable;
    void* result = table[22].call(game + table[22].offset, a, b, c);
    if (!result) result = __ct__6CDeityFPCcPCc(__nw__FUi(736), a, b);
    return result;
}
}

extern "C" {
// 0x80044488 (4 bytes): __sinit_GameAllocator_cpp
void __sinit_GameAllocator_cpp() {
}
}

extern "C" {
void* MakeAccentLight__6CLightFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* MakeAmbientLight__6CLightFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* MakeDynamicDirectionalLight__6CLightFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* MakeDynamicPointLight__6CLightFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* MakeStaticPointLight__6CLightFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* MakeStaticSun__6CLightFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__10CBoxRegionFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__11CVideoActorFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__11CWaterActorFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__12CScreenProxyFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__12CSplitRegionFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__13CSphereRegionFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__14CComplexRegionFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__14CSpringManagerFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__15CCylinderRegionFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__19CCameraPathBehaviorFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__21CCameraCircleBehaviorFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__21CCameraVectorBehaviorFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__27CCameraPointAttractBehaviorFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__6CActorFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__7CPickupFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
void* Make__7CWidgetFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName);
extern const ActorFactory lbl_80259884[26] = {
    {"Actor", Make__6CActorFPCcPCcPCc},
    {"Bouncer", Make__6CActorFPCcPCcPCc},
    {"BoxRegion", Make__10CBoxRegionFPCcPCcPCc},
    {"CameraAttractor", Make__27CCameraPointAttractBehaviorFPCcPCcPCc},
    {"CameraCircle", Make__21CCameraCircleBehaviorFPCcPCcPCc},
    {"CameraPath", Make__19CCameraPathBehaviorFPCcPCcPCc},
    {"CameraVector", Make__21CCameraVectorBehaviorFPCcPCcPCc},
    {"ComplexRegion", Make__14CComplexRegionFPCcPCcPCc},
    {"CylinderRegion", Make__15CCylinderRegionFPCcPCcPCc},
    {"Deity", MakeDeity__FPCcPCcPCc},
    {"Dynamic Light Directional", MakeDynamicDirectionalLight__6CLightFPCcPCcPCc},
    {"Dynamic Light Point", MakeDynamicPointLight__6CLightFPCcPCcPCc},
    {"Object", Make__6CActorFPCcPCcPCc},
    {"Pickup", Make__7CPickupFPCcPCcPCc},
    {"Platform", Make__6CActorFPCcPCcPCc},
    {"SphereRegion", Make__13CSphereRegionFPCcPCcPCc},
    {"SplitRegion", Make__12CSplitRegionFPCcPCcPCc},
    {"Spring Manager", Make__14CSpringManagerFPCcPCcPCc},
    {"Static Light Accent", MakeAccentLight__6CLightFPCcPCcPCc},
    {"Static Light Ambient", MakeAmbientLight__6CLightFPCcPCcPCc},
    {"Static Light Point", MakeStaticPointLight__6CLightFPCcPCcPCc},
    {"Static Light Sun", MakeStaticSun__6CLightFPCcPCcPCc},
    {"Video", Make__11CVideoActorFPCcPCcPCc},
    {"Water", Make__11CWaterActorFPCcPCcPCc},
    {"Widget", Make__7CWidgetFPCcPCcPCc},
    {"Widget: Screen proxy", Make__12CScreenProxyFPCcPCcPCc},
};
extern const char lbl_80259954[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80259980[] = "OS HALTED in DebugHalt()\n";
}
