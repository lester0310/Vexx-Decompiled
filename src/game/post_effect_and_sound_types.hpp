#ifndef GAME_POST_EFFECT_AND_SOUND_TYPES_HPP
#define GAME_POST_EFFECT_AND_SOUND_TYPES_HPP
// Declarations that PrismEdgedBlurFullscreenEffect.cpp, RadialBlurFullscreenEffect.cpp, SuckHoleFullscreenEffect.cpp, WaterWarpFullscreenEffect.cpp, SoundInfo.cpp, SoundManager.cpp, SoundsA.cpp share.
// Vexx (GJXP51) - more full-screen effects, CSoundInfo, CSoundManager and the front of CSounds: 0x8007C52C - 0x80080610
//
// INFERRED: a name such as unknown132 only tells the byte offset of a field. The other names come from the PS2 names of the functions, from the
// messages of the game and from how the code uses the values.
#include "game/materials_effects_types.hpp"

struct CSoundsData;
struct CSoundList;
struct CLevel;
struct CActor;
struct CMicrophone;
struct AudioInstance;
struct matrix4 {
    float m[4][4];
    Vec3 T() const { return Vec3(m[3][0], m[3][1], m[3][2]); }
};
struct Color {
    unsigned char r, g, b, a;
    Color() {}
    Color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) : r(r_), g(g_), b(b_), a(a_) {}
    void Set(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
        r = r_;
        g = g_;
        b = b_;
        a = a_;
    }
};
struct TexCoord {
    float u, v;
    TexCoord() {}
    void Set(float u_, float v_) {
        u = u_;
        v = v_;
    }
};
struct radian3 {
    float x, y, z;
    radian3() {}
};

struct x_bitmap {
    struct Header {
        int unknown0;
        short width, height;    // 4
    };
    int unknown0;
    Header* header;             // 4
    int unknown8[2];
    short width, height;        // 16
    char unknown20[11];
    unsigned char hasHeader;    // 31
    int Width() const { return hasHeader ? header->width : width; }
    int Height() const { return hasHeader ? header->height : height; }
};

// Values of AAA_Set3DParameterModulatorValue: 0 is the place of the sound, 1 its velocity.
struct AAA_SOURCE_3D_INFO {
    Vec3 position;
    Vec3 velocity;
    char unknown24[80];
};
// Same as in audio_driver.hpp
struct AAA_OBJECTSTATUS {
    int isStopped;
    int flags;
    int type;
    int category;
};

struct CSoundManager {
    CSoundsData* sounds;        // 0
    signed char frame;          // 4: counts from 0 to 3
    unsigned char enabled;      // 5
    char unknown6[2];
    unsigned int heap;          // 8
};

struct LevelVector {
    allocator alloc;
    CLevel** first;
    CLevel** last;
    CLevel** capacity;
    int empty() const { return last <= first; }
    CLevel*& back() { return *(last - 1); }
    CLevel* top() { return empty() ? 0 : back(); }
};
struct CGame {
    char unknown0[8];
    LevelVector levels;         // 8
    char unknown24[108];
    float frameTime;            // 132
    char unknown136[72];
    CSoundManager* soundManager; // 208
    int unknown212;
    int language;               // 216, INFERRED
};

struct SoundVariance {
    signed char id;
    signed char value;
};
struct CSoundInfo {
    int unknown0;
    Vec3 position;              // 4
    short id;                   // 16
    SoundVariance variances[4]; // 18
    signed char varianceCount;  // 26
    CSoundInfo();
};
// CSounds::CSoundList: one loaded sound
struct CSoundList {
    enum { StatePlaying = 1, StateStopped = 2, StateWaiting = 3, StateTooFar = 4 };
    Vec3 offset;                // 0
    short hotPoint;             // 12
    short distance;             // 14
    signed char slot;           // 16
    unsigned char state;        // 17
    unsigned char looped;       // 18, INFERRED
    AudioInstance* audio;       // 20
    CSoundInfo info;            // 24
    CSoundList();
    bool isLooped() const { return looped == 1; }
};
struct SoundVector {
    allocator alloc;
    CSoundList* first;
    CSoundList* last;
    CSoundList* capacity;
    CSoundList* begin() { return first; }
    CSoundList* end() { return last; }
    bool atEnd(CSoundList* item) const { return item == last; }
    unsigned int size() const { return static_cast<unsigned int>(last - first); }
};
struct CSoundsData {
    int unknown0;
    SoundVector sounds;         // 4
    int suppressed;             // 20
};

