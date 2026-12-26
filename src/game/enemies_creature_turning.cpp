// Vexx (GJXP51) - Creatures: choice of the next mode and turning
// Range: 0x801C6828 - 0x801C7020 (2040 bytes, 5 functions)
// Built with -mps-float. Owns .rodata 0x80283F74-0x80283F98, so the constants must stay literals.
#include "game/enemies_tiktok.hpp"

extern "C" {
// 0x801C6828 (276 bytes)
// Does the creature see the player? If not, it can go home.
int DetectPlayer__9CCreatureFv(CreatureCore* self) {
    int seen = 0;
    if (!m_AllCreaturesAreBrainDead__9CCreature) {
        ActorBase* player = FindPlayer(self->level, 0);
        if (player && !IgnoreThisTarget__9CCreatureCFRC6CActor(self, player))
            seen = fn_801C7760(self) > 0.0f;
    }
    if (!seen && self->Setting(8) && self->ModeId() != 15) {
        Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target, self->origin);
        if (!HasReachedMoveTarget__10CGeneralAiCFf(self, 0.5f))
            self->V140();
        else
            fn_801D3518(&self->target, 0);
    }
    return seen;
}

// 0x801C693C (212 bytes)
void DetectAndTargetPlayer__9CCreatureFv(CreatureCore* self) {
    if (!m_AllCreaturesAreBrainDead__9CCreature) {
        if (self->V120())
            self->V121(0);
        else if (PointsToPlayer(self->target1312.actor))
            fn_801D3518(&self->target1312, 0);
    }
}

// 0x801C6A10 (412 bytes)
// A new attack of the player near this creature: it can dodge.
void DetectPlayerAttack__9CCreatureFv(CreatureCore* self) {
    if (self->dodgeChance > 0.0f && self->ModeId() != 6) {
        PlayerActor* player = FindPlayer(self->level, 0);
        if (player && player->attack) {
            int attack = player->attack;
            int number = player->attackNumber;
            float reach = FirstSet(self->dodgeReach, self->reach864, 2.0f);
            float reachSquared = reach * reach;
            if (attack && number != self->lastAttack && (!self->targetKinds || (KindBit(attack) & self->targetKinds))
                && flatDistanceSquared(self->position, player->position) <= reachSquared
                && Absolute(YawTo__6CActorCFRC6CActor(self, player)) <= 1.39626336f) {
                self->lastAttack = number;
                if (x_frand__Fff(0.0f, 1.0f) <= self->dodgeChance) {
                    self->V121((int)player);
                    self->V129();
                }
            }
        }
    }
}

// 0x801C6BAC (512 bytes)
// Turns toward the look point or the target.
int TurnTowardsTarget__9CCreatureFf(CreatureCore* self, float time) {
    if (!m_AllCreaturesAreBrainDead__9CCreature) {
        if (HasTarget(&self->target1368) && self->turnScale > 0.0f) {
            bool direct = true;
            Vec3 point;
            if (self->Setting(64) && self->path[0] != -1 && HasTarget(&self->target) && *(NavData**)((char*)self->level + 260)) {
                direct = false;
                point = self->pathPoint;
            }
            if (direct)
                point = !self->hasLookPoint ? Position__Q210CGeneralAi7CTargetCFv(&self->target1368) : self->lookPoint;
            float angle = YawTo__6CActorCFRC7vector3(self, point);
            float turn = ClampAround(angle, 0.0f, self->V125() * self->speed * time);
            EditAngles(self).y += turn * self->turnScale;
        }
    }
    return 1;
}

// 0x801C6DAC (628 bytes)
// Turns up or down toward the target.
int PitchTowardsTarget__9CCreatureFf(CreatureCore* self, float time) {
    ActorTarget* target = &self->target1368;
    if (!m_AllCreaturesAreBrainDead__9CCreature && FindsTarget(target) && PitchingSpeed__9CCreatureCFv(self) != 0.0f && self->turnScale > 0.0f) {
        Vec3 point = Position__Q210CGeneralAi7CTargetCFv(target);
        if (TargetActor(self->target1368) && IsPlayer(TargetActor(*target))) {
            float above = 0.7f;
            Vec3 top = BasePosition__6CActorCFv(TargetActor(*target));
            point.y = top.y + above;
        }
        float angle = PitchTo__6CActorCFRC7vector3(self, point);
        float scale = self->turnScale;
        float turn = scale * ClampAround(angle, 0.0f, PitchingSpeed__9CCreatureCFv(self) * self->speed * time);
        if (turn != 0.0f) {
            Vec3& angles = EditAngles(self);
            angles.x = Clamp(x_ModAngle2__Ff(CopyAngles(self).x) + turn, -self->lowestPitch, self->highestPitch);
        }
    }
    return 1;
}
}
