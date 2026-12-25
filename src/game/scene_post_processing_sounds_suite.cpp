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
struct CLevel {
    char unknown0[172];
    CActorTree* actors;         // 172
};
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
struct CSuckHoleFullscreenEffect : CFullscreenEffect {
    int depth;                  // 36
    x_bitmap* oldTarget;        // 40
    Vec3* points;               // 44: a grid of 9 by 9
    TexCoord* texCoords;        // 48
    Color* colors;              // 52
    Vec3* stripPoints;          // 56
    TexCoord* stripTexCoords;   // 60
    Color* stripColors;         // 64
    Vec3* offsets;              // 68: from a point to the target
    float* unknown72;           // 72
    float* unknown76;           // 76
    int unknown80;
    int quadCount;              // 84
    float unknown88;
    float unknown92;
    float unknown96;
    float unknown100;
    float unknown104;
    Vec3 target;                // 108
    int inward;                 // 120, INFERRED
    int unknown124;
    int unknown128;
    int unknown132;
    int unknown136;
    CSuckHoleFullscreenEffect(float);
    ~CSuckHoleFullscreenEffect();
    void Reset();
    void SetCoordinateTarget(float x, float y, int inward_);
    void PreRender();
    void PostRender();
    void Set(int state_);
    void Display();
    void Clear();
};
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
void CPrismEdgedBlurFullscreenEffect::Display() {
    if (!isActive())
        return;
    int width;
    if (oldTarget->hasHeader) width = oldTarget->header->width; else width = oldTarget->width;
    int height;
    if (oldTarget->hasHeader) height = oldTarget->header->height; else height = oldTarget->height;
    unsigned char r = static_cast<unsigned char>(red * 255.0f);
    unsigned char g = static_cast<unsigned char>(green * 255.0f);
    unsigned char b = static_cast<unsigned char>(blue * 255.0f);
    UseDefault();
    DRAW_SetMode__FUi(0x05555333);
    if (_g_pFogManager)
        _g_pFogManager->Disable();
    ENG_SetFogLocked__Fi(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect);
    int steps = 16;
    float w = static_cast<float>(width);
    float h = static_cast<float>(height);
    float u0 = 0.0f, v0 = 0.0f, u1 = 1.0f, v1 = 1.0f;
    float endU = 0.9f;
    float endW = w * 0.6f;
    float endH = h * 0.6f;
    ScreenCamera* camera = _s_pPostProcessing__15CPostProcessing->camera;
    if (camera) {
        static Vec3 lastPosition;
        static radian3 lastRotation;
        Vec3 position = camera->position;
        radian3 rotation;
        GetRotations__6CActorCFP7radian3(camera, &rotation);
        Vec3 move;
        move = position - lastPosition;
        if (Length(move) > 0.25f) {
            lbl_802A4B08 = 1;
            if (lbl_802A4B04 > 0.1f)
                lbl_802A4B04 -= 0.026666667f;
            lastPosition = position;
            lastRotation = rotation;
        } else if (lbl_802A4B08 == 1) {
            if (lbl_802A4B04 < 0.95f) {
                lbl_802A4B04 += 0.006666667f;
            } else {
                lbl_802A4B04 = 0.95f;
                lbl_802A4B08 = 0;
            }
        }
    } else {
        lbl_802A4B08 = 0;
    }
    float stepW = (endW - w) / static_cast<float>(steps);
    float stepH = (endH - h) / static_cast<float>(steps);
    float stepU = (1.0f - endU) / static_cast<float>(steps);
    for (int i = 0; i < steps; ++i) {
        float alpha;
        if (i > 0) {
            if (lbl_802A4B08 == 1)
                alpha = lbl_802A4B04;
            else if (i < steps - 1)
                alpha = 0.7f;
            else
                alpha = 0.95f;
        } else {
            alpha = 1.0f;
        }
        fn_80012AD8(Color(r, g, b, static_cast<unsigned char>(alpha * 255.0f)), static_cast<float>(width) * 0.5f - w * 0.5f,
                    static_cast<float>(height) * 0.5f - h * 0.5f, 1.0f, w, h, u0, v0, u1, v1);
        w += stepW;
        h += stepH;
        u0 += stepU;
        u1 -= stepU;
        v0 += stepU;
        v1 -= stepU;
    }
    _g_pMaterialManager->ActivateMaterial(_g_pMaterialManager->defaultMaterial, 0, 0.0f, 0);
    DRAW_SetMode__FUi(0x05533335);
}

// 0x8007CA94
CPrismEdgedBlurFullscreenEffect::CPrismEdgedBlurFullscreenEffect()
    : CFullscreenEffect(s_pClassname__31CPrismEdgedBlurFullscreenEffect), depth(0), oldTarget(0), red(1.0f), green(1.0f), blue(1.0f) {}

// 0x8007CAF8
CPrismEdgedBlurFullscreenEffect::~CPrismEdgedBlurFullscreenEffect() {}

// 0x8007CB28
void CPrismEdgedBlurFullscreenEffect::PreRender() {
    if (isActive()) {
        if (depth == 0 && users.empty()) {
            oldTarget = ENG_GetRenderTarget__Fv();
            ENG_SetRenderTarget__FP8x_bitmap(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect);
        }
        ++depth;
    }
}

// 0x8007CBA0
void CPrismEdgedBlurFullscreenEffect::PostRender() {
    if (isActive() && depth > 0) {
        --depth;
        if (depth == 0 && users.empty())
            ENG_SetRenderTarget__FP8x_bitmap(oldTarget);
    }
}

// 0x8007CC04
void CPrismEdgedBlurFullscreenEffect::Clear() {
    if (isActive() && depth > 0 && users.empty())
        ENG_ClearRenderTarget__Fii(1, 1);
}

