// Vexx (GJXP51) - Enemies: creature core, shared by every enemy class
// Range: 0x801CE084 - 0x801CF960 (6364 bytes, 84 functions)
#include "game/creature.hpp"

extern "C" {
int CanCrossNavigationLink__9CCreatureCFRC8CNavLinki(Creature*) { return 1; }

void fn_801CE08C(Creature* self, const Vec3* home) {
    self->hasHome = true;
    self->home = *home;
    self->V76(15);
}

float TurningSpeed__9CCreatureCFv(Creature* self) {
    Animation* animation = self->animation;
    float value;
    if (animation) {
        float scale = self->bodyScale;
        float base = animation->speed;
        value = base + self->moveFactor * scale;
    } else {
        value = 0.0f;
    }
    return value;
}

float PitchingSpeed__9CCreatureCFv(Creature* self) {
    Animation* animation = self->animation;
    float value;
    if (animation) {
        float scale = self->bodyScale;
        float base = animation->weight;
        value = base + self->liftFactor * scale;
    } else {
        value = 0.0f;
    }
    return value;
}

float MovingSpeed__9CCreatureCFv(Creature* self) {
    Animation* animation = self->animation;
    float value;
    if (animation) {
        float scale = self->bodyScale;
        float base = animation->turn;
        value = base + self->turnFactor * scale;
    } else {
        value = 0.0f;
    }
    return value;
}

void IsOutsideLeashRange__9CCreatureCFv(Creature* self) { self->V143(&self->position); }

extern const float lbl_80284308;
const float lbl_80284308 = 0.0f;

float fn_801CC9C4(Creature*);
int ContainsPoint__7CRegionCFRC7vector3(Region*, const Vec3*);

inline float squaredGap(const Vec3& a, const Vec3& b) {
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return x * x + y * y + z * z;
}

// 0x801CE1A8: is the point outside this creature's home range or region?
bool IsOutsideLeashRange__9CCreatureCFRC7vector3(Creature* self, const Vec3& target) {
    Vec3 point = target;
    const Vec3& origin = self->origin;
    float squared = squaredGap(point, origin);
    float reach = self->range.reachScale * fn_801CC9C4(self) + self->range.reach;
    bool outside = false;
    if (squared >= reach * reach || (self->range.region && !ContainsPoint__7CRegionCFRC7vector3(self->range.region, &point)))
        outside = true;
    return outside;
}

void HandleCreatureSpawn__9CCreatureFP9CCreature(Creature* self, Creature* copy) { copy->copies = self->copies + 1; }

struct AttackHit { int words[25]; int force; };
struct AttackSource { void* word0; void* attack; };
struct PlayerActor : ActorBase {
    char pad608[1384];
    int attacks;                    // 1992
};
int HandleCollisionFromActor__6CActorFR6CActorRC10CCollision(Creature*, ActorBase*, Collision*);
Vec3 SourcePosition__10CCollisionCFv(Collision*);
AttackSource* FindAttack__20CRecentPlayerAttacksCFR10CCollisionRC6CActorRC7vector3RC6CActor(int*, AttackHit&, PlayerActor*, const Vec3&, Creature*);
void ApplyPlayerAttack__13CPlayerAttackCFR6CActorRC7vector3iR13CPlayerObject(void*, Creature*, int*, int, PlayerActor*);

inline bool isPlayer(ActorBase* actor) {
    bool player = true;
    if (!(actor->kinds & 8))
        player = false;
    return player;
}

int HandleCollisionFromActor__9CCreatureFR6CActorRC10CCollision(Creature* self, PlayerActor* actor, Collision* collision) {
    int result = HandleCollisionFromActor__6CActorFR6CActorRC10CCollision(self, actor, collision);
    if (isPlayer(actor)) {
        AttackHit hit;
        AttackHit& found = hit;
        AttackSource* attack = FindAttack__20CRecentPlayerAttacksCFR10CCollisionRC6CActorRC7vector3RC6CActor(&actor->attacks, found, actor, SourcePosition__10CCollisionCFv(collision), self);
        if (!attack)
            self->V114(actor, collision);
        else
            ApplyPlayerAttack__13CPlayerAttackCFR6CActorRC7vector3iR13CPlayerObject(attack->attack, self, &hit.words[6], found.force, actor);
    }
    return result;
}

void CCreature_SetOriginatingActorId(Creature*, int);
ActorBase* __opP6CActor__Ct8safe_ptr1Z6CActor(const ActorPtr*);
Associates* AddAssociatesIntermediate(Creature*);
void link__t8safe_ptr1Z6CActorP6CActor(ActorPtr*, ActorBase*);
void SetNormalDrawDistance__6CActorFf(Creature*, float);
void SetMaxDrawDistance__6CActorFf(Creature*, float);

void CCreature_CopyStateFrom(Creature* self, const Creature* other) {
    CCreature_SetOriginatingActorId(self, other->actorId);
    self->point488 = other->point488;
    ActorBase* associate = other->associates ? __opP6CActor__Ct8safe_ptr1Z6CActor(&other->associates->actor) : 0;
    link__t8safe_ptr1Z6CActorP6CActor(&AddAssociatesIntermediate(self)->actor, associate);
    self->value1120 = other->value1120;
    SetNormalDrawDistance__6CActorFf(self, other->fadeIn);
    SetMaxDrawDistance__6CActorFf(self, other->fadeOut);
    self->settings620 = other->settings620;
    self->value920 = other->value920;
}

void CCreature_HandleEntryIntoWater(Creature*);
void HandleEntryIntoRegion__6CActorFR7CRegion(Creature*, ActorBase*);

void HandleEntryIntoRegion__9CCreatureFR7CRegion(Creature* self, ActorBase* water) {
    if (!self->InWater() && water->FloatingDepth() > 0.0f)
        CCreature_HandleEntryIntoWater(self);
    HandleEntryIntoRegion__6CActorFR7CRegion(self, water);
}

extern int m_bPlayerIsInvincible__13CPlayerObject;
void BounceThisAndPlayer__9CCreatureFR6CActor(Creature*, Creature*);
void ApplyTouchDamageToPlayer__9CCreatureFR6CActori(Creature*, Creature*, int);

void BounceAndDamage__9CCreatureFR6CActor(Creature* self, Creature* other) {
    if (other->InvulnerableTime() == 0.0f && !m_bPlayerIsInvincible__13CPlayerObject) {
        BounceThisAndPlayer__9CCreatureFR6CActor(self, other);
        ApplyTouchDamageToPlayer__9CCreatureFR6CActori(self, other, 0);
    }
}

struct DamageInfo {
    float amount;
    int kind;
    ActorBase* source;
    int words[2];
};
DamageInfo* __11CDamageInfofi(DamageInfo*, float, int);

void ApplyTouchDamageToPlayer__9CCreatureFR6CActori(Creature* self, Creature* other, int kind) {
    if (self->contactDamage > 0.0f) {
        DamageInfo info;
        __11CDamageInfofi(&info, self->contactDamage, kind);
        DamageInfo* damage = &info;
        damage->source = self;
        other->V59(damage, 1);
        self->contactTimer = self->contactInterval;
    }
}

void HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(Creature* self, int, int value) { self->word916 = value; }

void HandleBeingHurt__9CCreatureFv(Creature* self) {
    if (!self->dying)
        self->V107();
}

void TurnOnCollisionWithPlayer__9CCreatureFv(Creature* self) {
    self->collisionKinds |= 8;
    self->collisionMask &= ~8;
    self->value928 = 0.0f;
}

void TurnOffCollisionWithPlayer__9CCreatureFf(Creature* self, float value) {
    self->value928 = value;
    self->collisionKinds &= ~8;
    self->collisionMask |= 8;
}

int fn_801983CC(Creature* player);

// 0x801CE608: is this creature immune to a kind of damage right now?
int IgnoreDeath__9CCreatureCFQ213CPlayerAttack16PlayerAttackType(Creature* self, int kind) {
    switch (self->ModeId()) {
    case 9:
    case 10:
        return 1;
    }
    int immune;
    switch (kind) {
    case 4:
    case 7:
    case 10:
        immune = self->immuneToFire;
        break;
    case 3:
    case 5:
    case 8:
        immune = self->immuneToImpact;
        break;
    case 1:
        immune = fn_801983CC(Player__6CLevelCFi(self->level, 0));
        break;
    default:
        immune = 0;
        break;
    }
    return immune;
}

void HandleObstacle__9CCreatureFR6CActorRC10CCollision(Creature*, int, ActorBase*);
void HandleFailedStep__6CActorFiRC10CCollisionR7vector3(Creature*, int, ActorBase*, int);

void CCreature_HandleFailedStep(Creature* self, int step, ActorBase* actor, int flags) {
    if (self->reportsFailedSteps)
        HandleObstacle__9CCreatureFR6CActorRC10CCollision(self, actor->kinds, actor);
    HandleFailedStep__6CActorFiRC10CCollisionR7vector3(self, step, actor, flags);
}

int ShouldIgnoreObstacleHandling__9CCreatureCFv(Creature*) { return 0; }

bool IsAbleToLeaveStunModeToEnter__9CCreatureCFi(Creature* self, int mode) {
    bool result = false;
    if ((mode >= 9 && mode <= 11) || (mode == 16 && self->dying))
        result = true;
    return result;
}

void ResetTargets__10CGeneralAiFv(Creature*);

void EnterIdleMode__9CCreatureFv(Creature* self) {
    self->StartCountdown(self->waitTime.Pick());
    ResetTargets__10CGeneralAiFv(self);
    self->word824 = 0;
    self->word828 = 0;
}

ActorBase* __cl__Ct8safe_ptr1Z6CActor(const ActorPtr*);
int IgnoreThisTarget__9CCreatureCFRC6CActor(Creature*, ActorBase*);

inline ActorBase* targetActor(const ActorTarget& target) {
    return target.kind == 1 ? __cl__Ct8safe_ptr1Z6CActor(&target.actor) : 0;
}

void AdvanceIdleMode__9CCreatureFf(Creature* self) {
    ActorBase* actor = targetActor(self->target1312);
    if (actor && !IgnoreThisTarget__9CCreatureCFRC6CActor(self, actor)) {
        self->V102();
    } else if (self->countdown.expired || (self->waitTime.IsUnlimited() && self->animationDone)) {
        self->V101();
    }
}

void ExitIdleMode__9CCreatureFv(Creature*) {}

void AdvanceAlertMode__9CCreatureFf(Creature* self) {
    if (self->countdown.expired || (self->searchTime.IsUnlimited() && self->animationDone))
        self->V103();
}

void ExitAlertMode__9CCreatureFv(Creature*) {}
void ExitPatrolMode__9CCreatureFv(Creature*) {}

void AdvanceApproachMode__9CCreatureFf(Creature* self) {
    ActorBase* actor = targetActor(self->target1312);
    if (!actor || IgnoreThisTarget__9CCreatureCFRC6CActor(self, actor)) {
        self->V111();
    } else {
        self->bodyScale = 1.0f;
        if (self->V144(1.0f))
            self->V105();
    }
}

void CCreature_ExitApproachMode(Creature*) {}
void ExitEvadeMode__9CCreatureFv(Creature*) {}
void ExitFlankMode__9CCreatureFv(Creature*) {}

void ExitAttackMode__9CCreatureFv(Creature* self) {
    self->scale908 = 1.0f;
    self->scale904 = 1.0f;
}

extern const float lbl_80284334, lbl_80284338;
const float lbl_80284334 = 1.0f;
const float lbl_80284338 = 0.0f;

void CommonStunSetup__9CCreatureFv(Creature*);
float YawTo__6CActorCFRC6CActor(Creature*, Creature*);

inline void facePlayer(Creature* self) {
    self->flags50 |= 2;
    self->rotation.Angles().y += YawTo__6CActorCFRC6CActor(self, Player__6CLevelCFi(self->level, 0));
}

void EnterStunnedMode__9CCreatureFv(Creature* self) {
    CommonStunSetup__9CCreatureFv(self);
    facePlayer(self);
    self->stunCount++;
}

void AdvanceStunnedMode__9CCreatureFf(Creature* self) {
    if (self->countdown.expired || (self->stunTime.IsUnlimited() && self->animationDone)) {
        if (self->IsDead()) {
            self->dying = true;
            self->V60();
        } else {
            self->V108();
        }
    }
}

void fn_802551F8(ActorList*, Creature*);

inline void resumeChase(Creature* self) {
    self->V116();
    self->bodyScale = 1.0f;
    self->value1308 = 0.0f;
    fn_802551F8(&self->level->targets, self);
}

void fn_801CEBB8(Creature* self) { resumeChase(self); }

void EnterStunFarMode__9CCreatureFv(Creature* self) {
    CommonStunSetup__9CCreatureFv(self);
    self->savedFriction = self->physics->friction;
    self->physics->friction = 1.5f;
    self->value1136 = -1.0f;
    facePlayer(self);
}

void AddPhysics__6CActorFv(ActorBase*);
void SetGravityEffect__6CActorFf(ActorBase*, float);

inline Physics* physics(Creature* self) {
    if (!self->physics)
        AddPhysics__6CActorFv(self);
    return self->physics;
}

void ExitStunFarMode__9CCreatureFv(Creature* self) {
    resumeChase(self);
    physics(self)->velocity.Zero();
    self->physics->friction = self->savedFriction;
    self->savedFriction = 0.0f;
}

void ExitStunHighMode__9CCreatureFv(Creature* self) {
    resumeChase(self);
    physics(self)->velocity.Zero();
    SetGravityEffect__6CActorFf(self, self->savedGravity);
    self->physics->friction = self->savedFriction;
    self->savedGravity = 0.0f;
    self->savedFriction = 0.0f;
}

int PlayAnyModeAnimationFrom__6CActorFi(Creature*, int);
float AnimationMultiplier__6CActorCFv(Creature*);
void setAnimationMultiplier(ActorBase*, int, float);

void EnterStunFuryMode__9CCreatureFv(Creature* self) {
    const float fast = 2.0f;
    CommonStunSetup__9CCreatureFv(self);
    PlayAnyModeAnimationFrom__6CActorFi(self, 8);
    self->savedAnimationSpeed = AnimationMultiplier__6CActorCFv(self);
    setAnimationMultiplier(self, 1, fast);
    self->timer776 = -1.0f;
}

void ExitStunFuryMode__9CCreatureFv(Creature* self) {
    resumeChase(self);
    setAnimationMultiplier(self, 1, self->savedAnimationSpeed);
}

void fn_801D3518(ActorTarget*, ActorBase*);
void Set__Q210CGeneralAi7CTargetFRC7vector3(ActorTarget*, const Vec3*);

void EnterRecoverMode__9CCreatureFv(Creature* self) {
    self->StartCountdown(self->recoverTime.Pick());
    fn_801D3518(&self->target, 0);
    self->bodyScale = 1.0f;
}

void AdvanceRecoverMode__9CCreatureFf(Creature* self) {
    self->bodyScale = 1.0f;
    if (self->countdown.expired || (self->recoverTime.IsUnlimited() && self->animationDone))
        self->V110();
}

void CCreature_ExitRecoverMode(Creature*) {}

void EnterTauntMode__9CCreatureFv(Creature* self) {
    self->StartCountdown(self->returnTime.Pick());
    fn_801D3518(&self->target, 0);
    self->word828++;
}

void AdvanceTauntMode__9CCreatureFf(Creature* self) {
    self->bodyScale = 1.0f;
    if (self->countdown.expired || (self->returnTime.IsUnlimited() && self->animationDone))
        self->V103();
}

void ExitTauntMode__9CCreatureFv(Creature*) {}
void ExitRetreatMode__9CCreatureFv(Creature*) {}

inline void setModeFinished(Creature* self, int finished) {
    bool hasMode = true;
    if (!self->mode)
        hasMode = false;
    if (hasMode)
        self->mode->finished = finished;
}

void CCreature_EnterReturnMode(Creature* self) {
    if (self->hasHome) {
        setModeFinished(self, 1);
        Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target, &self->home);
        Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target1368, &self->home);
    } else {
        Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target, &self->origin);
        Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target1368, &self->origin);
    }
    self->word824 = 0;
    self->word828 = 0;
}

