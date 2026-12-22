// Vexx (GJXP51) - QuagMain and the CGame main loop
// Range: 0x8003FAC8 - 0x8004448C (18884 bytes, 126 functions)
inline void* operator new(unsigned int, void* p) { return p; }
namespace x_std {
struct string {
    char* name;
    string(const string&);
    string& operator=(const string&);
    string& operator+=(const string&);
    ~string();
};
}
extern "C" { void fn_802229B8(void*, void*); void platform_level_set_dead(void*, int); void SetAllowsOthersToUpdate__6CLevelFi(void*, int); }
extern "C" { void fn_8005E3D4(void*); }
extern "C" { int x_strcmp__FPCcT0(const char*, const char*); void Update__13CSoundManagerFP5CGameP6CLevel(void*, void*, void*); }
extern "C" { char** fn_80222A28(void*, char**); void fn_80043048(void*, void*, int, int, int); }
extern "C" { void __as__Q25x_std6stringFRCQ25x_std6string(void*, const void*); unsigned int find_last_of__Q25x_std6stringCFPCcUi(void*, const char*, unsigned int); void erase__Q25x_std6stringFUiUi(void*, unsigned int, unsigned int); void fn_80015884(void*, const char*, ...); extern const unsigned int npos__Q25x_std6string; extern const char lbl_802596D0[], lbl_802596D4[]; }
struct RecoveryNamePair { char* first; char* second; };
struct RecoveryNameList { void* pad; RecoveryNamePair* begin; RecoveryNamePair* end; };
struct RecoveryLevelArray { void* spare; char** begin; char** end; int size() const { return end - begin; } char** slot(unsigned i) {return begin+i;} char* at(int i) const { char** p=begin+i; return *p; } };
struct RecoveryGameLevels { char pad[8]; RecoveryLevelArray active; inline RecoveryLevelArray* levels() { return &active; } };
struct RecoveryGamePending { char pad[24]; RecoveryLevelArray pending; inline RecoveryLevelArray* levels() { return &pending; } };
extern "C" { extern char lbl_803038D8[]; int fn_800AD684(void*, int, int, int, int); int fn_800AD688(void*, int); }
extern "C" { int fn_80043CC8(char*, void*); int fn_80046314(void*, void*, int); int fn_80046600(void*, void*, int); void fn_80043E58(char*, void*, int, int); }
extern "C" { int x_strlen__FPCc(const char*); int compare__Q25x_std6stringCFPCc(void*, const char*); void x_to_lower__Q25x_std6stringFv(void*); extern char lbl_80259668[], lbl_80259344[]; }
extern "C" { extern char lbl_80259618[]; char* platform_initial_game_filename(void*, void*); int x_printf__FPCce(const char*, ...); }
extern "C" { extern float lbl_80259B80, lbl_8030A8B4, lbl_80259704; }
extern "C" { extern char* lbl_802A4A1C; void* fn_80046BCC(void*, char*); void fn_80046C28(void*, int); }
extern "C" { void platform_level_standby(void*, int); void fn_80051D20(void*, int, int, volatile void*); }
extern "C" { extern char platform_full_name[]; }
extern "C" { void* platform_navlink_ctor(void*); }
extern "C" { void* __ct__Q25x_std6stringFPCc(void*, const char*); }
extern "C" { int NormalizePath__5CGameFRQ25x_std6string(char**); }
struct RecoveredSafePointer { void* p; operator bool() const { return p != 0; } };
extern "C" { void fn_80046CEC(void*); int fn_8004671C(void*, void*); int fn_80046F40(void*); }
extern "C" { char* x_data__Q25x_std6stringFv(void*); void x_resize__Q25x_std6stringFUi(void*, unsigned int); }
extern "C" { void ENG_GetResolution__FRiRi(int&, int&); void fn_800831D8(void*); void fn_8008317C(void*); }
extern "C" { extern char lbl_80259694[]; }
extern "C" { void* fn_80046F80(void*, void*); }
extern "C" { void* fn_800DDBB0(void*, void*, void*); }
extern "C" { void* __as__Q25x_std6stringFPCc(void*, const char*); }
extern "C" { void* __nw__19CGameClassAllocatorUi(unsigned int); }
extern "C" { void* __nw__FUi(unsigned int); }
extern "C" { void* fn_8007934C(void*); }
extern "C" { void* fn_80079B30(void*); }
extern "C" { void* fn_80076E98(void*); }
extern "C" { void* fn_80076200(void*); }
extern "C" { void* fn_80070F60(void*, void*); }
extern "C" { void* fn_800D9314(unsigned int); }
extern "C" { void* fn_800D92B4(void*); }
extern "C" { void fn_8015971C(); }
extern "C" { void fn_80057438(void*); void fn_80059030(void*); void fn_800578E8(void*); void fn_80050268(void*, int); void fn_802222A4(void*); }

class CGame {
public:
    x_std::string MakeDataFileName(const char*) const;
    void MoveLevelToStandby(void*);
    void InitializeFileSystem();
    void UpdateFakeJoystickInputs();
    void* PushLevel(void*, int, int);
    void PopLevel();
    int ScreenWidth();
    int ScreenHeight();
    void ResetHistories();
    bool HasPendingLevels();
    void InitializeLoadingScreen();
    void UpdateLoadingScreen();
    void RenderLoadingScreen();
    void SetLanguage(int);
};

class CActor {
public:
    void HandleSpawnedParticle(void*);
};

class CPortalManager {
public:
    void Initialize();
};

