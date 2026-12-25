// Vexx (GJXP51) - Enemy that turns its head: head and search
// Range: 0x801DD6F4 - 0x801DE38C (3224 bytes, 3 functions)
// Built with -mps-float. Owns .rodata 0x80285C70-0x80285CA4, so the constants must stay literals.
#include "game/enemies_stalkers.hpp"

extern "C" {
// 0x801DD6F4 (2436 bytes)
// Bone callback: turns the head to the target.
const Matrix4* HeadTrackCallBack__6CSharkFPC7matrix4PC7matrix4RC7vector3iPv(const Matrix4* m1, const Matrix4* m2, const Vec3& unused, int bone, void* actor) {
    Looker* self = static_cast<Looker*>(actor);
    if (!sym_CGeneralAi_CTarget_operator(&self->target))
        return m2;

    Matrix4 world = Pose(self)->objectToWorld;
    world = world * *m1;
    world.Translate(Pose(self)->objectToWorld.TransformNoTranslate(Vec3(0.0f, Pose(self)->height, 0.0f)));
    Vec3 position = world.GetTranslation();
    Look& look = self->look;

    Matrix4 parent;
    Pose(self)->skeleton->GetBoneMatrix(bone - 1, parent);
    parent.ClearTranslation();
    parent.InvertSRT();
    world.ClearTranslation();
    world = world * parent;

    Vec3 target = Position__Q210CGeneralAi7CTargetCFv(&self->target);
    target -= position;

    Vec3 forward(0.0f, 0.0f, -1.0f);
    forward = world * forward;

    float pitch = -Pitch(forward);
    float yaw = Heading(forward) + R_180;
    float targetPitch = -Pitch(target);
    float targetYaw = Heading(target) + R_180;

    yaw = Clamp(x_ModAngle2__Ff(targetYaw - yaw), look.lowest.yaw, look.highest.yaw);
    pitch = Clamp(x_ModAngle2__Ff(targetPitch - pitch), look.lowest.pitch, look.highest.pitch);

    const float turnRate = 0.1f;
    look.current.pitch += turnRate * x_MinAngleDiff__Fff(pitch, look.current.pitch);
    look.current.yaw += turnRate * x_MinAngleDiff__Fff(yaw, look.current.yaw);

    Matrix4 local;
    Pose(self)->skeleton->GetBoneMatrix(bone, local);
    local.ClearTranslation();
    self->head = parent;
    self->head = self->head * local;
    self->head.RotateY(-look.current.pitch);
    self->head.PreRotateZ(-look.current.yaw);
    return &self->head;
}

// 0x801DE078 (372 bytes)
void EnterRecoverMode__6CSharkFv(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
    self->StartCountdown(self->recoverTime.Pick());
    self->bodyScale = 1.0f;
    Vec3 ahead = ForwardInWorld__6CActorCFv(self);
    NormalizeFlat(ahead);
    ahead *= 15.0f;
    AimAt(self, ahead);
}

// 0x801DE1EC (416 bytes)
void AdvancePatrolMode__6CSharkFf(Creature* self) {
    if (TargetActor(self->target1312) && !IgnoreThisTarget__9CCreatureCFRC6CActor(self, Player(self)) && Player(self)->InvulnerableTime() < 0.0001f)
        self->V102();
    else if (IsAtHome(self) && IsOutsidePatrolRange__9CCreatureCFRC7vector3(self, Position__Q210CGeneralAi7CTargetCFv(&self->target)))
        self->V76(15);
    else if (self->countdown.expired) {
        self->V76(0);
        self->V101();
    } else if (HasReachedMoveTarget__10CGeneralAiCFf(self, lbl_802831A4))
        self->V147(0);
}
}
