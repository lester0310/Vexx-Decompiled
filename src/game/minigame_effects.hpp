#ifndef GAME_MINIGAME_EFFECTS_HPP
#define GAME_MINIGAME_EFFECTS_HPP
// Types of the full screen effects (motion blur, prismed edge blur, radial blur, shimmer, snapshot)
// in enemies_minigame_ai_camera. Names are INFERRED from the code, unless a retail symbol gives them.
#include "game/minigame_ai.hpp"

struct Matrix4 {
    float rows[4][4];
};
struct TexCoord {
    float u, v;
    TexCoord() {}
    void Set(float u_, float v_) {
        u = u_;
        v = v_;
    }
};
struct Vertex {
    float x, y, z;
    Vertex() {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};
struct VertexColor {
    unsigned char r, g, b, a;
    // A copy constructor: the compiler then keeps the color in memory.
    VertexColor(const VertexColor& other) : r(other.r), g(other.g), b(other.b), a(other.a) {}
    VertexColor() {}
    VertexColor(int r_, int g_, int b_, int a_) : r(r_), g(g_), b(b_), a(a_) {}
    void Set(int r_, int g_, int b_, int a_) {
        r = r_;
        g = g_;
        b = b_;
        a = a_;
    }
};

struct BitmapData {
    int unknown0;
    short width, height;            // 4
};
struct ScreenBitmap {
    int unknown0;
    BitmapData* data;               // 4
    int unknown8[2];
    short width, height;            // 16
    char unknown20[11];
    unsigned char hasData;          // 31
    int Width() const { return hasData ? data->width : width; }
    int Height() const { return hasData ? data->height : height; }
};

struct view {
    int words[110];
    view();
    ~view();                        // link name __dt__4viewFv: __dt__4viewFv
    void GetViewport(int& left, int& top, int& right, int& bottom) const;
};

#define SLOT(n) virtual void Slot##n();
#define SLOTS8(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7)
struct ScreenActor;
extern "C" const void* Refresh__6CActorCFv(const ScreenActor*);
struct ScreenActor {
    char unknown0[50];
    unsigned char viewDirty;        // 50
    char unknown51[21];
    AiVec3 position;                // 72
    char unknown84[40];
    ScreenActor* parent;            // 124
    char unknown128[480];
    // 608: table of virtual functions
    SLOTS8(1) SLOTS8(2) SLOTS8(3) SLOTS8(4) SLOTS8(5) SLOTS8(6) SLOTS8(7) SLOTS8(8)
    SLOTS8(9) SLOTS8(10) SLOTS8(11) SLOTS8(12)
    virtual void PlaceView(const void* parent);     // 97
};
struct ScreenCamera : ScreenActor {
    int unknown612;
    view world;                     // 616
    const view& View() {
        if (viewDirty) {
            PlaceView(parent ? Refresh__6CActorCFv(parent) : 0);
            viewDirty = 0;
        }
        return world;
    }
};

// Virtual table at 12620.
struct ScreenMaterialManager {
    char unknown0[12496];
    int state;                      // 12496
    char unknown12500[120];
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    virtual void Begin(int state, float value, int, int);   // 10
    SLOT(11) SLOT(12)
    virtual void RenderDeferred(int, int);          // 13
};
struct ScreenFogManager {
    char unknown0[68];
    SLOT(1) SLOT(2)
    virtual void Update();          // 3
};
// What a snapshot is drawn onto; table at 860.
struct ScreenLevel {
    char unknown0[364];
    ScreenCamera* camera;           // 364
    char unknown368[492];
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    virtual void Render(ScreenCamera* camera);      // 10
};

struct WarpValue {
    float value[4];
};
struct PostProcessing {
    char unknown0[64];
    ScreenCamera* camera;           // 64
    ScreenLevel* level;             // 68
    int warps;                      // 72
    struct Warp { float x, y, z, w; } warp[4];      // 76
    int warpCount;                  // 140
    void SetWarpCount(int count) { warpCount = count; }
    void SetWarp(int index, float x, float y, float z, float w) {
        warp[index].x = x;
        warp[index].y = y;
        warp[index].z = z;
        warp[index].w = w;
        warps = 1;
    }
};

// Copies of the screen that the effects draw from.
struct ScreenTexture {
    int unknown0[2];
    int texture[1];                 // 8
};
struct ScreenCopies;
extern "C" {
extern ScreenCopies* sharedCopies __asm__("s_pFrameStore");
void ScreenCopies_Create() __asm__("FrameStore_Create__Fv");
void FrameStore_AllocateColor__FPv(ScreenCopies*);
void FrameStore_AllocateAuxColor__FPv(ScreenCopies*);
void FrameStore_ReallocateAux__FPviiii(ScreenCopies*, int width, int height, int, int);
int FrameStore_Capture__FPviiiii(ScreenCopies*, int, int, int, int, int);
int FrameStore_CaptureAux__FPviiii(ScreenCopies*, int, int, int, int);
}
struct ScreenCopies {
    ScreenTexture* screen;          // 0
    int unknown4[2];
    ScreenTexture* bumps;           // 12
    int unknown16[5];
    int isCurrent;                  // 36
    static ScreenCopies* Get() {
        if (sharedCopies == 0)
            ScreenCopies_Create();
        return sharedCopies;
    }
    int* Screen() {
        if (screen == 0)
            FrameStore_AllocateColor__FPv(this);
        return screen ? screen->texture : 0;
    }
    int* Bumps() {
        if (bumps == 0)
            FrameStore_AllocateAuxColor__FPv(this);
        return bumps ? bumps->texture : 0;
    }
};

// Decides whether an effect is drawn for a camera.
struct EffectUser {
    virtual ~EffectUser();
    virtual int Uses(ScreenCamera* camera);
};
struct CameraVector {
    int unknown0;
    ScreenCamera** first;
    ScreenCamera** last;
    ScreenCamera** capacity;
    ScreenCamera** begin() const { return first; }
    ScreenCamera** end() const { return last; }
    int empty() const { return last <= first; }
};
struct ScreenEffect {
    int unknown0[2];
    int state;                      // 8
    CameraVector cameras;           // 12
    EffectUser* user;               // 28
    const void* table;              // 32
    int users;                      // 36
    int unknown40;
    int IsActive() const { return static_cast<unsigned int>(state - 1) <= 1; }
};
struct MotionBlurEffect : ScreenEffect {
    float amount;                   // 44
};
struct TintedBlurEffect : ScreenEffect {
    float red, green, blue;         // 44
    ScreenCamera* camera;           // 56, only in the prismed edge blur
};
struct ParticleLayer {
    char unknown0[32];
    int count;                      // 32
};
struct ShimmerEffect : ScreenEffect {
    ScreenLevel* level;             // 44
    int unknown48;
    ParticleLayer* particles;       // 52
};

struct SnapshotEffect;

extern "C" {
extern ScreenMaterialManager* _g_pMaterialManager;
extern ScreenFogManager* _g_pFogManager;
extern PostProcessing* screenEffects __asm__("_s_pPostProcessing__15CPostProcessing");
extern float moveAlpha_906;          // strength of the edge blur
extern int doMoveAlpha_909;            // whether the camera moved
ScreenBitmap* getRenderTarget() __asm__("ENG_GetRenderTarget__Fv");
void GetRotations__6CActorCFP7radian3(const ScreenActor*, AiVec3*);
float x_sqrt__Ff(float);
void x_sincos__FfRfRf(float, float&, float&);
void DRAW_SetMode__FUi(unsigned int);
void DRAW_SpriteUV__Ffffffffff5color(const VertexColor&, float x, float y, float z, float width, float height, float u0, float v0, float u1, float v1);
void DRAW_ClearScreen__Fiiiffiiiiii(int, int, int, float, float, int, int, int, int, int, int);
void DRAW_2DTriangles__FiPC7vector3PC5colorPC7vector2PC7vector3i(int, const Vertex*, const VertexColor*, const TexCoord*, int, int);
void ENG_Set2DClipArea__Fiiii(int, int, int, int);
void ENG_Get2DClipArea(int&, int&, int&, int&);
void ENG_GetResolution__FRiRi(int&, int&);
void ENG_SetAlphaBlendEnable__Fi(int);
void GXSetTexCoordGen2(int, int, int, int, int, int);
void GXSetNumTexGens(int);
void GXSetCullMode(int);
void GXLoadTexObj(const void*, int);
void GXSetIndTexMtx(int, const float (*)[3], int);
void GXSetIndTexCoordScale(int, int, int);
void GXSetIndTexOrder(int, int, int);
void GXSetNumIndStages(int);
void GXSetTevDirect(int);
void GXSetTevIndWarp(int, int, int, int, int);
void GXSetTevOp(int, int);
void GXSetTevOrder(int, int, int, int);
void GXSetNumTevStages(int);
void GXSetBlendMode(int, int, int, int);
void GXSetZMode(int, int, int);
void PreRender__14CShimmerEffectFv(SnapshotEffect*);
int Camera__6CLevelCFi(const ScreenLevel*, int);
void beginRender(ScreenLevel*, ScreenCamera*) __asm__("BeginRender__6CLevelFP7CCamera");
void endRender(ScreenLevel*, ScreenCamera*) __asm__("EndRender__6CLevelFP7CCamera");
void getViewMatrix(ScreenCamera*, Matrix4&) __asm__("GetViewToWorldMatrix__7CCameraCFR7matrix4");
void renderDeferred(ScreenMaterialManager*) __asm__("sym_CMaterialManager_DeferredPreRender");
int hasSecondStage(ParticleLayer*) __asm__("sym_CParticleSystem_ParticlesIn2ndRenderStage");
void renderParticles(ParticleLayer*, const Matrix4&, int stage) __asm__("sym_CParticleSystem_Render");
}

struct SnapshotEffect : ScreenEffect {
    int hasSource;                  // 44
    char source[1232];              // 48
    ScreenLevel* level;             // 1280
    ScreenCamera* Source() {
        if (hasSource)
            return reinterpret_cast<ScreenCamera*>(source);
        return screenEffects->camera;
    }
    ScreenLevel* Onto() {
        if (level)
            return level;
        return screenEffects->level;
    }
};

inline void beginMaterials() {
    float value = 0.0f;
    _g_pMaterialManager->Begin(_g_pMaterialManager->state, value, 0, 0);
}
inline void updateFog() {
    if (_g_pFogManager)
        _g_pFogManager->Update();
}

inline ScreenLevel* currentLevel(ShimmerEffect* effect) {
    if (effect->level)
        return effect->level;
    return screenEffects->level;
}
inline float scaled(float value, float scale) {
    return value * scale;
}
inline float along(float amount, float start, float range) {
    return amount * range + start;
}
inline void turnCorner(Vertex& corner, float angle) {
    float sine, cosine;
    x_sincos__FfRfRf(angle, sine, cosine);
    float x = corner.x;
    float y = corner.y;
    corner.x = cosine * x - sine * y;
    corner.y = cosine * y + sine * x;
}
inline float quotient(float value, float divisor) {
    return value / divisor;
}

#endif
