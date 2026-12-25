// Vexx (GJXP51) - Yabu guard dog and shared creature mode functions
// Range: 0x801CD790 - 0x801CE084 (2292 bytes, 29 functions)
#include "game/creature.hpp"

class CCreature {
public:
    void UpdateMode(float dt);
};

extern "C" {
void fn_800D3670(Creature*, int);
void fn_802551F8(ActorList*, Creature*);
void fn_802552E4(ActorList*, Creature*);
void fn_801CF4F0(Creature*, int);
extern int lbl_802A7D04;
void UpdateMode__6CActorFf(CCreature*, float);
int fn_800D01BC(Creature*);
int fn_800D5944(Creature*, int);
void HandleBeingRemovedFromLevel__6CActorFv(Creature*);
int fn_800518A4(Level*, const Vec3*);
void HandleEntryIntoWater__9CCreatureFv(Creature*);
extern int lbl_802A7D10;

// 0x801CD790: add or remove this creature from the level's chaser list.
void fn_801CD790(Creature* self, int leaving) {
    fn_800D3670(self, leaving);
    Level* level = self->level;
    if (!leaving)
        fn_802551F8(&level->chasers, self);
    else
        fn_802552E4(&level->chasers, self);
}

bool fn_801CD7E8(Creature* self) { return canReachPlayer(self); }

void fn_801CD88C(Creature* self) { fn_801CF4F0(self, 0); }
}

void CCreature::UpdateMode(float dt) {
    if (!lbl_802A7D04)
        UpdateMode__6CActorFf(this, dt);
}

extern "C" {
int fn_801CD8E0(Creature* self) {
    int handled = fn_800D01BC(self);
    if (!handled) {
        switch (self->ModeId()) {
        case 9:
        case 10:
            handled = fn_800D5944(self, 8);
            break;
        }
    }
    return handled;
}

bool fn_801CD944(Creature* self) { return self->ModeId() == 5; }

void fn_801CD968(Creature* self) {
    HandleBeingRemovedFromLevel__6CActorFv(self);
    fn_802551F8(&self->level->chasers, self);
    fn_802551F8(&self->level->targets, self);
}

void fn_801CD9B4(Creature* self) {
    if (!self->IsDead() && !self->InWater() && !(self->flags & 0x20) && fn_800518A4(self->level, &self->position))
        HandleEntryIntoWater__9CCreatureFv(self);
}

void fn_801CDA44(Creature* self) { self->V76(1); }
void fn_801CDA7C(Creature* self) { self->V76(2); }
void fn_801CDAB4(Creature* self) { self->V76(4); }
void fn_801CDAEC(Creature* self) { self->V76(6); }
void fn_801CDB24(Creature* self) { self->V76(7); }
void fn_801CDB5C(Creature* self) { self->V76(3); }
void fn_801CDB94(Creature* self) { self->V76(5); }
void fn_801CDBCC(Creature* self) { self->V76(8); }
void fn_801CDC04(Creature* self) { self->V76(9); }
void fn_801CDC3C(Creature* self) { self->V76(10); }
void fn_801CDC74(Creature* self) { self->V76(11); }
void fn_801CDCAC(Creature* self) { self->V76(12); }
void fn_801CDCE4(Creature* self) { self->V76(13); }
void fn_801CDD1C(Creature* self) { self->V76(14); }
void fn_801CDD54(Creature* self) { self->V76(15); }
void fn_801CDD8C(Creature* self) { self->V76(16); }

// 0x801CDDC4: choose the next mode; the counter stops endless recursion.
void fn_801CDDC4(Creature* self) {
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
Actor* fn_801D345C(ActorTarget*);
int fn_801C7A98(Creature*, Actor*);

int fn_801CDE5C(Creature* self) {
    if (targetIsSet(&self->target) && fn_801C7A98(self, fn_801D345C(&self->target)))
        self->V147(0);
    return 1;
}

int fn_801CDED4(Creature* self) {
    if (targetIsSet(&self->target) && fn_801C7A98(self, fn_801D345C(&self->target)))
        self->V148(0);
    return 1;
}

bool fn_801CDF4C(Creature* self, TextFileParser* parser) { return parseCreature(self, parser); }

void fn_801CF914(Creature*, Creature*);

void fn_801CE038(Creature* self, Creature* other) {
    if (!other)
        other = Player__6CLevelCFi(self->level, 0);
    if (other)
        fn_801CF914(self, other);
}
}
