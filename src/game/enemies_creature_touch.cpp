// Vexx (GJXP51) - Creatures: contact with the player
// Range: 0x801C8368 - 0x801C88B8 (1360 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x80284020-0x80284044, so the constants must stay literals.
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

// 0x801C84A0 (1048 bytes)
// The player touches the creature: bounce off its head, be hurt, or be pushed away.
void fn_801C84A0(CreatureCore* self, PlayerActor* player) {
    if (player->bounceKind == 2 && !IsKind(self, 64)) {
        self->dying = 1;
        fn_800CB864(self, 1, 1, 0.0f);
        return;
    }
    float feet = player->Position().y - fn_80196D34(player);
    float top = self->Position().y;
    const Shape* shape = ShapeOf(self)->shape;
    if (shape)
        top += shape->height * 0.5f;
    bool collides = CanCollide(self, player);
    if (feet > top && !IsKind(self, 64))
        sym_CCreature_PlayerBounceOffOfHeadEffect(self, player);
    else if (self->V99() && !fn_801C80E4(self, player)) {
        fn_801CE478(self, player);
        self->V115(player);
    } else if (collides) {
        Vec3 way = player->Position();
        way.SubtractFlat(self->Position());
        if (!NormalizeOnly(way))
            way.Set(1.0f, 0.0f, 0.0f);
        const float speed = 6.0f, time = 0.1f;
        if (!self->Setting(1) && !fn_80196720(player))
            fn_8019945C(player, way * speed, 0, time);
    }
}
}