// 0x8007CC5C: draws the screen eight times, turned a little further each time
void CRadialBlurFullscreenEffect::Display() {
    if (!isActive())
        return;
    unsigned char r = static_cast<unsigned char>(red * 255.0f);
    unsigned char g = static_cast<unsigned char>(green * 255.0f);
    unsigned char b = static_cast<unsigned char>(blue * 255.0f);
    int width = oldTarget->Width();
    int height = oldTarget->Height();
    int halfWidth = width / 2;
    int halfHeight = height / 2;
    _g_pMaterialManager->ActivateMaterial(_g_pMaterialManager->defaultMaterial, 0, 0.0f, 0);
    DRAW_SetMode__FUi(0x05555335);
    if (_g_pFogManager)
        _g_pFogManager->Disable();
    ConstrainXY__15CSnapshotEffectFRiRi(1);
    fn_800144DC(3);
    ENG_SetFogLocked__Fi(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect);
    Vec3 points[48];
    Color colors[48];
    TexCoord texCoords[48];
    for (int i = 0; i < 8; ++i) {
        points[i * 6].x = -halfWidth;
        points[i * 6].y = -halfHeight;
        points[i * 6].z = 0.0f;
        texCoords[i * 6].u = 0.0f;
        texCoords[i * 6].v = 0.0f;
        points[i * 6 + 1].x = halfWidth;
        points[i * 6 + 1].y = -halfHeight;
        points[i * 6 + 1].z = 0.0f;
        texCoords[i * 6 + 1].u = 1.0f;
        texCoords[i * 6 + 1].v = 0.0f;
        points[i * 6 + 2].x = halfWidth;
        points[i * 6 + 2].y = halfHeight;
        points[i * 6 + 2].z = 0.0f;
        texCoords[i * 6 + 2].u = 1.0f;
        texCoords[i * 6 + 2].v = 1.0f;
        points[i * 6 + 3].x = halfWidth;
        points[i * 6 + 3].y = halfHeight;
        points[i * 6 + 3].z = 0.0f;
        texCoords[i * 6 + 3].u = 1.0f;
        texCoords[i * 6 + 3].v = 1.0f;
        points[i * 6 + 4].x = -halfWidth;
        points[i * 6 + 4].y = halfHeight;
        points[i * 6 + 4].z = 0.0f;
        texCoords[i * 6 + 4].u = 0.0f;
        texCoords[i * 6 + 4].v = 1.0f;
        points[i * 6 + 5].x = -halfWidth;
        points[i * 6 + 5].y = -halfHeight;
        points[i * 6 + 5].z = 0.0f;
        texCoords[i * 6 + 5].u = 0.0f;
        texCoords[i * 6 + 5].v = 0.0f;
        for (int j = 0; j < 6; ++j) {
            float sine, cosine;
            float angle = -3.0f + 6.0f * (i * 0.125f);      // -3 to 3 degrees
            x_sincos__FfRfRf(angle * 0.0174532925f, sine, cosine);
            Turn(points[i * 6 + j], sine, cosine);
            points[i * 6 + j].x += halfWidth;
            points[i * 6 + j].y += halfHeight;
            colors[i * 6 + j].r = r;
            colors[i * 6 + j].g = g;
            colors[i * 6 + j].b = b;
            colors[i * 6 + j].a = 64;
        }
    }
    fn_80013DC0(48, points, colors, texCoords, 0, 1);
}

// 0x8007D124
CRadialBlurFullscreenEffect::CRadialBlurFullscreenEffect()
    : CFullscreenEffect(s_pClassname__27CRadialBlurFullscreenEffect), depth(0), oldTarget(0), red(1.0f), green(1.0f), blue(1.0f) {}

// 0x8007D188
CRadialBlurFullscreenEffect::~CRadialBlurFullscreenEffect() {}

// 0x8007D1B8
void CRadialBlurFullscreenEffect::PreRender() {
    if (isActive()) {
        if (depth == 0 && users.empty()) {
            oldTarget = ENG_GetRenderTarget__Fv();
            ENG_SetRenderTarget__FP8x_bitmap(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect);
        }
        ++depth;
    }
}

// 0x8007D230
void CRadialBlurFullscreenEffect::PostRender() {
    if (isActive() && depth > 0) {
        --depth;
        if (depth == 0 && users.empty())
            ENG_SetRenderTarget__FP8x_bitmap(oldTarget);
    }
}

// 0x8007D294
void CRadialBlurFullscreenEffect::Clear() {
    if (isActive() && depth > 0 && users.empty())
        ENG_ClearRenderTarget__Fii(1, 1);
}

// 0x8007D2EC
CSuckHoleFullscreenEffect::CSuckHoleFullscreenEffect(float number)
    : CFullscreenEffect(s_pClassname__25CSuckHoleFullscreenEffect), depth(0), oldTarget(0), unknown88(number), unknown92(0.0f), unknown96(0.0f),
      unknown100(1.0f), unknown104(0.0f), inward(0), unknown124(1), unknown128(1), unknown136(0) {
    quadCount = 64;
    points = new Vec3[81];
    offsets = new Vec3[81];
    texCoords = new TexCoord[81];
    colors = new Color[81];
    stripPoints = new Vec3[quadCount * 6];
    stripTexCoords = new TexCoord[quadCount * 6];
    stripColors = new Color[quadCount * 6];
    unknown72 = new float[81];
    unknown76 = new float[81];
    x_bitmap* screen = ENG_GetRenderTarget__Fv();
    float width = screen->Width();
    float height = screen->Height();
    Vec3 corner;
    float step = 0.125f;
    corner.x = 0.0f;
    corner.y = 0.0f;
    Vec3 center;
    center.x = width * 0.5f;
    center.y = height * 0.5f;
    center.z = 1.0f;
    float stepX = width * step;
    float stepY = height * step;
    float v = 0.0f;
    float y = 0.0f;
    for (int i = 0; i < 9; ++i, y += stepY, v += step) {
        float x = 0.0f;
        float u = 0.0f;
        for (int j = 0; j < 9; ++j) {
            points[i * 9 + j].x = x;
            points[i * 9 + j].y = y;
            points[i * 9 + j].z = 1.0f;
            texCoords[i * 9 + j].u = u;
            texCoords[i * 9 + j].v = v;
            colors[i * 9 + j].r = 255;
            colors[i * 9 + j].g = 255;
            colors[i * 9 + j].b = 255;
            colors[i * 9 + j].a = 255;
            x += stepX;
            u += step;
        }
    }
    SetCoordinateTarget(width * 0.5f, height * 0.5f, 1);
    unknown96 = 4.5f;
}

