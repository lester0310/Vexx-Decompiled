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
        const float reach = 4.0f;           // INFERRED: a named constant, because retail stores it before the -1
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
        if (probe.MoveAlong(side, self->radius * reach)) {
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
        // INFERRED: named constants. Retail stores them before the 0.01 of the first use, and only so the registers and the order agree.
        const float lift = 1.05f;           // in radii: how far the search starts from the wall
        const float reach = 3.0f;           // in radii: how far it looks past an edge
        const float least = 0.05f;          // a shorter part of the step is not worth a move
        const float part = 0.95f;           // stops a little before the obstacle
        vector3 step = wallSide * right + wallUp * up;
        step += normal * 0.01f;
        probe.PutAt(position);
        probe.WarpBy(normal * (self->radius * lift));
        if (probe.MoveBy(step)) {
            CCollision hit;
            if (fn_801E894C(self, hit, probe.position, normal, step)) {
                result = 1;
                sym_CWallClimber_SetCollision(self, hit);
            } else {
                vector3 ahead = step;
                ahead.Normalize();
                if (probe.MoveAlong(ahead, self->radius * reach)) {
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
        } else if (probe.collision.fraction >= least) {
            vector3 place = probe.Position() + step * probe.collision.fraction * part;
            CCollision hit;
            if (fn_801E894C(self, hit, place, normal, step)) {
                result = 1;
                sym_CWallClimber_SetCollision(self, hit);
            }
        }
    }
    return result;
}

}
