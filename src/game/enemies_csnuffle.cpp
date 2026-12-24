// Vexx (GJXP51) - The base creature: construction, setup, update, and the choice of a mode
// Range: 0x801C3378 - 0x801C63F4 (12412 bytes, 23 functions)
// Built with -mps-float.
#include "game/enemies_snuffle.hpp"

extern "C" {
// 0x801C3378 (152 bytes)
void fn_801C3378(BaseCreature* self) {
    self->value1308 = self->times.attack.Pick();
    self->byte943 = 1;
}

// 0x801C3410 (180 bytes)
float fn_801C3410(int mode) {
    const float slow = 0.3f, walk = 0.7f, full = 1.0f, half = 0.5f;
    switch (mode) {
    case 1:
        return slow;
    case 2:
        return walk;
    case 3:
        return full;
    case 4:
        return full;
    case 5:
        return half;
    case 6:
        return half;
    case 7:
        return full;
    case 8:
        return full;
    case 9:
        return half;
    case 10:
        return 0.0f;
    }
    return 0.0f;
}

// 0x801C34C4 (168 bytes)
float fn_801C34C4(int mode) {
    const float slow = 0.3f, half = 0.5f, twice = 2.0f, full = 1.0f;
    switch (mode) {
    case 1:
        return slow;
    case 2:
        return half;
    case 3:
        return twice;
    case 4:
        return full;
    case 5:
        return full;
    case 6:
        return half;
    case 7:
        return full;
    case 8:
        return full;
    case 9:
        return full;
    case 10:
        return full;
    }
    return 0.0f;
}

// 0x801C356C (112 bytes)
ModeTimeRanges* fn_801C356C(ModeTimeRanges* self) {
    reinterpret_cast<ModeTimes*>(self)->values[0] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[1] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[2] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[3] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[4] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[5] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[6] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[7] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[8] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[9] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[10] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[11] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[12] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[13] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[14] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[15] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[16] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[17] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[18] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[19] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[20] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[21] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[22] = 0.0f;
    reinterpret_cast<ModeTimes*>(self)->values[23] = 0.0f;
    return self;
}

// 0x801C35DC (612 bytes)
void fn_801C35DC(BaseCreature* self) {
    self->hasHome = 0;
    self->home.Zero();
    self->textured = 0;
    self->value936 = -1.0f;
    self->lastAnimation = -1;
    reinterpret_cast<int*>(&self->settings620)[-1] = 0;
    self->seenAttack = 0;
    self->timer776 = -1.0f;
    self->value780 = -0.35f;
    self->contactTimer = 0.0f;
    self->lifeTime = 0.0f;
    self->lostTime = -1.0f;
    self->fallTime = -1.0f;
    self->dying = 0;
    self->byte942 = 0;
    self->byte943 = 1;
    self->word828 = 0;
    self->word824 = 0;
    self->value896 = 0.0f;
    self->value796 = 1.0f;
    self->value800 = 1.0f;
    self->timer1284 = 100.0f;
    self->timer1288 = 1.0f;
    self->speed = 1.0f;
    self->scale908 = 1.0f;
    self->scale904 = 1.0f;
    self->timer928 = 0.0f;
    self->velocity1168.Zero();
    self->velocity1180.Zero();
    self->value1192 = 0.8f;
    self->pushScale = 1.0f;
    self->reportsFailedSteps = 1;
    self->speedScale = 1.0f;
    self->speedRate = 1.0f;
    self->copies = 1;
    self->byte945 = 1;
    self->overlayListBegin = 0;
    self->overlayList = 0;
    self->byte944 = 0;
    self->pushRate = 0.0f;
    self->value1120 = 0.0f;
    self->word1240 = 0;
    self->word1244 = 0;
    self->savedAnimationSpeed = 0.0f;
    self->savedGravity = 0.0f;
    self->savedFriction = 0.0f;
    self->value1136 = 0.0f;
    self->stunCount = 0;
    self->originatingActorId = 0;
    self->word948 = 0;
    self->fixedSpeeds = 0;
    self->pathPoint.Zero();
    self->node = -1;
    self->lastNode = -1;
    self->bodyScale = 0.0f;
    self->countdown.left = 0.0f;
    self->countdown.expired = 0;
    self->value1308 = 0.0f;
    self->lastAttack = 0;
    self->value924 = 0.0f;
    fn_80226014(self->damageFactors, self->damageFactors + 11, 0.0f);
    fn_80226014(self->moveSpeeds, self->moveSpeeds + 11, 0.0f);
    fn_80226014(self->turnSpeeds, self->turnSpeeds + 11, 0.0f);
    self->contactInterval = 0.0f;
    self->reincarnationsLeft = 0;
    self->settings620 = 0;
    self->value920 = 0.0f;
    self->probeDepth = 0.0f;
    self->headRoom = 0.0f;
    self->probeRadius = 0.0f;
    self->probeHeight = 0.0f;
    self->value812 = 0.0f;
    self->reach864 = 0.0f;
    self->value868 = 0.0f;
    self->value624 = 0.0f;
    self->value816 = 0.0f;
    self->value872 = 0.0f;
    self->targetKinds = 0;
    self->value884 = 0.0f;
    self->attackReach = 0.0f;
    self->dodgeChance = 0.0f;
    self->value888 = 0.0f;
    self->value892 = 0.0f;
    self->moveFactor = 0.0f;
    self->liftFactor = 0.0f;
    self->turnFactor = 0.0f;
    self->value856 = 0.0f;
    self->value860 = 0.0f;
    self->value792 = 0.0f;
    self->value788 = 0.0f;
    self->value808 = 0.0f;
    self->value804 = 0.0f;
    self->contactDamage = 0.0f;
    fn_802553F0(self->path, self->path + 4, -1);
}

// 0x801C3840 (192 bytes)
BaseCreatureTable* fn_801C3840(BaseCreatureTable* self, int type, int name, int file) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, type, name, file);
    self->table = lbl_802C2830;
    ClearPair(self->property640);
    ClearRange(self->range);
    fn_801C356C(&self->times);
    __t8safe_ptr1Z6CActor(&self->actor1196);
    self->depthTask = 0;
    self->heightTask = 0;
    self->overlay = 0;
    fn_801D3410(&self->target1312);
    fn_801D3410(&self->target);
    fn_801D3410(&self->target1368);
    lbl_802A7D0C++;
    fn_801C35DC(reinterpret_cast<BaseCreature*>(self));
    return self;
}

