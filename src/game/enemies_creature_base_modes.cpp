// Vexx (GJXP51) - Creatures: the modes that all creatures have
// Range: 0x801CA6A8 - 0x801CC49C (7668 bytes, 20 functions)
// Built with -mps-float. Owns .rodata 0x802840BC-0x802841A8, so the constants must stay literals.
#include "game/enemies_contact.hpp"

extern "C" {
// 0x801CA6A8 (232 bytes)
void HandleTooCloseToGround__9CCreatureFR6CActorRC10CCollision(Creature* self) {
    if (self->ModeId() != 10 && Velocity(self).y <= 0.0f) {
        float speed = maxFloat(self->animation ? self->animation->value20 : 0.0f, 1.0f);
        self->velocity1168.Set(0.0f, speed, 0.0f);
        self->velocity1180.Set(0.0f, speed * _g_JinxedGame->value132, 0.0f);
    }
}

// 0x801CA790 (216 bytes)
void EnterAlertMode__9CCreatureFv(Creature* self) {
    self->StartCountdown(self->searchTime.Pick());
    self->bodyScale = 1.0f;
    fn_801D3518(&self->target, 0);
    self->word824 = 0;
    self->word828 = 0;
}

// 0x801CA868 (228 bytes)
void EnterPatrolMode__9CCreatureFv(Creature* self) {
    self->StartCountdown(self->range688.Pick());
    ResetTargets__10CGeneralAiFv(self);
    self->V147(0);
    self->word824 = 0;
    self->word828 = 0;
}

// 0x801CA94C (344 bytes)
void AdvancePatrolMode__9CCreatureFf(Creature* self) {
    if (Prey(self) && !IgnoreThisTarget__9CCreatureCFRC6CActor(self, Player(self))) {
        self->V102();
    } else if (IsNearHome(self) && IsOutsidePatrolRange__9CCreatureCFRC7vector3(self, Position__Q210CGeneralAi7CTargetCFv(&self->target))) {
        self->V111();
    } else if (self->countdown.expired) {
        self->V76(0);
        self->V100();
    } else if (HasReachedMoveTarget__10CGeneralAiCFf(self, 0.5f)) {
        self->V147(0);
    }
}

// 0x801CAAA4 (348 bytes)
void EnterApproachMode__9CCreatureFv(Creature* self) {
    self->StartCountdown(self->range704.Pick());
    CopyTarget(self->target, self->target1312);
    SetModeTaskList__6CActorFPCPFR6CActor_i(self, ApproachTasks__22_unnamed_Creature_cpp_);
    self->bodyScale = 1.0f;
    void* effect = self->V153();
    if (effect)
        PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(self, effect, 1.0f, 0);
    self->pushScale = 0.0f;
    RampUpMovementMultiplier__9CCreatureFf(self, self->value812);
}

// 0x801CAC00 (668 bytes)
// The player hits it: it flies away from the player.
void EnterEvadeMode__9CCreatureFv(Creature* self) {
    Creature* player = Player(self);
    self->StartCountdown(self->range712.Pick());
    SetTargets__10CGeneralAiFP6CActor(self, player);
    CopyTarget(self->target, self->target1312);
    SetModeTaskList__6CActorFPCPFR6CActor_i(self, lbl_80284400);
    self->bodyScale = 1.0f;
    void* effect = self->V151();
    if (effect)
        PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(self, effect, 1.0f, 1);
    if (player) {
        Vec3 away = self->Position() - player->Position();
        away.y *= 0.1f;
        SetLength(away, 2.0f);
        self->velocity1168 += away;
        Vec3& push = self->push;
        push += away * 0.2f;
    }
}

// 0x801CAE9C (760 bytes)
// Follows the prey, but keeps some distance.
void AdvanceEvadeMode__9CCreatureFf(Creature* self) {
    Creature* prey = Prey(self);
    self->bodyScale = 1.0f;
    if (!prey || IgnoreThisTarget__9CCreatureCFRC6CActor(self, prey)) {
        self->V111();
    } else if (self->countdown.expired) {
        self->V106();
    } else if (prey->InvulnerableTime() > 0.0f && self->state4096) {
        self->V109();
    } else {
        self->bodyScale = 1.0f;
        float near = self->value872;
        float far = near * 1.5f;
        float square = ActorDistanceSquared(self, prey);
        if (square < Square(near)) {
            Vec3 away = self->Position() - prey->Position();
            Vec3 direction = Normalized(away);
            if (Dot(Velocity(self), away) < 1.0f) {
                if (!self->physics)
                    AddPhysics__6CActorFv(self);
                self->physics->velocity += away * (1.0f - Dot(self->physics->velocity, away));
            }
            fn_801D3518(&self->target, 0);
        } else if (square > Square(far)) {
            fn_801D3518(&self->target, prey);
        }
    }
}

// 0x801CB194 (252 bytes)
void EnterFlankMode__9CCreatureFv(Creature* self) {
    self->StartCountdown(self->range720.Pick());
    self->bodyScale = 1.0f;
    void* effect = self->V152();
    if (effect)
        PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(self, effect, 1.0f, 1);
}

// 0x801CB290 (260 bytes)
void AdvanceFlankMode__9CCreatureFf(Creature* self) {
    Creature* prey = Prey(self);
    self->bodyScale = 1.0f;
    if (!prey || IgnoreThisTarget__9CCreatureCFRC6CActor(self, prey))
        self->V111();
    else if (self->countdown.expired)
        self->V103();
    else if (prey->InvulnerableTime() > 0.0f && self->state4096 && !self->word828)
        self->V109();
    else
        FlankTarget__9CCreatureFv(self);
}

// 0x801CB394 (332 bytes)
void EnterAttackMode__9CCreatureFv(Creature* self) {
    self->bodyScale = 1.0f;
    CopyTarget(self->target, self->target1312);
    self->StartCountdown(self->range728.Pick());
    self->word824++;
    self->word828 = 0;
    if (!self->V146()) {
        self->scale908 = 0.0f;
        self->scale904 = 0.0f;
    } else {
        self->pushScale = 0.0f;
        RampUpMovementMultiplier__9CCreatureFf(self, self->value816);
    }
}

// 0x801CB4E0 (528 bytes)
void AdvanceAttackMode__9CCreatureFf(Creature* self, float) {
    // Not Prey(self): the two tests below must read the same variable.
    Creature* prey = self->target1312.kind == 1 ? static_cast<Creature*>(__cl__Ct8safe_ptr1Z6CActor(&self->target1312.actor)) : 0;
    self->bodyScale = 1.0f;
    if (!prey || !(prey->flags & 0x40000)) {
        self->V100();
    } else if (self->range728.IsUnlimited()) {
        if (self->animationDone) {
            self->V76(0);
            if (!(prey->InvulnerableTime() > 0.0f && self->state4096 && self->V109()))
                self->V108();
        }
    } else if (prey->InvulnerableTime() > 0.0f && self->state4096) {
        self->V109();
    } else if (self->countdown.expired || !prey || IgnoreThisTarget__9CCreatureCFRC6CActor(self, prey)) {
        self->V108();
    } else if (self->V146() && !self->V144(1.1f) && self->state8) {
        self->V103();
    }
}

// 0x801CB6F0 (308 bytes)
void CommonStunSetup__9CCreatureFv(Creature* self) {
    self->velocity1168.Zero();
    self->StartCountdown(self->stunTime.Pick());
    ResetTargets__10CGeneralAiFv(self);
    self->bodyScale = 1.0f;
    self->V117(0.0f);
    SetModeFinished(self, 1);
    fn_802552E4(&self->level->targets, self);
}

// 0x801CB824 (320 bytes)
void AdvanceStunFarMode__9CCreatureFf(Creature* self, float time) {
    if (self->animationDone)
        PlayAnyModeAnimationFrom__6CActorFi(self, 9);
    if (((self->byte105 | self->byte104) & 1) && self->ModeTime() > 0.2f) {
        SetModeFinished(self, 0);
        if (self->IsDead()) {
            self->dying = 1;
            self->V60();
        } else {
            self->V108();
        }
    } else if (self->value1136 >= 0.0f) {
        self->value1136 += time;
    }
}

// 0x801CB964 (236 bytes)
void EnterStunHighMode__9CCreatureFv(Creature* self) {
    CommonStunSetup__9CCreatureFv(self);
    self->savedGravity = Gravity(self);
    SetGravityEffect__6CActorFf(self, 1.0f);
    self->savedFriction = self->physics->friction;
    self->physics->friction = 1.5f;
    self->value1136 = -1.0f;
    ChangeAngles(self).y += YawTo__6CActorCFRC6CActor(self, Player(self));
}

// 0x801CBA50 (388 bytes)
void AdvanceStunHighMode__9CCreatureFf(Creature* self, float time) {
    if (self->animationDone)
        PlayAnyModeAnimationFrom__6CActorFi(self, 10);
    if (((self->byte105 | self->byte104) & 1) && self->ModeTime() > 0.2f) {
        SetModeFinished(self, 0);
        if (self->IsDead()) {
            self->dying = 1;
            self->V60();
        } else if (self->AnimationHas(0x180)) {
            self->dying = 1;
            SetHealth__6CActorFfii(self, 1, 1, 0.0f);
        } else {
            self->V108();
        }
    } else if (self->value1136 >= 0.0f) {
        self->value1136 += time;
    }
}

// 0x801CBBD4 (548 bytes)
void AdvanceStunFuryMode__9CCreatureFf(Creature* self, float time) {
    if ((self->stunTime.IsUnlimited() && self->animationDone) || self->countdown.expired) {
        if (self->timer776 < 0.0f)
            self->timer776 = 0.0f;
        if (self->timer776 > 0.5f) {
            if (self->IsDead()) {
                self->dying = 1;
                self->V60();
            } else {
                self->V108();
            }
        } else {
            self->timer776 += time;
        }
    } else {
        const float ahead = 0.8f;
        Creature* player = Player(self);
        Vec3 point = ForwardInWorld__6CActorCFv(player);
        point *= ahead;
        point += player->Position();
        point.y += self->value780;
        SetMovementTowards__6CActorFRC7vector3(self, point);
        ChangeAngles(self).y = CurrentAngles(player).y - 3.1415927f;
    }
}

// 0x801CBDF8 (340 bytes)
void EnterRetreatMode__9CCreatureFv(Creature* self) {
    self->StartCountdown(self->range760.Pick());
    self->value896 = self->value888 > 0.0f ? PickAround(self->value888, self->value892) : 1.0f;
    self->V148(0);
    self->bodyScale = 1.0f;
    self->word824 = 0;
    self->word828 = 0;
}

// 0x801CBF4C (428 bytes)
void AdvanceRetreatMode__9CCreatureFf(Creature* self) {
    if ((self->value888 > 0.0f && PlayerDistanceSquared(self) >= Square(self->value896)) || self->countdown.expired) {
        self->V100();
    } else if (IsNearHome(self) || HasReachedMoveTarget__10CGeneralAiCFf(self, 0.5f) || self->V142()) {
        self->V148(0);
    }
}

// 0x801CC0F8 (508 bytes)
// Goes back to its home.
void AdvanceReturnMode__9CCreatureFf(Creature* self) {
    if (self->hasHome) {
        Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target, self->home);
        if (HasReachedMoveTarget__10CGeneralAiCFf(self, 0.5f)) {
            SetModeFinished(self, 0);
            self->V100();
            self->hasHome = 0;
        }
    } else {
        Creature* prey = Prey(self);
        const float shortest = 1.0f;
        if (!(self->ModeTime() < shortest)) {
            if (prey && !IgnoreThisTarget__9CCreatureCFRC6CActor(self, prey)) {
                self->V102();
            } else if (!IsNearHome(self)) {
                if (StandsStill(self)) {
                    if (HasReachedMoveTarget__10CGeneralAiCFf(self, 0.5f)) {
                        ChangeAngles(self).y = self->value184;
                        self->V100();
                    }
                } else {
                    self->V101();
                }
            }
        }
    }
}

// 0x801CC2F4 (424 bytes)
// Stretches the body: it gets lower and wider in a wave.
const Matrix4& RenderMatrix__9CCreatureCFR7matrix4(Creature* self, Matrix4& matrix) {
    if (self->value1284 <= 0.5f) {
        Matrix4 space;
        matrix = RenderMatrix__6CActorCFR7matrix4(self, space);
        float height = (x_cos__Ff(2.0f * self->value1284 * 6.2831855f) + 1.0f) * 0.5f * (1.0f - self->value1288) + self->value1288;
        float width = 1.0f - height + 1.0f;
        Vec3 scale(width, height, width);
        Stretch(matrix, scale);
        return matrix;
    } else {
        return RenderMatrix__6CActorCFR7matrix4(self, matrix);
    }
}
}
