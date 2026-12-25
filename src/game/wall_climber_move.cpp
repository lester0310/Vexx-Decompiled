// Vexx (GJXP51) - Wall climber: tests of a place and movement
// Range: 0x801E87E0 - 0x801E92B8 (2776 bytes, 3 functions)
// Built with -mps-float. Owns .rodata 0x80287528-0x80287564, so the constants must stay literals.
#include "game/countdown_display.hpp"

extern "C" {
// 0x801E87E0 (364 bytes)
int fn_801E87E0(const CWallClimber* self, const CCollision& hit, const vector3* normal, const vector3* direction) {
    vector3 hitNormal = hit.normal;
    int result = 0;
    if (hit.face && self->CanHold(hit) && hit.edge < 0 && hit.corner < 0) {
        if (normal) {
            bool isForward = hitNormal.Dot(*direction) < 0.0f;
float dot = normal->Dot(hitNormal);
            bool isWithin = isForward ? dot >= -self->forwardLimit : dot >= -self->backwardLimit;
            result = isWithin;
        } else {
            result = 1;
        }
    }
    return result;
}

// 0x801E894C (840 bytes)
int fn_801E894C(const CWallClimber* self, CCollision& found, const vector3& position, const vector3& normal, const vector3& direction) {
    CSpaceProbe probe(self->level, self->radius, self->mask, vector3(1.0f, 0.0f, 0.0f), vector3(0.0f, 1.0f, 0.0f), vector3(0.0f, 0.0f, 1.0f));
    probe.position = position;
    int result = 0;
    if (probe.MoveBy(normal * (-self->radius * 2.5f))) {
        vector3 side = direction;
        float length = side.Length();
        if (length > 0.0f) {
            side *= -1.0f / length;
        } else {
            side = normal.Cross(lbl_8031ECF4);
            length = side.Length();
            if (length > 0.0f)
                side *= -1.0f / length;
        }
        if (probe.MoveAlong(side, self->radius * 4.0f)) {
            result = 0;
        } else if (fn_801E87E0(self, probe.collision, &normal, &direction)) {
            result = 1;
            found = probe.collision;
        }
    } else if (fn_801E87E0(self, probe.collision, &normal, &direction)) {
        result = 1;
        found = probe.collision;
    }
    return result;
}

// INFERRED: how far it pushes away from the wall. A named constant, because retail stores it after all others of the function.
extern const float kWallGap;

// 0x801E8C94 (1572 bytes)
int fn_801E8C94(CWallClimber* self, float right, float up, const vector3& upDirection) {
    int result = 0;
    if (right == 0.0f && up == 0.0f) {
        result = 1;
    } else if (self->isActive) {
        vector3 position = self->Position();
        vector3 normal = self->Normal();
        vector3 wallUp = upDirection - normal * upDirection.Dot(normal);
        wallUp.Normalize();
        vector3 wallSide = wallUp.Cross(normal);
        CSpaceProbe probe(self->level, self->radius, self->mask, vector3(1.0f, 0.0f, 0.0f), vector3(0.0f, 1.0f, 0.0f), vector3(0.0f, 0.0f, 1.0f));
        vector3 step = wallSide * right + wallUp * up;
        step += normal * kWallGap;
        probe.PutAt(position);
        probe.WarpBy(normal * (self->radius * 1.05f));
        if (probe.MoveBy(step)) {
            CCollision hit;
            if (fn_801E894C(self, hit, probe.position, normal, step)) {
                result = 1;
                sym_CWallClimber_SetCollision(self, hit);
            } else {
                vector3 ahead = step;
                ahead.Normalize();
                if (probe.MoveAlong(ahead, self->radius * 3.0f)) {
                    if (fn_801E894C(self, hit, probe.position, normal, step)) {
                        result = 1;
                        sym_CWallClimber_SetCollision(self, hit);
                    }
                } else if (fn_801E87E0(self, probe.collision, &normal, &step)) {
                    result = 1;
                    sym_CWallClimber_SetCollision(self, probe.collision);
                }
            }
        } else if (fn_801E87E0(self, probe.collision, &normal, &step)) {
            result = 1;
            sym_CWallClimber_SetCollision(self, probe.collision);
        } else if (probe.collision.fraction >= 0.05f) {
            vector3 place = probe.Position() + step * probe.collision.fraction * 0.95f;
            CCollision hit;
            if (fn_801E894C(self, hit, place, normal, step)) {
                result = 1;
                sym_CWallClimber_SetCollision(self, hit);
            }
        }
    }
    return result;
}

extern const float kWallGap = 0.01f;
}
