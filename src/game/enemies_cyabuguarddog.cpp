// Vexx (GJXP51) - Yabu guard dog and shared creature mode functions
// Range: 0x801CD790 - 0x801CE084 (2292 bytes, 29 functions)
#include "game/creature.hpp"

class CCreature {
public:
    void UpdateMode(float dt);
};

inline float distance(float value) { return value < 0.0f ? -value : value; }

extern "C" {
void fn_800D3670(Creature*, int);
void fn_802551F8(ActorList*, Creature*);
void fn_802552E4(ActorList*, Creature*);
void fn_801CF4F0(Creature*, int);
extern int lbl_802A7D04;
void fn_800C01BC(CCreature*, float);
int fn_800D01BC(Creature*);
int fn_800D5944(Creature*, int);
void fn_800D5428(Creature*);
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

// 0x801CD7E8: is the player at a height this creature can reach?
bool fn_801CD7E8(Creature* self) {
    if (!Player__6CLevelCFi(self->level, 0))
        return false;
    if (!self->IsFlying()) {
        const float reach = 20.0f;
        if (distance(Player__6CLevelCFi(self->level, 0)->position.y - self->position.y) > reach)
            return false;
    }
    return true;
}

void fn_801CD88C(Creature* self) { fn_801CF4F0(self, 0); }
}

void CCreature::UpdateMode(float dt) {
    if (!lbl_802A7D04)
        fn_800C01BC(this, dt);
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
    fn_800D5428(self);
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

struct TextFileParser;
struct Property;
extern const Property lbl_80283B54, lbl_802831B8, lbl_80283218, lbl_80283354;
int GetProperty__15CTextFileParserFPvPC9CProperty(TextFileParser*, void*, const Property*);
int fn_800C9194(Creature*, TextFileParser*);

inline bool parse(TextFileParser* parser, void* value, const Property* property) {
    bool parsed = false;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, value, property))
        parsed = true;
    return parsed;
}

bool fn_801CDF4C(Creature* self, TextFileParser* parser) {
    return GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80283B54)
        || parse(parser, &self->word620[5], &lbl_802831B8)
        || parse(parser, &self->word620[7], &lbl_80283218)
        || parse(parser, &self->word620[15], &lbl_80283354)
        || fn_800C9194(self, parser);
}

void fn_801CF914(Creature*, Creature*);

void fn_801CE038(Creature* self, Creature* other) {
    if (!other)
        other = Player__6CLevelCFi(self->level, 0);
    if (other)
        fn_801CF914(self, other);
}
}