// The data of a message to an actor. INFERRED: the base class; the loops of CSounds::Update need its nested constructor.
struct Message {
    int type;
    Message(int type_) : type(type_) {}
};
struct SoundMessage : Message {
    int slot;
    int kind;
    SoundMessage(int type_, int slot_, int kind_) : Message(type_), slot(slot_), kind(kind_) {}
};

struct CActorPhysics {
    char unknown0[28];
    Vec3 velocity;              // 28
};
// The first 608 bytes of an actor
struct ActorData {
    char unknown0[50];
    unsigned char viewChanged;  // 50, camera only
    char unknown51[21];
    Vec3 position;              // 72
    char unknown84[4];
    CLevel* level;              // 88
    char unknown92[32];
    CActor* parent;             // 124
    char unknown128[148];
    CActorPhysics* physics;     // 276
    char unknown280[328];
};
#define UNUSED4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#define UNUSED16(n) UNUSED4(n##0) UNUSED4(n##1) UNUSED4(n##2) UNUSED4(n##3)
extern "C" const Vec3 m_ZeroVector__6CActor;
struct CActor : ActorData {
    UNUSED4(a) UNUSED4(b) UNUSED4(c)
    virtual int HandleMessage(int message, int sender, void* data);     // 13
    const Vec3& Velocity() const { return physics ? physics->velocity : m_ZeroVector__6CActor; }
};
struct view {
    int words[110];
    view() __asm__("__ct__4viewFv");
    ~view();
    void SetViewport(int left, int top, int width, int height) __asm__("SetViewport__4viewiiii");
};
extern "C" void* Refresh__6CActorCFv(const CActor*);
struct CameraActor : ActorData {
    UNUSED16(a) UNUSED16(b) UNUSED16(c) UNUSED16(d) UNUSED16(e) UNUSED16(f)
    virtual void UpdateView(void* parentPlace);     // 97
};
struct ScreenCamera : CameraActor {
    int unknown612;
    view cameraView;                                // 616
    view& View() {
        if (viewChanged) {
            UpdateView(parent ? Refresh__6CActorCFv(parent) : 0);
            viewChanged = 0;
        }
        return cameraView;
    }
};

struct CActorTree {
    CActor* first;
    int unknown4;
    int count;                  // 8
};
#include "game/vector3_fields.hpp"
#include "game/level.hpp"
// CActorTree::CConstDeepIterator
extern "C" void __pp__Q210CActorTree18CConstDeepIteratorFv(void*);
struct ActorIterator {
    CActor* actor;
    ActorIterator(const CActorTree* tree) : actor(tree->count ? tree->first : 0) {}
    int valid() const { return actor != 0; }
    CActor* operator*() const { return actor; }
    void operator++() { __pp__Q210CActorTree18CConstDeepIteratorFv(this); }
};
struct CParticle {
    char unknown0[16];
    Vec3 position;              // 16
    char unknown28[8];
    Vec3 velocity;              // 36
    Vec3 Position() const { return position; }
    const Vec3& Velocity() const { return velocity; }
};

struct MaterialManagerData { char unknown0[12496]; int defaultMaterial; char unknown12500[120]; };
struct CMaterialManager : MaterialManagerData {
    UNUSED4(a) UNUSED4(b) virtual void c0();
    virtual void ActivateMaterial(int material, int stage, float time, const void* timer);  // 10
};
struct FogManagerData { char unknown0[68]; };
struct CFogManager : FogManagerData {
    virtual void unused1();
    virtual void unused2();
    virtual void Disable();     // 3, INFERRED
};

