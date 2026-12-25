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
void HandleCollisionWithPlayer__7CTikTokFR6CActorRC10CCollision(Creature* self, Player* other) {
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
void HandleBeingHurt__7CTikTokFv(Creature* self) {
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
    return m_ModeTable__7CTikTok;
}

// 0x801E13E4 (12 bytes)
char* ModeHierarchy__7CTikTokCFv() {
    return m_ModeHierarchy__7CTikTok;
}

// 0x801E13F0 (32 bytes)
void EnterIgnite__7CTikTokFR6CActor(Creature* self) {
    EnterIgniteMode__7CTikTokFv(self);
}

// 0x801E1410 (32 bytes)
void AdvanceIgnite__7CTikTokFR6CActorf(Creature* self) {
    AdvanceIgniteMode__7CTikTokFf(self);
}

// 0x801E1430 (32 bytes)
void ExitIgnite__7CTikTokFR6CActor(Creature* self) {
    ExitIgniteMode__7CTikTokFv(self);
}

// 0x801E1450 (48 bytes)
void __dt__7CTikTokFv(CreatureTable* self) {
    self->table = __vt__7CTikTok;
    __dt__9CCreatureFv(self);
}
}
