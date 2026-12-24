// Vexx (GJXP51) - Creatures: contact with other actors
// Range: 0x801C88B8 - 0x801C9414 (2908 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80284044-0x8028406C, so the constants must stay literals.
// The code matches. The unit is open because its double needs 8-byte alignment: the original file ran from 0x801C8368 to the end of
// enemies_cghost (.rodata from 0x80284020), so the three parts must be joined when enemies_cghost is finished.
#include "game/enemies_tiktok.hpp"

extern "C" {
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
        if (!fn_80167288(&static_cast<PlayerActor*>(other)->attackRecord, hit, other, other->position, self))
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
            const Vec3& normal = contact->normal;
            Vec3 along = normal * Dot(way, normal);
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
            const float kept = 0.3f;
            SlowAlong(Velocity(other), contact->normal, kept);
            SlowAlong(Velocity(self), contact->normal, kept);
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