void ExitReturnMode__9CCreatureFv(Creature* self) { ResetTargets__10CGeneralAiFv(self); }

void EnterDieMode__9CCreatureFv(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
    self->word824 = 0;
    self->word828 = 0;
    self->speedScale = 0.0f;
    self->speedRate = 0.0f;
    setModeFinished(self, 1);
}

void AdvanceDieMode__9CCreatureFf(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
    if (self->animationDone)
        self->V55();
}

void ExitDieMode__9CCreatureFv(Creature*) {}
void EnterTumbleMode__9CCreatureFv(Creature* self) { self->V183(); }
void AdvanceTumbleMode__9CCreatureFf(Creature* self) { self->V184(); }
void ExitTumbleMode__9CCreatureFv(Creature* self) { self->V185(); }
void EnterTurnAwayFromObstacleMode__9CCreatureFv(Creature*) {}

void AdvanceTurnAwayFromObstacleMode__9CCreatureFf(Creature* self) {
    const Vec3* point = &self->point1228;
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target1368, point);
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target, point);
    if (self->ModeTime() > 0.5f) {
        Level* level = self->level;
        ActorTarget* target = &self->target1312;
        fn_801D3518(target, Player__6CLevelCFi(level, 0));
        self->V103();
    }
}

void ExitTurnAwayFromObstacleMode__9CCreatureFv(Creature*) {}
int ChooseEvadeAnimationOverlay__9CCreatureFv(Creature*) { return 0; }
int ChooseFlankAnimationOverlay__9CCreatureFv(Creature*) { return 0; }
int ChooseApproachAnimationOverlay__9CCreatureFv(Creature*) { return 0; }

