// Vexx (GJXP51) - Creatures: contact with the player and with other actors
// Range: 0x801C84A0 - 0x801C9414 (3956 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x8028402C-0x8028406C, so the constants must stay literals.
#include "game/enemies_tiktok.hpp"

extern "C" {
void sym_CCreature_PlayerBounceOffOfHeadEffect(CreatureCore* self, PlayerActor* player);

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
        if (!self->Setting(1) && !fn_80196720(player))
            fn_8019945C(player, way * 6.0f, 0, 0.1f);
    }
}

// 0x801C88B8 (2908 bytes)
// The creature hits another actor.
void fn_801C88B8(CreatureCore* self, CreatureTables* other, Contact* contact, void* response) {
    if (contact->surface && (contact->surface->flags & 8) && contact->surface->damage > 0.0f && !IsKind(self, 64)) {
        self->dying = 1;
        if (!IsDead(self))
            fn_800CB864(self, 1, 1, 0.0f);
        else
            self->V60();
        return;
    }
    if (IsKind(other, 8)) {
        HandleCollision(self, other, contact, response);
        AttackHit hit;
        if (!fn_80167288((char*)other + 1992, hit, other, other->position, self))
            self->V114(other, contact);
        return;
    }
    if (Mode(self) == 10 || Mode(self) == 9) {
        HandleCollision(self, other, contact, response);
        int state = AnimationState(self);
        bool changed = !(state & 1);
        if (changed && (state & 2) && (self->bounceTimer < 0.0f || self->bounceTimer > 0.2f) && ModeTime(self) > 0.2f) {
            const float speed = 5.0f;
            Vec3 way = contact->motion;
            Vec3 along = contact->normal * Dot(way, contact->normal);
            way -= along * 2.0f;
            Normalize(way);
            way *= speed;
            Velocity(self) = way;
            self->bounceTimer = 0.0f;
        }
        return;
    }
    if (MovesOnlyAhead(self) && (IsKind(other, 2) || IsKind(other, 256)) && (contact->part92 >= 0 || contact->part88 >= 0)) {
        HandleCollision(self, other, contact, response);
        if (fn_801C9B84(self)) {
            Vec3 way = self->position;
            way.SubtractFlat(self->point196);
            if (!NormalizeOnly(way)) {
                way = lbl_80309FAC;
                NormalizeFlat(way);
            }
            Vec3 normal = contact->normal;
            NormalizeFlat(normal);
            if (Mode(self) == 7 || Mode(self) == 6 || Dot(normal, way) >= -0.1) {
                if (fn_801C9C04(self, way, 1, 1, contact, 0))
                    fn_801C9D88(self, way, way);
            }
        }
        return;
    }
    if (self->movesOnlyAhead) {
        CreatureTables* creature = AsCreature(other);
        if (creature && CanCollide(self, creature)) {
            SlowAlong(Velocity(other), contact->normal);
            SlowAlong(Velocity(self), contact->normal);
            if (IsAbove(self, creature) && CurrentVelocity(self).SquaredLength() <= Square(3.0f)) {
                Velocity(self).y = 0.0f;
                Vec3 away = self->position;
                away -= creature->position;
                away.y = 0.0f;
                SetLength(away, 2.0f);
                Velocity(self) += away;
                Velocity(self).y = 2.0f;
            }
        }
    }
    HandleCollision(self, other, contact, response);
}
}