// 0x8007D648
void CSuckHoleFullscreenEffect::Reset() {
    x_bitmap* screen = ENG_GetRenderTarget__Fv();
    float width = screen->Width();
    float height = screen->Height();
    float radius = x_sqrt__Ff(width * width + height * height) * 0.5f;
    for (int i = 0; i < 9; ++i) {
        for (int j = 0; j < 9; ++j) {
            if (inward == 0) {
                unknown72[i * 9 + j] = 0.0f;
                unknown76[i * 9 + j] = Length(offsets[i * 9 + j]) / radius;
                unknown76[i * 9 + j] += (1.0f - Length(offsets[i * 9 + j]) / radius) * 0.5f;
            } else {
                unknown72[i * 9 + j] = 1.0f;
                unknown76[i * 9 + j] = -(1.0f - Length(offsets[i * 9 + j]) / radius);
                unknown76[i * 9 + j] += -(Length(offsets[i * 9 + j]) / radius) * 0.5f;
            }
        }
    }
    unknown96 = 2.5f;
    unknown92 = 0.0f;
    unknown104 = 0.0f;
    unknown124 = 1;
    unknown136 = 0;
}

// 0x8007D890
CSuckHoleFullscreenEffect::~CSuckHoleFullscreenEffect() {
    if (points) {
        delete[] points;
        points = 0;
        delete[] texCoords;
        texCoords = 0;
        delete[] colors;
        colors = 0;
        delete[] stripPoints;
        stripPoints = 0;
        delete[] stripTexCoords;
        stripTexCoords = 0;
        delete[] stripColors;
        stripColors = 0;
    }
    if (offsets) {
        delete[] offsets;
        offsets = 0;
        delete[] unknown72;
        unknown72 = 0;
        delete[] unknown76;
        unknown76 = 0;
    }
}

// 0x8007D990
void CSuckHoleFullscreenEffect::PreRender() {
    if (isActive()) {
        if (depth == 0 && unknown128 == 0) {
            oldTarget = ENG_GetRenderTarget__Fv();
            ENG_SetRenderTarget__FP8x_bitmap(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect);
            ENG_ClearRenderTarget__Fii(1, 1);
            view screen;
            screen = _s_pPostProcessing__15CPostProcessing->camera->View();
            screen.SetViewport(0, 0, s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect->Width(), s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect->Height());
            _s_pPostProcessing__15CPostProcessing->camera->cameraView = screen;
        }
        ++depth;
    }
}

// 0x8007DB9C
void CSuckHoleFullscreenEffect::PostRender() {
    if (isActive()) {
        if (depth > 0) {
            --depth;
            if (depth == 0 && unknown128 == 0) {
                ENG_SetRenderTarget__FP8x_bitmap(oldTarget);
                view screen;
                screen = _s_pPostProcessing__15CPostProcessing->camera->View();
                screen.SetViewport(0, 0, oldTarget->Width(), oldTarget->Height());
                _s_pPostProcessing__15CPostProcessing->camera->cameraView = screen;
            }
        }
        if (unknown128 != unknown124) {
            unknown128 = unknown124;
            unknown132 = 1;
        }
    }
}

// 0x8007DDA8
void CSuckHoleFullscreenEffect::Set(int state_) { state = state_; }

// 0x8007DDB0
void CSuckHoleFullscreenEffect::SetCoordinateTarget(float x, float y, int inward_) {
    target.x = x;
    target.y = y;
    target.z = 1.0f;
    inward = inward_;
    for (int i = 0; i < 9; ++i) {
        for (int j = 0; j < 9; ++j) {
            offsets[i * 9 + j].x = target.x - points[i * 9 + j].x;
            offsets[i * 9 + j].y = target.y - points[i * 9 + j].y;
            offsets[i * 9 + j].z = target.z - points[i * 9 + j].z;
        }
    }
    Reset();
}

// 0x8007DE68
void CSuckHoleFullscreenEffect::Display() {}

// 0x8007DE6C
void CSuckHoleFullscreenEffect::Clear() {}

// 0x8007DE70
CWaterWarpFullscreenEffect::CWaterWarpFullscreenEffect()
    : CFullscreenEffect(s_pClassname__26CWaterWarpFullscreenEffect) {
    rows = 3;
    pointRows = 4;
    pointCount = 16;
    columns = 3;
    pointColumns = 4;
    quadCount = 9;
    amount = 0.03f;
    oldTarget = 0;
    red = 64;
    speedScaleY = 0.5f;
    speedScaleX = 0.5f;
    green = 128;
    blue = 255;
    depth = 0;
    x_srand(static_cast<unsigned int>(x_GetTime__Fv()));
    int count = pointColumns * pointRows;
    ripples = new Ripple[count];
    while (count--) {
        ripples[count].limitX = x_frand__Fff(0.0f, 3.141593f);
        ripples[count].limitY = x_frand__Fff(amount * 0.5f, amount);
        ripples[count].x = x_frand__Fff(-ripples[count].limitX, ripples[count].limitX);
        ripples[count].y = x_frand__Fff(-ripples[count].limitY, ripples[count].limitY);
        ripples[count].speedX = x_frand__Fff(-ripples[count].limitX, ripples[count].limitX) * speedScaleX;
        ripples[count].speedY = x_frand__Fff(-ripples[count].limitY, ripples[count].limitY) * speedScaleY;
        ripples[count].time = 0.0f;
    }
    points = new Vec3[pointCount];
    texCoords = new TexCoord[pointCount];
    colors = new Color[pointCount];
    stripPoints = new Vec3[quadCount * 6];
    stripTexCoords = new TexCoord[quadCount * 6];
    stripColors = new Color[quadCount * 6];
}