void __dt__16CSimpleAnimationFv(Overlay*, int);

inline void setOverlay(Creature* self, Overlay* overlay) {
    if (self->overlay)
        __dt__16CSimpleAnimationFv(self->overlay, 3);
    self->overlay = overlay;
}

void StopAnimationOverlay__9CCreatureFv(Creature* self) { setOverlay(self, 0); }

void CCreature_SetAnimationOverlayPlayListBegin(Creature* self, int* list) {
    self->overlayListBegin = list;
    self->overlayList = list;
}

void SetAnimationOverlayPlayListNext__9CCreatureFPCQ226CCreatureAnimationOverlays13CPlayListItem(Creature* self, int* list) {
    if (!list)
        self->overlayList = self->overlayListBegin;
    else
        self->overlayList = list;
}

void* __nw__FUi(unsigned int size);
Overlay* __ct__16CSimpleAnimationFv(void*);
Overlay* Start__26CCreatureAnimationOverlaysFR16CSimpleAnimationQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(int, Overlay*, int, float, int);
extern int CreatureAnimationOverlays__22_unnamed_Creature_cpp_;

bool PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(Creature* self, int animation, float blend, int flags) {
    bool playing = false;
    if (!animation) {
        setOverlay(self, 0);
        playing = true;
    } else {
        if (!self->overlay)
            setOverlay(self, __ct__16CSimpleAnimationFv(__nw__FUi(100)));
        Overlay* overlay = Start__26CCreatureAnimationOverlaysFR16CSimpleAnimationQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(CreatureAnimationOverlays__22_unnamed_Creature_cpp_, self->overlay, animation, blend, flags);
        if (overlay)
            playing = true;
        else
            setOverlay(self, overlay);
    }
    return playing;
}

