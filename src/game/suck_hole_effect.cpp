// Vexx (GJXP51) - Suck-hole screen effect: construction
// Range: 0x801F47A8 - 0x801F4860 (184 bytes, 4 functions). Owns the method table at 0x802D1790 (80 bytes), which the compiler makes.
#include "game/suck_hole_effect.hpp"

class CSuckHoleFullscreenEffectPS2 : public CSuckHoleFullscreenEffect {
public:
    CSuckHoleFullscreenEffectPS2(float radius, float unused);
    virtual ~CSuckHoleFullscreenEffectPS2();
    virtual void Display();
};

// 0x801F47A8 (72 bytes)
extern "C" CSuckHoleFullscreenEffect* Alloc__25CSuckHoleFullscreenEffectFff(float radius, float unused) {
    return new CSuckHoleFullscreenEffectPS2(radius, unused);
}

// 0x801F47F0 (60 bytes)
CSuckHoleFullscreenEffectPS2::CSuckHoleFullscreenEffectPS2(float radius, float unused) : CSuckHoleFullscreenEffect(radius, unused) {}

// 0x801F482C (48 bytes)
CSuckHoleFullscreenEffectPS2::~CSuckHoleFullscreenEffectPS2() {}

// 0x801F485C (4 bytes)
void CSuckHoleFullscreenEffectPS2::Display() {}