// 0x801C3900 (268 bytes)
void fn_801C3900(BaseCreatureTable* self, int flags) {
    self->table = lbl_802C2830;
    if (--lbl_802A7D0C == 0) {
        if (lbl_802A7D08)
            fn_801CFA54(lbl_802A7D08, 3);
        lbl_802A7D08 = 0;
    }
    destroyPointer(&self->target1368.actor, 2);
    destroyPointer(&self->target.actor, 2);
    destroyPointer(&self->target1312.actor, 2);
    if (self->overlay)
        fn_8020D00C(self->overlay, 3);
    delete self->heightTask;
    delete self->depthTask;
    destroyPointer(&self->actor1196, 2);
    __dt__6CActorFv(self, flags);
}

// 0x801C3A0C (2244 bytes)
void fn_801C3A0C(BaseCreature* self) {
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x40000);
    self->byte109 = 1;
    self->flags68 |= 0x200000;
    self->frame = fn_801CF750();
    if (self->times.wait.base != 0.0f && HasMode(self, 1))
        self->mode1 = 1;
    if (self->times.range688.base != 0.0f && HasMode(self, 2))
        self->mode2 = 1;
    if (self->times.range704.base != 0.0f && HasMode(self, 4))
        self->mode4 = 1;
    if (self->times.range728.base != 0.0f && HasMode(self, 5))
        self->mode5 = 1;
    if (self->times.range712.base != 0.0f && HasMode(self, 6))
        self->mode6 = 1;
    if (self->times.range720.base != 0.0f && HasMode(self, 7))
        self->mode7 = 1;
    if (self->times.stun.base != 0.0f && HasMode(self, 8))
        self->mode8 = 1;
    if (self->word1240 && HasMode(self, 9))
        self->mode9 = 1;
    if (self->word1244 && HasMode(self, 10))
        self->mode10 = 1;
    if (self->times.recover.base != 0.0f && HasMode(self, 12))
        self->mode12 = 1;
    if (self->times.comeBack.base != 0.0f && HasMode(self, 13))
        self->mode13 = 1;
    if (self->times.range760.base != 0.0f && HasMode(self, 14))
        self->mode14 = 1;
    if (self->times.search.base != 0.0f && HasMode(self, 3))
        self->mode3 = 1;
    if (HasMode(self, 18))
        self->mode18 = 1;
    if (self->probeDepth > 0.0f || (self->animation && self->animation->value40 > 0.0f))
        self->state8000 = 1;
    if (AnimationOf(self) && AnimationHas(AnimationOf(self), 0xBB))
        self->state4000 = 1;
    if (!lbl_802A7D08)
        lbl_802A7D08 = constructAnimations(__nw__FUi(4));
    if (self->actorId && fn_80126780(_g_JinxedGame->instanceValues, self))
        self->copies++;
    Setup__6CActorFv(self);
    if (self->animation) {
        if (AnimationHas(self->animation, 0x20))
            self->inWater = 1;
        if (AnimationHas(self->animation, 0x80))
            self->inAir = 1;
        if (AnimationHas(self->animation, 1))
            self->movesOnlyAhead = 1;
    }
    if (SpawnerOf(self) && self->byte945) {
        BaseCreature* spawner = AsBaseCreature(SpawnerOf(self));
        if (spawner)
            spawner->V210(self);
    }
    if (self->movesOnlyAhead) {
        UseGroundInfo__6CActorFi(self, 1);
        float reach = self->animation->value36;
        if (reach > 0.0f) {
            fn_800C2D8C(self, 1);
            StepNow(self)->reach = reach;
            StepNow(self)->height = reach;
        }
    }
    if (ModeOf(self) == 0 && MindOf(self) && TextLength(MindOf(self)->text) == 0)
        self->V100();
    if (self->probeRadius == 0.0f)
        self->probeRadius = 0.3f;
    if ((self->InWater() || self->InAir()) && self->probeDepth != 0.0f) {
        SetTask(self->depthTask, constructTask(__nw__FUi(196)));
        Vec3 from(0.0f, self->probeHeight, 0.0f);
        Vec3 to(0.0f, self->probeHeight, -self->probeDepth);
        fn_80219054(self->depthTask, self->level, self, from, self, to, self->probeRadius, 3);
        self->depthTask->Start();
    }
    if (self->headRoom != 0.0f) {
        SetTask(self->heightTask, constructTask(__nw__FUi(196)));
        Vec3 from(0.0f, 0.0f, 0.0f);
        Vec3 to(0.0f, -(self->headRoom + self->probeRadius), 0.0f);
        fn_80219054(self->heightTask, self->level, self, from, self, to, self->probeRadius, 3);
        self->heightTask->Start();
    }
    float none = 0.0f;
    fn_800D231C(self)->value20 = none;
    if (!(self->kinds & 64))
        fn_800D6DC0(self, View(self)->drawDistance * 1.2f);
    fn_800D6C58(self, self->fadeIn * 0.9f);
    fn_800D6D0C(self, self->fadeOut * 0.9f);
}

