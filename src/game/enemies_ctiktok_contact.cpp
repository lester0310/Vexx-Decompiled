// Vexx (GJXP51) - TikTok: contact with the player, ignite mode
// Range: 0x801E11D0 - 0x801E1480 (688 bytes, 9 functions)
// Built with -mps-float. Owns .rodata 0x802863B0-0x802863B8, so the constants must stay literals.
#include "game/enemies_creature_modes.hpp"

struct Player : Creature {
    char pad1400[820];
    int suit;                       // 2220
};

extern "C" {
// 0x801E11D0 (312 bytes)
void HandleBeingHurt__7CTikTokFv(Creature* self, Player* other) {
    if (other->suit == 2) {
        self->dying = 1;
        SetHealth__6CActorFfii(self, 1, 1, 0.0f);
    } else if (self->ModeId() == 5 && ((other->flags ^ 0x2000) & 0x2000) != 0) {
        if (!IgnoreThisTarget__9CCreatureCFRC6CActor(self, other)) {
            BounceThisAndPlayer__9CCreatureFR6CActor(self, other);
            ApplyTouchDamageToPlayer__9CCreatureFR6CActori(self, other, 7);
            self->value1308 = self->attackTime.Pick();
            self->V76(12);
        }
    }
}

// 0x801E1308 (168 bytes)
void HandleAttackFromPlayer__7CTikTokFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(Creature* self) {
    if (Mode(self) == 12)
        self->V107();
    else if (Mode(self) != 5 && Mode(self) != 19)
        self->V76(19);
}

// 0x801E13B0 (40 bytes)
void fn_801E13B0(int initialize, int priority) {
    if (priority != 0xFFFF)
        return;
    if (initialize == 0)
        return;
    lbl_8031ECC0 = 0;
}

// 0x801E13D8 (12 bytes)
char* ModeTable__7CTikTokCFv() {
    return lbl_80286358;
}

// 0x801E13E4 (12 bytes)
char* ModeHierarchy__7CTikTokCFv() {
    return lbl_80286348;
}

// 0x801E13F0 (32 bytes)
void fn_801E13F0(Creature* self) {
    fn_801E166C(self);
}

// 0x801E1410 (32 bytes)
void fn_801E1410(Creature* self) {
    fn_801E168C(self);
}

// 0x801E1430 (32 bytes)
void fn_801E1430(Creature* self) {
    fn_801E16D4(self);
}

// 0x801E1450 (48 bytes)
void __dt__7CTikTokFv(CreatureTable* self) {
    self->table = lbl_802CC160;
    __dt__9CCreatureFv(self);
}
}
