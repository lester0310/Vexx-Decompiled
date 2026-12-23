// Vexx (GJXP51) - pre_cache_manager
// Range: 0x80053C28 - 0x80056184
#include "game/particles_front_types.hpp"

extern "C" {
// 0x80053C28 (380 bytes): __dt__16CPreCacheManagerFv
void __dt__16CPreCacheManagerFv() {
}
}

extern "C" {
// 0x80053DA4 (3176 bytes): LoadPreCacheFiles__16CPreCacheManagerFRCQ25x_std7strings
void LoadPreCacheFiles__16CPreCacheManagerFRCQ25x_std7strings() {
}
}

extern "C" {
// 0x80054A0C (308 bytes): LoadSoundResource__16CPreCacheManagerFRCQ25x_std6string
void LoadSoundResource__16CPreCacheManagerFRCQ25x_std6string() {
}
}

extern "C" {
// 0x80054B40 (180 bytes): fn_80054B40
void fn_80054B40() {
}
}

extern "C" {
// 0x80054BF4 (180 bytes): fn_80054BF4
void fn_80054BF4() {
}
}

extern "C" {
// 0x80054CA8 (180 bytes): fn_80054CA8
void fn_80054CA8() {
}
}

extern "C" {
// 0x80054D5C (864 bytes): fn_80054D5C
void fn_80054D5C() {
}
}

extern "C" {
// 0x800550BC (472 bytes): GetResourceTypeFromFileName__16CPreCacheManagerFRCQ25x_std6string
void GetResourceTypeFromFileName__16CPreCacheManagerFRCQ25x_std6string() {
}
}

extern "C" {
// 0x80055294 (224 bytes): ParseInputPCL__16CPreCacheManagerFRCQ25x_std6string
void ParseInputPCL__16CPreCacheManagerFRCQ25x_std6string() {
}
}

extern "C" {
// 0x80055374 (1516 bytes): ParseInputPCL__16CPreCacheManagerFR20CPlainTextFileParser
void ParseInputPCL__16CPreCacheManagerFR20CPlainTextFileParser() {
}
}

extern "C" {
// 0x80055960 (264 bytes): fn_80055960
void fn_80055960() {
}
}

extern "C" {
// 0x80055A68 (140 bytes): __ct__16CPreCacheManagerFP6CLevel
void __ct__16CPreCacheManagerFP6CLevel() {
}
}

extern "C" {
// 0x80055AF4 (220 bytes): ReleasePreCacheHandles__16CPreCacheManagerFv
void ReleasePreCacheHandles__16CPreCacheManagerFv() {
}
}

extern "C" {
// 0x80055BD0 (168 bytes): FreeSoundResources__16CPreCacheManagerFv
void FreeSoundResources__16CPreCacheManagerFv() {
}
}

extern "C" {
// 0x80055C78 (96 bytes): fn_80055C78
void fn_0x80229BAC(void*, void*);
extern void* _gTextureResourceManager;
struct SceneTextureHandle {
    void* resource;
    void* owner;
    ~SceneTextureHandle() { fn_0x80229BAC(owner, resource); }
};
void fn_80228A98(SceneTextureHandle*, void*, const char*);
void fn_8022A604(char*, const SceneTextureHandle*);
void fn_80055C78(char* self, const char* const* name) {
    SceneTextureHandle handle;
    fn_80228A98(&handle, _gTextureResourceManager, *name);
    fn_8022A604(self, &handle);
    *reinterpret_cast<int*>(self + 0xA0) += 1;
}
}

extern "C" {
// 0x80055CD8 (108 bytes): fn_80055CD8
void fn_0x80229CF8(void*, void*);
extern void* lbl_802A6280;
struct SceneModelHandle {
    void* resource;
    void* owner;
    ~SceneModelHandle() { fn_0x80229CF8(owner, resource); }
};
void fn_800AAA80(SceneModelHandle*, void*, const char*, int, int, int);
void fn_8022A68C(char*, const SceneModelHandle*);
void fn_80055CD8(char* self, const char* const* name) {
    SceneModelHandle handle;
    fn_800AAA80(&handle, lbl_802A6280, *name, 0, 0, 0);
    fn_8022A68C(self + 0x10, &handle);
    *reinterpret_cast<int*>(self + 0xA4) += 1;
}
}

extern "C" {
// 0x80055D44 (96 bytes): fn_80055D44
void fn_0x80229E44(void*, void*);
extern void* _gAnimResourceManager;
struct SceneAnimHandle {
    void* resource;
    void* owner;
    ~SceneAnimHandle() { fn_0x80229E44(owner, resource); }
};
void fn_802290EC(SceneAnimHandle*, void*, const char*);
void fn_8022A714(char*, const SceneAnimHandle*);
void fn_80055D44(char* self, const char* const* name) {
    SceneAnimHandle handle;
    fn_802290EC(&handle, _gAnimResourceManager, *name);
    fn_8022A714(self + 0x20, &handle);
    *reinterpret_cast<int*>(self + 0xA8) += 1;
}
}

extern "C" {
// 0x80055DA4 (96 bytes): fn_80055DA4
void fn_0x80229F90(void*, void*);
extern void* lbl_802A6288;
struct SceneSoundHandle {
    void* resource;
    void* owner;
    ~SceneSoundHandle() { fn_0x80229F90(owner, resource); }
};
void fn_80229600(SceneSoundHandle*, void*, const char*);
void fn_8022A79C(char*, const SceneSoundHandle*);
void fn_80055DA4(char* self, const char* const* name) {
    SceneSoundHandle handle;
    fn_80229600(&handle, lbl_802A6288, *name);
    fn_8022A79C(self + 0x30, &handle);
    *reinterpret_cast<int*>(self + 0xC0) += 1;
}
}

extern "C" {
// 0x80055E04 (144 bytes): fn_80055E04
struct SceneActorTypeInfo;
SceneActorTypeInfo* FindType__14CActorTypeListCFPCc(void*, const char*);
SceneActorTypeInfo* AddTypeInfoFromFile__14CActorTypeListFPCc(void*, const char*);
void AddReference__14CActorTypeInfoCFPC6CLevel(SceneActorTypeInfo*, void*);
extern const char lbl_8025AFB4[];

void fn_80055E04(char* self, const char* const* name) {
    if (FindType__14CActorTypeListCFPCc(*reinterpret_cast<void**>(reinterpret_cast<char*>(_g_Game) + 0xDC), *name) == 0) {
        SceneActorTypeInfo* info =
            AddTypeInfoFromFile__14CActorTypeListFPCc(*reinterpret_cast<void**>(reinterpret_cast<char*>(_g_Game) + 0xDC), *name);
        if (info == 0) {
            LogWarning__5CGameFPCce(_g_Game, lbl_8025AFB4, *name);
        } else {
            AddReference__14CActorTypeInfoCFPC6CLevel(info, *reinterpret_cast<void**>(self + 0x70));
        }
    }
    *reinterpret_cast<int*>(self + 0xB8) += 1;
}
}

extern "C" {
// 0x80055E94 (176 bytes): GetParticleName__16CPreCacheManagerFRQ25x_std6string
void GetParticleName__16CPreCacheManagerFRQ25x_std6string() {
}
}

extern "C" {
// 0x80055F44 (280 bytes): DoesFileExistInAPreCacheList__16CPreCacheManagerFUi
void DoesFileExistInAPreCacheList__16CPreCacheManagerFUi() {
}
}

extern "C" {
// 0x8005605C (296 bytes): fn_8005605C
void fn_8005605C() {
}
}