int MovesTowardsTargetDuringAttack__9CCreatureCFv(Creature*) { return 1; }

void HandleRootTranslate__6CActorFRC7vector3(Creature*, const Vec3*);

void HandleRootTranslate__9CCreatureFRC7vector3(Creature* self, const Vec3& push) {
    Vec3 scaled = push;
    scaled *= self->pushScale;
    HandleRootTranslate__6CActorFRC7vector3(self, &scaled);
}

void RampUpMovementMultiplier__9CCreatureFf(Creature* self, float time) {
    if (time <= 0.0f) {
        self->pushScale = 1.0f;
        self->pushRate = 0.0f;
    } else {
        self->pushScale = minFloat(self->pushScale, 1.0f);
        self->pushRate = (1.0f - self->pushScale) / time;
    }
}

void fn_801CF6F0(Creature* self, const Creature* other) { self->range = other->range; }

extern unsigned char lbl_802A7D18;

int MakeNextInfrequentUpdateMask__9CCreatureFv() { return lbl_802A7D18++ & 31; }

int NumberOfReincarnationsLeft__9CCreatureCFv(const Creature* self) { return self->reincarnationsLeft; }
void CCreature_SetNumberOfReincarnationsLeft(Creature* self, int count) { self->reincarnationsLeft = count; }
int Next__6CActorCFv(const Creature* self) { return self->originatingActorId; }
void CCreature_SetOriginatingActorId(Creature* self, int id) { self->originatingActorId = id; }