extern "C" {
extern CGame* _g_Game;
extern CMaterialManager* _g_pMaterialManager;
extern CFogManager* _g_pFogManager;
extern x_bitmap* s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect;          // the texture that the screen is drawn to
extern const char* s_pClassname__31CPrismEdgedBlurFullscreenEffect;        // the names of the effects
extern const char* s_pClassname__27CRadialBlurFullscreenEffect;
extern const char* s_pClassname__25CSuckHoleFullscreenEffect;
extern const char* s_pClassname__26CWaterWarpFullscreenEffect;
extern float lbl_802A4B04;              // how strong the edges are blurred
extern int lbl_802A4B08;                // set while the camera moves
extern int lbl_802A4B28;                // how many more failed sounds are reported
extern void* m_EmptyData__Q25x_std6string;
extern const unsigned int npos__Q25x_std6string;

x_bitmap* ENG_GetRenderTarget__Fv();                // the render target
void ENG_SetRenderTarget__FP8x_bitmap(x_bitmap*);
void ENG_ClearRenderTarget__Fii(int, int);
void DRAW_SetMode__FUi(unsigned int mode);
void ENG_SetFogLocked__Fi(x_bitmap*);   // INFERRED: sets the texture. The name of the symbol does not fit this use.
void ConstrainXY__15CSnapshotEffectFRiRi(int);
void fn_800144DC(int);
void fn_80012AD8(Color, float x, float y, float z, float width, float height, float u0, float v0, float u1, float v1);
void fn_80013DC0(int count, const Vec3*, const Color*, const TexCoord*, int, int);
void GetRotations__6CActorCFP7radian3(const ScreenCamera*, radian3*);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
double x_GetTime__Fv();
void x_srand(unsigned int);
float x_frand__Fff(float, float);

void ignore_arena_count__FRCUi(const unsigned int&);
int AAA_Initialize(const char* path, int rate, float maximum, unsigned int, void* behavior);
void AAA_InitializeHelperAppPath(const char* path);
void AAA_AudioDriverTick();
int AAA_PlayAudioObject(AudioInstance*, int);
int AAA_StopAudioObject(AudioInstance*, float time);
int AAA_FreeAudioObject(AudioInstance*);
void AAA_PauseAll();
void AAA_ResumeAll();
int AAA_GetAudioObjectStatus(AudioInstance*, AAA_OBJECTSTATUS*);
int AAA_Set3DParameterModulatorValue(AudioInstance*, int name, void* value);
int AAA_ShutDown();
AudioInstance* AAA_LoadAudioObject(int id);
int AAA_PauseAudioObject(AudioInstance*);
int AAA_ResumeAudioObject(AudioInstance*);
int AAA_SetInstanceVariance(AudioInstance*, int name, int value);
int AAA_SetParameterModulatorValue(AudioInstance*, int name, float value, float time);
int AAA_GetParameterModulatorValue(AudioInstance*, int name, float* value);
int AAA_ReserveStreamBuffers(int);
int fn_8013B83C(int);
int fn_8013B910(int id);

void LogWarning__5CGameFPCce(CGame*, const char*, ...);
void TriggerAllUniversalSoundLinks__5CGameFv(CGame*);
int MicrophoneCount__6CLevelCFv(const CLevel*);
void GetHotPoint__6CActorCFiR7matrix4(const CActor*, int, matrix4&);
int x_sscanf__FPCcPCce(const char* text, const char* format, ...);     // sscanf

void* sym_nw__19CGameClassAllocatorUi(unsigned int);
CSoundsData* __ct__7CSoundsFv(void*);
void __dt__7CSoundsFv(CSoundsData*, int);
AudioInstance* SetModulatorValues__7CSoundsFRC10CSoundInfoPUi(CSoundsData*, const CSoundInfo&);
void GetCollisionMaterialTypeAndModifierSoundIndex__7CSoundsFUiRiRi(CSoundsData*, unsigned int material, int& low, int& high);
CSoundList* FindSound__7CSoundsFRC10CSoundInfo(CSoundsData*, const CSoundInfo&);
CSoundList* FindSound__7CSoundsFi(CSoundsData*, int slot);
int StopAndFreeSound__7CSoundsFRPQ27CSounds10CSoundListf(CSoundsData*, CSoundList*&, float);
void fn_800822C8(CSoundsData*, CSoundList*);
CSoundList* fn_80231024(SoundVector*, CSoundList*);
void fn_80231134(SoundVector*, const CSoundList&);
int IsSoundSuppressed__7CSoundsFv(CSoundsData*);
int IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(CSoundsData*, CSoundList*&, CLevel*);
void FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO(CSoundsData*, const CLevel*, AAA_SOURCE_3D_INFO&);

CSoundInfo* __ct__10CSoundInfoFv(CSoundInfo*);
void Copy__10CSoundInfoFRC10CSoundInfo(CSoundInfo*, const CSoundInfo&);
void Update__7CSoundsFP5CGameP6CLevel(CSoundsData*, CGame*, CLevel*);
int PlayAudioObject__13CSoundManagerFPvi(CSoundManager*, AudioInstance*, int);
void sym_CSoundManager_StopAudioObject(CSoundManager*, AudioInstance*, float);
void FreeAudioObject__13CSoundManagerFPv(CSoundManager*, AudioInstance*);
AudioInstance* LoadSound__7CSoundsFRC10CSoundInfoRPQ27CSounds10CSoundListii(CSoundsData*, const CSoundInfo&, CSoundList*& sound, int slot, int always);
int PlayASound__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(CSoundsData*, CSoundList*&, CLevel*);
}