// 0x801C42D0 (276 bytes)
void fn_801C42D0(BaseCreature* self) {
    fn_800BCCFC(self);
    if (self->range.word24) {
        Region* buffer[10];
        QuickVector<Region*> regions(buffer, 10);
        int count = fn_8004D850(self->level, regions, self->position, 0, 0);
        if (count <= 0)
            LogWarning__5CGameFPCce(reinterpret_cast<CGame*>(_g_JinxedGame), "Creature leashed to region but was not in a region");
        else {
            Region* lowest = 0;
            float height = 0.0f;
            for (int i = 0; i < count; i++) {
                Region* region = regions[i];
                const Shape* shape = reinterpret_cast<const ShapedActor*>(region)->shape;
                if (shape && (!lowest || shape->height < height)) {
                    lowest = region;
                    height = shape->height;
                }
            }
            self->range.region = lowest;
        }
    }
    if (self->Setting(0x40)) {
        NavData* nav = LevelOf(self)->nav;
        if (nav)
            self->node = fn_800767E4(nav, self->position);
    }
}

// 0x801C43E4 (760 bytes)
void fn_801C43E4(BaseCreature* self) {
    ActorBase* enemy = TargetActor(self->target1312);
    self->bodyScale = 1.0f;
    float nearest = FirstOf(self->attackReach, self->reach864, 3.0f) * 0.9f;
    float farthest = nearest * 1.5f;
    float away;
    if (self->InWater())
        away = ActorDistanceSquared(self, enemy);
    else
        away = FlatActorDistance(self, enemy);
    if (away < nearest * nearest) {
        Vec3 way = self->position;
        way -= enemy->position;
        if (!self->InWater())
            way.y = 0.0f;
        Normalize(way);
        if (Dot(CurrentVelocity(self), way) < 3.0f) {
            Vec3& velocity = Velocity(self);
            velocity += way * (3.0f - Dot(velocity, way));
        }
        fn_801D3518(&self->target, 0);
    } else if (away > farthest * farthest)
        fn_801D3518(&self->target, enemy);
}

