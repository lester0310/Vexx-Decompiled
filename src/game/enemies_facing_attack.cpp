// Vexx (GJXP51) - Enemy that attacks when it faces the player
// Range: 0x801CFDD4 - 0x801CFEC8 (244 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x802845A0-0x802845A8, so the constants must stay literals.
#include "game/enemies_projectile_enemies.hpp"

extern "C" {
// 0x801CFDD4 (244 bytes)
void Update__13CFlemblossom2Ff(FacingEnemy* self, float time) {
    if (fn_801CD7E8(self)) {
        float x = Player(self)->position.x;
        float z = Player(self)->position.z;
        if (distance(x_MinAngleDiff__Fff(fn_800D56A0(self, x, z), self->value184)) < self->maximumAngle) {
            self->V122(time);
            self->attacks = self->V144(1.0f);
        } else {
            self->attacks = 0;
        }
        Update__9CCreatureFf(self, time);
    }
}
}
