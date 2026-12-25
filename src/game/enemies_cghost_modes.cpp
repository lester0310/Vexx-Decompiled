// Vexx (GJXP51) - Ghost: damage and modes; creation of the lunging enemies
// Range: 0x801E25F4 - 0x801E31EC (3064 bytes, 45 functions)
// Built with -mps-float. Owns .rodata 0x80286604-0x80286638, so the constants must stay literals.
#include "game/enemies_ghost_guard.hpp"

extern "C" {
void fn_801C88B8(Creature*, DamageInfo*, int, int);
// 0x801E25F4 (40 bytes)
void fn_801E25F4(int initialize, unsigned short priority) {
    if (priority == 0xFFFF && initialize != 0)
        lbl_8031ECC8 = 0;
}

// 0x801E261C (12 bytes)
const char* fn_801E261C() {
    return lbl_802864A8;
}

// 0x801E2628 (12 bytes)
const char* fn_801E2628() {
    return lbl_80286494;
}

// 0x801E2634 (52 bytes)
void fn_801E2634(Creature* self) {
    self->V212();
}

// 0x801E2668 (52 bytes)
void fn_801E2668(Creature* self) {
    self->V213();
}

// 0x801E269C (52 bytes)
void fn_801E269C(Creature* self) {
    self->V214();
}

// 0x801E26D0 (72 bytes)
void fn_801E26D0(Creature* self) {
    fn_801C3A0C(self);
    self->byte944 = 1;
    self->fixedSpeeds = 1;
    fn_800D6AB4(self, 0.0f);
}

// 0x801E2718 (96 bytes)
void fn_801E2718(Creature* self, float time) {
    fn_801C7148(self, time);
    self->V122(time);
    fn_801C4A18(self, time);
}

// 0x801E2778 (164 bytes)
void fn_801E2778(Ghost* self, DamageInfo* damage, int argument2, int argument3) {
    bool stuns = true;
    if (!(damage->kinds & 2))
        stuns = false;
    if (stuns && self->ModeId() != 19) {
        self->stunned = 1;
        self->V76(19);
    }
    fn_801C88B8(self, damage, argument2, argument3);
}

// 0x801E281C (160 bytes)
void fn_801E281C(Creature* self, Attacker* player) {
    if (player->bounceKind == 2) {
        self->dying = 1;
        SetHealth__6CActorFfii(self, 1, 1, 0.0f);
    } else if (self->V99()) {
        fn_801CE478(self, player);
        self->V76(19);
    }
}

// 0x801E28BC (124 bytes)
bool fn_801E28BC(Creature* self) {
    return IsDangerous(self);
}

// 0x801E2938 (116 bytes)
void fn_801E2938(Creature* self, int kind, int value, float* damage) {
    if (!self->V99())
        *damage = 0.0f;
    fn_801CE574(self, kind, value, damage);
}

// 0x801E29AC (4 bytes)
void fn_801E29AC() {
}

// 0x801E29B0 (4 bytes)
void fn_801E29B0() {
}

// 0x801E29B4 (4 bytes)
void fn_801E29B4() {
}

// 0x801E29B8 (28 bytes)
void fn_801E29B8(Creature* self) {
    self->settings548 &= ~8;
    self->collisionMask |= 10;
}

// 0x801E29D4 (32 bytes)
void fn_801E29D4(Creature* self) {
    self->collisionMask &= ~8;
    self->collisionMask &= ~2;
    self->settings548 |= 8;
}

// 0x801E29F4 (68 bytes)
void fn_801E29F4(Creature* self) {
    self->V13(6, self, lbl_802A7E1C);
}

// 0x801E2A38 (176 bytes)
void fn_801E2A38(Creature* self) {
    const float visible = 0.15f;
    fn_801D3518(&self->target1368, Player(self));
    fn_801D3518(&self->target, 0);
    if (fn_800D6A94(self) > visible && (self->settings548 & 8))
        self->V116();
    if (self->animationDone)
        self->V132();
}

// 0x801E2AE8 (4 bytes)
void fn_801E2AE8() {
}

// 0x801E2AEC (144 bytes)
void fn_801E2AEC(Creature* self) {
    if (fn_800D6A94(self) < 0.4f) {
        self->V117(0.0f);
        if (fn_800D6A94(self) < 0.001f)
            self->V76(2);
    }
}

// 0x801E2B7C (148 bytes)
void fn_801E2B7C(Creature* self) {
    fn_801CF960(self);
    self->value1308 = self->attackTime.Pick();
}

// 0x801E2C10 (120 bytes)
void fn_801E2C10(Creature* self) {
    self->V13(6, self, lbl_802A7E18);
    self->V117(0.0f);
    fn_801CF960(self);
}

// 0x801E2C88 (68 bytes)
void fn_801E2C88(Creature* self) {
    if (self->animationDone)
        self->V55();
}

// 0x801E2CCC (12 bytes)
const char* fn_801E2CCC() {
    return lbl_80286508;
}

// 0x801E2CD8 (12 bytes)
const char* fn_801E2CD8() {
    return lbl_80286500;
}

// 0x801E2CE4 (48 bytes)
void fn_801E2CE4(CreatureTable* self) {
    self->table = lbl_802CD588;
    fn_801C3900(self);
}

// 0x801E2D14 (100 bytes)
LungerTable* fn_801E2D14(int type, int name, int file) {
    LungerTable* enemy = static_cast<LungerTable*>(operator new(1408));
    fn_801C3840(reinterpret_cast<CreatureTable*>(enemy), type, name, file);
    enemy->word1400 = 0;
    enemy->table = lbl_802CCEC8;
    return enemy;
}

// 0x801E2D78 (104 bytes)
int fn_801E2D78(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80286528) != 0)
        parsed = 1;
    else if (fn_801CDF4C(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801E2DE0 (116 bytes)
void fn_801E2DE0(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        fn_801C7148(self, time);
        self->V122(time);
        fn_801C4A18(self, time);
    }
}

// 0x801E2E54 (56 bytes)
void fn_801E2E54(Creature* self) {
    self->V76(5);
}

// 0x801E2E8C (104 bytes)
void fn_801E2E8C(Creature* self) {
    if (self->animationDone || !(Player(self)->flags & 0x40000))
        self->V76(19);
}

// 0x801E2EF4 (12 bytes)
const char* fn_801E2EF4() {
    return lbl_80286550;
}

// 0x801E2F00 (12 bytes)
const char* fn_801E2F00() {
    return lbl_8028653C;
}

// 0x801E2F0C (32 bytes)
void fn_801E2F0C(Creature* self) {
    fn_801E30A4(self);
}

// 0x801E2F2C (32 bytes)
void fn_801E2F2C(Creature* self) {
    fn_801E30E4(self);
}

// 0x801E2F4C (32 bytes)
void fn_801E2F4C(Creature* self) {
    fn_801E312C(self);
}

// 0x801E2F6C (48 bytes)
void fn_801E2F6C(CreatureTable* self) {
    self->table = lbl_802CD588;
    fn_801C3900(self);
}

// 0x801E2F9C (104 bytes)
LungerTable* fn_801E2F9C(int type, int name, int file) {
    LungerTable* enemy = static_cast<LungerTable*>(operator new(1416));
    fn_801C3840(reinterpret_cast<CreatureTable*>(enemy), type, name, file);
    enemy->word1400 = 0;
    enemy->lunging = 0;
    enemy->table = lbl_802CC808;
    return enemy;
}

// 0x801E3004 (104 bytes)
int fn_801E3004(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80286590) != 0)
        parsed = 1;
    else if (fn_801CDF4C(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801E306C (56 bytes)
void fn_801E306C(Creature* self) {
    self->V76(20);
}

// 0x801E30A4 (64 bytes)
void fn_801E30A4(Creature* self) {
    fn_801CF914(self, Player(self));
}

// 0x801E30E4 (72 bytes)
void fn_801E30E4(Creature* self) {
    if (self->animationDone)
        self->V76(5);
}

// 0x801E312C (4 bytes)
void fn_801E312C(Creature*) {
}

// 0x801E3130 (188 bytes)
void fn_801E3130(Lunger* self) {
    self->StartCountdown(self->range728.Pick());
    self->lunging = 0;
}
}