// 0x801C46DC (236 bytes)
void fn_801C46DC(BaseCreature* self) {
    SetOverlay(self, 0);
    if (!self->overlayList) {
        if (Mode(self) == 6 || Mode(self) == 7)
            self->V103();
    } else if (!self->overlayList->animation)
        self->V150();
    else {
        fn_801CF50C(self, self->overlayList->animation, self->overlayList->speed, self->overlayList->flags);
        self->overlayList++;
    }
}

// 0x801C47C8 (592 bytes): CCreature::SetMode
int sym_CCreature_SetMode(BaseCreature* self, int mode) {
    if (mode != ModeOf(self)) {
        fn_801CF4A0(self);
        setOverlayList(self, 0);
    }
    self->pushScale = 1.0f;
    if (mode == 9 || mode == 10) {
        if (Mode(self) != 8 && Mode(self) != 9 && Mode(self) != 10)
            self->stunCount = 1;
    }
    if (Mode(self) == 8 || Mode(self) == 11) {
        bool again = StunsAgain(mode);
        if (again || self->countdown.expired || (self->times.stun.IsUnlimited() && self->animationDone) || self->V155(mode)) {
            SetModeFinished(self, 0);
            if (again)
                fn_800D4634(self, 0);
        } else
            return 0;
        if (mode != 8 && mode != 9 && mode != 10)
            self->stunCount = 0;
    } else if (Mode(self) == 10 || Mode(self) == 9) {
        if (mode != 8 && mode != 9 && mode != 10)
            self->stunCount = 0;
    }
    if (self->Setting(8) && mode == 2)
        return self->V126();
    return fn_800D4634(self, mode);
}