extern const char lbl_802841B0[], lbl_802841A8[];

const char* fn_801CF788() { return lbl_802841B0; }

const char* fn_801CF794() { return lbl_802841A8; }

// The two creature classes built here, seen without their virtual functions so
// that the table pointer can be set.
struct PlainCreature : ActorBase {
    const void* modes;              // 608
    int words612[197];
    int word1400;
};
extern const void* const lbl_802C2188[];
extern const void* const lbl_802C1AE0[];
void fn_801C3840(PlainCreature*, const char*, const char*, const char*);
void __dt__9CCreatureFv(PlainCreature*, int);

PlainCreature* fn_801CF7A0(PlainCreature* self, const char* name, const char* geometry, const char* animation) {
    fn_801C3840(self, name, geometry, animation);
    self->modes = lbl_802C2188;
    return self;
}

void fn_801CF7DC(PlainCreature* self, int flags) {
    self->modes = lbl_802C2188;
    __dt__9CCreatureFv(self, flags);
}

PlainCreature* __ct__9CCreatureFPCcPCcPCc(PlainCreature* self, const char* name, const char* geometry, const char* animation) {
    fn_801C3840(self, name, geometry, animation);
    self->word1400 = 1;
    self->modes = lbl_802C1AE0;
    return self;
}

void fn_801CF850(PlainCreature* self, int flags) {
    self->modes = lbl_802C1AE0;
    __dt__9CCreatureFv(self, flags);
}

ActorBase* get__17safe_ptrCFv(const ActorPtr*);

ActorBase* fn_801CF880(const Creature* self) { return get__17safe_ptrCFv(&self->actor1196); }

void fn_801CF8A4(Creature* self, ActorBase* actor) { link__t8safe_ptr1Z6CActorP6CActor(&self->actor1196, actor); }

void SetTargets__10CGeneralAiFRC7vector3(Creature* self, const Vec3* point) {
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target1312, point);
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target1368, point);
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target, point);
}

void SetTargets__10CGeneralAiFP6CActor(Creature* self, ActorBase* actor) {
    fn_801D3518(&self->target1312, actor);
    fn_801D3518(&self->target1368, actor);
    fn_801D3518(&self->target, actor);
}
}
