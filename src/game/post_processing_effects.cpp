// Vexx (GJXP51) - shadow manager, shimmer and snapshot effects
// Range: 0x80218608 - 0x80218D2C

// The virtual tables are linked from the retail data section, not emitted here.
#pragma interface

struct Vec3 {
    float x, y, z;
};

// One entry of a virtual table; entry 0 is unused.
struct VirtualEntry {
    short adjust;
    short index;
    void (*function)();
};
// Calls entry `slot` of the table on `object`.
#define VIRTUAL_CALL(Type, object, table, slot) \
    reinterpret_cast<Type>((table)[slot].function)(reinterpret_cast<char*>(object) + (table)[slot].adjust

typedef void* (*GetCall)(void*);
struct x_bitmap;
struct x_material;
typedef x_material* (*AddMaterialCall)(void*, x_bitmap*, int, int);
typedef void (*DrawCall)(void*, x_bitmap*);

class CLevel;
struct view;

extern "C" {
void Reset__8x_bitmapFv(x_bitmap*);
int VRAM_GetRenderTargetBitmapFormat__Fv();
void SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(x_bitmap*, int format, int width, int height);
void VRAM_RegisterRenderTarget__FR8x_bitmapi(x_bitmap*, int);
void VRAM_UnRegisterRenderTarget(x_bitmap*) __asm__("UNREF__FRCQ25x_std84vector_");
x_bitmap* ENG_GetRenderTarget__Fv();
void fn_80006318(int, int);
void fn_80006164();
void ENG_SetRenderTarget__FP8x_bitmap(x_bitmap*);
void GetZLimits__C4viewRfT1(const view*, float& nearest, float& farthest);
void SetZLimits__4viewff(view*, float nearest, float farthest);
void SetMemory__15CParticleSystemFP21CParticleSystemMemory(void*, void*);
void KillAll__15CParticleSystemFv(void*);
void DeleteMaterial(void*, x_material*) __asm__("CMaterialManager__DeleteMaterial");
extern const char* lbl_802A8100;
extern const char* lbl_802A8108;
extern const float lbl_8028AD50, lbl_8028AD54, lbl_8028ADD8;
}

struct x_bitmap {
    int words[8];
    x_bitmap() { Reset__8x_bitmapFv(this); }
    ~x_bitmap();
};

struct Game {
    char unknown0[140];
    float frameTime;                // 140
    char unknown144[116];
    VirtualEntry* table;            // 260
};
extern Game* _g_Game;

struct MaterialManager {
    char unknown0[12620];
    VirtualEntry* table;            // 12620
};
extern MaterialManager* _g_pMaterialManager;

struct ParticleBase {
    int unknown0;
    float step;                     // 4
    float frameTime;                // 8
    float lastFrameTime;            // 12
    float speed;                    // 16
    char unknown20[48];
    int unknown68;                  // 68
    int unknown72;                  // 72
    char unknown76[20];
    int drawsToBitmap;              // 96
    x_bitmap* bitmap;               // 100
    char unknown104[17384];
    virtual ~ParticleBase();        // table at 17488
    virtual void Update();
};
struct ParticleSystem : ParticleBase {
    int unknown17492;
    ParticleSystem();
};

struct LevelEffects {
    int unknown0[2];
    void* effects;                  // 8
    void* particleTable;            // 12
    void* unknown16;                // 16
    void* unknown20;
    void* swooshes;                 // 24
};
class CLevel {
public:
    char unknown0[492];
    LevelEffects* effects;          // 492
};

extern "C" {
void Initialise__15CParticleSystemFP10CEffectSysP13CSwooshSystemP13CLoadParticleP20CRenderParticleTableP6CLevelfUiUi(
    ParticleSystem*, void* effects, void* swooshes, void* loader, void* table, CLevel*, float, unsigned int, unsigned int);
}

struct CShadowManager {
    char unknown0[16];
    int camera[110];                // 16: a view
    x_bitmap* bitmap;               // 456
    char unknown460[580];
    int active;                     // 1040
    int unknown1044;
    x_bitmap* lastTarget;           // 1048
    int width, height;              // 1052
    char unknown1060[16];
    Vec3 light;                     // 1076
    int hasLight;                   // 1088
    view* View() { return reinterpret_cast<view*>(camera); }
    void SetShadowRenderTarget();
};

// CPostProcessing::CEffect
struct Effect {
    int unknown0[2];
    unsigned int state;             // 8
    int unknown12[5];
    Effect(const char* name);
    virtual ~Effect();              // table at 32
    virtual void Update();
    virtual void Begin();
    virtual void End();
    virtual int IsReady();
};

struct CPostProcessing {
    char unknown0[64];
    x_bitmap* source;               // 64
    struct Screen* screen;          // 68
};
extern CPostProcessing* _s_pPostProcessing__15CPostProcessing;

struct Screen {
    char unknown0[860];
    VirtualEntry* table;            // 860
};

inline x_bitmap* newRenderTarget(x_bitmap*& target) {
    target = new x_bitmap;
    return target;
}

// Makes and frees the bitmap an effect draws to when it was not given one.
inline void makeBitmap(x_bitmap*& bitmap, int& ownsBitmap) {
    ownsBitmap = 1;
    bitmap = new x_bitmap;
    SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(bitmap, VRAM_GetRenderTargetBitmapFormat__Fv(), 256, 256);
    VRAM_RegisterRenderTarget__FR8x_bitmapi(bitmap, 0);
}
inline void freeBitmap(x_bitmap*& bitmap, int& ownsBitmap) {
    if (bitmap && ownsBitmap) {
        VRAM_UnRegisterRenderTarget(bitmap);
        delete bitmap;
        bitmap = 0;
        ownsBitmap = 0;
    }
}

struct CShimmerEffect : Effect {
    int ownsBitmap;                 // 36
    x_bitmap* bitmap;               // 40
    CLevel* level;                  // 44
    int unknown48;                  // 48
    ParticleSystem* particles;      // 52
    CShimmerEffect(CLevel* level_, x_bitmap* bitmap_);
    ~CShimmerEffect();
    void Update();
};

struct SnapshotView {
    int words[308];
    SnapshotView();
    ~SnapshotView();
};
struct CSnapshotEffect : Effect {
    int ownsBitmap;                 // 36
    x_bitmap* bitmap;               // 40
    int hasSource;                  // 44
    SnapshotView source;            // 48
    Screen* screen;                 // 1280
    x_material* opaque;             // 1284
    x_material* blended;            // 1288
    CSnapshotEffect(x_bitmap* bitmap_);
    ~CSnapshotEffect();
    void Update();
    void Begin();
    virtual void Unknown6();
    virtual void Snap();
    virtual void Unknown8();
    virtual x_material* GetOpaque();
    virtual x_material* GetBlended();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    x_bitmap* Source() {
        if (hasSource)
            return reinterpret_cast<x_bitmap*>(&source);
        return _s_pPostProcessing__15CPostProcessing->source;
    }
    Screen* Onto() {
        if (screen)
            return screen;
        return _s_pPostProcessing__15CPostProcessing->screen;
    }
};

extern "C" {
// 0x80218608
void InitRenderToTexture__14CShadowManagerFv(CShadowManager* self) { self->active = 1; }

// 0x80218614: keeps the far plane in front of the near plane
void ResetRenderToTexture__14CShadowManagerFv(CShadowManager* self) {
    float nearest, farthest;
    self->active = 0;
    view* camera = self->View();
    GetZLimits__C4viewRfT1(camera, nearest, farthest);
    farthest -= lbl_8028AD50;
    if (farthest < nearest)
        farthest = nearest + lbl_8028AD54;
    SetZLimits__4viewff(camera, nearest, farthest);
}

// 0x80218690
int fn_80218690(CShadowManager* self) { return self->active; }

// 0x80218698
void InitShadowRenderTarget__14CShadowManagerFv(CShadowManager* self) {
    self->bitmap = new x_bitmap;
    SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(self->bitmap, VRAM_GetRenderTargetBitmapFormat__Fv(),
        self->width, self->height);
    VRAM_RegisterRenderTarget__FR8x_bitmapi(self->bitmap, 1);
}

// 0x802186F8
void ReleaseShadowRenderTarget__14CShadowManagerFv(CShadowManager* self) {
    VRAM_UnRegisterRenderTarget(self->bitmap);
    delete self->bitmap;
    self->bitmap = 0;
}
}

// 0x80218744
void CShadowManager::SetShadowRenderTarget() {
    lastTarget = ENG_GetRenderTarget__Fv();
    ENG_SetRenderTarget__FP8x_bitmap(bitmap);
}

extern "C" {
// 0x8021877C
void fn_8021877C(CShadowManager* self) { ENG_SetRenderTarget__FP8x_bitmap(self->lastTarget); }

// 0x802187A0
int WasVisible__14CShadowManagerFP5CMeshP6CActor() { return 1; }

// 0x802187A8
void GarnerZBounds__14CShadowManagerFP6CActor() {}

// 0x802187AC
void fn_802187AC() { fn_80006164(); }

// 0x802187CC
void SetShadowLightSourcePosition__14CShadowManagerF7vector3(CShadowManager* self, const Vec3& light) {
    self->light = light;
    self->hasLight = 1;
}
}

CShimmerEffect::CShimmerEffect(CLevel* level_, x_bitmap* bitmap_) : Effect(lbl_802A8100), ownsBitmap(0) {
    unknown48 = -1;
    ownsBitmap = 0;
    level = level_;
    if (bitmap_) {
        bitmap = bitmap_;
    } else {
        makeBitmap(bitmap, ownsBitmap);
    }
    if (level_) {
        particles = new ParticleSystem;
        LevelEffects* effects = level_->effects;
        Initialise__15CParticleSystemFP10CEffectSysP13CSwooshSystemP13CLoadParticleP20CRenderParticleTableP6CLevelfUiUi(
            particles, effects->effects, effects->swooshes, effects->particleTable, effects->unknown16, level_, lbl_8028ADD8, 25, 64);
        if (VIRTUAL_CALL(GetCall, _g_Game, _g_Game->table, 52)))
            SetMemory__15CParticleSystemFP21CParticleSystemMemory(particles, VIRTUAL_CALL(GetCall, _g_Game, _g_Game->table, 52)));
        particles->bitmap = bitmap;
        particles->drawsToBitmap = 1;
        particles->unknown68 = 0;
        particles->unknown72 = 0;
    }
}