// 0x801C4A18 (2668 bytes)
void fn_801C4A18(BaseCreature* self, float time) {
    fn_800C2D8C(self, StepOf(self) && GroundOf(self) && GroundOf(self)->kind && !IsOnGround(self));
    bool over = false;
    Animation* animation = self->animation;
    if (self->timer928 > 0.0f) {
        self->timer928 -= time;
        if (self->timer928 <= 0.0f)
            self->V116();
    }
    if (self->pushRate != 0.0f) {
        self->pushScale += self->pushRate * time;
        if (self->pushScale <= 0.0f) {
            self->pushScale = 0.0f;
            self->pushRate = 0.0f;
        } else if (self->pushScale >= 1.0f) {
            self->pushScale = 1.0f;
            self->pushRate = 0.0f;
        }
    }
    if ((self->InAir() || self->InWater()) && Exists(self->depthTask) && !lbl_802A7D04 && self->depthTask->active) {
        if (self->depthTask->hit) {
            const Obstacle& obstacle = self->depthTask->obstacle;
            if (obstacle.actor && !IsKind(obstacle.actor, 8))
                touchObstacle(self, obstacle.actor, obstacle);
        }
        self->depthTask->V3();
        fn_80051FD0(self->level, self->depthTask, 0, self);
    }
    if (Exists(self->heightTask) && !lbl_802A7D04 && self->heightTask->active) {
        if (self->heightTask->hit) {
            const Obstacle& obstacle = self->heightTask->obstacle;
            if (obstacle.actor && !IsKind(obstacle.actor, 8))
                fn_801CA6A8(self, obstacle.actor, obstacle);
        }
        self->heightTask->V3();
        fn_80051FD0(self->level, self->heightTask, 0, self);
    }
    fn_801C5484(self, time);
    if (self->lifeTime > 0.0f) {
        self->lifeTime -= time;
        if (self->lifeTime <= 0.0f)
            over = true;
    }
    if (over)
        self->V55();
    else {
        if (self->contactTimer > 0.0f)
            self->contactTimer -= time;
        if (self->bodyScale > 0.0f) {
            const float scale = self->bodyScale;
            self->bodyScale = Approach(scale, 0.0f, 1.0f / Larger(self->value624, 1.0f) * time);
        }
    }
    static float fastest = Square(10.0f);
    if (self->velocity1168.SquaredLength() > fastest)
        self->velocity1168 *= 0.25f;
    self->push += self->velocity1180;
    Vec3 movement = self->velocity1168 * time;
    Add(self->push, movement);
    if (Exists(self->overlay) && self->overlay->IsSetup()) {
        Turning turn;
        if (updateAnimation(self->overlay, movement, turn, fn_800D65D8(self) * time) == 3)
            self->V149();
        else
            Add(self->push, WorldDirection__6CActorCFRC7vector3(self, movement));
    } else if (!self->overlay && self->overlayList)
        self->V149();
    if (self->value1308 > 0.0f)
        self->value1308 -= time;
    if (self->countdown.left > 0.0f) {
        self->countdown.left -= time;
        if (self->countdown.left <= 0.0f) {
            self->countdown.expired = 1;
            self->countdown.left = 0.0f;
        }
    }
    Update__6CActorFf(self, time);
    if ((_g_JinxedGame->frame & 31) == self->frame)
        self->V98();
    if (animation && AnimationHas(animation, 0x180) && ModeOf(self) != 10) {
        Velocity(self).x = Approach(CurrentVelocity(self).x, 0.0f, time * 10.0f);
        Velocity(self).z = Approach(CurrentVelocity(self).z, 0.0f, time * 10.0f);
        Velocity(self).y = Approach(CurrentVelocity(self).y, 0.0f, time * 10.0f);
    }
    self->velocity1168.x = Approach(self->velocity1168.x, 0.0f, time);
    self->velocity1168.y = Approach(self->velocity1168.y, 0.0f, time);
    self->velocity1168.z = Approach(self->velocity1168.z, 0.0f, time);
    self->velocity1180.x = Approach(self->velocity1180.x, 0.0f, time);
    self->velocity1180.y = Approach(self->velocity1180.y, 0.0f, time);
    self->velocity1180.z = Approach(self->velocity1180.z, 0.0f, time);
    if (!IsKind(self, 64)) {
        RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x4000);
        if (CurrentVelocity(self).y < 0.0f || IsDead(self) || self->lostTime >= 0.0f)
            AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
        else
            RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
    }
    if (self->timer1284 < 0.5f)
        self->timer1284 += time;
    if (self->value936 >= 0.0f && !fn_801555B4(_g_JinxedGame)) {
        self->value936 += time;
        if (self->value936 > 0.2f) {
            self->textured = 0;
            self->value936 = -1.0f;
            if (View(self)->body)
                View(self)->body->model->SetTexture(-1);
        }
    }
}