class CShadowManager {
public:
    unsigned int IsCollectingShadows();
};
extern "C" {
void fn_8003F964();
void fn_80005288();
void fn_80006164();
void fn_80006174();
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
struct ShadowLayout { char prefix[228]; unsigned collecting; };
struct StringHeader { unsigned length, capacity; };
struct StringIndex { void* spare; int* begin; int* end; };
struct StringGroupLayout { void* header; StringIndex index; };
struct GameLayout {
    void* current;
    void* system;
    char active[16], pending[16];
    char* root;
    unsigned creation[12];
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
extern char* _g_Game;
extern void* _g_pMaterialManager;
extern char* lbl_802A629C;
extern char* lbl_802A62A0;
extern int lbl_802A4A10;
extern char lbl_803038D8[];
extern const float lbl_802592A4, lbl_802592A8;
void __ct__4viewFv(void*);
void SetZLimits__4viewff(void*, float, float);
void SetViewport__4viewiiii(void*, int, int, int, int);
void fn_80159AB4();
void platform_system_install();
void fn_800862C4();
void platform_profiler_install();
void fn_800AC4C8(int, int);
void fn_800AA2E4();
void fn_800ABCD0();
void fn_800AD340();
void fn_800AA8C0();
char* MakeGame();
void fn_8007BDBC(int, int);
void Install__5CFontFv();
void Install__21UncompressedAnimationFUiUi(unsigned, unsigned);
void fn_8013877C(int*, int*);
void fn_801387C8();
void fn_8013882C();
void fn_800AD6B8(void*, void (*)(), void (*)());
void fn_800AD6B4(void*, int, int);
void fn_8008609C();
void fn_80201F9C();
void fn_80041BB0(char*);
void fn_800AD6B0(void*, int, int, int, int, int);
void fn_800B18C0(void*, int);
void fn_80005388(void*);
int APP_Quitting();
void fn_800ABACC(void*, int);
void fn_800AB7F8(void*, int);
void platform_post_remove();
void fn_800B2514();
void platform_profiler_remove();
void fn_800862E4();
void fn_80201F40();
void fn_800AC584();
void fn_800AA330();
void fn_800ABD10();
void fn_800ACEA4();
void fn_800AA918();
void fn_800FDD28();
void fn_80005EE8();
void fn_8001166C(void*, int);
int QuagMain__FiPPc(int, char**) {
    struct Slot { short offset, pad; void (*call)(void*); };
    struct IntSlot { short offset, pad; void (*call)(void*, int); };
    ENG_Activate__Fiiii(640, 480, 1, 0xc0000);
    fn_8003F964();
    unsigned view[110];
    __ct__4viewFv(view);
    int width, height;
    ENG_GetResolution__FRiRi(width, height);
    SetZLimits__4viewff(view, lbl_802592A4, lbl_802592A8);
    SetViewport__4viewiiii(view, 0, 0, width, height);
    fn_80159AB4();
    platform_system_install();
    fn_800862C4();
    platform_profiler_install();
    fn_800AC4C8(0, 0);
    fn_800AA2E4();
    fn_800ABCD0();
    fn_800AD340();
    fn_800AA8C0();
    _g_Game = MakeGame();
    fn_8007BDBC(width, height);
    IntSlot* init = (IntSlot*)((GameLayout*)_g_Game)->vtable;
    init[2].call(_g_Game + init[2].offset, 0);
    Slot* table = (Slot*)((AudioLayout*)lbl_802A62A0)->vtable;
    table[10].call(lbl_802A62A0 + table[10].offset);
    Install__5CFontFv();
    Install__21UncompressedAnimationFUiUi(32, 65536);
    int first, second;
    fn_8013877C(&first, &second);
    fn_800AD6B8(lbl_803038D8, fn_801387C8, fn_8013882C);
    fn_800AD6B4(lbl_803038D8, 1, 0);
    while (!lbl_802A4A10) {
        fn_8008609C();
        fn_80201F9C();
        fn_80041BB0(_g_Game);
        fn_800AD6B4(lbl_803038D8, 1, 0);
        fn_80006164();
        Slot* game = (Slot*)((GameLayout*)_g_Game)->vtable;
        game[4].call(_g_Game + game[4].offset);
        char* materials = (char*)_g_pMaterialManager;
        Slot* material = (Slot*)((MaterialLayout*)materials)->vtable;
        material[16].call(materials + material[16].offset);
        fn_800AD6B0(lbl_803038D8, 1, 99999, 99999, 99999, 99999);
        fn_800B18C0(0, 1);
        fn_80006174();
        fn_80005388(view);
        fn_80005288();
        fn_800ABACC(lbl_802A629C, APP_Quitting());
        fn_800AB7F8(lbl_802A629C, 0);
    }
    if (_g_Game) {
        IntSlot* destroy = (IntSlot*)((GameLayout*)_g_Game)->vtable;
        destroy[1].call(_g_Game + destroy[1].offset, 3);
    }
    _g_Game = 0;
    platform_post_remove();
    fn_800B2514();
    platform_profiler_remove();
    fn_800862E4();
    fn_80201F40();
    fn_800AC584();
    fn_800AA330();
    fn_800ABD10();
    fn_800ACEA4();
    fn_800AA918();
    fn_800FDD28();
    fn_80005EE8();
    fn_8001166C(view, 2);
    return 0;
}
}

extern "C" {
// 0x8003FD80 (100 bytes): fn_8003FD80
int fn_8003FD80(int mode, unsigned int kind) { if (kind == 65535) { if (mode) return fn_800AD684(lbl_803038D8, 600, 3, -1, -1); else return fn_800AD688(lbl_803038D8, 2); } return mode; }
}

extern "C" {
// 0x8003FDE4 (32 bytes): fn_8003FDE4
void fn_8003FDE4() {
    fn_8015971C();
}
}

extern "C" {
// 0x8003FE04 (44 bytes): fn_8003FE04
int fn_8003FE04() { return fn_8003FD80(1, 65535); }
}

extern "C" {
// 0x8003FE30 (44 bytes): fn_8003FE30
int fn_8003FE30() { return fn_8003FD80(0, 65535); }
}

extern "C" {
// 0x8003FE5C (872 bytes): fn_8003FE5C
void fn_800DCB2C(void*, int);
void fn_8007EB28(void*, int);
void fn_800855B4(void*, int);
void fn_80044EA0(void*, int);
void fn_80083020(void*, int);
void fn_801245C4(void*, int);
void fn_801266F0(void*, int);
void fn_80044BD0(void*, int);
void fn_800AD92C(void*, int);
extern char lbl_802A8190[];
extern char* m_EmptyData__Q25x_std6string;
void fn_80043418(RecoveryGameLevels*);
void fn_800415B8(RecoveryGameLevels*);
void fn_0x802229A8(void*);
void fn_8007EB88(void*);
void Delete__Q25x_std6stringFv(void*);
void __builtin_delete(void*);
void fn_80222928(void*, int);
void fn_80222894(void*, int);
void fn_80222208(void*, int);
void* fn_80044B68(void*);
void* fn_80044778(void*);
void* fn_80082FCC(void*);
void* platform_fonts_ctor(void*);
void* fn_800AD8E8(void*);
void* platform_tree_files_ctor(void*);
void* fn_80085504(void*);
void* fn_8007EABC(void*);
void* fn_800DCAC4(void*, int);
void* platform_actor_values_ctor(void*);
void fn_80222844(void*, void*);
void fn_8022286C(void*, void*);
void fn_80222900(void*, void*);
unsigned* __ct__Q25CGame18CLevelCreationInfoFv(unsigned*);
void reserve__Q25x_std6stringFUi(void*, unsigned);
void fn_8022240C(void*, int);
void fn_80222530(void*, int);
void fn_80222684(void*, int);
extern const unsigned lbl_802593A0;
extern const float lbl_802593A4, lbl_802593A8;
// Layout inferred from the constructor and cleanup accesses.
GameLayout* fn_8003FE5C(GameLayout* self, const char* title) {
    char allocators[4];
    // Share the zero value across pointer and flag initialization.
    unsigned zero = 0;
    self->vtable = lbl_802A8190;
    self->system = (void*)zero;
    fn_80222844(self->active, allocators);
    fn_80222844(self->pending, allocators + 1);
    char** root = &self->root;
    *root = m_EmptyData__Q25x_std6string;
    __ct__Q25CGame18CLevelCreationInfoFv(self->creation);
    self->filename = m_EmptyData__Q25x_std6string;
    char** titleSlot = &self->title;
    *titleSlot = m_EmptyData__Q25x_std6string;
    fn_8022286C(self->names, allocators + 2);
    fn_80222900(self->listeners, allocators + 3);
    self->host = 0;
    self->config = 0;
    void** valuesSlot = &self->values;
    self->values = 0;
    self->fonts = 0;
    self->resource = (void*)zero;
    self->language = 0;
    self->files = 0;
    self->memory = 0;
    self->sound = 0;
    self->input = 0;
    self->renderer = 0;
    self->message = m_EmptyData__Q25x_std6string;
    self->delta = lbl_802593A0;
    self->state = 0;
    __as__Q25x_std6stringFPCc(root, lbl_80259344);
    self->time = lbl_802593A0;
    GameLayout::Timer timer = {0, 0};
    self->timer = timer;
    self->scale = lbl_802593A0;
    self->paused = 0;
    self->current = 0;
    if (self->resource) fn_80046C28(self->resource, 3);
    self->resource = (void*)zero;
    self->rate = lbl_802593A0;
    self->headless = zero;
    self->farPlane = lbl_802593A4;
    self->color[0] = 255;
    self->color[1] = 255;
    self->color[2] = 255;
    self->color[3] = 255;
    self->nearPlane = lbl_802593A8;
    self->flags = 0x05035000;
    void* host = fn_80044B68(__nw__FUi(20));
    if (self->host) fn_80044BD0(self->host, 3);
    self->host = (char*)host;
    void* input = fn_80044778(__nw__FUi(28));
    __builtin_delete(self->input);
    self->input = input;
    __as__Q25x_std6stringFPCc(titleSlot, title);
    void* language = fn_80082FCC(__nw__FUi(16));
    if (self->language) fn_80083020(self->language, 3);
    self->language = language;
    void* fonts = platform_fonts_ctor(__nw__FUi(16));
    if (self->fonts) fn_801245C4(self->fonts, 3);
    self->fonts = fonts;
    void* system = fn_800AD8E8(__nw__FUi(20));
    if (self->system) fn_800AD92C(self->system, 3);
    self->system = system;
    void* files = platform_tree_files_ctor(__nw__FUi(112));
    if (self->files) fn_80044EA0(self->files, 3);
    self->files = files;
    void* memory = fn_80085504(__nw__FUi(300));
    if (self->memory) fn_800855B4(self->memory, 3);
    self->memory = memory;
    void* sound = fn_8007EABC(__nw__FUi(12));
    if (self->sound) fn_8007EB28(self->sound, 3);
    self->sound = sound;
    self->enabled = zero;
    self->locale = ((HostLayout*)self->host)->locale;
    void* renderer = fn_800DCAC4(__nw__FUi(28), 0);
    if (self->renderer) fn_800DCB2C(self->renderer, 3);
    self->renderer = renderer;
    void* values = platform_actor_values_ctor(__nw__FUi(32));
    if (*valuesSlot) fn_801266F0(*valuesSlot, 3);
    *valuesSlot = values;
    self->counters.a = 0;
    self->counters.b = 0;
    self->counters.c = 0;
    reserve__Q25x_std6stringFUi(&self->filename, 500);
    fn_8022240C(self->active, 10);
    fn_8022240C(self->pending, 10);
    fn_80222530(self->names, 10);
    fn_80222684(self->listeners, 10);
    reserve__Q25x_std6stringFUi(&self->message, 100);
    return self;
}
}

extern "C" {
// 0x800401C4 (636 bytes): fn_800401C4
inline void disposeString(char** str) {
    if (*str != m_EmptyData__Q25x_std6string) Delete__Q25x_std6stringFv(str);
}
inline void disposeCreationInfo(char* info) {
    disposeString(&((char**)info)[10]);
    disposeString((char**)info);
}
void fn_800401C4(char* self, int flags) {
    ((GameLayout*)self)->vtable = lbl_802A8190;
    fn_80043418((RecoveryGameLevels*)self);
    fn_800415B8((RecoveryGameLevels*)self);
    RecoveryGamePending* game = (RecoveryGamePending*)self;
    while (game->levels()->end > game->levels()->begin) {
        char* level = game->levels()->end[-1];
        fn_0x802229A8(game->levels());
        fn_80043048(self, level, 0, 0, 0);
    }
    fn_8007EB88(((GameLayout*)self)->sound);
    char* empty = m_EmptyData__Q25x_std6string;
    ((GameLayout*)self)->files = 0;
    char** str = &((GameLayout*)self)->message;
    if (*str != empty) Delete__Q25x_std6stringFv(str);
    if (((GameLayout*)self)->renderer) fn_800DCB2C(((GameLayout*)self)->renderer, 3);
    __builtin_delete(((GameLayout*)self)->input);
    if (((GameLayout*)self)->sound) fn_8007EB28(((GameLayout*)self)->sound, 3);
    if (((GameLayout*)self)->memory) fn_800855B4(((GameLayout*)self)->memory, 3);
    if (((GameLayout*)self)->files) fn_80044EA0(((GameLayout*)self)->files, 3);
    if (((GameLayout*)self)->language) fn_80083020(((GameLayout*)self)->language, 3);
    if (((GameLayout*)self)->resource) fn_80046C28(((GameLayout*)self)->resource, 3);
    if (((GameLayout*)self)->fonts) fn_801245C4(((GameLayout*)self)->fonts, 3);
    if (((GameLayout*)self)->values) fn_801266F0(((GameLayout*)self)->values, 3);
    char* manager = ((GameLayout*)self)->config;
    if (manager) {
        struct Slot { short offset, pad; void (*call)(void*, int); };
        Slot* table = (Slot*)((GameConfigLayout*)manager)->vtable;
        table[1].call(manager + table[1].offset, 3);
    }
    if (((GameLayout*)self)->host) fn_80044BD0(((GameLayout*)self)->host, 3);
    fn_80222928(self + 116, 2);
    fn_80222894(self + 100, 2);
    disposeString(&((GameLayout*)self)->title);
    disposeString(&((GameLayout*)self)->filename);
    disposeCreationInfo(self + 44);
    disposeString(&((GameLayout*)self)->root);
    fn_80222208(self + 24, 2);
    fn_80222208(self + 8, 2);
    if (((GameLayout*)self)->system) fn_800AD92C(((GameLayout*)self)->system, 3);
    if (flags & 1) __builtin_delete(self);
}
}

extern "C" {
// 0x80040440 (412 bytes): fn_80040440
void* fn_80042B44(RecoveryGamePending*, const char*);
char* FindLevelByFileName__5CGameCFPCc(RecoveryGameLevels*, const char*);
void fn_800525D0(void*, int);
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
    fn_80051D20(level, 28, 0, &event);
}
char* fn_80040440(char* self, const char* name, int, int callbacks, char* actor, int flags) {
    char* level = (char*)fn_80042B44((RecoveryGamePending*)self, name);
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
        fn_800525D0(level, flags);
        if (!((GameConfigLayout*)((GameLayout*)self)->config)->mode) {
            if (callbacks) {
                Slot* table = (Slot*)((GameLayout*)self)->vtable;
                table[9].call(self + table[9].offset);
            }
            Load__6CLevelFPCc(level, name);
            fn_802229B8(self + 24, &level);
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
// 0x800405DC (348 bytes): fn_800405DC
int x_stricmp__FPCcT0(const char*, const char*);
inline void tryStandby(char* level) {
    if (!level[849] && !level[850]) sendStandby(level);
}
struct ReverseLevel {
    char** cursor;
    ReverseLevel() : cursor(0) {}
    ReverseLevel(char** end) : cursor(end) {}
    bool operator!=(const ReverseLevel& rhs) const { return cursor != rhs.cursor; }
    char* operator*() const { return cursor[-1]; }
    void operator++() { --cursor; }
};
struct StandbyEvent { int code; ~StandbyEvent() {} };
int fn_800405DC(RecoveryGameLevels* self, const char* name) {
    StandbyEvent event;
    int found = 0;
    if (!name) {
        ReverseLevel it;
        // Keep the initial null cursor store separate from the end assignment.
        ((volatile ReverseLevel&)it).cursor = self->levels()->end;
        while (!found && it != ReverseLevel(self->levels()->begin)) {
            char* level = *it;
            if (!level[849]) {
                if (!level[850]) {
                    platform_level_standby(level, 1);
                    event.code = 128;
                    fn_80051D20(level, 28, 0, &event);
                }
                found = 1;
            }
            ++it;
        }
    } else {
        char** it = self->levels()->begin;
        while (!found && it != self->levels()->end) {
            char* level = *it;
            if (!x_stricmp__FPCcT0(((LevelLayout*)level)->filename, name)) {
                tryStandby(level);
                found = 1;
            }
            ++it;
        }
    }
    return found;
}
}

extern "C" {
// 0x80040738 (312 bytes): fn_80040738
int fn_800442D8(char*);
extern const char lbl_802593AC[];
void LogWarning__5CGameFPCce(void*, ...);
inline unsigned* initLevelInfo(unsigned* info, unsigned* second) {
    unsigned empty = (unsigned)m_EmptyData__Q25x_std6string;
    info[0] = empty;
    *second = empty;
    info[1] = 1;
    info[2] = 1;
    info[3] = 0;
    info[4] = 0;
    info[6] = 0;
    info[7] = 0;
    info[8] = 1;
    info[9] = 0;
    info[5] = 0;
    info[11] = 0;
    return info;
}
inline void copyLevelOptions(volatile unsigned* dest, const volatile unsigned* info) {
    dest[1] = info[1];
    dest[2] = info[2];
    dest[3] = info[3];
    dest[4] = info[4];
    dest[5] = info[5];
    dest[6] = info[6];
    dest[7] = info[7];
    dest[8] = info[8];
    dest[9] = info[9];
}
inline void assignLevelInfo(char* self, const volatile unsigned* info) {
    unsigned* dest = ((GameLayout*)self)->creation;
    *(x_std::string*)dest = *(const x_std::string*)info;
    copyLevelOptions(dest, info);
    *(x_std::string*)(dest + 10) = *(const x_std::string*)(info + 10);
    ((volatile unsigned*)dest)[11] = info[11];
}
inline void queueLevel(char* self, const volatile unsigned* info) {
    if (fn_800442D8(self))
        LogWarning__5CGameFPCce(self, lbl_802593AC, *(char**)info, (char*)((GameLayout*)self)->creation[0]);
    assignLevelInfo(self, info);
}
inline void clearLevelInfo(unsigned* info, unsigned* second) {
    if (*(volatile unsigned*)second != (unsigned)m_EmptyData__Q25x_std6string)
        Delete__Q25x_std6stringFv(second);
    if (info[0] != (unsigned)m_EmptyData__Q25x_std6string)
        Delete__Q25x_std6stringFv(info);
}
void ChangeToDataFileName__5CGameCFRQ25x_std6string(void*, char**);
void fn_80040738(char* self, const char* file, int a, int b) {
    unsigned info[12];
    initLevelInfo(info, info + 10);
    assignLevelInfo(self, info);
    clearLevelInfo(info, info + 10);
    char** name = (char**)((GameLayout*)self)->creation;
    __as__Q25x_std6stringFPCc(name, file);
    ((GameLayout*)self)->creation[4] = a;
    ((GameLayout*)self)->creation[3] = b;
    ChangeToDataFileName__5CGameCFRQ25x_std6string(self, name);
}
}

inline x_std::string::~string() {
    if (name != m_EmptyData__Q25x_std6string)
        Delete__Q25x_std6stringFv(this);
}

extern "C" {
// 0x80040870 (1012 bytes): fn_80040870
void fn_80043114(void*);
int x_TotalAllocatedBlocks__Fv();
void fn_8005263C(void*, int);
char** fn_80222ABC(char**, char**, char**);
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
            it = fn_80222A28(self->levels(), it);
            found = level;
        } else ++it;
    }
    return found;
}
inline x_std::string makePath(const unsigned* info) { return x_std::string(*(const x_std::string*)info); }
char* fn_80040870(char* self, const unsigned* info) {
    struct Slot { short offset, pad; void (*call)(void*); };
    struct Factory { short offset, pad; char* (*call)(void*, const char*); };
    struct Ready { short offset, pad; void (*call)(void*, void*, int); };
    RecoveryGameLevels* game = (RecoveryGameLevels*)self;
    RecoveryGamePending* pending = (RecoveryGamePending*)self;
    fn_80043114(self);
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
            fn_8005263C(level, blocks);
            fn_800525D0(level, info[11]);
            created = 1;
        } else {
            RecoveryLevelArray* active = game->levels();
            push = 0;
            char** it = fn_80222ABC(active->begin, active->end, &level);
            if (it != active->end) {
                fn_80222A28(active, it);
                fn_802229B8(active, &level);
                if (info[9]) platform_level_set_rendered(level, 1);
            }
        }
    } else {
        removePending(pending, copy.name);
        platform_level_moved(level, 1);
        if (info[9]) platform_level_set_rendered(level, 1);
    }
    __as__Q25x_std6stringFPCc(level + 168, (const char*)info[10]);
    if (push) ((CGame*)self)->PushLevel(level, info[4], info[3]);
    platform_level_portal(level, info[5]);
    platform_level_reload(level, info[1]);
    SetUpdated__6CLevelFi(level, info[2]);
    if (info[6]) {
        RecoveryLevelArray* v = game->levels();
        if (v->end[-1] == level && (unsigned)v->size() > 1) {
            int n = v->size();
            char** previous = v->slot(n - 2);
            char** last = v->slot(n - 1);
            char* temp = *last;
            *last = *previous;
            *previous = temp;
        }
    } else if (info[7]) {
        RecoveryLevelArray* v = game->levels();
        if (v->end[-1] == level) {
            char* last = v->end[-1];
            char** first = v->begin;
            v->end[-1] = *first;
            *first = last;
        }
    }
    if (created && level) {
        if (info[8]) {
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
// 0x80040C64 (1656 bytes): fn_80040C64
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
int fn_800B7180(GameFileParser*);
const char* platform_text_filename(void*);
void Add__19CIndexedStringGroupFPCcUi(void*, const char*, unsigned);
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
void __apl__Q25x_std6stringFPCc(void*, const char*);
void insert__Q25x_std6stringFUiRCQ25x_std6stringUiUi(void*, unsigned, const void*, unsigned, unsigned);
void fn_800431C4(char*, const char*);
char* DataFileName__5CGameCFPCc(void*, const char*);
void ReportSeriousError__5CGameFPCce(void*, ...);
extern char lbl_80309C16[], lbl_80309C00[];
extern const char lbl_802593E8[], lbl_80259400[], lbl_80259408[], lbl_8025940C[], lbl_80259444[];
extern const char lbl_80259470[], lbl_8025947C[], lbl_80259480[], lbl_8025949C[], lbl_802594A4[];
extern const char lbl_802594B8[], lbl_80259500[], lbl_80259534[];
inline int driveLetter(int c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}
struct GameFileName { char* text; ~GameFileName() { disposeString(&text); } };
int fn_80040C64(void* object, const char* filename) {
    struct StartLevel { short offset, pad; const char* (*call)(void*); };
    GameLayout* game = (GameLayout*)object;
    char* self = (char*)object;
    GameFileParser parser;
    __ct__20CPlainTextFileParserFPCc(&parser, filename);
    int success;
    {
        int error = 0;
        GameFileName current;
        __ct__Q25x_std6stringFPCc(&current, filename);
        // The initial level and the three directives use the same local storage.
        union FileArgument {
            unsigned info[12];
            struct { char* directory; unsigned reserved; char* redirected; } redirect;
            char* path;
            char* name;
        } work;
        StartLevel* table = (StartLevel*)game->vtable;
        const char* initial = table[16].call(self + table[16].offset);
        int useFile = initial == 0;
        if (initial) {
            Add__19CIndexedStringGroupFPCcUi(game->system, initial, 0);
            initLevelInfo(work.info, work.info + 10);
            __as__Q25x_std6stringFPCc(work.info, initial);
            work.info[8] = 1;
            if (fn_800442D8(self))
                LogWarning__5CGameFPCce(self, lbl_802593AC, *(char**)work.info, (char*)((GameLayout*)self)->creation[0]);
            unsigned* dest = ((GameLayout*)self)->creation;
            __as__Q25x_std6stringFRCQ25x_std6string((void*)dest, work.info);
            ((volatile unsigned*)dest)[1] = ((volatile unsigned*)work.info)[1];
            ((volatile unsigned*)dest)[2] = ((volatile unsigned*)work.info)[2];
            ((volatile unsigned*)dest)[3] = ((volatile unsigned*)work.info)[3];
            ((volatile unsigned*)dest)[4] = ((volatile unsigned*)work.info)[4];
            ((volatile unsigned*)dest)[5] = ((volatile unsigned*)work.info)[5];
            ((volatile unsigned*)dest)[6] = ((volatile unsigned*)work.info)[6];
            ((volatile unsigned*)dest)[7] = ((volatile unsigned*)work.info)[7];
            ((volatile unsigned*)dest)[8] = ((volatile unsigned*)work.info)[8];
            ((volatile unsigned*)dest)[9] = ((volatile unsigned*)work.info)[9];
            copyPendingName(work.info + 10, &dest[10]);
            ((volatile unsigned*)dest)[11] = ((volatile unsigned*)work.info)[11];
            clearLevelInfo(work.info, work.info + 10);
        }
        if (parser.open()) {
            Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_802593E8, current.text);
            GetNext__20CPlainTextFileParserFv(&parser);
            while (!parser.finished() && !error) {
                if (parser.isKey(lbl_80259400 /* GoTo */)) {
                    work.redirect.directory = m_EmptyData__Q25x_std6string;
                    const char* path = parser.value;
                    if (*path == '\\' || (driveLetter(*path) && path[1] == ':'))
                        __as__Q25x_std6stringFPCc(&work.redirect.directory, path);
                    else
                        __as__Q25x_std6stringFPCc(&work.redirect.directory, DataFileName__5CGameCFPCc(self, path));
                    work.redirect.redirected = m_EmptyData__Q25x_std6string;
                    __as__Q25x_std6stringFRCQ25x_std6string(&work.redirect.redirected, &work.redirect.directory);
                    if (((StringHeader*)work.redirect.redirected)[-1].length)
                        __apl__Q25x_std6stringFPCc(&work.redirect.redirected, lbl_80259408);
                    *(x_std::string*)&work.redirect.redirected += *(const x_std::string*)&current;
                    fn_800431C4(self, work.redirect.directory);
                    if (!Load__20CPlainTextFileParserFPCc(&parser, work.redirect.redirected, 0))
                        Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_8025940C, work.redirect.redirected);
                    else {
                        Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_80259444, work.redirect.directory);
                        __as__Q25x_std6stringFRCQ25x_std6string(&current, &work.redirect.redirected);
                    }
                    GetNext__20CPlainTextFileParserFv(&parser);
                    disposeString(&work.redirect.redirected);
                    disposeString(&work.redirect.directory);
                } else if (parser.isKey(lbl_80259470 /* DataPath */)) {
                    __ct__Q25x_std6stringFPCc(&work.path, parser.value);
                    if (!driveLetter(*work.path) || work.path[1] != ':') {
                        unsigned split = find_last_of__Q25x_std6stringCFPCcUi(&current, lbl_8025947C, npos__Q25x_std6string);
                        if (split != npos__Q25x_std6string)
                            insert__Q25x_std6stringFUiRCQ25x_std6stringUiUi(&work.path, 0, &current, 0, split + 1);
                    }
                    fn_800431C4(self, work.path);
                    Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_80259480, game->root);
                    GetNext__20CPlainTextFileParserFv(&parser);
                    disposeString(&work.path);
                } else if (parser.isKey(lbl_8025949C /* Level */) && parser.sameLine()) {
                    if (useFile) {
                        Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_802594A4, parser.value);
                        void* levels = game->system;
                        new (&work.name) x_std::string(((CGame*)game)->MakeDataFileName(parser.value));
                        Add__19CIndexedStringGroupFPCcUi(levels, work.name, 0);
                        disposeString(&work.name);
                    }
                    GetNext__20CPlainTextFileParserFv(&parser);
                } else if (parser.isKey(lbl_8025949C /* Level */)) {
                    ReportSeriousError__5CGameFPCce(self, lbl_802594B8);
                    error = 1;
                } else {
                    Print__7CDebugIFiPCce(lbl_80309C00, 0, lbl_80259500, parser.key,
                        fn_800B7180(&parser) ? platform_text_filename(parser.source()) : lbl_80259344);
                    error = 1;
                    GetNext__20CPlainTextFileParserFv(&parser);
                }
            }
        } else {
            ReportSeriousError__5CGameFPCce(self, lbl_80259534, current.text);
            error = 1;
        }
        success = !error;
    }
    __dt__20CPlainTextFileParserFv(&parser, 2);
    return success;
}
}

