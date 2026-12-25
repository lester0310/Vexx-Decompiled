// Vexx (GJXP51) - AI target and head of the GooBeast
// Range: 0x801D34C0 - 0x801D3F34 (2676 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x80284BC4-0x80284BDC, so the constants must stay literals.
#include "game/enemies_goobeast.hpp"

extern "C" {
// 0x801D34C0 (88 bytes)
// The actor or the point that the target stands for, or 0.
int sym_CGeneralAi_CTarget_operator(const ActorTarget* target) {
    int found;
    if (target->kind != 0) {
        if (target->kind == 1) {
            found = reinterpret_cast<int>(__cl__Ct8safe_ptr1Z6CActor(&target->actor));
        } else {
            found = 0;
            if (target->kind == 2)
                found = reinterpret_cast<int>(&target->point);
        }
    } else {
        found = 0;
    }
    return found;
}

// 0x801D3518 (56 bytes)
void fn_801D3518(ActorTarget* target, Creature* actor) {
    int kind = 1;
    if (!actor)
        kind = 0;
    target->kind = kind;
    link__t8safe_ptr1Z6CActorP6CActor(&target->actor, actor);
}

// 0x801D3550 (92 bytes)
void Set__Q210CGeneralAi7CTargetFRC7vector3(ActorTarget* target, const Vec3& point) {
    target->kind = 2;
    link__t8safe_ptr1Z6CActorP6CActor(&target->actor, 0);
    target->point = point;
}

// 0x801D35AC (2440 bytes)
// Bone callback: turns the head to the player.
const Matrix4* HeadTrackCallBack__13CBaseGooBeastFPC7matrix4PC7matrix4RC7vector3iPv(const Matrix4* m1, const Matrix4* m2, const Vec3& unused, int bone, void* actor) {
    GooBeast* self = static_cast<GooBeast*>(actor);
    if (!Player(self))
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

    Vec3 target = Player(self)->Position();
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
    self->head.PreRotateX(-look.current.yaw);
    return &self->head;
}
}