// 0x8007E188
void CWaterWarpFullscreenEffect::PreRender() {
    if (isActive()) {
        if (depth == 0 && users.empty()) {
            oldTarget = ENG_GetRenderTarget__Fv();
            ENG_SetRenderTarget__FP8x_bitmap(s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect);
            view screen;
            screen = _s_pPostProcessing__15CPostProcessing->camera->View();
            screen.SetViewport(0, 0, s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect->Width(), s_pSharedRenderTarget__Q215CPostProcessing17CFullscreenEffect->Height());
            _s_pPostProcessing__15CPostProcessing->camera->cameraView = screen;
        }
        ++depth;
    }
}

// 0x8007E390
void CWaterWarpFullscreenEffect::PostRender() {
    if (isActive() && depth > 0) {
        --depth;
        if (depth == 0 && users.empty()) {
            ENG_SetRenderTarget__FP8x_bitmap(oldTarget);
            view screen;
            screen = _s_pPostProcessing__15CPostProcessing->camera->View();
            screen.SetViewport(0, 0, oldTarget->Width(), oldTarget->Height());
            _s_pPostProcessing__15CPostProcessing->camera->cameraView = screen;
        }
    }
}

// 0x8007E588: moves the ripples
void CWaterWarpFullscreenEffect::Update() {
    if (state == StateOn || !users.empty()) {
        int count = (columns + 1) * (rows + 1);
        while (count--) {
            ripples[count].x += ripples[count].speedX * _g_Game->frameTime;
            if (ripples[count].x > 6.28318548f)
                ripples[count].x -= 6.28318548f;
            else if (ripples[count].x < -6.28318548f)
                ripples[count].x += 6.28318548f;
            ripples[count].y += ripples[count].speedY * ripples[count].time * _g_Game->frameTime;
            if (ripples[count].time < 1.0f) {
                ripples[count].time += _g_Game->frameTime;
                if (ripples[count].time < 1.0f)     // the original is wrong here: the time jumps to 1 at once
                    ripples[count].time = 1.0f;
            }
            if (Absolute(ripples[count].y) >= ripples[count].limitY) {
                ripples[count].speedY = -ripples[count].speedY;
                ripples[count].time = 0.0f;
                ripples[count].y = ripples[count].y > 0.0f ? ripples[count].limitY : -ripples[count].limitY;
            }
        }
    }
}

// 0x8007E70C
CWaterWarpFullscreenEffect::~CWaterWarpFullscreenEffect() {
    if (ripples) {
        delete[] ripples;
        ripples = 0;
    }
    if (points) {
        delete[] points;
        points = 0;
        delete[] texCoords;
        texCoords = 0;
        delete[] colors;
        colors = 0;
        delete[] stripPoints;
        stripPoints = 0;
        delete[] stripTexCoords;
        stripTexCoords = 0;
        delete[] stripColors;
        stripColors = 0;
    }
}

// 0x8007E7E4
void CWaterWarpFullscreenEffect::Clear() {
    if (isActive() && depth > 0 && users.empty())
        ENG_ClearRenderTarget__Fii(0, 1);
}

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
inline int HasSounds(const CSoundManager* self) { return self->sounds != 0; }
inline void UseHeap(unsigned int heap) { ignore_arena_count__FRCUi(heap); }

