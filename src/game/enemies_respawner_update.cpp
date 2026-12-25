// Vexx (GJXP51) - Respawner: brings an actor back out of sight of the camera
// Range: 0x801E4174 - 0x801E4414 (672 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x8028690C-0x80286910, so the constants must stay literals.
#include "game/enemies_ghost_guard.hpp"

extern "C" {
// 0x801E4174 (44 bytes)
void fn_801E4174() {
    fn_801E3794(1, 0xFFFF);
}

// 0x801E41A0 (128 bytes)
void Render__11CAttachmentFv(ActorBase* self) {
    Matrix place;
    GuardedActor* owner = DrivingMachinePart__6CActorCFv(self);
    if (owner) {
        GuardedActor* part = FindMachineConnection__6CActorCFP6CActor(owner, self);
        if (part && part->bone >= 0 && part->hotPoint >= 0) {
            GetHotPoint__6CActorCFiR7matrix4(owner, part->hotPoint, place);
            SetObjectToWorld__6CActorFRC7matrix4(self, place);
        }
    }
    Render__6CActorFv(self);
}

// 0x801E4220 (92 bytes)
CreatureTable* fn_801E4220(int type, int name, int file) {
    CreatureTable* actor = static_cast<CreatureTable*>(operator new(616));
    __ct__6CActorFPCcPCcPCc_800BA2D4(actor, type, name, file);
    actor->table = lbl_802CE2F0;
    return actor;
}

// 0x801E427C (408 bytes)
void fn_801E427C(Respawner* self, float time) {
    Update__6CActorFf(self, time);
    CameraActor* camera = static_cast<CameraActor*>(Camera__6CLevelCFi(self->level, 0));
    if (!self->subject) {
        self->V55();
    } else if (camera) {
        SetPosition__6CActorFRC7vector3(reinterpret_cast<Creature*>(self), self->subject->Position());
        CameraView& view = camera->View();
        if (self->age >= self->delay && !SphereInView__4viewFQ24view6systemRC7vector3f(view, 0, self->Position(), self->subject->radius84 * 2.0f)
            && FlatDistanceSquared(camera, self) >= Square(30.0f)) {
            float fadeIn = self->subject->fadeIn;
            float fadeOut = self->subject->fadeOut;
            SpawnActor__6CLevelFP6CActorP6CActor(self->level, self->subject, 0);
            fn_800D6C58(self->subject, fadeIn);
            fn_800D6D0C(self->subject, fadeOut);
            self->subject = 0;
            self->V55();
        }
    }
}
}
