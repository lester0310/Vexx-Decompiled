// Vexx (GJXP51) - particle_container
// Range: 0x80052FE8 - 0x80053C28
#include "game/particles_front_types.hpp"

extern "C" {
// 0x80052FE8 (396 bytes): fn_80052FE8
void fn_80052FE8(SceneParticleResources* self, unsigned int flags) {
    if (self->particleSystem.IsPresent()) {
        fn_800A3280(self->particleSystem.target);
    }

    if (self->shimmer != 0) {
        fn_8007C018(_s_pPostProcessing__15CPostProcessing, self->shimmer);
        char* shimmer = self->shimmer;
        if (shimmer != 0) {
            const SceneIntVirtualCall& entry = (*reinterpret_cast<const SceneIntVirtualCall**>(shimmer + 0x20))[1];
            entry.call(shimmer + entry.adjustment, 3);
        }
        self->shimmer = 0;
    }

    if (self->swooshSystem.IsPresent()) {
        int activeSwooshSystems = --lbl_802A4A74;
        if (activeSwooshSystems == 0) {
            if (lbl_802A4A70 != 0) {
                fn_800A5F94(lbl_802A4A70, 3);
            }
            lbl_802A4A70 = 0;
        }
    }
    if (self->swooshSystem.target != 0) {
        fn_800A9880(self->swooshSystem.target, 3);
    }

    char* renderPoints = self->renderPoints;
    if (renderPoints != 0) {
        fn_80226A3C(renderPoints + 4, 2);
        __builtin_delete(renderPoints);
    }
    if (self->particleTable != 0) {
        fn_800A5584(self->particleTable, 3);
    }
    if (self->particleLoader != 0) {
        fn_8008E0C0(self->particleLoader, 3);
    }
    if (self->effectSystem != 0) {
        fn_80086E88(self->effectSystem, 3);
    }
    char* system = self->particleSystem.target;
    if (system != 0) {
        const SceneIntVirtualCall& entry = (*reinterpret_cast<const SceneIntVirtualCall**>(system + 0x4450))[1];
        entry.call(system + entry.adjustment, 3);
    }
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}

// 0x80053174 (660 bytes): CParticleContainer::EnableParticleSystem
void CParticleContainer::EnableParticleSystem() {
}

extern "C" {
// 0x80053408 (296 bytes): fn_80053408
void fn_80053408(char* self) {
    void*& effectSystem = *reinterpret_cast<void**>(self + 8);
    if (effectSystem != 0) {
        fn_80086E88(effectSystem, 3);
    }
    effectSystem = 0;
    void* effects = CEffectSys_Create(__nw__FUi(0x1B4));
    if (effectSystem != 0) {
        fn_80086E88(effectSystem, 3);
    }
    struct EffectsPrefix {
        char unknown[8];
        void* effects;
    };
    reinterpret_cast<EffectsPrefix*>(self)->effects = effects;

    if (lbl_802A4A70 == 0) {
        lbl_802A4A70 = fn_800A5F54(__nw__FUi(0x18));
        char swooshPath[264];
        GetDataFileName__5CGameCFPCcPc(_g_Game, lbl_8025A77C, swooshPath);
        fn_800A60F4(lbl_802A4A70, swooshPath);
    }
    char*& particleLoader = *reinterpret_cast<char**>(self + 0xC);
    char* previousLoader = particleLoader;
    ++lbl_802A4A74;
    if (previousLoader != 0) {
        fn_8008E0C0(previousLoader, 3);
    }
    particleLoader = 0;
    char* loader = static_cast<char*>(fn_800941D0(__nw__FUi(0xE4)));
    if (particleLoader != 0) {
        fn_8008E0C0(particleLoader, 3);
    }
    particleLoader = loader;
    __as__Q25x_std6stringFPCc(reinterpret_cast<SceneString*>(loader + 8), lbl_8025A798);
    *reinterpret_cast<void**>(particleLoader) = lbl_802A4A70;
    *reinterpret_cast<void**>(particleLoader + 0xE0) = *reinterpret_cast<void**>(self);
}
}

struct ParticleCameraMatrix {
    float elements[16];
};

extern "C" {
extern int lbl_8030A8BC[6];
extern const float lbl_8025A7C4;
extern const float lbl_8025A7C8;
extern const float lbl_8025A7CC;
extern const char lbl_8025A79C[];
extern const char lbl_8025A7B0[];
extern char lbl_80309C09[];
int CLevel_GetCurrentCameraMatrix(ParticleLevelTime*, ParticleCameraMatrix*);
void CParticleSystem_Render(ParticleLoopState*, const ParticleCameraMatrix*, int);
void fn_800A9A88(void*, const ParticleCameraMatrix*);
void CDebugI_PrintToScreen_802269B0(void*, const char*, float, float, ...);
}

// 0x80053530 (264 bytes): CParticleContainer::Render
void CParticleContainer::Render(int stage) {
    if (!loop.IsPresent() || lbl_8030A8BC[0] == 0 || lbl_8030A8BC[3] == 0) {
        return;
    }

    ParticleCameraMatrix camera;
    if (!CLevel_GetCurrentCameraMatrix(level, &camera)) {
        return;
    }

    if (stage == 1) {
        fn_800A9A88(loop.target->swooshSystem, &camera);
    }
    if (loop.target->particleCount != 0) {
        CParticleSystem_Render(loop.target, &camera, stage);

        const float* debugX = &lbl_8025A7C4;
        CDebugI_PrintToScreen_802269B0(lbl_80309C09, lbl_8025A79C, *debugX, lbl_8025A7C8,
                                     loop.target->particleCount);
        CDebugI_PrintToScreen_802269B0(lbl_80309C09, lbl_8025A7B0, *debugX, lbl_8025A7CC,
                                     *reinterpret_cast<const int*>(swooshPoints + 8));
    }
}

extern "C" {
// 0x80053638 (980 bytes): SpawnParticle__18CParticleContainerFPCciRC7matrix4PC18CSpawnParticleVars
void SpawnParticle__18CParticleContainerFPCciRC7matrix4PC18CSpawnParticleVars() {
}
}

extern "C" {
// 0x80053A0C (44 bytes): fn_80053A0C
struct ParticleContainerStorage {
    void* level;
    void* field04;
    void* field08;
    void* field0C;
    void* field10;
    void* field14;
    void* field18;
    void* field1C;
};

ParticleContainerStorage* fn_80053A0C(ParticleContainerStorage* self, void* level) {
    self->level = level;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field14 = 0;
    self->field1C = 0;
    self->field04 = 0;
    self->field18 = 0;
    return self;
}
}

// 0x80053A38 (148 bytes): CParticleContainer::Update
void CParticleContainer::Update() {
    ParticleLoopState* state = loop.target;
    if (loop.IsPresent()) {
        float scale = state->timeScale;
        float deltaTime = level->deltaTime;
        float previousDeltaTime = state->deltaTime;
        state->deltaTime = deltaTime;
        state->previousDeltaTime = previousDeltaTime;
        state->scaledTime = deltaTime * scale;

        char* object = reinterpret_cast<char*>(loop.target);
        SceneVirtualEntry* table = *reinterpret_cast<SceneVirtualEntry**>(object + 0x4450);
        table[2].call(object + table[2].adjustment);
        Advance__13CSwooshSystem(*reinterpret_cast<void**>(reinterpret_cast<char*>(loop.target) + 0x68),
                                level->deltaTime);
    }
}

extern "C" {
// 0x80053ACC (224 bytes): fn_80053ACC
void fn_80053ACC() {
}
}

extern "C" {
// 0x80053BAC (124 bytes): fn_80053BAC
void* fn_80053BAC(char* self) {
    char*& shimmerEffect = *reinterpret_cast<char**>(self + 0x1C);
    if (shimmerEffect == 0) {
        char* effect = static_cast<char*>(Alloc__14CShimmerEffectFP6CLevelP8x_bitmap(
            *reinterpret_cast<void**>(self), 0));
        void* processing = _s_pPostProcessing__15CPostProcessing;
        shimmerEffect = effect;
        AddEffect__15CPostProcessingFPQ215CPostProcessing7CEffect(processing, effect);

        char* current = shimmerEffect;
        const SceneIntVirtualCall& entry = (*reinterpret_cast<const SceneIntVirtualCall**>(current + 0x20))[5];
        entry.call(current + entry.adjustment, 1);
    }
    return shimmerEffect;
}
}