extern "C" {
// 0x8007E83C: reads "S=sound V=variance,value V=..."
int sym_CSoundInfo_Parse(CSoundInfo* self, const char* text) {
    int read = 0;
    if (!text || !*text) {
        self->id = -1;
        read = 1;
    } else {
        int id, variance, value;
        char junk;      // the third argument of the sscanf calls; the formats do not use it
        if (x_sscanf__FPCcPCce(text, "S=%d", &id, &junk) > 0) {
            self->id = id;
            read = 1;
            int from = 0;
            String rest;
            rest = text;
            int at;
            do {
                at = rest.find("V=", from);
                if (at != -1) {
                    rest = rest.substr(at);
                    if (x_sscanf__FPCcPCce(rest.c_str(), "V=%d,%d", &variance, &value, &junk) > 0) {
                        ++from;
                        self->variances[self->varianceCount].id = variance;
                        self->variances[self->varianceCount].value = value;
                        ++self->varianceCount;
                    }
                }
            } while (at != -1);
        }
    }
    return read;
}

// 0x8007E9D4: constructor
CSoundInfo* __ct__10CSoundInfoFv(CSoundInfo* self) {
    self->id = -1;
    for (int i = 0; i < 4; ++i) {
        self->variances[i].id = -1;
        self->variances[i].value = -1;
    }
    self->varianceCount = 0;
    self->position.Zero();
    return self;
}

// 0x8007EA24: SetPosition
void SetPosition__10CSoundInfoFRC7vector3(CSoundInfo* self, const Vec3& position) { self->position = position; }

// 0x8007EA44: Copy
void Copy__10CSoundInfoFRC10CSoundInfo(CSoundInfo* self, const CSoundInfo& other) {
    self->id = other.id;
    self->position = other.position;
    self->varianceCount = other.varianceCount;
    for (int i = 0; i < self->varianceCount; ++i) {
        self->variances[i].id = other.variances[i].id;
        self->variances[i].value = other.variances[i].value;
    }
}

// 0x8007EABC: constructor
CSoundManager* __ct__13CSoundManagerFv(CSoundManager* self) {
    self->sounds = 0;
    self->heap = 1;
    CSoundsData* sounds = __ct__7CSoundsFv(sym_nw__19CGameClassAllocatorUi(24));
    if (self->sounds)
        __dt__7CSoundsFv(self->sounds, 3);
    self->enabled = 0;
    self->sounds = sounds;
    self->frame = 0;
    return self;
}

// 0x8007EB28: destructor
void __dt__13CSoundManagerFv(CSoundManager* self, int flags) {
    UseHeap(self->heap);
    if (self->sounds)
        __dt__7CSoundsFv(self->sounds, 3);
    if (flags & 1)
        operator delete(self);
}

// 0x8007EB88
void fn_8007EB88() { AAA_ShutDown(); }

// INFERRED: limits of the audio driver
struct AudioSettings {
    int voices;             // 0
    int streams;            // 4
    int unknown8;
    int size12;
    int unknown16;
    int size20;
    int unknown24;
    int size28;
    int unknown32;
};
// 0x8007EBA8: Initialize
void Initialize__13CSoundManagerFPCc(CSoundManager* self, const char* path) {
    AudioSettings settings;
    settings.voices = 36;
    settings.streams = 25;
    settings.unknown8 = 0;
    settings.size12 = 4096;
    settings.unknown16 = 0;
    settings.size20 = 4096;
    settings.unknown24 = 0;
    settings.size28 = 4096;
    settings.unknown32 = 1;
    if (AAA_Initialize(path, 44100, 20.0f, 0, &settings) == 0)
        self->enabled = 1;
}

// 0x8007EC34
void fn_8007EC34(CSoundManager*, int value) { AAA_ReserveStreamBuffers(value); }

// 0x8007EC58
void fn_8007EC58(CSoundManager*, const char* path) { AAA_InitializeHelperAppPath(path); }

// 0x8007EC7C
void Tick__13CSoundManagerFv(CSoundManager* self) {
    if (self->enabled == 1) {
        UseHeap(self->heap);
        AAA_AudioDriverTick();
        UseHeap(self->heap);
        if (HasSounds(self))
            TriggerAllUniversalSoundLinks__5CGameFv(_g_Game);
        self->frame = (self->frame + 1) % 4;
    }
}

// 0x8007ED24
void Update__13CSoundManagerFP5CGameP6CLevel(CSoundManager* self, CGame* game, CLevel* level) {
    UseHeap(self->heap);
    Update__7CSoundsFP5CGameP6CLevel(self->sounds, game, level);
    UseHeap(self->heap);
}

// 0x8007ED84: CleanupAfterLevelDeletion
void CleanupAfterLevelDeletion__13CSoundManagerFv(CSoundManager* self) {
    if (self->enabled == 1) {
        UseHeap(self->heap);
        for (int i = 0; i < 100; ++i)
            AAA_AudioDriverTick();
        UseHeap(self->heap);
    }
}

// 0x8007EDEC
AudioInstance* LoadAudioObject__13CSoundManagerFi(CSoundManager* self, int id, int now) {
    UseHeap(self->heap);
    if (fn_8013B910(id) == 0 && now == 0)
        fn_8013B83C(1);
    else
        fn_8013B83C(0);
    AudioInstance* audio = AAA_LoadAudioObject(id);
    fn_8013B83C(1);
    UseHeap(self->heap);
    return audio;
}

// 0x8007EE80
int PlayAudioObject__13CSoundManagerFPvi(CSoundManager* self, AudioInstance* audio, int count) {
    UseHeap(self->heap);
    int result = AAA_PlayAudioObject(audio, count);
    UseHeap(self->heap);
    return result;
}

// 0x8007EEE4: PauseAudioObject
void PauseAudioObject__13CSoundManagerFPv(CSoundManager* self, AudioInstance* audio) {
    UseHeap(self->heap);
    AAA_PauseAudioObject(audio);
    UseHeap(self->heap);
}

// 0x8007EF38: ResumeAudioObject
void ResumeAudioObject__13CSoundManagerFPv(CSoundManager* self, AudioInstance* audio) {
    UseHeap(self->heap);
    AAA_ResumeAudioObject(audio);
    UseHeap(self->heap);
}

// 0x8007EF8C
void sym_CSoundManager_StopAudioObject(CSoundManager* self, AudioInstance* audio, float time) {
    UseHeap(self->heap);
    AAA_StopAudioObject(audio, time);
    UseHeap(self->heap);
}

// 0x8007EFF0: FreeAudioObject
void FreeAudioObject__13CSoundManagerFPv(CSoundManager* self, AudioInstance* audio) {
    UseHeap(self->heap);
    AAA_FreeAudioObject(audio);
    UseHeap(self->heap);
}

// 0x8007F044
void sym_CSoundManager_PauseAll(CSoundManager* self) {
    UseHeap(self->heap);
    if (self->enabled == 1)
        AAA_PauseAll();
    UseHeap(self->heap);
}

// 0x8007F09C
void sym_CSoundManager_ResumeAll(CSoundManager* self) {
    UseHeap(self->heap);
    if (self->enabled == 1)
        AAA_ResumeAll();
    UseHeap(self->heap);
}

// 0x8007F0F4: LoadSound
AudioInstance* LoadSound__7CSoundsFRC10CSoundInfoRPQ27CSounds10CSoundListii(CSoundsData* self, const CSoundInfo& info, CSoundList*& sound, int slot, int always) {
    if (!_g_Game->soundManager->enabled)
        return 0;
    if (info.id == -1) {
        LogWarning__5CGameFPCce(_g_Game, "LoadSound: Invalid SoundId = -1");
        return 0;
    }
    if (slot == 0)
        sound = FindSound__7CSoundsFRC10CSoundInfo(self, info);
    else
        sound = FindSound__7CSoundsFi(self, slot);
    AudioInstance* audio;
    if (sound == self->sounds.end() || always == 0) {
        CSoundList entry;
        Copy__10CSoundInfoFRC10CSoundInfo(&entry.info, info);
        audio = SetModulatorValues__7CSoundsFRC10CSoundInfoPUi(self, info);
        entry.slot = slot;
        entry.audio = audio;
        if (!audio) {
            if (lbl_802A4B28 > 0) {
                --lbl_802A4B28;
                LogWarning__5CGameFPCce(_g_Game, "LoadSound couldn't load sound");
            }
        } else {
            fn_80231134(&self->sounds, entry);
            sound = self->sounds.end() - 1;
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(entry.audio, &status);
            if (status.category == 2)
                AAA_SetInstanceVariance(entry.audio, 2, _g_Game->language);
        }
    } else {
        audio = sound->audio;
    }
    return audio;
}

// 0x8007F2B4: LoadSound
AudioInstance* LoadSound__7CSoundsFRC10CSoundInfoii(CSoundsData* self, const CSoundInfo& info, int slot, int always) {
    CSoundList* sound = self->sounds.end();
    if (!_g_Game->soundManager->enabled)
        return 0;
    if (slot == 0)
        sound = FindSound__7CSoundsFRC10CSoundInfo(self, info);
    else
        sound = FindSound__7CSoundsFi(self, slot);
    if (sound != self->sounds.end()) {
        AAA_OBJECTSTATUS status;
        AAA_GetAudioObjectStatus(sound->audio, &status);
        if (status.type == 32) {
            StopAndFreeSound__7CSoundsFRPQ27CSounds10CSoundListf(self, sound, -1.0f);
            if (slot == 0)
                sound = FindSound__7CSoundsFRC10CSoundInfo(self, info);
            else
                sound = FindSound__7CSoundsFi(self, slot);
        }
    }
    if (slot != 0 && sound != self->sounds.end()) {
        sym_CSoundManager_StopAudioObject(_g_Game->soundManager, sound->audio, 0.0f);
        FreeAudioObject__13CSoundManagerFPv(_g_Game->soundManager, sound->audio);
        fn_80231024(&self->sounds, sound);
    }
    return LoadSound__7CSoundsFRC10CSoundInfoRPQ27CSounds10CSoundListii(self, info, sound, slot, always);
}

// 0x8007F418
int PlayASound__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(CSoundsData* self, CSoundList*& sound, CLevel* level) {
    int found = 0;
    if (!_g_Game->soundManager->enabled)
        return 0;
    if (sound != self->sounds.end()) {
        if (self->suppressed == 1 || (self->suppressed == 2 && sound->distance > 0)) {
            if (sound->looped == 1)
                sound->state = CSoundList::StateWaiting;
        } else {
            if (!level)
                level = _g_Game->levels.top();
            if (sound->distance <= 0) {
                int result = PlayAudioObject__13CSoundManagerFPvi(_g_Game->soundManager, sound->audio, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->info.id);
                sound->state = CSoundList::StatePlaying;
            } else if (IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level) == 1) {
                sound->state = CSoundList::StateTooFar;
            } else if (sound->looped == 1) {
                sound->state = CSoundList::StateWaiting;
            } else {
                sound->state = CSoundList::StatePlaying;
            }
        }
        found = 1;
    } else {
        LogWarning__5CGameFPCce(_g_Game, "Trying to play sound %d that wasn't loaded.", sound->info.id);
    }
    return found;
}

