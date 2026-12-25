// Vexx (GJXP51) - Creation of a projectile enemy and its step
// Range: 0x801D0048 - 0x801D0268 (544 bytes, 8 functions)
// Built with -mps-float. Owns .rodata 0x80284608-0x80284610, so the constants must stay literals.
#include "game/enemies_projectile_enemies.hpp"

extern "C" {
// 0x801D0048 (72 bytes)
void fn_801D0048(int type, int name, int file) {
    __ct__13CFlemblossom1FPCcPCcPCc(static_cast<CreatureTable*>(operator new(1400)), type, name, file);
}

// 0x801D0090 (12 bytes)
const char* ModeTable__13CFlemblossom1CFv() {
    return lbl_8028451C;
}

// 0x801D009C (12 bytes)
const char* ModeHierarchy__13CFlemblossom1CFv() {
    return lbl_80284514;
}

// 0x801D00A8 (68 bytes)
CreatureTable* __ct__13CFlemblossom1FPCcPCcPCc(CreatureTable* self, int type, int name, int file) {
    fn_801C3840(self, type, name, file);
    self->table = lbl_802C3580;
    reinterpret_cast<FacingTable*>(self)->fixedSpeeds = 1;
    return self;
}

// 0x801D00EC (48 bytes)
void __dt__13CFlemblossom1Fv(CreatureTable* self) {
    self->table = lbl_802C3580;
    __dt__9CCreatureFv(self);
}

// 0x801D011C (104 bytes)
int ParseProperty__13CFlemblossom1FR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8028453C) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D0184 (76 bytes)
void fn_801D0184(Creature* self, float time) {
    if (fn_801CD7E8(self))
        Update__9CCreatureFf(self, time);
}

// 0x801D01D0 (152 bytes)
void AdvanceAttackMode__13CFlemblossom1Ff(Creature* self, float time) {
    if (Player(self)->InvulnerableTime() < 0.0001f)
        AdvanceAttackMode__9CCreatureFf(self, time);
    else
        self->V76(1);
}
}