// 0x801C5484 (776 bytes)
void fn_801C5484(BaseCreature* self, float time) {
    BaseSlots* player = __opP6CActor__Ct8safe_ptr1Z6CActor(&LevelOf(self)->player);
    if (!self->dying && self->V142() && !self->V120() && player && !IsKind(self, 64)) {
        if (self->lostTime < 0.0f && !self->Setting(16) && !self->hasHome)
            self->lostTime = 0.0f;
        const Animation* animation = self->animation;
        if (CurrentVelocity(self).y < 0.0f
            && (!animation || (!AnimationHas(animation, 0x20) && (!AnimationHas(animation, 0x80) || ModeOf(self) == 10)))) {
            if (self->fallTime < 0.0f)
                self->fallTime = 0.0f;
        } else
            self->fallTime = -1.0f;
    } else
        self->lostTime = -1.0f;
    if (self->lostTime >= 0.0f) {
        self->lostTime += time;
        if (self->lostTime > 20.0f) {
            self->dying = 1;
            const char* message = "DespawnLostCreature";
            linkPointer(&AddAssociatesIntermediate(player)->actor, self);
            player->V13(6, player, message);
        }
    }
    if (!self->Setting(128) && self->fallTime >= 0.0f) {
        if (self->fallTime > 2.5f) {
            self->dying = 1;
            SetModeFinished(self, 0);
            if (IsDead(self))
                self->V60();
            else
                fn_800CB864(self, 1, 1, 0.0f);
        } else
            self->fallTime += time;
    }
}

// 0x801C578C (424 bytes): CCreature::HandleEntryIntoWater
void sym_CCreature_HandleEntryIntoWater(BaseCreature* self) {
    if (self->age <= 0.2f) {
        LogWarning__5CGameFPCce(_g_Game, "Removing creature %s which drowned almost immediately", actorIdText(self));
        self->V55();
    } else if (IsDead(self)) {
        self->dying = 1;
        self->V60();
    } else if (Mode(self) == 10 || Mode(self) == 9) {
        const float slower = 0.3f;
        fn_800CB864(self, 1, 0, 0.0f);
        self->dying = 1;
        sym_CActor_SetAnimationMultiplier(self, 1, fn_800D65D8(self) * slower);
    } else {
        self->dying = 1;
        fn_800CB864(self, 1, 1, 0.0f);
    }
    BaseSlots* player = __opP6CActor__Ct8safe_ptr1Z6CActor(&LevelOf(self)->player);
    if (player)
        player->V13(6, self, "CreatureHitWater");
}

// 0x801C5934 (236 bytes)
void fn_801C5934(BaseCreature* self) {
    if (!FindPlayer(self->level, 0))
        return;
    if (!fn_801555B4(_g_JinxedGame) && self->value936 >= 0.0f && View(self)->body) {
        SkeletonSlots* model = View(self)->body->model;
        if (self->textured)
            model->SetTexture((lbl_8031CFC0 + self->lastAnimation)->id);
        else
            model->SetTexture(-1);
        self->textured = !self->textured;
    }
    fn_800C812C(self);
}

// 0x801C5A20 (176 bytes)
int fn_801C5A20(BaseCreature* self) {
    int result = 0;
    if (++lbl_802A7D10 > 5)
        result = self->V126();
    else if (ModeOf(self) != 1) {
        if (self->mode1)
            result = self->V126();
        else if (self->mode2)
            result = self->V101();
    }
    lbl_802A7D10--;
    return result;
}

// 0x801C5AD0 (192 bytes)
int fn_801C5AD0(BaseCreature* self) {
    int result = 0;
    if (++lbl_802A7D10 > 5)
        result = self->V126();
    else if (ModeOf(self) != 2) {
        if (self->mode2)
            result = self->V127();
        else if (self->mode1)
            result = self->V100();
    }
    lbl_802A7D10--;
    return result;
}

