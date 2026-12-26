// Vexx (GJXP51) - Wall climber: the hold of the player on a wall (class CWallClimber)
// Range: 0x801E86D4 - 0x801E9718 (4164 bytes, 11 functions)
// Built with -mps-float. Owns .rodata 0x80287528-0x802875B0, so the constants must stay literals. The unit was three files
// (wall_climber_move, _vectors and _attach): the double at 0x802875A0 needs the 8-byte alignment of the start of the first one.
#include "game/dialog_background_slide.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802874B8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802874E4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80287500[] = "Filename not saved in release builds.";
}

extern "C" {
// The memory of the constant (0, 1, 0), which the header declares as a vector3. It has no constructor here, because the initializer below is written out.
struct VectorMemory {
    float x, y, z;
};
VectorMemory upVectorMemory __asm__("m_YAxis__12CWallClimber");

// 0x801E86D4 (268 bytes)
void sym_CWallClimber_SetCollision(CWallClimber* self, const CCollision& hit) {
    self->actor.Link(hit.m_target);
    if (self->actor.IsSet()) {
        self->position = self->actor->LocalPosition(hit.m_contact.m_touchPoint);
        self->normal = self->actor->UnscaledLocalDirection(hit.m_contact.m_normal);
        self->faceNormal = self->actor->UnscaledLocalDirection(hit.FaceNormal());
    }
}

// 0x801E87E0 (364 bytes)
int CanGrab__12CWallClimberCFRC10CCollisionPC7vector3PC7vector3(const CWallClimber* self, const CCollision& hit, const vector3* normal, const vector3* direction) {
    vector3 hitNormal = hit.m_contact.m_normal;
    int result = 0;
    if (hit.m_face && self->CanHold(hit) && hit.m_targetVertex < 0 && hit.m_targetEdge < 0) {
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
int CanGrabNearby__12CWallClimberCFR10CCollisionRC7vector3RC7vector3RC7vector3(const CWallClimber* self, CCollision& found, const vector3& position, const vector3& normal, const vector3& direction) {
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
            side = normal.Cross(m_YAxis__12CWallClimber);
            length = side.Length();
            if (length > 0.0f)
                side *= -1.0f / length;
        }
        if (probe.MoveAlong(side, self->radius * reach)) {
            result = 0;
        } else if (CanGrab__12CWallClimberCFRC10CCollisionPC7vector3PC7vector3(self, probe.collision, &normal, &direction)) {
            result = 1;
            found = probe.collision;
        }
    } else if (CanGrab__12CWallClimberCFRC10CCollisionPC7vector3PC7vector3(self, probe.collision, &normal, &direction)) {
        result = 1;
        found = probe.collision;
    }
    return result;
}

// 0x801E8C94 (1572 bytes)
int Move__12CWallClimberFffRC7vector3(CWallClimber* self, float right, float up, const vector3& upDirection) {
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
            if (CanGrabNearby__12CWallClimberCFR10CCollisionRC7vector3RC7vector3RC7vector3(self, hit, probe.position, normal, step)) {
                result = 1;
                sym_CWallClimber_SetCollision(self, hit);
            } else {
                vector3 ahead = step;
                ahead.Normalize();
                if (probe.MoveAlong(ahead, self->radius * reach)) {
                    if (CanGrabNearby__12CWallClimberCFR10CCollisionRC7vector3RC7vector3RC7vector3(self, hit, probe.position, normal, step)) {
                        result = 1;
                        sym_CWallClimber_SetCollision(self, hit);
                    }
                } else if (CanGrab__12CWallClimberCFRC10CCollisionPC7vector3PC7vector3(self, probe.collision, &normal, &step)) {
                    result = 1;
                    sym_CWallClimber_SetCollision(self, probe.collision);
                }
            }
        } else if (CanGrab__12CWallClimberCFRC10CCollisionPC7vector3PC7vector3(self, probe.collision, &normal, &step)) {
            result = 1;
            sym_CWallClimber_SetCollision(self, probe.collision);
        } else if (probe.collision.m_contact.m_fraction >= least) {
            vector3 place = probe.Position() + step * probe.collision.m_contact.m_fraction * part;
            CCollision hit;
            if (CanGrabNearby__12CWallClimberCFR10CCollisionRC7vector3RC7vector3RC7vector3(self, hit, place, normal, step)) {
                result = 1;
                sym_CWallClimber_SetCollision(self, hit);
            }
        }
    }
    return result;
}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_80287564[] = "Blocking on an async load for CRC=%x.\n";

// 0x801E92B8 (64 bytes)
void __sinit_WallClimber_cpp(int isStart, int priority) {
    if (priority != 65535)
        return;
    if (isStart == 0)
        return;
    m_YAxis__12CWallClimber.x = 0.0f;
    m_YAxis__12CWallClimber.y = 1.0f;
    m_YAxis__12CWallClimber.z = 0.0f;
}

// 0x801E92F8 (148 bytes)
vector3 sym_CWallClimber_Normal(const CWallClimber* self) {
    vector3 v = self->normal;
    if (self->actor.IsSet())
        self->actor->GetUnscaledWorldDirection(v);
    return v;
}

// 0x801E938C (148 bytes)
vector3 sym_CWallClimber_FaceNormal(const CWallClimber* self) {
    vector3 v = self->faceNormal;
    if (self->actor.IsSet())
        self->actor->GetUnscaledWorldDirection(v);
    return v;
}

// 0x801E9420 (148 bytes)
vector3 sym_CWallClimber_Position(const CWallClimber* self) {
    vector3 v = self->position;
    if (self->actor.IsSet())
        self->actor->GetWorldPosition(v);
    return v;
}

// 0x801E94B4 (472 bytes)
CWallClimber* __ct__12CWallClimberFPC6CLevelfiUiUcffff(CWallClimber* self, const CLevel* level, float radius, float a, float b, float forward, float backward, int mask, int materialKinds, int faceKinds) {
    self->level = level;
    __t8safe_ptr1Z6CActor(&self->actor);
    self->radius = radius;
    self->isActive = 0;
    self->mask = mask;
    self->materialKinds = materialKinds;
    self->faceKinds = faceKinds;
    self->value24 = Loosen(a);
    self->value28 = Loosen(b);
    self->forwardLimit = Loosen(forward);
    self->backwardLimit = Loosen(backward);
    return self;
}

// 0x801E968C (96 bytes)
int Start__12CWallClimberFRC10CCollision(CWallClimber* self, const CCollision& hit) {
    self->isActive = 0;
    if (CanGrab__12CWallClimberCFRC10CCollisionPC7vector3PC7vector3(self, hit, 0, 0) != 0) {
        self->isActive = 1;
        sym_CWallClimber_SetCollision(self, hit);
    }
    return self->isActive;
}

// 0x801E96EC (44 bytes)
void _GLOBAL__I_WallClimber_cpp() {
    __sinit_WallClimber_cpp(1, 65535);
}
}
