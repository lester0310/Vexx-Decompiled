// Vexx (GJXP51) - Yabu guard dog and shared creature mode functions
// Range: 0x801CD790 - 0x801CE084 (2292 bytes, 29 functions)
#include "game/creature.hpp"

class CCreature {
public:
    void UpdateMode(float dt);
};

extern "C" {
void HandleChangeInUpdateStatus__6CActorFi(Creature*, int);
void fn_802551F8(ActorList*, Creature*);
void fn_802552E4(ActorList*, Creature*);
void SetAnimationOverlayPlayListNext__9CCreatureFPCQ226CCreatureAnimationOverlays13CPlayListItem(Creature*, int);
extern int lbl_802A7D04;
void UpdateMode__6CActorFf(CCreature*, float);
int PlayAnyModeAnimation__6CActorFv(Creature*);
int PlayAnyModeAnimationFrom__6CActorFi(Creature*, int);
void HandleBeingRemovedFromLevel__6CActorFv(Creature*);
int fn_800518A4(Level*, const Vec3*);
void HandleEntryIntoWater__9CCreatureFv(Creature*);
extern int lbl_802A7D10;

// 0x801CD790: add or remove this creature from the level's chaser list.
void HandleChangeInUpdateStatus__9CCreatureFi(Creature* self, int leaving) {
    HandleChangeInUpdateStatus__6CActorFi(self, leaving);
    Level* level = self->level;
    if (!leaving)
        fn_802551F8(&level->chasers, self);
    else
        fn_802552E4(&level->chasers, self);
}

bool fn_801CD7E8(Creature* self) { return canReachPlayer(self); }

void fn_801CD88C(Creature* self) { SetAnimationOverlayPlayListNext__9CCreatureFPCQ226CCreatureAnimationOverlays13CPlayListItem(self, 0); }
}

void CCreature::UpdateMode(float dt) {
    if (!lbl_802A7D04)
        UpdateMode__6CActorFf(this, dt);
}

extern "C" {
int PlayAnyModeAnimation__9CCreatureFv(Creature* self) {
    int handled = PlayAnyModeAnimation__6CActorFv(self);
    if (!handled) {
        switch (self->ModeId()) {
        case 9:
        case 10:
            handled = PlayAnyModeAnimationFrom__6CActorFi(self, 8);
            break;
        }
    }
    return handled;
}

bool BounceAndDamagePlayerOnCollision__9CCreatureCFv(Creature* self) { return self->ModeId() == 5; }

void fn_801CD968(Creature* self) {
    HandleBeingRemovedFromLevel__6CActorFv(self);
    fn_802551F8(&self->level->chasers, self);
    fn_802551F8(&self->level->targets, self);
}

void DoInfrequentUpdate__9CCreatureFv(Creature* self) {
    if (!self->IsDead() && !self->InWater() && !(self->flags & 0x20) && fn_800518A4(self->level, &self->position))
        HandleEntryIntoWater__9CCreatureFv(self);
}

void DoIdle__9CCreatureFv(Creature* self) { self->V76(1); }
void DoPatrol__9CCreatureFv(Creature* self) { self->V76(2); }
void DoApproach__9CCreatureFv(Creature* self) { self->V76(4); }
void DoEvade__9CCreatureFv(Creature* self) { self->V76(6); }
void DoFlank__9CCreatureFv(Creature* self) { self->V76(7); }
void DoAlert__9CCreatureFv(Creature* self) { self->V76(3); }
void DoAttack__9CCreatureFv(Creature* self) { self->V76(5); }
void DoStunned__9CCreatureFv(Creature* self) { self->V76(8); }
void DoStunFar__9CCreatureFv(Creature* self) { self->V76(9); }
void DoStunHigh__9CCreatureFv(Creature* self) { self->V76(10); }
void DoStunFury__9CCreatureFv(Creature* self) { self->V76(11); }
void DoRecover__9CCreatureFv(Creature* self) { self->V76(12); }
void DoTaunt__9CCreatureFv(Creature* self) { self->V76(13); }
void DoRetreat__9CCreatureFv(Creature* self) { self->V76(14); }
void DoReturn__9CCreatureFv(Creature* self) { self->V76(15); }
void DoDie__9CCreatureFv(Creature* self) { self->V76(16); }

// 0x801CDDC4: choose the next mode; the counter stops endless recursion.
void EnterEvadeOrNextBestMode__9CCreatureFv(Creature* self) {
    if (++lbl_802A7D10 > 5)
        self->V126();
    else if (self->surrendered)
        self->V129();
    else
        self->V106();
    --lbl_802A7D10;
}

struct Actor;
int targetIsSet(ActorTarget*);
Actor* Position__Q210CGeneralAi7CTargetCFv(ActorTarget*);
int IsOutsidePatrolRange__9CCreatureCFRC7vector3(Creature*, Actor*);

int CheckPatrolTarget__9CCreatureFR6CActor(Creature* self) {
    if (targetIsSet(&self->target) && IsOutsidePatrolRange__9CCreatureCFRC7vector3(self, Position__Q210CGeneralAi7CTargetCFv(&self->target)))
        self->V147(0);
    return 1;
}

int CheckRetreatTarget__9CCreatureFR6CActor(Creature* self) {
    if (targetIsSet(&self->target) && IsOutsidePatrolRange__9CCreatureCFRC7vector3(self, Position__Q210CGeneralAi7CTargetCFv(&self->target)))
        self->V148(0);
    return 1;
}

bool ParseProperty__9CCreatureFR15CTextFileParser(Creature* self, TextFileParser* parser) { return parseCreature(self, parser); }

void SetTargets__10CGeneralAiFP6CActor(Creature*, Creature*);

void TargetPlayer__9CCreatureFP6CActor(Creature* self, Creature* other) {
    if (!other)
        other = Player__6CLevelCFi(self->level, 0);
    if (other)
        SetTargets__10CGeneralAiFP6CActor(self, other);
}
}