// 0x801C5B90 (184 bytes)
int fn_801C5B90(BaseCreature* self) {
    int result = 0;
    if (++lbl_802A7D10 > 5)
        result = self->V126();
    else if (ModeOf(self) != 3) {
        if (self->mode3)
            result = self->V131();
        else
            result = self->V103();
    }
    lbl_802A7D10--;
    return result;
}

// 0x801C5C48 (308 bytes)
int fn_801C5C48(BaseCreature* self) {
    int result = 0;
    if (++lbl_802A7D10 > 5)
        result = self->V126();
    else if (!FindsTarget(&self->target1312))
        self->V100();
    else if (ModeOf(self) != 4) {
        if (self->mode4 && !self->V144(1.0f))
            result = self->V128();
        else if (self->HasMode5() || self->HasMode7())
            result = self->V105();
        else
            result = self->V110();
    }
    lbl_802A7D10--;
    return result;
}

// 0x801C5D7C (380 bytes)
int fn_801C5D7C(BaseCreature* self) {
    int result = 0;
    ActorBase* enemy = TargetActor(self->target1312);
    if (++lbl_802A7D10 > 5)
        result = self->V126();
    else if (!enemy)
        result = self->V100();
    else if (self->mode7 && self->word824 > 0
        && (InvulnerableTime(enemy) > 0.0f || x_frand__Fff(0.0f, 1.0f) <= self->dodgeChance)) {
        if (ModeOf(self) == 7) {
            self->V76(0);
            fn_801CF4A0(self);
        }
        result = self->V130();
    }
    if (!result)
        result = self->V106();
    lbl_802A7D10--;
    return result;
}

// 0x801C5EF8 (396 bytes)
int fn_801C5EF8(BaseCreature* self) {
    int result = 0;
    ActorBase* enemy = TargetActor(self->target1312);
    if (++lbl_802A7D10 > 5)
        result = self->V126();
    else if (ModeOf(self) != 5) {
        if (InvulnerableTime(enemy) > 0.0f) {
            if (self->mode13 && self->V109())
                result = 1;
            else {
                self->value1308 = 2.0f;
                result = self->V100();
            }
        } else if (self->mode5) {
            if (self->V144(1.0f))
                result = self->V132();
            else
                result = self->V103();
        } else
            result = self->V108();
    }
    lbl_802A7D10--;
    return result;
}

// 0x801C6084 (880 bytes)
int fn_801C6084(BaseCreature* self) {
    int result = 0;
    if (++lbl_802A7D10 > 5)
        result = self->V126();
    else
        switch (self->damageKind) {
        case 1:
        case 2:
            if (self->mode8) {
                self->V76(0);
                int held = fn_801983CC(FindPlayer(self->level, 0));
                if (Mode(self) == 10 || Mode(self) == 9) {
                    SetModeFinished(self, 0);
                    if (held)
                        result = self->V136();
                    else
                        result = self->V134();
                    if (!result)
                        SetModeFinished(self, 1);
                } else if (held)
                    result = self->V136();
                else
                    result = self->V133();
            }
            break;
        case 3:
        case 5:
        case 8:
            if (self->mode9) {
                bool stunned = IsStunned(self, 10);
                if (stunned)
                    SetModeFinished(self, 0);
                result = self->V134();
                if (result)
                    fn_800D5944(self, 17);
                else if (stunned)
                    SetModeFinished(self, 1);
            } else if (self->mode8) {
                self->V76(0);
                result = self->V133();
            }
            break;
        case 4:
        case 7:
        case 10:
            if (self->mode10) {
                bool stunned = IsStunned(self, 9);
                if (stunned)
                    SetModeFinished(self, 0);
                result = self->V135();
                if (result)
                    fn_800D5944(self, 17);
                else if (stunned)
                    SetModeFinished(self, 1);
            } else if (self->mode8) {
                self->V76(0);
                result = self->V133();
            }
            break;
        }
    if (!result)
        result = self->V108();
    lbl_802A7D10--;
    return result;
}
}