// 0x8007F598: SetMaterialType
int SetMaterialType__7CSoundsFPQ27CSounds10CSoundListUi(CSoundsData* self, CSoundList* sound, unsigned int material) {
    int found = 0;
    if (sound != self->sounds.end()) {
        if (material) {
            int low = 0;
            int high = 0;
            GetCollisionMaterialTypeAndModifierSoundIndex__7CSoundsFUiRiRi(self, material, low, high);
            SetVariance(sound, 0, low);
            SetVariance(sound, 1, high);
            found = 1;
        } else {
            LogWarning__5CGameFPCce(_g_Game, "no material type for SetMaterialType for sound: %d", sound->info.id);
            SetVariance(sound, 0, 1);
            SetVariance(sound, 1, 1);
            found = 1;
        }
    }
    return found;
}

// 0x8007F668
void Update__7CSoundsFP5CGameP6CLevel(CSoundsData* self, CGame*, CLevel* level) {
    CSoundList* sound = self->sounds.begin();
    if (IsSoundSuppressed__7CSoundsFv(self) == 1)
        return;
    if (_g_Game->soundManager->enabled != 1)
        return;
    while (sound != self->sounds.end()) {
        switch (sound->state) {
        case CSoundList::StateTooFar:
            if (IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level) == 1) {
                int result = PlayAudioObject__13CSoundManagerFPvi(_g_Game->soundManager, sound->audio, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->info.id);
                sound->state = CSoundList::StatePlaying;
            }
            ++sound;
            break;
        case CSoundList::StatePlaying: {
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(sound->audio, &status);
            if (status.isStopped) {
                if (sound->isLooped()) {
                    sound->state = CSoundList::StateWaiting;
                    ++sound;
                } else {
                    int slot = sound->slot;
                    fn_800822C8(self, sound);
                    if (slot) {
                        SoundMessage message(0, slot, 2);
                        for (ActorIterator it(level->actors); it.valid(); ++it)
                            (*it)->HandleMessage(40, 0, &message);
                    }
                }
            } else {
                if (sound->isLooped() && _g_Game->soundManager->frame == 0
                    && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level) == 0) {
                    sym_CSoundManager_StopAudioObject(_g_Game->soundManager, sound->audio, -1.0f);
                    sound->state = CSoundList::StateWaiting;
                }
                if (MicrophoneCount__6CLevelCFv(level) > 1) {
                    Vec3 position = sound->info.position;
                    AAA_SOURCE_3D_INFO source;
                    source.position.x = position.x;
                    source.position.y = position.y;
                    source.position.z = position.z;
                    source.velocity.x = 0.0f;
                    source.velocity.y = 0.0f;
                    source.velocity.z = 0.0f;
                    FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO(self, level, source);
                    AAA_Set3DParameterModulatorValue(sound->audio, 0, &source.position);
                }
                ++sound;
            }
            break;
        }
        case CSoundList::StateWaiting:
            if (sound->isLooped() && _g_Game->soundManager->frame == 0
                && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level) == 1)
                PlayASound__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level);
            ++sound;
            break;
        default:
            ++sound;
            break;
        }
    }
}