extern "C" {
// 0x800412DC (496 bytes): fn_800412DC
char* fn_80044A4C(void*);
void fn_80126744(void*, int, int);
void fn_800ADB08(void*);
void fn_80074D74(void*);
void fn_80124484(void*, const char*);
void fn_80043AF0(char*);
void fn_80082CC0(void*, const char*);
void fn_80045844(void*, const char*, int, int, int);
void fn_8007EC58(void*, const char*);
void fn_8007EBA8(void*, const char*);
void fn_8007EC34(void*, const char*);
void platform_memory_unit_initialize(void*, const char*);
char* DataFileName__5CGameCFPCc(void*, const char*);
extern int lbl_8030A970;
extern const char lbl_8025957C[], lbl_80259598[], lbl_802595B4[];
extern const char lbl_802595CC[], lbl_802595E4[], lbl_802595FC[];
void fn_800412DC(char* self, char* config) {
    if (!config) config = fn_80044A4C(__nw__FUi(112));
    char* old = ((GameLayout*)self)->config;
    if (old) {
        struct Slot { short offset, pad; void (*call)(void*, int); };
        Slot* table = (Slot*)((GameConfigLayout*)old)->vtable;
        table[1].call(old + table[1].offset, 3);
    }
    ((GameLayout*)self)->config = config;
    fn_80126744(((GameLayout*)self)->values, ((GameConfigLayout*)config)->width, ((GameConfigLayout*)config)->height);
    fn_800ADB08(((GameLayout*)self)->system);
    RecoveryGameLevels* game = (RecoveryGameLevels*)self;
    while (game->levels()->end > game->levels()->begin) ((CGame*)self)->PopLevel();
    struct Slot { short offset, pad; void (*call)(void*); };
    Slot* table = (Slot*)((GameLayout*)self)->vtable;
    table[13].call(self + table[13].offset);
    if (!self[226]) {
        fn_80074D74(_g_pMaterialManager);
        fn_80124484(((GameLayout*)self)->fonts, lbl_8025957C);
    }
    fn_80043AF0(self);
    fn_80082CC0(((GameLayout*)self)->language, lbl_80259598);
    fn_8008317C(((GameLayout*)self)->language);
    if (!self[226]) {
        if (!lbl_8030A970) {
            fn_80045844(((GameLayout*)self)->files, DataFileName__5CGameCFPCc(self, lbl_802595B4), 0, 0, 0);
            fn_8007EC58(((GameLayout*)self)->sound, DataFileName__5CGameCFPCc(self, lbl_802595CC));
            fn_8007EBA8(((GameLayout*)self)->sound, DataFileName__5CGameCFPCc(self, lbl_802595E4));
            fn_8007EC34(((GameLayout*)self)->sound, DataFileName__5CGameCFPCc(self, lbl_802595B4));
        }
        platform_memory_unit_initialize(((GameLayout*)self)->memory, DataFileName__5CGameCFPCc(self, lbl_802595FC));
    }
    if (((GameConfigLayout*)((GameLayout*)self)->config)->mode) ((CPortalManager*)self)->Initialize();
}
}