CShimmerEffect::~CShimmerEffect() {
    freeBitmap(bitmap, ownsBitmap);
    if (particles) {
        KillAll__15CParticleSystemFv(particles);
        delete particles;
        particles = 0;
    }
}

// 0x80218A28
void CShimmerEffect::Update() {
    if ((state == 1 || state == 2) && particles) {
        ParticleSystem* system = particles;
        float frameTime = _g_Game->frameTime;
        system->lastFrameTime = system->frameTime;
        system->frameTime = frameTime;
        system->step = frameTime * system->speed;
        particles->Update();
    }
}

CSnapshotEffect::CSnapshotEffect(x_bitmap* bitmap_) : Effect(lbl_802A8108), ownsBitmap(0), hasSource(0), screen(0) {
    if (bitmap_) {
        bitmap = bitmap_;
        ownsBitmap = 0;
    } else {
        makeBitmap(bitmap, ownsBitmap);
    }
    opaque = VIRTUAL_CALL(AddMaterialCall, _g_pMaterialManager, _g_pMaterialManager->table, 4), bitmap, 0, 0);
    blended = VIRTUAL_CALL(AddMaterialCall, _g_pMaterialManager, _g_pMaterialManager->table, 4), bitmap, 0, 1);
}

CSnapshotEffect::~CSnapshotEffect() {
    DeleteMaterial(_g_pMaterialManager, opaque);
    freeBitmap(bitmap, ownsBitmap);
}

// 0x80218C4C
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
x_material* CSnapshotEffect::GetOpaque() { return opaque; }

// 0x80218C54
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
x_material* CSnapshotEffect::GetBlended() { return blended; }

// 0x80218C5C - 0x80218C6C
void CSnapshotEffect::Unknown11() {}
void CSnapshotEffect::Unknown12() {}
void CSnapshotEffect::Update() {}
void CSnapshotEffect::Unknown6() {}
void CSnapshotEffect::Unknown8() {}

void CSnapshotEffect::Snap() {
    x_bitmap* target = ENG_GetRenderTarget__Fv();
    ENG_SetRenderTarget__FP8x_bitmap(bitmap);
    fn_80006318(1, 1);
    x_bitmap* from = Source();
    Screen* onto = Onto();
    if (onto && from)
        VIRTUAL_CALL(DrawCall, onto, onto->table, 10), from);
    ENG_SetRenderTarget__FP8x_bitmap(target);
}

// 0x80218D24, 0x80218D28
void CSnapshotEffect::Begin() {}
void CSnapshotEffect::Unknown13() {}
