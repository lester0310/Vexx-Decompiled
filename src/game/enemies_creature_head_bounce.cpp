// Vexx (GJXP51) - Creatures: the player bounces off the head
// Range: 0x801C8368 - 0x801C84A0 (312 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80284020-0x8028402C, so the constants must stay literals.
#include "game/enemies_tiktok.hpp"

extern "C" {
// 0x801C8368 (312 bytes)
// The player lands on the head of this creature and jumps off it.
void sym_CCreature_PlayerBounceOffOfHeadEffect(CreatureCore* self, PlayerActor* player) {
    if (!fn_80196720(player)) {
        if (ModeOf(player) != 56) {
            int jump = 29;
            bool held = true;
            if (!player->held3376)
                held = false;
            if (held)
                jump = 10;
            player->V76(jump);
            if (!player->physics)
                AddPhysics__6CActorFv(player);
            Vec3& velocity = player->physics->velocity;
            velocity.y *= 0.75f;
            NoHeightTuningOnJump__13CPlayerObject(player);
        }
        if (self->timer1288 < 1.0f)
            self->timer1284 = 0.0f;
        player->V13(6, self, lbl_802A7D14);
        self->V13(6, player, lbl_802A7D14);
    }
}
}