// 0x8007F9A8: Update
void Update__7CSoundsFP6CLevel(CSoundsData* self, CLevel* level) {
    if (IsSoundSuppressed__7CSoundsFv(self) == 1)
        return;
    CSoundList* sound = self->sounds.begin();
    if (_g_Game->soundManager->enabled != 1)
        return;
    while (sound != self->sounds.end()) {
        switch (sound->state) {
        case CSoundList::StateTooFar:
            if (IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level) == 1) {
                int result = PlayAudioObject__13CSoundManagerFPvi(_g_Game->soundManager, sound->audio, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->info.id);
                sound->state = CSoundList::StatePlaying;
            }
            ++sound;
            break;
        case CSoundList::StatePlaying: {
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(sound->audio, &status);
            if (status.isStopped) {
                if (sound->isLooped()) {
                    sound->state = CSoundList::StateWaiting;
                    ++sound;
                } else {
                    int slot = sound->slot;
                    fn_800822C8(self, sound);
                    if (slot) {
                        SoundMessage message(0, slot, 1);
                        for (ActorIterator it(level->actors); it.valid(); ++it)
                            (*it)->HandleMessage(40, 0, &message);
                    }
                }
            } else {
                if (sound->isLooped() && _g_Game->soundManager->frame == 0
                    && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level) == 0) {
                    sym_CSoundManager_StopAudioObject(_g_Game->soundManager, sound->audio, 1.0f);
                    sound->state = CSoundList::StateWaiting;
                }
                if (MicrophoneCount__6CLevelCFv(level) > 1) {
                    Vec3 position = sound->info.position;
                    AAA_SOURCE_3D_INFO source;
                    source.position.x = position.x;
                    source.position.y = position.y;
                    source.position.z = position.z;
                    source.velocity.x = 0.0f;
                    source.velocity.y = 0.0f;
                    source.velocity.z = 0.0f;
                    FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO(self, level, source);
                    AAA_Set3DParameterModulatorValue(sound->audio, 0, &source.position);
                }
                ++sound;
            }
            break;
        }
        case CSoundList::StateWaiting:
            if (sound->isLooped() && _g_Game->soundManager->frame == 0
                && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level) == 1)
                PlayASound__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, level);
            ++sound;
            break;
        default:
            ++sound;
            break;
        }
    }
}

// 0x8007FCD4
void Update__7CSoundsFPC11CMicrophoneP6CActor(CSoundsData* self, const CMicrophone*, CActor* actor) {
    if (self->sounds.size() == 0)
        return;
    if (IsSoundSuppressed__7CSoundsFv(self) == 1)
        return;
    if (_g_Game->soundManager->enabled != 1)
        return;
    CSoundList* sound = self->sounds.begin();
    while (sound != self->sounds.end()) {
        switch (sound->state) {
        case CSoundList::StateTooFar:
            if (IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, actor->level) == 1) {
                int result = PlayAudioObject__13CSoundManagerFPvi(_g_Game->soundManager, sound->audio, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->info.id);
                sound->state = CSoundList::StatePlaying;
            }
            ++sound;
            break;
        case CSoundList::StatePlaying: {
            AAA_SOURCE_3D_INFO source;
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(sound->audio, &status);
            if (status.isStopped) {
                if (sound->looped == 1) {
                    sound->state = CSoundList::StateWaiting;
                    ++sound;
                } else {
                    int slot = sound->slot;
                    fn_800822C8(self, sound);
                    if (slot) {
                        SoundMessage message(0, slot, 0);
                        actor->HandleMessage(40, 0, &message);
                    }
                }
            } else if (sound->looped == 1 && _g_Game->soundManager->frame == 0
                       && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, actor->level) == 0) {
                sym_CSoundManager_StopAudioObject(_g_Game->soundManager, sound->audio, -1.0f);
                sound->state = CSoundList::StateWaiting;
                ++sound;
            } else {
                if (sound->hotPoint != -1) {
                    matrix4 place;
                    GetHotPoint__6CActorCFiR7matrix4(actor, sound->hotPoint, place);
                    Vec3 position = place.T();
                    source.position.x = position.x;
                    source.position.y = position.y;
                    source.position.z = position.z;
                } else {
                    const Vec3& position = actor->position;
                    source.position.x = position.x + sound->offset.x;
                    source.position.y = position.y + sound->offset.y;
                    source.position.z = position.z + sound->offset.z;
                }
                source.velocity.x = actor->Velocity().x;
                source.velocity.y = actor->Velocity().y;
                source.velocity.z = actor->Velocity().z;
                if (MicrophoneCount__6CLevelCFv(actor->level) > 1)
                    FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO(self, actor->level, source);
                AAA_Set3DParameterModulatorValue(sound->audio, 0, &source.position);
                AAA_Set3DParameterModulatorValue(sound->audio, 1, &source.velocity);
                ++sound;
            }
            break;
        }
        case CSoundList::StateWaiting:
            if (sound->looped == 1 && _g_Game->soundManager->frame == 0
                && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, actor->level) == 1)
                PlayASound__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, actor->level);
            ++sound;
            break;
        default:
            ++sound;
            break;
        }
    }
}
}

