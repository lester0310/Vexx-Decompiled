// Vexx (GJXP51) - The wall climbing creature
// Range: 0x801E9718 - 0x801EB928 (8720 bytes, 10 functions)
// Built with -mps-float. Owns .rodata 0x80287620-0x8028768C, so the constants must stay literals.
#include "game/dialog_background_slide.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802875B0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802875DC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802875F8[] = "Filename not saved in release builds.";
}

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031ED04).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

extern "C" {
// 0x801E9718 (620 bytes)
int Probe__13CClimberProbeFv(CClimberProbe* self) {
    vector3 offset(0.0f, self->reach, 0.0f);
    self->isAbove = self->actor->level->FindClosestBlockingCollisionFromSphere(self->above, self->actor, 3, self->step, offset, self->radius)
        && ((self->above.Material() && (self->above.Material()->kinds & 4)) || (self->above.m_face && (self->above.m_face->m_flags & 8)));
    offset.Set(0.0f, 0.0f, -self->reach);
    offset = self->actor->ToLocal().Turn(offset);
    self->isBehind = self->actor->level->FindClosestBlockingCollisionFromSphere(self->behind, self->actor, 3, self->step, offset, self->radius)
        && ((self->behind.Material() && (self->behind.Material()->kinds & 1)) || (self->behind.m_face && (self->behind.m_face->m_flags & 4)));
    if (self->isAbove)
        self->pointAbove = self->above.m_contact.m_touchPoint;
    if (self->isBehind)
        self->pointBehind = self->behind.m_contact.m_touchPoint;
    return self->isAbove | self->isBehind;
}

// 0x801E9984 (384 bytes)
int DoProbe__12CShimmyProbeFi(LedgeHands* self, int side) {
    const float reach = 0.3f;
    vector3 point = self->player->Position();
    vector3 way;
    side == 0 ? point.MoveScaled(way, self->player->LeftwardInWorld(), reach)
              : point.MoveScaled(way, self->player->RightwardInWorld(), reach);
    point.y += reach;
    way.SetScaled(self->player->ForwardInWorld(), 0.5f);
    return TestThisPosition__12CShimmyProbeFi7vector37vector3(self, side, point, way);
}

// 0x801E9B04 (872 bytes)
int TestThisPosition__12CShimmyProbeFi7vector37vector3(LedgeHands* self, int side, vector3 start, vector3 step) {
    CCollision hit;
    int result = 0;
    const float radius = 0.1f;
    if (self->player->level->FindClosestBlockingCollisionFromSphere(hit, self->player, 3, start, step, radius) == 1) {
        start = hit.TouchPoint();
        const float height = 0.3f;
        const float inside = -0.02f;
        const float flat = 0.2f;
        vector3 toward(0.0f, 0.0f, 1.0f);
        float angle = hit.FaceNormal().Heading();
        bool isLedge = false;
        toward.RotateY(angle);
        start += toward * inside;
        start.y += height;
        step.Set(0.0f, -0.5f, 0.0f);
        if (self->player->level->FindClosestBlockingCollisionFromSphere(hit, self->player, 3, start, step, radius) && hit.FaceNormal().y > flat) {
            if ((hit.Material() && (hit.Material()->kinds & 2)) || (hit.m_face && (hit.m_face->m_flags & 2)))
                isLedge = true;
        }
        if (isLedge) {
            self->actors[side] = hit.Target();
            self->part = hit.MaterialTypes();
            self->Place(side, angle, hit.TouchPoint());
            result = 1;
        }
    }
    return result;
}

// 0x801E9E6C (824 bytes)
int Validate__12CShimmyProbeFv(LedgeHands* self) {
    int result = 0;
    const float below = -0.4f;
    const float flat = 0.2f;
    CCollision hit;
    vector3 leftPoint = self->WorldPoint(0);
    leftPoint.y += flat;
    vector3 leftStep(0.0f, below, 0.0f);
    if (self->player->level->FindClosestBlockingCollisionFromSphere(hit, self->player, 3, leftPoint, leftStep, 0.1f)
        && ((hit.Material() && (hit.Material()->kinds & 2)) || (hit.m_face && (hit.m_face->m_flags & 2)))
        && hit.FaceNormal().y > flat) {
        vector3 rightPoint = self->WorldPoint(1);
        rightPoint.y += flat;
        vector3 rightStep(0.0f, below, 0.0f);
        if (self->player->level->FindClosestBlockingCollisionFromSphere(hit, self->player, 3, rightPoint, rightStep, 0.1f)
            && ((hit.Material() && (hit.Material()->kinds & 2)) || (hit.m_face && (hit.m_face->m_flags & 2)))
            && hit.FaceNormal().y > flat)
            result = 1;
    }
    return result;
}

// 0x801EA1A4 (3288 bytes)
int Move__12CShimmyProbeFif(LedgeHands* self, int side, float distance) {
    const float turnLimit = 1.3962634f;
    const float shortest = 0.4f;
    vector3 step;
    vector3 point = self->WorldPoint(side);
    float angle = self->WorldAngle(side);
    int result = 0;
    vector3 between = self->WorldPoint(0) - self->WorldPoint(1);
    float oldLength = between.Length();
    step.Set(distance, 0.0f, 0.0f);
    step.RotateY(angle);
    self->SetWorldPoint(side, point + step);
    between = self->WorldPoint(0) - self->WorldPoint(1);
    between.Length();
    int isCloser = 1;
    if (side == 1) {
        if (distance > 0.0f)
            isCloser = 0;
    } else {
        if (distance < 0.0f)
            isCloser = 0;
    }
    vector3 toPlayer = self->player->Position() - self->WorldPoint(side);
    if (toPlayer.Length() < 1.0f) {
        if (Reestablish__12CShimmyProbeFi(self, side)) {
            if (Absolute(x_MinAngleDiff__Fff(angle, self->WorldAngle(side))) < turnLimit || oldLength < shortest || isCloser)
                result = 1;
            else
                Print__7CDebugIFiPCce(&lbl_80309C01, 0, "Ok\n");
        }
    } else {
        vector3 before = self->player->Position() - point;
        if (before.Length() > toPlayer.Length()) {
            if (Reestablish__12CShimmyProbeFi(self, side)) {
                if (Absolute(x_MinAngleDiff__Fff(angle, self->WorldAngle(side))) < turnLimit || oldLength < shortest || isCloser)
                    result = 1;
                else
                    Print__7CDebugIFiPCce(&lbl_80309C01, 0, "Ok\n");
            }
        }
        }
    if (result) {
        vector3 place = point + step;
        vector3 way = place - self->player->Position();
        way = self->player->ToLocal().Turn(way);
        if (side == 0) {
            if (way.x > -0.05f)
                result = 0;
        } else {
            if (way.x < 0.05f)
                result = 0;
        }
    }
    if (!result) {
        self->SetWorldPoint(side, point);
        self->SetWorldAngle(side, angle);
    }
    return result;
}

// 0x801EAE7C (748 bytes)
int EstablishHandPositions__12CShimmyProbeFRC7vector3RC7vector3(LedgeHands* self, const vector3& left, const vector3& right) {
    self->actors[1] = self->actors[0] = self->player;
    vector3 way;
    way.z = right.z - left.z;
    way.x = right.x - left.x;
    way.y = right.y - left.y;
    float angle = way.Heading() - 1.5707964f;
    self->SetWorldAngle(0, angle);
    self->angles[1] = self->angles[0];
    self->SetWorldPoint(0, left);
    self->SetWorldPoint(1, right);
    return Reestablish__12CShimmyProbeFi(self, 0) && Reestablish__12CShimmyProbeFi(self, 1);
}

// 0x801EB168 (1812 bytes)
int Reestablish__12CShimmyProbeFi(LedgeHands* self, int side) {
    int result = 1;
    const float below = -0.1f;
    const float back = -0.15f;
    vector3 start, step;
    start = self->WorldPoint(side);
    step.Set(0.0f, 0.0f, back);
    step.RotateY(self->WorldAngle(side));
    start -= step;
    start.y += below;
            if (!TestThisPosition__12CShimmyProbeFi7vector37vector3(self, side, start, step)) {
        start = self->WorldPoint(side);
        step.Set(0.0f, 0.0f, back);
        step.RotateY(self->WorldAngle(side) + 1.134464f);
        start -= step;
        start.y += below;
        step *= 4.0f;
        if (!TestThisPosition__12CShimmyProbeFi7vector37vector3(self, side, start, step)) {
            start = self->WorldPoint(side);
            step.Set(0.0f, 0.0f, back);
            step.RotateY(self->WorldAngle(side) - 1.134464f);
            start -= step;
            start.y += below;
            step *= 4.0f;
            if (!TestThisPosition__12CShimmyProbeFi7vector37vector3(self, side, start, step))
                result = 0;
        }
    }
    return result;
}

// 0x801EB87C (40 bytes)
void __sinit_ClimberProbe_cpp(int isStart, int priority) {
    if (priority != 65535)
        return;
    if (isStart == 0)
        return;
    staticObject.m_value = 0;
}

// 0x801EB8A4 (88 bytes)
int GrabTest__12CShimmyProbeFv(LedgeHands* self) {
    return DoProbe__12CShimmyProbeFi(self, 0) && DoProbe__12CShimmyProbeFi(self, 1);
}

// 0x801EB8FC (32 bytes)
void _GLOBAL__I_ClimberProbe_cpp() {
    __sinit_ClimberProbe_cpp(1, 65535);
}
}