inline CSoundInfo::CSoundInfo() { __ct__10CSoundInfoFv(this); }
inline CSoundList::CSoundList() {
    slot = -1;
    hotPoint = -1;
    audio = 0;
    state = 0;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    distance = 20;
    looped = 0;
}

// The class tables are linked from the retail data section, not emitted here.
#pragma interface
struct CPrismEdgedBlurFullscreenEffect : CFullscreenEffect {
    int depth;                  // 36
    x_bitmap* oldTarget;        // 40
    float red, green, blue;     // 44
    CPrismEdgedBlurFullscreenEffect();
    ~CPrismEdgedBlurFullscreenEffect();
    void PreRender();
    void PostRender();
    void Display();
    void Clear();
};
struct CRadialBlurFullscreenEffect : CFullscreenEffect {
    int depth;                  // 36
    x_bitmap* oldTarget;        // 40
    float red, green, blue;     // 44
    CRadialBlurFullscreenEffect();
    ~CRadialBlurFullscreenEffect();
    void PreRender();
    void PostRender();
    void Display();
    void Clear();
};
#include "game/suck_hole_effect.hpp"
struct Ripple {
    float x, y;
    float speedX;               // 8
    float limitX;               // 12
    float speedY;               // 16
    float limitY;               // 20
    float time;                 // 24
};
struct CWaterWarpFullscreenEffect : CFullscreenEffect {
    int columns, rows;          // 36: squares
    int pointColumns, pointRows; // 44
    int pointCount;             // 52
    float amount;               // 56
    int quadCount;              // 60
    Ripple* ripples;            // 64
    int depth;                  // 68
    x_bitmap* oldTarget;        // 72
    Vec3* points;               // 76
    TexCoord* texCoords;        // 80
    Color* colors;              // 84
    Vec3* stripPoints;          // 88
    TexCoord* stripTexCoords;   // 92
    Color* stripColors;         // 96
    unsigned char red, green, blue; // 100
    float speedScaleX;          // 104
    float speedScaleY;          // 108
    CWaterWarpFullscreenEffect();
    ~CWaterWarpFullscreenEffect();
    void PreRender();
    void PostRender();
    void Clear();
    void Update();
};

inline float Length(const Vec3& v) { return x_sqrt__Ff(v.dot(v)); }
inline void Turn(Vec3& point, const float& sine, const float& cosine) {
    float x = point.x;
    float y = point.y;
    point.x = cosine * x - sine * y;
    point.y = cosine * y + sine * x;
}
inline float Absolute(float value) { return value < 0.0f ? -value : value; }

// 0x8007C52C
inline void UseDefault(float time = 0.0f) { _g_pMaterialManager->ActivateMaterial(_g_pMaterialManager->defaultMaterial, 0, time, 0); }

struct String {
    char* data;
    allocator memory;
    String() { data = static_cast<char*>(m_EmptyData__Q25x_std6string); }
    String(const String&);
    ~String() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete();
    }
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    String& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    String& operator=(const String& other) __asm__("__as__Q25x_std6stringFRCQ25x_std6string");
    unsigned int find(const char* text, unsigned int from) const __asm__("find__Q25x_std6stringCFPCcUi");
    String substr(unsigned int from, unsigned int count = npos__Q25x_std6string) const __asm__("substr__Q25x_std6stringCFUiUi");
    const char* c_str() const { return data; }
};

inline void SetVariance(CSoundList* sound, int index, int value) { AAA_SetInstanceVariance(sound->audio, sound->info.variances[index].id, value); }


inline void StopAndErase(CSoundsData* self, CSoundList*& sound, float time) {
    if (sound != self->sounds.end()) {
        sym_CSoundManager_StopAudioObject(_g_Game->soundManager, sound->audio, time);
        FreeAudioObject__13CSoundManagerFPv(_g_Game->soundManager, sound->audio);
        sound = fn_80231024(&self->sounds, sound);
    }
}

#endif