extern "C" {
// 0x800414CC (236 bytes): fn_800414CC
void fn_80050484(void*);
int FollowBehavior__13CJinxedCameraCFv(void*);
void platform_level_set_rendered(void*, int);
void fn_800414CC(RecoveryGameLevels* self) {
    char** it = self->levels()->begin;
    while (it != self->levels()->end) {
        char* level = *it;
        if (level[850]) {
            platform_level_standby(level, 0);
            it = fn_80222A28(self->levels(), it);
            fn_802229B8(((RecoveryGamePending*)self)->levels(), &level);
            fn_80050484(level);
            if ((FollowBehavior__13CJinxedCameraCFv(level) & 2) &&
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
// 0x800415B8 (264 bytes): fn_800415B8
void fn_800415B8(RecoveryGameLevels* self) {
    for (int i = self->levels()->size() - 1; i >= 0; --i) {
        char** it = self->levels()->begin + i;
        char* level = *it;
        if (level[849]) {
            fn_80222A28(self->levels(), it);
            fn_80043048(self, level, 1, 1, 1);
            GameLayout::Timer empty = {0, 0};
            ((GameLayout*)self)->timer = empty;
        }
    }
    RecoveryGamePending* game = (RecoveryGamePending*)self;
    for (int i = game->levels()->size() - 1; i >= 0; --i) {
        char** it = game->levels()->begin + i;
        char* level = *it;
        if (level[849]) {
            fn_80222A28(game->levels(), it);
            fn_80043048(self, level, 1, 1, 0);
        }
    }
}
}

extern "C" {
// 0x800416C0 (312 bytes): fn_800416C0
void ENG_BeginRenderMode();
void fn_800DCCFC(void*, void*);
void fn_800DCC58(void*);
void fn_80043114(void*);
void fn_80072A70(void*, int);
void fn_8007ED84(void*);
inline void releaseLevel(void* game, void* object, int materials, int flush, int sound) {
    char* self = (char*)game;
    char* level = (char*)object;
    ENG_BeginRenderMode();
    fn_800DCCFC(((GameLayout*)self)->renderer, level);
    if (level) {
        struct Slot { short offset, pad; void (*call)(void*, int); };
        Slot* table = (Slot*)((LevelLayout*)level)->vtable;
        table[2].call(level + table[2].offset, 3);
    }
    fn_800DCC58(((GameLayout*)self)->renderer);
    fn_80043114(self);
    if (materials) fn_80072A70(_g_pMaterialManager, 2);
    if (flush) {
        struct Slot { short offset, pad; void (*call)(void*); };
        char* manager = lbl_802A629C;
        Slot* table = (Slot*)((AudioLayout*)manager)->vtable;
        Slot* method = table + 7;
        method->call(manager + method->offset);
    }
    if (sound) fn_8007ED84(((GameLayout*)self)->sound);
}
void fn_80051134(void*);
int fn_80051F54(void*);
void fn_800416C0(RecoveryGameLevels* self) {
    for (int i = self->levels()->size() - 1; i >= 0; --i) {
        char* level = self->levels()->at(i);
        fn_80051134(level);
        if (fn_80051F54(level)) {
            int state = ((LevelLayout*)level)->state;
            int ready = 0;
            if (!state) ready = 1;
            else if (state == 11) ready = 1;
            if (ready) {
                fn_80222A28(self->levels(), self->levels()->begin + i);
                releaseLevel(self, level, 1, 1, 0);
                GameLayout::Timer empty = {0, 0};
                ((GameLayout*)self)->timer = empty;
            }
        }
    }
}
}

extern "C" {
// 0x800417F8 (952 bytes): fn_800417F8
extern int lbl_8030A9B4;
extern char lbl_8031FB30[], lbl_803038D8[];
extern const float lbl_80259634;
char* Player__6CLevelCFi(char*, int);
int fn_800D2424(void*);
int* fn_800D5F8C(void*);
struct GameListeners;
void fn_80041DD4(GameListeners*);
void Tick__13CSoundManagerFv(void*);
void fn_80044618(void*, float);
int fn_801387C0();
void fn_800AD6BC(void*, int);
void fn_800846D0(void*);
void fn_80050F80(void*);
void fn_800DCC54(void*);
void fn_800441E8(void*);
inline char* currentLevel(RecoveryLevelArray* list) {
    int empty = list->end <= list->begin;
    return !empty ? list->end[-1] : 0;
}
inline int playerActive(char* player) {
    return ((ActorLayout*)player)->active && fn_800D2424(player);
}
inline int inputPressed(int* input) {
    struct Device { char pad[32]; int flags; char rest[48]; };
    int pressed = 1;
    Device* devices = (Device*)lbl_8031FB30;
    int* flags = &devices->flags;
    if (!(flags[input[1]*21] & 8)) pressed = 0;
    return pressed;
}
void __ct__Q25x_std6stringFRCQ25x_std6string(void*, const void*);
void fn_800417F8(char* self, float delta) {
    struct Slot { short offset, pad; void (*call)(void*); };
    struct Action { short offset, pad; void (*call)(void*, int); };
    struct Update { short offset, pad; void (*call)(void*, float); };
    RecoveryGameLevels* game = (RecoveryGameLevels*)self;
    if (lbl_8030A9B4 && currentLevel(game->levels()) && Player__6CLevelCFi(currentLevel(game->levels()), 0)
        && playerActive(Player__6CLevelCFi(currentLevel(game->levels()), 0))
        && inputPressed(fn_800D5F8C(Player__6CLevelCFi(currentLevel(game->levels()), 0)))) {
        Action* table = (Action*)((GameLayout*)self)->vtable;
        table[51].call(self + table[51].offset, 0);
    }
    fn_800416C0(game);
    fn_800415B8(game);
    fn_800414CC(game);
    fn_80041DD4((GameListeners*)self);
    int tick = 1;
    if (self[224] && !((GameConfigLayout*)((GameLayout*)self)->config)->mode) {
        Slot* table = (Slot*)((GameLayout*)self)->vtable;
        table[10].call(self + table[10].offset);
        tick = 1;
    }
    if (tick) {
        // A single pass keeps delta in f31 across the manager calls.
        do {
            ((GameLayout*)self)->elapsed += delta;
            Tick__13CSoundManagerFv(((GameLayout*)self)->sound);
            fn_80044618(((GameLayout*)self)->input, delta);
        } while (false);
        if (fn_800442D8(self)) {
            fn_800AD6BC(lbl_803038D8, fn_801387C0());
            unsigned data[12];
            unsigned* copy = data;
            const volatile unsigned* pending = ((GameLayout*)self)->creation;
            new(data) x_std::string(*(x_std::string*)(self + 44));
            copyLevelOptions(copy, pending);
            __ct__Q25x_std6stringFRCQ25x_std6string(data + 10, self + 84);
            copy[11] = pending[11];
            __as__Q25x_std6stringFPCc(self + 44, lbl_80259344);
            fn_80040870(self, data);
            if (data[10] != (unsigned)m_EmptyData__Q25x_std6string)
                Delete__Q25x_std6stringFv(data + 10);
            if (data[0] != (unsigned)m_EmptyData__Q25x_std6string)
                Delete__Q25x_std6stringFv(data);
        }
        fn_800846D0(((GameLayout*)self)->memory);
        int allow = 1;
        for (int i = game->levels()->size() - 1; i >= 0; --i) {
            char* level = game->levels()->at(i);
            int run = !level[850] && allow && level[844];
            if (run) {
                ((GameLayout*)self)->levelTime = ((LevelLayout*)level)->time + delta;
                Update* table = (Update*)((LevelLayout*)level)->vtable;
                table[6].call(level + table[6].offset, delta);
                ((GameLayout*)self)->levelTime = lbl_80259634;
            } else fn_80050F80(level);
            allow = allow && level[846];
        }
        ++((GameLayout*)self)->state;
    }
    fn_800DCC54(((GameLayout*)self)->renderer);
    fn_800441E8(self);
}
}

extern "C" {
// 0x80041BB0 (548 bytes): fn_80041BB0
long long fn_8013ACB8();
extern double g_sOneOverTimerTicksPerSecond;
extern const float lbl_8025965C;
extern void* lbl_802A4B48;
extern const char lbl_80259638[];
extern void (*lbl_802A6758)();
const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float*, const float*);
void fn_80074E70(void*);
void VRAM_NewVramChain(void*, float);
void fn_80084444(void*);
int fn_80044104(void**);
char* fn_80044120(void**, int);
void ReportSeriousError__5CGameFPCce(void*, ...);
void fn_80052464(void*);
void fn_80041BB0(char* self) {
    struct Frame { char pad[132]; float delta; char gap[32]; long long last; };
    Frame* frame = (Frame*)self;
    struct Tick { short offset, pad; float (*call)(void*, float); };
    struct Change { short offset, pad; void (*call)(void*, int, int); };
    int previous = *(int*)((GameLayout*)self)->input;
    long long now = fn_8013ACB8();
    long long elapsed = frame->last ? now - frame->last : 0;
    float seconds = elapsed * g_sOneOverTimerTicksPerSecond;
    float minimum = lbl_8025965C;
    *(volatile float*)&frame->delta = seconds;
    float speed = lbl_8030A8B4;
    frame->last = now;
    frame->delta = seconds * speed;
    frame->delta = *max__H1Zf_5x_stdRCX01T1_RCX01(&frame->delta, &minimum);
    Tick* table = (Tick*)((GameLayout*)self)->vtable;
    frame->delta = table[38].call(self + table[38].offset, frame->delta);
    fn_80074E70(_g_pMaterialManager);
    VRAM_NewVramChain(self, frame->delta);
    table = (Tick*)((GameLayout*)self)->vtable;
    table[3].call(self + table[3].offset, frame->delta);
    ((CGame*)self)->UpdateFakeJoystickInputs();
    int current = *(int*)((GameLayout*)self)->input;
    if (previous != current) {
        Change* changes = (Change*)((GameLayout*)self)->vtable;
        changes[36].call(self + changes[36].offset, previous, current);
    }
    if (lbl_802A4B48) fn_80084444(lbl_802A4B48);
    if (!((RecoveryGameLevels*)self)->levels()->size() && !fn_800442D8(self)) {
        if (fn_80044104((void**)self) <= 0)
            ReportSeriousError__5CGameFPCce(self, lbl_80259638);
        else fn_80040738(self, fn_80044120((void**)self, 0), 0, 0);
    }
    RecoveryGamePending* pending = (RecoveryGamePending*)self;
    for (unsigned i = 0; i < (unsigned)pending->levels()->size(); ++i)
        fn_80052464(pending->levels()->at(i));
    lbl_802A6758();
}
}

extern "C" {
// 0x80041DD4 (548 bytes): fn_80041DD4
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
int fn_800524F0(char*);
char* __rf__17safe_ptrCFv(void*);
LevelListener* fn_80222B18(LevelListeners*, LevelListener*);
inline void notifyListeners(GameListeners* self, char* level) {
    if (fn_800524F0(level)) {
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
            if (remove) it = fn_80222B18(self->list(), it);
            else ++it;
        }
    }
}
void fn_80041DD4(GameListeners* self) {
    RecoveryGamePending* pending = (RecoveryGamePending*)self;
    for (unsigned i = 0; i < (unsigned)pending->levels()->size(); ++i)
        notifyListeners(self, pending->levels()->at(i));
    RecoveryGameLevels* active = (RecoveryGameLevels*)self;
    for (unsigned i = 0; i < (unsigned)((RecoveryGameLevels*)self)->levels()->size(); ++i)
        notifyListeners(self, active->levels()->at(i));
}
}

extern "C" {
// 0x80041FF8 (344 bytes): fn_80041FF8
void fn_80041FF8(char* self, const char* name) {
    fn_80043418((RecoveryGameLevels*)self);
    unsigned info[12];
    initLevelInfo(info, info + 10);
    __as__Q25x_std6stringFPCc(info, ((GameLayout*)self)->filename);
    __as__Q25x_std6stringFPCc(info + 10, name);
    queueLevel(self, info);
    clearLevelInfo(info, info + 10);
}
}

extern "C" {
// 0x80042150 (396 bytes): fn_80042150
extern char* _g_pFogManager;
extern const float lbl_80259660, lbl_80259664;
void fn_800056FC(int, float);
void fn_800B18C0(void*, int);
void fn_80042150(char* self) {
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
        if (!first) fn_800056FC(0, lbl_80259660);
        ((GameLayout*)self)->levelTime = ((LevelLayout*)level)->time;
        if (level[845]) {
            Slot* table = (Slot*)((LevelLayout*)level)->vtable;
            table[9].call(level + table[9].offset);
            fn_800B18C0(level, 0);
        }
        ++k;
        *(char**)self = 0;
        ((GameLayout*)self)->levelTime = lbl_80259664;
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
// 0x80042504 (256 bytes): fn_80042504
struct GameFlags { char pad[184]; unsigned state; };
void fn_80042504(GameFlags* self, unsigned flags) {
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
// 0x80042604 (232 bytes): fn_80042604
void* x_memcpy__FPvPCvi(void*, const void*, int);
int fn_80042604(char** str) {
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
// 0x800427FC (436 bytes): fn_800427FC
void __ct__Q25x_std6stringFRCQ25x_std6string(void*, const void*);
void fn_80222B58(void*);
bool platform_has_pending_levels(void*);
int fn_800427FC(char* self, unsigned flags) {
    int pending = platform_has_pending_levels(self);
    if (pending) {
        struct Entry { char* name; unsigned char a, b; };
        struct List { void* spare; Entry* begin; Entry* end; };
        List* list = (List*)((GameLayout*)self)->names;
        Entry* last = list->end - 1;
        struct Pending { Entry copy; unsigned info[12]; } work;
        Entry* entry = &work.copy;
        __ct__Q25x_std6stringFRCQ25x_std6string(entry, last);
        entry->a = last->a;
        entry->b = last->b;
        fn_80222B58(list);
        unsigned* info = initLevelInfo(work.info, work.info + 10);
        *(x_std::string*)info = *(const x_std::string*)entry;
        work.info[4] = work.copy.a;
        work.info[3] = work.copy.b;
        work.info[8] = flags;
        if (fn_800442D8(self))
            LogWarning__5CGameFPCce(self, lbl_802593AC, *(char**)work.info, (char*)((GameLayout*)self)->creation[0]);
        unsigned* dest = ((GameLayout*)self)->creation;
        __as__Q25x_std6stringFRCQ25x_std6string((void*)dest, work.info);
        ((volatile unsigned*)dest)[1] = ((volatile unsigned*)work.info)[1];
        ((volatile unsigned*)dest)[2] = ((volatile unsigned*)work.info)[2];
        ((volatile unsigned*)dest)[3] = ((volatile unsigned*)work.info)[3];
        ((volatile unsigned*)dest)[4] = ((volatile unsigned*)work.info)[4];
        ((volatile unsigned*)dest)[5] = ((volatile unsigned*)work.info)[5];
        ((volatile unsigned*)dest)[6] = ((volatile unsigned*)work.info)[6];
        ((volatile unsigned*)dest)[7] = ((volatile unsigned*)work.info)[7];
        ((volatile unsigned*)dest)[8] = ((volatile unsigned*)work.info)[8];
        ((volatile unsigned*)dest)[9] = ((volatile unsigned*)work.info)[9];
        copyPendingName(work.info + 10, (void*)&dest[10]);
        ((volatile unsigned*)dest)[11] = ((volatile unsigned*)work.info)[11];
        clearLevelInfo(work.info, work.info + 10);
        if (entry->name != m_EmptyData__Q25x_std6string)
            Delete__Q25x_std6stringFv(entry);
    }
    return pending;
}
}

extern "C" {
// 0x800429B0 (152 bytes): fn_800429B0
void fn_800429B0(RecoveryGameLevels* self) { int event[2]; int* payload=event; unsigned i=0; fn_8005E3D4(payload); for (; i<(unsigned)self->levels()->size(); ++i) { char* level=self->levels()->at(i); if (!level[849]) fn_80051D20(level,19,0,payload); } }
}

extern "C" {
// 0x80042A48 (8 bytes): fn_80042A48
void* fn_80042A48(void*, void* value) {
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
// 0x80042B34 (8 bytes): fn_80042B34
int fn_80042B34() {
    return 0;
}
}

extern "C" {
// 0x80042B3C (8 bytes): fn_80042B3C
int fn_80042B3C() {
    return 0;
}
}

extern "C" {
// 0x80042B44 (152 bytes): fn_80042B44
void* fn_80042B44(RecoveryGamePending* self, const char* name) { for (unsigned i=0; i<(unsigned)self->levels()->size(); ++i) { char* level=self->levels()->at(i); if (x_strcmp__FPCcT0(((LevelLayout*)level)->filename,name)==0) return self->levels()->at(i); } return 0; }
}

extern "C" {
// 0x80042BDC (220 bytes): fn_80042BDC
int fn_80042BDC(RecoveryGamePending* self, int mask1, int mask2) { int found=0; char** it=self->levels()->begin; while (it<self->levels()->end) { char* level=*it; bool matches=(!mask1 || (((LevelLayout*)level)->flags&mask1)) && (!mask2 || (((LevelLayout*)level)->flags2&mask2)); if (matches) { it=fn_80222A28(self->levels(),it); found=1; fn_80043048(self,level,1,1,0); } else ++it; } return found; }
}

extern "C" {
// 0x80042CB8 (172 bytes): fn_80042CB8
int fn_80042CB8(RecoveryGamePending* self, const char* name) { int found=0; RecoveryLevelArray* v=self->levels(); char** it=v->begin; while (!found && it<self->levels()->end) { char* level=*it; if (x_strcmp__FPCcT0(((LevelLayout*)level)->filename,name)==0) { it=fn_80222A28(self->levels(),it); found=1; fn_80043048(self,level,1,1,0); } else ++it; } return found; }
}

extern "C" {
// 0x80042D64 (224 bytes): fn_80042D64
int fn_80042D64(RecoveryGameLevels* self, int mask1, int mask2) { int found=0; for (char** it=self->levels()->begin; it!=self->levels()->end; ++it) { char* level=*it; bool matches=(!level[849] && (!mask1 || (((LevelLayout*)level)->flags&mask1)) && (!mask2 || (((LevelLayout*)level)->flags2&mask2))); if (matches) { platform_level_standby(level,1); found=1; int event=128; fn_80051D20(level,28,0,&event); } } return found; }
}

// 0x80042E44 (104 bytes): CGame::MoveLevelToStandby
void CGame::MoveLevelToStandby(void* level) { char* p = (char*)level; if (!p[849] && !p[850]) { platform_level_standby(level, 1); int event = 128; fn_80051D20(level, 28, 0, &event); } }

extern "C" {
// 0x80042EAC (8 bytes): fn_80042EAC
int fn_80042EAC() {
    return 0;
}
}

extern "C" {
// 0x80042EB4 (72 bytes): __ct__Q25CGame18CLevelCreationInfoFv
unsigned* __ct__Q25CGame18CLevelCreationInfoFv(unsigned* info) { return initLevelInfo(info, info + 10); }
}

extern "C" {
// 0x80042EFC (192 bytes): PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo
void PushLevelSoon__5CGameFRCQ25CGame18CLevelCreationInfo(char* self, const unsigned* info) { queueLevel(self, info); }
}

extern "C" {
// 0x80042FBC (36 bytes): fn_80042FBC
void* fn_80042FBC(char* p, const char* value) {
    return __as__Q25x_std6stringFPCc(p + 92, value);
}
}

// 0x80042FE0 (4 bytes): CActor::HandleSpawnedParticle
void CActor::HandleSpawnedParticle(void*) {
}

extern "C" {
// 0x80042FE4 (4 bytes): fn_80042FE4
void fn_80042FE4() {
}
}

// 0x80042FE8 (4 bytes): CPortalManager::Initialize
void CPortalManager::Initialize() {
}

// 0x80042FEC (92 bytes): CGame::InitializeFileSystem
void CGame::InitializeFileSystem() { char* self = (char*)this; while (!fn_80040C64(this, platform_initial_game_filename(((GameLayout*)self)->host, ((GameLayout*)self)->title))) x_printf__FPCce(lbl_80259618); }

extern "C" {
// 0x80043048 (204 bytes): fn_80043048
void fn_80043048(void* game, void* object, int materials, int flush, int sound) {
    releaseLevel(game, object, materials, flush, sound);
}
}

extern "C" {
// 0x80043114 (76 bytes): fn_80043114
extern char* _g_GameAllocator;
void fn_800FECCC();
void fn_800FDD00();
void fn_80043114(void*) {
    struct Slot { short offset, pad; void (*call)(void*); };
    char* allocator = _g_GameAllocator;
    if (allocator) {
        Slot* table = *(Slot**)allocator;
        table[5].call(allocator + table[5].offset);
    }
    fn_800FECCC();
    fn_800FDD00();
}
}

extern "C" {
// 0x80043160 (76 bytes): fn_80043160
float fn_80043160(float x) { float upper = lbl_80259B80 * lbl_8030A8B4; float lower = lbl_80259704; float result; if (x <= lower) result = lower; else if (x >= upper) result = upper; else result = x; return result; }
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
// 0x800431B4 (8 bytes): fn_800431B4
int fn_800431B4() {
    return -1;
}
}

extern "C" {
// 0x800431BC (8 bytes): fn_800431BC
int fn_800431BC() {
    return 0;
}
}

extern "C" {
// 0x800431C4 (136 bytes): fn_800431C4
inline int recovery_name_length(const char* name) { if (name) return x_strlen__FPCc(name); return 0; }
void fn_800431C4(char* self, const char* name) { if (recovery_name_length(name) <= 259) { void* str = self + 40; __as__Q25x_std6stringFPCc(str, name); if (!compare__Q25x_std6stringCFPCc(str, lbl_80259668)) __as__Q25x_std6stringFPCc(str, lbl_80259344); x_to_lower__Q25x_std6stringFv(str); } }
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
void* CGame::PushLevel(void* level, int dead, int others) { char* self=(char*)this; if (!level) { struct VSlot { short offset; short pad; void* (*call)(void*,int); }; VSlot* table=(VSlot*)((GameLayout*)self)->vtable; level=table[20].call(self+table[20].offset,0); } fn_802229B8(self+8,&level); platform_level_set_dead(level,dead); SetAllowsOthersToUpdate__6CLevelFi(level,others); fn_80050268(level,0); platform_level_standby(level,0); GameLayout::Timer empty={0,0}; ((GameLayout*)self)->timer=empty; return level; }

extern "C" {
// 0x800433D8 (4 bytes): fn_800433D8
void fn_800433D8() {
}
}

// 0x800433DC (60 bytes): CGame::PopLevel
void CGame::PopLevel() { void*** p = (void***)((GameLayout*)this)->active; if (p[2] > p[1]) fn_80050268(p[2][-1], 1); }

extern "C" {
// 0x80043418 (120 bytes): fn_80043418
void fn_80043418(RecoveryGameLevels* self) { for (unsigned int i=0; i<(unsigned int)self->levels()->size(); ++i) fn_80050268(self->levels()->at(i),1); }
}

extern "C" {
// 0x80043490 (44 bytes): fn_80043490
void fn_80043490(void*, void* p) { if (p) fn_80050268(p, 1); }
}

extern "C" {
// 0x800434BC (132 bytes): fn_800434BC
void fn_800434BC(RecoveryGameLevels* self, void* skip) { for (unsigned int i=0; i<(unsigned int)self->levels()->size(); ++i) { char* p=self->levels()->at(i); if (p!=skip) fn_80050268(p,1); } }
}

extern "C" {
// 0x80043540 (4 bytes): fn_80043540
void fn_80043540() {
}
}

extern "C" {
// 0x80043544 (36 bytes): fn_80043544
void fn_80043544(void*, void* p) { fn_80057438(p); }
}

extern "C" {
// 0x80043568 (36 bytes): fn_80043568
void fn_80043568(void*, void* p) { fn_80059030(p); }
}

extern "C" {
// 0x8004358C (36 bytes): fn_8004358C
void fn_8004358C(void*, void* p) { fn_800578E8(p); }
}

extern "C" {
// 0x800435B0 (4 bytes): fn_800435B0
void fn_800435B0() {
}
}

extern "C" {
// 0x800435B4 (56 bytes): fn_800435B4
void* fn_800435B4(void*, void* value) {
    return fn_80070F60(__nw__19CGameClassAllocatorUi(48), value);
}
}

extern "C" {
// 0x800435EC (40 bytes): fn_800435EC
void* fn_800435EC() {
    return fn_800D92B4(fn_800D9314(20));
}
}

extern "C" {
// 0x80043614 (80 bytes): fn_80043614
void* fn_80043614(void*, void* a) {
    int n = x_TotalAllocatedBlocks__Fv(); void* p = fn_80046F80(__nw__FUi(864), a); fn_8005263C(p, n); return p;
}
}

extern "C" {
// 0x80043664 (240 bytes): CreateActor__5CGameFP6CLevelPCcPCcPCc
struct ActorFactory {
    const char* type;
    void* (*create)(const char*, const char*, const char*);
};
extern const ActorFactory lbl_80259884[];
extern const char lbl_8025968C[];
const ActorFactory* FindCreationInfo__13ActorCreationFPCcPCQ213ActorCreation13CCreationInfoi(const char*, const ActorFactory*, int);
void* __ct__6CActorFPCcPCcPCc_800BA2D4(void*, const char*, const char*, const char*);
void* fn_800E7BAC(void*, const char*, const char*, const char*);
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
    if (!actor && !x_stricmp__FPCcT0(type, lbl_8025968C))
        actor = fn_800E7BAC(((LevelLayout*)level)->actors, name, type, args);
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
// 0x800437CC (124 bytes): fn_800437CC
void fn_800437CC(char** str) {
    fn_80042604(str);
    if (*(int*)(*str - 8)) {
        char* p = x_data__Q25x_std6stringFv(str);
        while (*p) { if (*p == '/') *p = '\\'; ++p; }
        x_resize__Q25x_std6stringFUi(str, *(unsigned int*)(*str - 8));
    }
}
}

extern "C" {
// 0x80043848 (12 bytes): fn_80043848
char* fn_80043848() {
    return lbl_80259694;
}
}

// 0x80043854 (44 bytes): CGame::ScreenWidth
int CGame::ScreenWidth() { int width, height; ENG_GetResolution__FRiRi(width, height); return width; }

// 0x80043880 (44 bytes): CGame::ScreenHeight
int CGame::ScreenHeight() { int width, height; ENG_GetResolution__FRiRi(width, height); return height; }

extern "C" {
// 0x800438AC (196 bytes): fn_800438AC
void* fn_800438AC(char* self, int mask, int require1, int require2) { RecoveryLevelArray* levels = ((RecoveryGameLevels*)self)->levels(); int covered1 = 0, covered2 = 0; char* result = 0; for (int i=levels->size()-1; !result && i>=0; --i) { char* level=levels->at(i); if (!level[849] && (((LevelLayout*)level)->flags & mask) && (!require1 || (level[844] && !covered1)) && (!require2 || (level[845] && !covered2))) result=level; if (!level[846]) covered1=1; if (!level[847]) covered2=1; } return result; }
}

extern "C" {
// 0x80043970 (184 bytes): fn_80043970
void* fn_80043970(char* self, int id) { RecoveryLevelArray* active = ((RecoveryGameLevels*)self)->levels(); char* result = 0; for (int i = ((RecoveryGameLevels*)self)->levels()->size() - 1; !result && i >= 0; --i) { char* level = ((RecoveryGameLevels*)self)->levels()->at(i); if (((LevelLayout*)level)->id == id) result = level; } RecoveryLevelArray* pending = ((RecoveryGamePending*)self)->levels(); for (int i = pending->size() - 1; !result && i >= 0; --i) { char* level = pending->at(i); if (((LevelLayout*)level)->id == id) result = level; } return result; }
}

extern "C" {
// 0x80043A28 (40 bytes): fn_80043A28
void* fn_80043A28() {
    return fn_8007934C(__nw__19CGameClassAllocatorUi(72));
}
}

extern "C" {
// 0x80043A50 (40 bytes): fn_80043A50
void* fn_80043A50() {
    return fn_80079B30(__nw__19CGameClassAllocatorUi(172));
}
}

extern "C" {
// 0x80043A78 (40 bytes): fn_80043A78
void* fn_80043A78() {
    return fn_80076E98(__nw__19CGameClassAllocatorUi(112));
}
}

extern "C" {
// 0x80043AA0 (40 bytes): fn_80043AA0
void* fn_80043AA0() { return platform_navlink_ctor(__nw__19CGameClassAllocatorUi(36)); }
}

extern "C" {
// 0x80043AC8 (40 bytes): fn_80043AC8
void* fn_80043AC8() {
    return fn_80076200(__nw__FUi(92));
}
}

extern "C" {
// 0x80043AF0 (108 bytes): fn_80043AF0
void fn_80043AF0(char* self) { GetDataFileName__5CGameCFPCcPc(self, lbl_802A4A1C, platform_full_name); char* filename = platform_full_name; void* mem = __nw__FUi(20); void* value = fn_80046BCC(mem, filename); void** slot = &((GameLayout*)self)->resource; if (*slot) fn_80046C28(*slot, 3); *slot = value; }
}

// 0x80043B5C (60 bytes): CGame::ResetHistories
void CGame::ResetHistories() { RecoveredSafePointer p = ((GameLayout*)this)->histories; if (p) fn_80046CEC(p.p); }

extern "C" {
// 0x80043B98 (4 bytes): fn_80043B98
void fn_80043B98() {
}
}

extern "C" {
// 0x80043B9C (140 bytes): fn_80043B9C
void fn_80043B9C(char* self, void* name, int value, int, int, int enabled, int arg) { RecoveredSafePointer* manager = &((GameLayout*)self)->histories; if (*manager && name && fn_80046314(manager->p, name, value) && enabled) fn_80043E58(self, name, value, arg); }
}

extern "C" {
// 0x80043C28 (160 bytes): fn_80043C28
void fn_80043C28(char* self, void* name, int value, int enabled, int arg) { RecoveredSafePointer* manager = &((GameLayout*)self)->histories; if (*manager && name) { int result = fn_80043CC8(self, name) + value; if (fn_80046600(manager->p, name, value) && enabled) fn_80043E58(self, name, result, arg); } }
}

extern "C" {
// 0x80043CC8 (68 bytes): fn_80043CC8
int fn_80043CC8(char* self, void* a) { RecoveredSafePointer* p = &((GameLayout*)self)->histories; return *p ? fn_8004671C(p->p, a) : 0; }
}

extern "C" {
// 0x80043D0C (72 bytes): fn_80043D0C
int fn_80043D0C(char* self) { RecoveredSafePointer* p = &((GameLayout*)self)->histories; int result = 0; if (*p) result = fn_80046F40(p->p); return result; }
}

extern "C" {
// 0x80043D54 (260 bytes): fn_80043D54
int FollowBehavior__13CJinxedCameraCFv(void*);
void fn_80043D54(RecoveryGameLevels* self, int event, int arg, void* data, int pending) {
    for (unsigned i = 0; i < (unsigned)self->levels()->size(); ++i) {
        char* level = self->levels()->at(i);
        if (!level[849]) fn_80051D20(level, event, arg, data);
    }
    if (pending) {
        RecoveryLevelArray* v = ((RecoveryGamePending*)self)->levels();
        for (char** it = v->begin; it != ((RecoveryGamePending*)self)->levels()->end; ++it) {
            char* level = *it;
            if (!level[849] && !(FollowBehavior__13CJinxedCameraCFv(level) & 2))
                fn_80051D20(level, event, arg, data);
        }
    }
}
}

extern "C" {
// 0x80043E58 (256 bytes): fn_80043E58
void fn_8004F3FC(void*, void*);
void fn_80043E58(char* self, void* name, int value, int target) {
    struct Event { void* name; int value; int flags; };
    Event event;
    Event* payload = &event;
    payload->name = name;
    payload->value = value;
    payload->flags = 0;
    if (!target) {
        for (unsigned i = 0; i < (unsigned)((RecoveryGameLevels*)self)->levels()->size(); ++i) {
            char* level = ((RecoveryGameLevels*)self)->levels()->at(i);
            if (!level[849]) fn_8004F3FC(level, &event);
        }
        RecoveryLevelArray* pending = ((RecoveryGamePending*)self)->levels();
        for (char** it = pending->begin; it != pending->end; ++it) {
            char* level = *it;
            if (!level[849] && !(FollowBehavior__13CJinxedCameraCFv(level) & 2))
                fn_8004F3FC(level, &event);
        }
    } else {
        fn_8004F3FC((void*)target, &event);
    }
}
}

extern "C" {
// 0x80043F58 (140 bytes): TriggerAllUniversalSoundLinks__5CGameFv
void TriggerAllUniversalSoundLinks__5CGameFv(RecoveryGameLevels* self) { for (unsigned int i=0; i<(unsigned int)self->levels()->size(); ++i) { char* level=self->levels()->at(i); if (!level[849]) Update__13CSoundManagerFP5CGameP6CLevel(((GameLayout*)self)->sound,self,level); } }
}

extern "C" {
// 0x80043FE4 (8 bytes): fn_80043FE4
int fn_80043FE4() {
    return 1;
}
}

extern "C" {
// 0x80043FEC (216 bytes): fn_80043FEC
void fn_80222B9C(void*, void*);
inline void resolveFilename(void* self, const char* name, char* path) {
    GetDataFileName__5CGameCFPCcPc(self, name, path);
}
void fn_80043FEC(char* self, const char* name, int a, int b) {
    if (name && *name) {
        struct Entry { char* name; unsigned char a, b; };
        struct List { void* spare; Entry* begin; Entry* end; };
        struct Workspace { Entry initial; char path[260]; } work;
        List* list = (List*)((GameLayout*)self)->names;
        Entry* temp = &work.initial;
        temp->name = m_EmptyData__Q25x_std6string;
        fn_80222B9C(list, temp);
        if (temp->name != m_EmptyData__Q25x_std6string)
            Delete__Q25x_std6stringFv(temp);
        Entry* entry = list->end - 1;
        __as__Q25x_std6stringFPCc(entry, name);
        entry->a = a;
        entry->b = b;
        if (((const StringHeader*)entry->name)[-1].length) {
            if (*entry->name == '$') {
                resolveFilename(self, entry->name, work.path);
                __as__Q25x_std6stringFPCc(entry, work.path);
            } else NormalizePath__5CGameFRQ25x_std6string(&entry->name);
        }
    }
}
}

extern "C" {
// 0x800440C4 (36 bytes): fn_800440C4
void fn_800440C4(char* p) { fn_802222A4(p + 100); }
}

// 0x800440E8 (28 bytes): CGame::HasPendingLevels
bool CGame::HasPendingLevels() { void** p = (void**)((GameLayout*)this)->names; return p[2] > p[1]; }

extern "C" {
// 0x80044104 (28 bytes): fn_80044104
int fn_80044104(void** p) { StringIndex* index = &((StringGroupLayout*)p[1])->index; return index->end - index->begin; }
}

extern "C" {
// 0x80044120 (44 bytes): fn_80044120
char* fn_80044120(void** self, int index) { char** q=(char**)self[1]; int* p=(int*)q[2]+index; int off=*p; return off ? q[0]+off : 0; }
}

extern "C" {
// 0x8004414C (4 bytes): fn_8004414C
void fn_8004414C() {
}
}

extern "C" {
// 0x80044150 (4 bytes): fn_80044150
void fn_80044150() {
}
}

extern "C" {
// 0x80044154 (4 bytes): fn_80044154
void fn_80044154() {
}
}

extern "C" {
// 0x80044158 (4 bytes): fn_80044158
void fn_80044158() {
}
}

extern "C" {
// 0x8004415C (4 bytes): fn_8004415C
void fn_8004415C() {
}
}

extern "C" {
// 0x80044160 (4 bytes): fn_80044160
void fn_80044160() {
}
}

extern "C" {
// 0x80044164 (4 bytes): fn_80044164
void fn_80044164() {
}
}

extern "C" {
// 0x80044168 (4 bytes): fn_80044168
void fn_80044168() {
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
// 0x80044180 (12 bytes): fn_80044180
void fn_80044180(char* p) {
    p[224] = 0;
}
}

// 0x8004418C (84 bytes): CGame::SetLanguage
void CGame::SetLanguage(int language) { char* p = (char*)this; if (((GameLayout*)p)->locale != language && language) { fn_800831D8(((GameLayout*)p)->language); ((GameLayout*)p)->locale = language; fn_8008317C(((GameLayout*)p)->language); } }

extern "C" {
// 0x800441E0 (8 bytes): fn_800441E0
int fn_800441E0() {
    return 0;
}
}

extern "C" {
// 0x800441E8 (4 bytes): fn_800441E8
void fn_800441E8(void*) {
}
}

extern "C" {
// 0x800441EC (176 bytes): fn_800441EC
void fn_800441EC(void*, RecoveryNameList* list) { unsigned int index=1; for (RecoveryNamePair* it=list->begin; it!=list->end; ++it, ++index) { char** name=&it->second; __as__Q25x_std6stringFRCQ25x_std6string(name,&it->first); unsigned int pos=find_last_of__Q25x_std6stringCFPCcUi(name,lbl_802596D0,npos__Q25x_std6string); if (pos!=npos__Q25x_std6string) erase__Q25x_std6stringFUiUi(name,0,pos+1); fn_80015884(name,lbl_802596D4,index,it->second); } }
}

extern "C" {
// 0x8004429C (8 bytes): fn_8004429C
void* fn_8004429C(void*, void* value) {
    return value;
}
}

// 0x800442A4 (8 bytes): CShadowManager::IsCollectingShadows
unsigned int CShadowManager::IsCollectingShadows() { return ((ShadowLayout*)this)->collecting; }

extern "C" {
// 0x800442AC (36 bytes): fn_800442AC
void* fn_800442AC(char* p, const char* value) {
    return __as__Q25x_std6stringFPCc(p + 228, value);
}
}

extern "C" {
// 0x800442D0 (8 bytes): fn_800442D0
void* fn_800442D0(void*, void* value) {
    return value;
}
}

extern "C" {
// 0x800442D8 (24 bytes): fn_800442D8
inline int recovery_string_empty(const char* data) { return ((const StringHeader*)data)[-1].length == 0; }
int fn_800442D8(char* self) { char* data = *(char**)((GameLayout*)self)->creation; return !recovery_string_empty(data); }
}

extern "C" {
// 0x800442F0 (64 bytes): fn_800442F0
void* fn_800442F0(void*, void* a, void* b) {
    return fn_800DDBB0(__nw__FUi(736), a, b);
}
}

extern "C" {
// 0x80044330 (220 bytes): fn_80044330
void fn_80044330(RecoveryGameLevels* self) {
    for (int i = 0; i < self->levels()->size(); ++i) {
        char* level = self->levels()->at(i);
        unsigned flags = ((LevelLayout*)level)->flags;
        if (flags & 128) {
            if (level) fn_80050268(level, 1);
        } else if ((flags & 768) && !level[849] && !level[850]) {
            platform_level_standby(level, 1);
            int event = 128;
            fn_80051D20(level, 28, 0, &event);
        }
    }
}
}

extern "C" {
// 0x8004440C (8 bytes): fn_8004440C
int fn_8004440C() {
    return 0;
}
}

extern "C" {
// 0x80044414 (116 bytes): fn_80044414
void* fn_80044414(void* a, void* b, void* c) {
    struct Slot { short offset, pad; void* (*call)(void*, void*, void*, void*); };
    char* game = _g_Game;
    Slot* table = (Slot*)((GameLayout*)game)->vtable;
    void* result = table[22].call(game + table[22].offset, a, b, c);
    if (!result) result = fn_800DDBB0(__nw__FUi(736), a, b);
    return result;
}
}

extern "C" {
// 0x80044488 (4 bytes): fn_80044488
void fn_80044488() {
}
}
