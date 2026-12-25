// Vexx (GJXP51) - Suck-hole screen effect: construction
// Range: 0x801F47A8 - 0x801F4860 (184 bytes, 4 functions)
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

extern "C" {
int Alloc__25CSuckHoleFullscreenEffectFff(float number1, float number2) {
    Result___nw__FUi* value20 = static_cast<Result___nw__FUi*>(operator new(140));
    return __ct__28CSuckHoleFullscreenEffectPS2Fff(reinterpret_cast<Argument0_fn_801F47F0*>(value20), number1, number2);
}

int __ct__28CSuckHoleFullscreenEffectPS2Fff(Argument0_fn_801F47F0* argument0, float number1, float number2) {
    __ct__25CSuckHoleFullscreenEffectFff(argument0, number1);
    argument0->field32 = reinterpret_cast<int>(&__vt__28CSuckHoleFullscreenEffectPS2);
    return reinterpret_cast<int>(argument0);
}

void __dt__28CSuckHoleFullscreenEffectPS2Fv(Argument0_fn_801F482C* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&__vt__28CSuckHoleFullscreenEffectPS2);
    __dt__25CSuckHoleFullscreenEffectFv(argument0, argument1);
}

void Display__28CSuckHoleFullscreenEffectPS2Fv() {
}
}