inline void StopAndErase(CSoundsData* self, CSoundList*& sound, float time) {
    if (sound != self->sounds.end()) {
        sym_CSoundManager_StopAudioObject(_g_Game->soundManager, sound->audio, time);
        FreeAudioObject__13CSoundManagerFPv(_g_Game->soundManager, sound->audio);
        sound = fn_80231024(&self->sounds, sound);
    }
}

extern "C" {
// 0x8008004C: Update
void Update__7CSoundsFPC11CMicrophonePC9CParticle(CSoundsData* self, const CActor* microphone, const CParticle* particle) {
    if (self->sounds.size() == 0)
        return;
    if (!microphone)
        return;
    if (IsSoundSuppressed__7CSoundsFv(self) == 1)
        return;
    if (_g_Game->soundManager->enabled != 1)
        return;
    CSoundList* sound = self->sounds.begin();
    while (sound != self->sounds.end()) {
        switch (sound->state) {
        case CSoundList::StateTooFar:
            if (IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, microphone->level) == 1) {
                int result = PlayAudioObject__13CSoundManagerFPvi(_g_Game->soundManager, sound->audio, -200);
                if (result < 0)
                    LogWarning__5CGameFPCce(_g_Game, "failed to play sound. err:%d  Sound %d", result, sound->info.id);
                sound->state = CSoundList::StatePlaying;
            }
            ++sound;
            break;
        case CSoundList::StatePlaying: {
            AAA_SOURCE_3D_INFO source;
            AAA_OBJECTSTATUS status;
            AAA_GetAudioObjectStatus(sound->audio, &status);
            if (status.isStopped) {
                if (sound->looped == 1) {
                    sound->state = CSoundList::StateWaiting;
                    ++sound;
                } else if (status.flags & 2) {
                    StopAndErase(self, sound, -1.0f);
                } else {
                    sound->state = CSoundList::StateStopped;
                    ++sound;
                }
            } else {
                if (sound->looped == 1 && _g_Game->soundManager->frame == 0
                    && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, microphone->level) == 0) {
                    sym_CSoundManager_StopAudioObject(_g_Game->soundManager, sound->audio, -1.0f);
                    sound->state = CSoundList::StateWaiting;
                }
                source.position.x = particle->Position().x + sound->offset.x;
                source.position.y = particle->Position().y + sound->offset.y;
                source.position.z = particle->Position().z + sound->offset.z;
                source.velocity.x = particle->Velocity().x;
                source.velocity.y = particle->Velocity().y;
                source.velocity.z = particle->Velocity().z;
                AAA_Set3DParameterModulatorValue(sound->audio, 0, &source.position);
                AAA_Set3DParameterModulatorValue(sound->audio, 1, &source.velocity);
                ++sound;
            }
            break;
        }
        case CSoundList::StateWaiting:
            if (sound->looped == 1 && _g_Game->soundManager->frame == 0
                && IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, microphone->level) == 1)
                PlayASound__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, sound, microphone->level);
            ++sound;
            break;
        default:
            ++sound;
            break;
        }
    }
}

// 0x80080388: Volume
int Volume__7CSoundsFPQ27CSounds10CSoundListfif(CSoundsData*, CSoundList* sound, int relative, float volume, float time) {
    float value;
    if (relative == 1) {
        if (AAA_GetParameterModulatorValue(sound->audio, 0, &value) == 0) {
            value += volume;
            if (value > 1.0f)
                value = 1.0f;
            else if (value < -1.0f)
                value = -1.0f;
            if (AAA_SetParameterModulatorValue(sound->audio, 0, value, time) != 0)
                LogWarning__5CGameFPCce(_g_Game, "Volume failed to set modulator.");
        } else {
            LogWarning__5CGameFPCce(_g_Game, "Volume failed to get modulator.");
        }
    } else {
        value = volume;
        if (value > 1.0f)
            value = 1.0f;
        else if (value < 0.0f)
            value = 0.0f;
        if (AAA_SetParameterModulatorValue(sound->audio, 0, value, time) != 0)
            LogWarning__5CGameFPCce(_g_Game, "Volume failed to set modulator.");
    }
    return 1;
}

// 0x800804CC: Pan
int Pan__7CSoundsFPQ27CSounds10CSoundListfif(CSoundsData*, CSoundList* sound, int relative, float pan, float time) {
    float value;
    if (relative == 1) {
        if (AAA_GetParameterModulatorValue(sound->audio, 1, &value) == 0) {
            value += pan;
            if (value > 1.0f)
                value = 1.0f;
            else if (value < -1.0f)
                value = -1.0f;
            if (AAA_SetParameterModulatorValue(sound->audio, 1, value, time) != 0)
                LogWarning__5CGameFPCce(_g_Game, "Pan failed to set modulator.");
        } else {
            LogWarning__5CGameFPCce(_g_Game, "Pan failed to get modulator.");
        }
    } else {
        value = pan;
        if (value > 1.0f)
            value = 1.0f;
        else if (value < -1.0f)
            value = -1.0f;
        if (AAA_SetParameterModulatorValue(sound->audio, 1, value, time) != 0)
            LogWarning__5CGameFPCce(_g_Game, "Pan failed to set modulator.");
    }
    return 1;
}
}
