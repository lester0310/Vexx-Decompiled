// Vexx (GJXP51) - Enemy that carries the player to its drop point
// Range: 0x801D2384 - 0x801D2A14 (1680 bytes, 3 functions)
// Built with -mps-float. Owns .rodata 0x80284998-0x80284A20, so the constants must stay literals.
#include "game/enemies_flymbee.hpp"

extern "C" {
// 0x801D2384 (164 bytes)
void DetectAndTargetPlayer__6CFlinkFv(Creature* self) {
    if (self->ModeId() != 5 && IsAttackable(Player(self))) {
        if (DropPoint(self))
            DetectAndTargetPlayer__9CCreatureFv(self);
        else
            LogWarning__5CGameFPCce(_g_JinxedGame, "No specified drop-point actor for Flink. You should be using the FlinkAndDropPoint actor Group");
    }
}

// 0x801D2428 (372 bytes)
void EnterAttackMode__6CFlinkFv(Carrier* self) {
    EnterAttackMode__9CCreatureFv(self);
    self->offset = Player(self)->position;
    self->offset -= self->Position();
    Vec3 point = DropPoint(self)->position;
    point.y += distance(self->offset.y) + 3.0f;
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target, point);
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target1368, point);
    BeginDangling__13CPlayerObjectFP6CActori(Player(self), self, 1);
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(Player(self), 0x40000);
    self->liftTime = -1.0f;
    self->speed = self->animation->turn;
    self->start = self->position;
}

// 0x801D259C (1144 bytes)
void AdvanceAttackMode__6CFlinkFf(Carrier* self, float time) {
    const float longest = 1.5f;
    self->bodyScale = 1.0f;
    if (self->liftTime >= 0.0f) {
        self->liftTime += time;
        if (self->liftTime > longest) {
            ReleasePlayer__6CFlinkFv(self);
            Player(self)->V54(self, 9, 0, 0);
        } else {
            Vec3 point = self->position;
            point += self->offset;
            Vec3 center = self->position;
            center.y -= 3.0f;
            ConstantBlend__8BlendingFR7vector3RC7vector3ff(point, center, 3.0f, time);
            SetPosition__6CActorFRC7vector3(Player(self), point);
            self->offset = point;
            self->offset -= self->Position();
        }
    } else if (HasReachedMoveTarget__10CGeneralAiCFf(self, lbl_802831A4)) {
        self->liftTime = 0.0f;
        fn_801D3518(&self->target, 0);
        fn_801D3518(&self->target1368, 0);
    } else {
        Vec3 point = self->position;
        point += self->offset;
        Vec3 center = self->position;
        const float radius = 2.75f;
        const Vec3& next = self->point196;
        Vec3 move = next - self->Position();
        center.y -= 3.0f;
        move *= self->V124();
        move *= longest;
        center.x += move.x;
        center.z += move.z;
        ConstantBlend__8BlendingFR7vector3RC7vector3ff(point, center, radius, time);
        SetPosition__6CActorFRC7vector3(Player(self), point);
        self->offset = point;
        self->offset -= self->Position();
        float left = ActorDistanceSquared(self, DropPoint(self));
        float all = SquaredDistance(self->start, DropPoint(self)->Position());
        float part = all > 0.0f ? left / all : 0.0f;
        // Retail has the start of EaseSpeed() in both branches.
        if (part < 0.15f) {
            self->bodyScale = 0.0f;
            EaseSpeed(self);
        } else {
            EaseSpeed(self);
        }
    }
}
}
