// Vexx (GJXP51) - CShimmerEffect: heat haze, made of particles that are drawn to a bitmap
// Range: 0x802187F4 - 0x80218AA0 (684 bytes, 3 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x8028AD58-0x8028AE04.
#include "game/post_effect_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8028AD58[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028AD84[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028ADA0[] = "Filename not saved in release builds.";
extern const char lbl_8028ADC8[] = "ShimmerEffect";  // s_pClassname points to it
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
extern "C" const char* s_pClassname__14CShimmerEffect;
const char* s_pClassname__14CShimmerEffect __attribute__((aligned(8))) = lbl_8028ADC8;

struct Game {
    char unknown0[140];
    float frameTime;                // 140
    char unknown144[116];
    VirtualEntry* table;            // 260
};
extern Game* _g_Game;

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

struct CParticleContainer {
    int unknown0[2];
    void* effects;                  // 8
    void* particleTable;            // 12
    void* unknown16;                // 16
    void* unknown20;
    void* swooshes;                 // 24
};
#include "game/level.hpp"

extern "C" {
void Initialise__15CParticleSystemFP10CEffectSysP13CSwooshSystemP13CLoadParticleP20CRenderParticleTableP6CLevelfUiUi(
    ParticleSystem*, void* effects, void* swooshes, void* loader, void* table, CLevel*, float, unsigned int, unsigned int);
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

CShimmerEffect::CShimmerEffect(CLevel* level_, x_bitmap* bitmap_) : Effect(s_pClassname__14CShimmerEffect), ownsBitmap(0) {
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
        CParticleContainer* effects = level_->m_particles;
        Initialise__15CParticleSystemFP10CEffectSysP13CSwooshSystemP13CLoadParticleP20CRenderParticleTableP6CLevelfUiUi(
            particles, effects->effects, effects->swooshes, effects->particleTable, effects->unknown16, level_, 60.0f, 25, 64);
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

// A string of the inline functions that wait for a resource, not used in this build
extern const char lbl_8028ADDC[] = "Blocking on an async load for CRC=%x.\n";
