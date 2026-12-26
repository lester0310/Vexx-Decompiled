// Vexx (GJXP51) - CPostEffects: 0x8007B340 - 0x8007B84C
// INFERRED: the file name, from the class.
#include "game/materials_effects_types.hpp"

struct CPostEffects;

struct CScene {
    char unknown0[496];
    CPostEffects* effects;      // 496
};

struct SceneVector {
    allocator alloc;
    CScene** first;
    CScene** last;
    CScene** capacity;
    int size() const { return last - first; }
    CScene*& operator[](int index) { return first[index]; }
};

struct CGame {
    char unknown0[8];
    SceneVector levels;         // 8
    SceneVector hiddenLevels;   // 24
};
extern CGame* _g_Game;

struct CPostEffects {
    FullscreenVector effects;
    CPostEffects();
    ~CPostEffects();
    void DeleteAllEffects();
};

extern "C" {
CFullscreenEffect** destroy_up_n__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__FPPQ215CPostProcessing17CFullscreenEffectUi(CFullscreenEffect** from, CFullscreenEffect** to, CFullscreenEffect* const& value);
CFullscreenEffect** find_PPQ215CPostProcessing17CFullscreenEffect_PQ215CPostProcessing17CFullscreenEffect___5x_stdFPPQ215CPostProcessing17CFullscreenEffectPPQ215CPostProcessing17CFullscreenEffectRCPQ215CPostProcessing17CFullscreenEffect(CFullscreenEffect** from, CFullscreenEffect** to, CFullscreenEffect* const& value);
int HasEffect__12CPostEffectsCFPQ215CPostProcessing17CFullscreenEffect(CPostEffects* self, CFullscreenEffect* effect);
int RemoveEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(CPostEffects* self, CFullscreenEffect* effect);

// 0x8007B340: adds an effect here and takes it from every other level
void AddEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(CPostEffects* self, CFullscreenEffect* effect) {
    if (effect) {
        CGame* game = _g_Game;
        for (int i = 0; i < game->levels.size(); ++i) {
            CPostEffects* other = game->levels[i]->effects;
            if (other != self)
                RemoveEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(other, effect);
        }
        for (int j = 0; j < game->hiddenLevels.size(); ++j) {
            CPostEffects* other = game->hiddenLevels[j]->effects;
            if (other != self)
                RemoveEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(other, effect);
        }
        if (!HasEffect__12CPostEffectsCFPQ215CPostProcessing17CFullscreenEffect(self, effect))
            self->effects.push_back(effect);
    }
}
}

// 0x8007B45C
CPostEffects::CPostEffects() {}

// 0x8007B490
CPostEffects::~CPostEffects() { DeleteAllEffects(); }

// 0x8007B4DC
void CPostEffects::DeleteAllEffects() {
    while (!effects.empty()) {
        CFullscreenEffect* effect = effects.back();
        effects.pop_back();
        RemoveFullscreenEffect__15CPostProcessingFPQ215CPostProcessing17CFullscreenEffect(_s_pPostProcessing__15CPostProcessing, effect);
        delete effect;
    }
}

extern "C" {
// 0x8007B568: DeleteAllEffectsExcept
void DeleteAllEffectsExcept__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(CPostEffects* self, CFullscreenEffect* kept) {
    CFullscreenEffect** item = self->effects.begin();
    while (item != self->effects.end()) {
        CFullscreenEffect* effect = *item;
        if (effect == kept) {
            ++item;
        } else {
            item = self->effects.erase(item);
            RemoveFullscreenEffect__15CPostProcessingFPQ215CPostProcessing17CFullscreenEffect(_s_pPostProcessing__15CPostProcessing, effect);
            delete effect;
        }
    }
    if (!HasEffect__12CPostEffectsCFPQ215CPostProcessing17CFullscreenEffect(self, kept))
        AddEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(self, kept);
}

// 0x8007B628: whether the effect is in the list
int HasEffect__12CPostEffectsCFPQ215CPostProcessing17CFullscreenEffect(CPostEffects* self, CFullscreenEffect* effect) {
    return destroy_up_n__Q25x_std108vector_PQ215CPostProcessing17CFullscreenEffect_Q25x_std50allocator_PQ215CPostProcessing17CFullscreenEffect__FPPQ215CPostProcessing17CFullscreenEffectUi(self->effects.begin(), self->effects.end(), effect) != self->effects.end();
}

// 0x8007B67C: takes an effect from the list without deleting it
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int RemoveEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(CPostEffects* self, CFullscreenEffect* effect) {
    CFullscreenEffect** item = find_PPQ215CPostProcessing17CFullscreenEffect_PQ215CPostProcessing17CFullscreenEffect___5x_stdFPPQ215CPostProcessing17CFullscreenEffectPPQ215CPostProcessing17CFullscreenEffectRCPQ215CPostProcessing17CFullscreenEffect(self->effects.begin(), self->effects.end(), effect);
    int found = item != self->effects.end();
    if (found)
        self->effects.erase(item);
    return found;
}

// 0x8007B6E4: DeleteEffect
int DeleteEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(CPostEffects* self, CFullscreenEffect* effect) {
    CFullscreenEffect** item = find_PPQ215CPostProcessing17CFullscreenEffect_PQ215CPostProcessing17CFullscreenEffect___5x_stdFPPQ215CPostProcessing17CFullscreenEffectPPQ215CPostProcessing17CFullscreenEffectRCPQ215CPostProcessing17CFullscreenEffect(self->effects.begin(), self->effects.end(), effect);
    int found = item != self->effects.end();
    if (found) {
        self->effects.erase(item);
        RemoveFullscreenEffect__15CPostProcessingFPQ215CPostProcessing17CFullscreenEffect(_s_pPostProcessing__15CPostProcessing, effect);
        delete effect;
        effect = 0;
    }
    return found;
}

// 0x8007B78C: TurnOnAllEffects
void TurnOnAllEffects__12CPostEffectsFv(CPostEffects* self) {
    for (CFullscreenEffect** item = self->effects.begin(); item != self->effects.end(); ++item)
        (*item)->Set(1);
}

// 0x8007B7EC: TurnOffAllEffects
void TurnOffAllEffects__12CPostEffectsFv(CPostEffects* self) {
    for (CFullscreenEffect** item = self->effects.begin(); item != self->effects.end(); ++item)
        (*item)->Set(0);
}
}
