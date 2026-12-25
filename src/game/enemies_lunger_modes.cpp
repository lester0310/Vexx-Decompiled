// Vexx (GJXP51) - Lunging enemy: update and modes
// Range: 0x801E1D64 - 0x801E25F4 (2192 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x802865A0-0x802865DC, so the constants must stay literals.
#include "game/enemies_ghost_guard.hpp"

extern "C" {
// 0x801E1D64 (1076 bytes)
void Update__8CSnickerFf(Creature* self, float time) {
    const float maximumLean = 0.7853982f;
    if (fn_801CD7E8(self)) {
        if (Mode(self) == 19) {
            ChangeAngles(self).z = Approach(CurrentAngles(self).z, 0.0f, time * 0.61086524f);
        } else if (Mode(self) == 20 || Mode(self) == 5) {
            Vec3 toTarget = Position__Q210CGeneralAi7CTargetCFv(&self->target);
            toTarget -= self->Position();
            float turn;
            {
                Vec3 forward = ForwardInWorld__6CActorCFv(self);
                float heading = Heading(forward);
                turn = x_MinAngleDiff__Fff(heading, Heading(toTarget));
            }
            if (turn > 0.0f)
                turn = -turn;
            ChangeAngles(self).z = Approach(CurrentAngles(self).z, x_ModAngle2__Ff(CurrentAngles(self).z + turn), time * 0.08726646f);
            ChangeAngles(self).z = Clamp(CurrentAngles(self).z, -0.7853982f, maximumLean);
        }
        self->bodyScale = Mode(self) != 5 && Mode(self) != 19 ? 0.0f : 1.0f;
        MoveTowardsTarget__9CCreatureFf(self, time);
        self->V122(time);
        Update__9CCreatureFf(self, time);
    }
}

// 0x801E2198 (164 bytes)
bool BounceAndDamagePlayerOnCollision__8CSnickerCFv(Creature* self) {
    bool result = false;
    if (Mode(self) == 20 || IsDangerous(self))
        result = true;
    return result;
}

// 0x801E223C (720 bytes)
void AdvanceAttackMode__8CSnickerFf(Lunger* self) {
    if (self->countdown.expired || !(Player(self)->flags & 0x40000)) {
        self->V76(19);
    } else if (!self->lunging) {
        SetTargets__10CGeneralAiFP6CActor(self, Player(self));
        if (FlatDistanceSquared(self, Player(self)) < Square(2.0f)) {
            Vec3 forward = ForwardInWorld__6CActorCFv(self);
            Vec3 toPlayer = Player(self)->position;
            forward.y = 0.0f;
            toPlayer.SubtractFlat(self->Position());
            if (AngleBetween(forward, toPlayer) < 0.5235988f) {
                AimBeyondPlayer(self, 2.5f);
                self->lunging = 1;
            }
        }
    } else if (HasReachedMoveTarget__10CGeneralAiCFf(self, lbl_802831A4)) {
        self->lunging = 0;
    }
}

// 0x801E250C (232 bytes)
void fn_801E250C(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
    self->value1308 = self->attackTime.Pick();
    ChangeAngles(self).z = 0.0f;
}
}
