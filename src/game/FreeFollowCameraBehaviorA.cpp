// Vexx (GJXP51) - FreeFollowCameraBehaviorA
// Range: 0x8020F0EC - 0x80213BB0.
#include "game/water_mesh_follow_types.hpp"

// Values that all free follow cameras start with.
struct FollowCameraParameters {
    float radius1;
    float radius2;                          // 4
    float radius3;                          // 8
    float radius4;                          // 12
    float unknown16;
    float distanceBelow;                    // 20
    float distanceAbove;                    // 24
    float unknown28;
    float unknown32;
    float unknown36;
    float unknown40;
    float unknown44;
    float unknown48;
    float unknown52;
};

extern "C" {
vector3 FocusActorPosition__18CThirdPersonCameraCFv(const CActor*);                 // FocusActorPosition__18CThirdPersonCameraCFv
void SetCollision__6CActorFfi(CActor*, float, int);
void AddSphereParts__18CCollisionGeometryFif(CCollisionGeometry*, float, int);  // AddSphereParts
void AddPhysics__6CActorFv(CActor*);
void SetMass__13CBasicPhysicsFf(CBasicPhysics*, float);
void SetCollides__6CActorFi(CActor*, int);
void reserve__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FUi(void*, unsigned int);              // reserve
void reserve__Q25x_std32vector_f_Q25x_std12allocator_f__FUi(void*, unsigned int);              // reserve

extern int lbl_8031F4A4[];                          // directions of the dome
extern int lbl_8031F4B4[];                          // distances of the dome points
extern FollowCameraParameters lbl_8030A0DC;
extern float lbl_802A63D4;                          // radius of the occlusion test
extern int kCollisionAvoidanceTypes;                            // collision mask of the occlusion test

float ActorWeight__25CFreeFollowCameraBehaviorFPC6CActor(const CFreeFollowCameraBehavior*, const CActor*);
vector3 AdjustMovementForOccludingGeometry__25CFreeFollowCameraBehaviorF7vector3(const CFreeFollowCameraBehavior*, const vector3 movement);
}

extern "C" void Initialize__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior*);

// 0x8020F0EC
CFreeFollowCameraBehavior::CFreeFollowCameraBehavior(const char* a, const char* b, const char* c) : CCameraBehavior(a, b, c) {
    Initialize__25CFreeFollowCameraBehaviorFv(this);
}

extern "C" {
extern const char lbl_8028A638[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028A664[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028A680[] = "Filename not saved in release builds.";

// 0x8020F154: Initialize
void Initialize__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    self->unknown1656[0] = 0;
    self->unknown768 = 0.0f;
    self->heightOffset = 0.0f;
    self->yawFlags = 0;
    self->unknown1804 = 0.0f;
    self->unknown1812 = 0.0f;
    self->unknown1816 = 0.0f;
    self->additionalRadius = 0.0f;
    self->desiredAdditionalRadius = 0.0f;
    self->lookatBlendTime = 0.0f;
    self->collisionCount = 0;
    self->ZeroRelativeVector();
    self->ZeroLookatVector();
    self->unknown1104 = 0.1f;
    if (Camera__15CCameraBehaviorCFv(self)) {
        self->lookatPrevious = Camera__15CCameraBehaviorCFv(self)->LookatPoint();
        self->lookatCurrent = Camera__15CCameraBehaviorCFv(self)->LookatPoint();
    } else {
        self->lookatPrevious.SetZero();
        self->lookatCurrent.SetZero();
    }
    self->followPull.SetZero();
    self->unknown1768 = 0;
    self->fixedHeight = 0;
    self->pullWeight = 0.0f;
    self->desiredPullWeight = 0.0f;
    self->unknown756 = 0.0f;
    self->unknown748 = 0.0f;
    self->unknown752 = 0.0f;
    self->yawSpeed = 0.0f;
    self->unknown764 = 0.0f;
    self->unknown1780.SetZero();
    self->unknown1792.SetZero();
    self->yawWanted = 0;
    self->desiredYaw = 0.0f;
    self->unknown1196 = lbl_8030A0DC.unknown44;
    self->unknown1200 = lbl_8030A0DC.unknown32;
    self->radius1 = lbl_8030A0DC.radius1;
    self->radius2 = lbl_8030A0DC.radius2;
    self->radius3 = lbl_8030A0DC.radius3;
    self->radius4 = lbl_8030A0DC.radius4;
    self->desiredRadius1 = lbl_8030A0DC.radius1;
    self->desiredRadius2 = lbl_8030A0DC.radius2;
    self->desiredRadius3 = lbl_8030A0DC.radius3;
    self->desiredRadius4 = lbl_8030A0DC.radius4;
    self->distanceBelow = lbl_8030A0DC.distanceBelow;
    self->distanceAbove = lbl_8030A0DC.distanceAbove;
    self->overrideAbove = self->overrideBelow = -1.0f;
    self->desiredBelow = self->distanceBelow;
    self->desiredAbove = self->distanceAbove;
    self->occludedTime = 0.0f;
    self->unknown1688 = 0.0f;
    self->unknown1676.SetZero();
    self->desiredLookatBlend = self->lookatBlend = 0.05f;
    self->verticalBlend = lbl_8030A0DC.unknown28;
    self->desiredVerticalBlend = lbl_8030A0DC.unknown28;
    self->followDistance = 10.0f;
    self->unknown620 = 0.0f;
    self->unknown624 = 0.0f;
    SetCollision__6CActorFfi(self, lbl_802A63D4, 0);
    AddSphereParts__18CCollisionGeometryFif(self->collision, 0.0f, 1);
    CCollisionPart* part = self->collision->parts[0];
    part->SetRadius(lbl_802A63D4);
    part->m_info.m_position = vector3(0.0f, 0.0f, 0.0f);
    part->m_isSolid = 1;
    part->m_isActive = 1;
    AddPhysics__6CActorFv(self);
    SetMass__13CBasicPhysicsFf(self->physics, 10.0f);
    self->physics->unknown12 = 0.0f;
    self->physics->unknown20 = 0.0f;
    self->physics->unknown24 = 0.01f;
    kCollisionAvoidanceTypes = _g_Game->collisionMasks->player | 0x102;
    SetCollides__6CActorFi(self, 1);
    self->ClearFlags(0x10);
    self->collisionMask = kCollisionAvoidanceTypes;
    self->unknown115 = 1;
    reserve__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FUi(lbl_8031F4A4, 1000);
    reserve__Q25x_std32vector_f_Q25x_std12allocator_f__FUi(lbl_8031F4B4, 1000);
}

extern const float lbl_8028A6C0 = 0.0f;

// 0x8020F4F4: removes the actors that are followed for a time
void RemoveAllActorsToKeepInView__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    for (FollowMap::iterator it = self->followed.begin(); it != self->followed.end();) {
        int remove = 0;
        if (Actor__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FRCQ35x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___8iterator(it)) {
            ActorToFollowInfo info = *FollowInfo(it);
            if (!info.temporary)
                remove = 1;
        }
        if (remove)
            it = self->followed.erase(it);
        else
            ++it;
    }
}

// 0x8020F628: ActorWeight
float ActorWeight__25CFreeFollowCameraBehaviorFPC6CActor(const CFreeFollowCameraBehavior* self, const CActor* actor) {
    float weight = 0.0f;
    if (GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor) {
        vector3 offset = actor->position;
        offset -= FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
        float full = self->followDistance * 0.4f;
        float distance = offset.Length();
        if (distance < self->followDistance) {
            if (distance < full) {
                weight = 1.0f;
            } else {
                float range = self->followDistance - full;
                float over = distance - full;
                weight = 1.0f - over / range;
            }
        }
    }
    return weight;
}

// 0x8020F748: UpdateActorsToKeepInViewWeights
void UpdateActorsToKeepInViewWeights__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    for (FollowMap::iterator it = self->followed.begin(); it != self->followed.end(); ++it) {
        ActorToFollowInfo* info = FollowInfo(it);
        float weight = 0.0f;
        float rate = 0.03f;
        if (!info->removed) {
            const CActor* actor = Actor__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FRCQ35x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___8iterator(it);
            if (!info->attenuated)
                weight = 1.0f;
            else if (actor)
                weight = ActorWeight__25CFreeFollowCameraBehaviorFPC6CActor(self, actor);
        } else {
            rate = 0.1f;
        }
        FloatBlend__FffRffi(info->weight, weight, info->weight, rate, 1);
    }
}

// 0x8020F860: CalculateActorsToKeepInViewPull
void CalculateActorsToKeepInViewPull__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    vector3 total(0.0f, 0.0f, 0.0f);
    vector3 pull(0.0f, 0.0f, 0.0f);
    int count = 0;
    if (GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor) {
        FollowMap::iterator it;
        for (it = self->followed.begin(); it != self->followed.end(); ++it) {
            ActorToFollowInfo* info = FollowInfo(it);
            if (info->attenuated) {
                count++;
                vector3 offset = info->position;
                offset -= FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
                offset *= info->weight;
                offset *= 0.5f;
                total += offset;
            }
        }
        if (count) {
            if (count > 1)
                total *= 2.0f / count;
            pull = total;
            pull.y *= 0.25f;
        }
    }
    self->followPull = LinearVector3Blend__FRC7vector3RC7vector3fi(self->followPull, pull, 0.2f, 1);
    self->followPull *= self->pullWeight;
}

// 0x8020FB00: ActorsToKeepInViewDebugInfo
void ActorsToKeepInViewDebugInfo__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    char text[56];
    FollowMap::iterator it;
    for (it = self->followed.begin(); it != self->followed.end(); ++it) {
        ActorToFollowInfo* info = FollowInfo(it);
        const CActor* actor = Actor__72CActorInfoList_6CActor_Q225CFreeFollowCameraBehavior17ActorToFollowInfo_FRCQ35x_std196list_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo__Q25x_std95allocator_Q25x_std74pair_17safe_ptr_6CActor__Q225CFreeFollowCameraBehavior17ActorToFollowInfo___8iterator(it);
        if (actor)
            x_sprintf__FPcPCce(text, "%s wt:%6.3f %s", actor->name, info->weight, info->attenuated ? "" : "NA");
        else
            x_sprintf__FPcPCce(text, "NULL wt:%6.3f %s", info->weight, info->attenuated ? "" : "NA");
    }
}

// 0x8020FC24: Radius2
float Radius2__25CFreeFollowCameraBehaviorCFv(const CFreeFollowCameraBehavior* self) {
    float radius = self->radius2;
    const CActor* focus = self->CameraFocusActor();
    if (focus && !self->followed.size()) {
        vector3 movement = FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
        movement -= focus->previousPosition;
        movement.y = 0.0f;
        if (movement.LengthSquared() <= 0.0f)
            radius = (self->radius3 - self->radius2) * 0.5f + self->radius2;
    }
    return radius + self->additionalRadius + self->unknown1816;
}

// 0x8020FD30: Radius3
float Radius3__25CFreeFollowCameraBehaviorCFv(const CFreeFollowCameraBehavior* self) {
    float radius = self->radius3;
    const CActor* focus = self->CameraFocusActor();
    if (focus && !self->followed.size()) {
        vector3 movement = FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
        movement -= focus->previousPosition;
        movement.y = 0.0f;
        if (movement.LengthSquared() <= 0.0f)
            radius = (self->radius3 - self->radius2) * 0.5f + self->radius2;
    }
    return radius + self->additionalRadius + self->unknown1816;
}

void fn_802164CC(CTerrainAvoidanceCone*, float, int, int, int);     // SetParameters
void SetBaseRadius__21CTerrainAvoidanceConeFf(CTerrainAvoidanceCone*, float);    // SetBaseRadius
void SetApexRadius__21CTerrainAvoidanceConeFf(CTerrainAvoidanceCone*, float);    // SetApexRadius
int GetAverageBasePoint__21CTerrainAvoidanceConeFR7vector3(CTerrainAvoidanceCone*, vector3&);  // GetAverageBasePoint
vector3 ForwardInWorld__6CActorCFv(const CActor*);
vector3 ZAxisInWorld__6CActorCFv(const CActor*);
const vector3& CurrentVelocity__6CActorCFv(const CActor*);
vector3 SourcePosition__10CCollisionCFv(const CCollision*);
float LineValueAtGivenX__Ffffff(float x0, float y0, float x1, float y1, float x);     // LineValueAtGivenX
extern const float lbl_8026D6B8;                    // time of one frame

// 0x8020FE3C: GetTAConeApex
vector3 GetTAConeApex__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    vector3 apex = self->lookatPrevious;
    if (Camera__15CCameraBehaviorCFv(self)) {
        apex = Camera__15CCameraBehaviorCFv(self)->LookatPoint();
        if (GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor) {
            vector3 from = static_cast<CActor*>(GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor)->position;
            CCollision collision;
            const CActor* focus;
            vector3 move = ForwardInWorld__6CActorCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor) *
                -(focus = GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor, CurrentVelocity__6CActorCFv(focus).Dot(ZAxisInWorld__6CActorCFv(focus)));
            if (move.LengthSquared() > 0.001f &&
                FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                    self->level, collision, 0, kCollisionAvoidanceTypes, from, move, 0.0f))
                apex = SourcePosition__10CCollisionCFv(&collision);
            else
                apex = from + move;
        }
    }
    return apex;
}

// 0x80210090: TAConeBaseRadius
float TAConeBaseRadius__25CFreeFollowCameraBehaviorCFv(const CFreeFollowCameraBehavior* self) {
    float radius = 0.85f;
    if (self->CameraFocusActor()) {
        float speed = Lesser(1.0f, self->CameraFocusActor()->Velocity().Length() / 6.0f);
        radius = 0.85f + speed * 0.65f;
    }
    return radius;
}

// 0x80210194: CalculateTerrainAvoidanceHintVector
int CalculateTerrainAvoidanceHintVector__25CFreeFollowCameraBehaviorFR7vector3RC7vector3f(CFreeFollowCameraBehavior* self, vector3& hint, const vector3& position, float) {
    const float scale = 0.25f;
    int found = 0;
    hint.SetZero();
    self->cone.level = self->level;
    self->cone.SetDebug(self->debug);
    fn_802164CC(&self->cone, 0.75f, 1, 5, 0);
    vector3 apex = GetTAConeApex__25CFreeFollowCameraBehaviorFv(self);
    self->cone.SetAxis(apex, position);
    float radius = TAConeBaseRadius__25CFreeFollowCameraBehaviorCFv(self);
    SetBaseRadius__21CTerrainAvoidanceConeFf(&self->cone, radius);
    SetApexRadius__21CTerrainAvoidanceConeFf(&self->cone, radius * 0.35f);
    vector3 point;
    switch (GetAverageBasePoint__21CTerrainAvoidanceConeFR7vector3(&self->cone, point)) {
    case 1:
        found = 1;
        hint = point;
        hint -= position;
        break;
    case 0: {
        found = 1;
        vector3 offset = point;
        offset -= position;
        hint = offset;
        break;
    }
    case 2:
        break;
    default:
        found = 0;
        break;
    }
    hint *= scale;
    return found;
}

extern const float lbl_8028A760 = 0.0f;

// 0x802103DC: TestForOcclusion
int TestForOcclusion__25CFreeFollowCameraBehaviorCFv(const CFreeFollowCameraBehavior* self) {
    if (self->CameraFocusActor() && !GetThirdPersonCamera__15CCameraBehaviorCFv(self)->IsLocked() && self->CameraFocusActor()->IsCollidable() &&
        Camera__15CCameraBehaviorCFv(self)->IsCollidable()) {
        CCollision collision;
        vector3 from = self->position;
        vector3 to = self->CameraFocusActor()->position;
        if (self->unknown1656[0] == 1) {
            vector3 swap = from;
            from = to;
            to = swap;
        }
        vector3 move = to;
        move -= from;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                self->level, collision, 0, kCollisionAvoidanceTypes, from, move, 0.0f))
            return 1;
    }
    return 0;
}

// 0x80210670: PointToFollow
vector3 PointToFollow__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    const CActor* focus = self->CameraFocusActor();
    vector3 point = Camera__15CCameraBehaviorCFv(self)->LookatPoint();
    if (self->followed.size())
        point = self->lookatCurrent;
    else if (focus)
        point = FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
    return point;
}

float CalculatePosBlendFromActorCameraDistance__25CFreeFollowCameraBehaviorCFf(const CFreeFollowCameraBehavior*, float);

// 0x80210778: CalculateDesiredPosition
vector3 CalculateDesiredPosition__25CFreeFollowCameraBehaviorFf(CFreeFollowCameraBehavior* self, float time) {
    vector3 desired;
    vector3 offset;
    vector3 position;
    vector3 follow = PointToFollow__25CFreeFollowCameraBehaviorFv(self);
    position = self->position;
    offset = self->position;
    offset.x -= follow.x;
    offset.y = 0.0f;
    offset.z -= follow.z;
    desired = self->position;
    float distance = offset.Length();
    if (distance == 0.0f) {
        vector3 away(0.0f, 0.0f, 1.0f);
        away += follow;
        return away;
    }
    offset.SetLength(self->DesiredDistanceFromFollowPoint(distance));
    desired = follow;
    desired += offset;
    desired.y = self->DesiredYCoordinate(follow.y, distance);
    float blend;
    if (self->followed.size())
        blend = 0.1f;
    else
        blend = CalculatePosBlendFromActorCameraDistance__25CFreeFollowCameraBehaviorCFf(self, distance);
    int ticks = static_cast<int>(time / lbl_8026D6B8);
    const vector3& start = self->position;
    float y = desired.y;
    desired.y = 0.0f;
    vector3 from = start;
    from.y = 0.0f;
    vector3 next = LinearVector3Blend__FRC7vector3RC7vector3fi(from, desired, blend, ticks);
    FloatBlend__FffRffi(start.y, y, next.y, self->verticalBlend, ticks);
    return next;
}

// 0x80210A90: DesiredPositionVerticalBlendSpeed
float DesiredPositionVerticalBlendSpeed__25CFreeFollowCameraBehaviorCFf(const CFreeFollowCameraBehavior* self, float difference) {
    float speed = lbl_8030A0DC.unknown28;
    if (self->unknown752 != 0.0f) {
        speed = 0.1f;
    } else if (self->Distance() < Radius2__25CFreeFollowCameraBehaviorCFv(self)) {
        speed = 0.1f;
    } else if (GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor) {
        if (static_cast<CActor*>(GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor)->Velocity().LengthSquared() > 0.01f) {
            if (difference > self->unknown1200) {
                if (difference < lbl_8030A0DC.unknown36)
                    speed = LineValueAtGivenX__Ffffff(self->unknown1200, lbl_8030A0DC.unknown28, lbl_8030A0DC.unknown36, lbl_8030A0DC.unknown40, difference);
                else
                    speed = lbl_8030A0DC.unknown40;
            } else if (difference < self->unknown1196) {
                if (difference > lbl_8030A0DC.unknown48)
                    speed = LineValueAtGivenX__Ffffff(self->unknown1196, lbl_8030A0DC.unknown28, lbl_8030A0DC.unknown48, lbl_8030A0DC.unknown52, difference);
                else
                    speed = lbl_8030A0DC.unknown52;
            }
        }
    }
    return speed;
}

// 0x80210BEC: CalculatePosBlendFromActorCameraDistance
float CalculatePosBlendFromActorCameraDistance__25CFreeFollowCameraBehaviorCFf(const CFreeFollowCameraBehavior* self, float distance) {
    if (distance < self->Radius1())
        return 1.0f;
    if (distance < Radius2__25CFreeFollowCameraBehaviorCFv(self)) {
        float blend = lbl_8030A0DC.unknown16;
        float slope = blend / (self->Radius1() - Radius2__25CFreeFollowCameraBehaviorCFv(self));
        return (distance - self->Radius1()) * slope + lbl_8030A0DC.unknown16;
    }
    if (distance < Radius3__25CFreeFollowCameraBehaviorCFv(self))
        return 0.0f;
    if (distance < self->Radius4()) {
        float blend = lbl_8030A0DC.unknown16;
        float slope = blend / (self->Radius4() - Radius3__25CFreeFollowCameraBehaviorCFv(self));
        return (distance - Radius3__25CFreeFollowCameraBehaviorCFv(self)) * slope;
    }
    return lbl_8030A0DC.unknown16;
}

// 0x80210D28: PivotPointForSpin
vector3 PivotPointForSpin__25CFreeFollowCameraBehaviorCFv(const CFreeFollowCameraBehavior* self) {
    vector3 pivot;
    const CThirdPersonCamera* camera = GetThirdPersonCamera__15CCameraBehaviorCFv(self);
    if (camera) {
        if (camera->focusActor) {
            pivot = FocusActorPosition__18CThirdPersonCameraCFv(camera);
            pivot.y += 0.5f;
        } else {
            pivot = camera->LookatPoint();
        }
    } else {
        pivot = Camera__15CCameraBehaviorCFv(self)->LookatPoint();
    }
    return pivot;
}

// 0x80210E54: TestForSpinBlocked
int TestForSpinBlocked__25CFreeFollowCameraBehaviorCFf(const CFreeFollowCameraBehavior* self, float angle) {
    int blocked = 0;
    vector3 pivot = self->CameraFocusActor()->position;
    vector3 target = RotateAboutPosition__15CCameraBehaviorCFRC7vector3RC7vector3RCf(self, self->position, pivot, angle);
    CCollision collision;
    vector3 from = pivot;
    vector3 move = target;
    move -= from;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            self->level, collision, self->CameraFocusActor(), kCollisionAvoidanceTypes, from, move, 0.15f)) {
        float twice = angle * 2.0f;
        target = RotateAboutPosition__15CCameraBehaviorCFRC7vector3RC7vector3RCf(self, self->position, pivot, twice);
        from = pivot;
        move = target;
        move -= from;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                self->level, collision, self->CameraFocusActor(), kCollisionAvoidanceTypes, from, move, 0.15f))
            blocked = 1;
    }
    return blocked;
}

// 0x802110AC: MovementDueToYawChange
vector3 MovementDueToYawChange__25CFreeFollowCameraBehaviorFff(const CFreeFollowCameraBehavior* self, float speed, float time) {
    vector3 movement(0.0f, 0.0f, 0.0f);
    if (time != 0.0f) {
        vector3 pivot = PivotPointForSpin__25CFreeFollowCameraBehaviorCFv(self);
        vector3 offset = self->position;
        offset -= pivot;
        movement = RotateAboutPosition__15CCameraBehaviorCFRC7vector3RC7vector3RCf(self, self->position, pivot, time * speed);
        movement -= self->position;
    }
    return movement;
}
}

// Room for the collision that a movement collects.
struct CCollisionSubspace {
    int unknown0[6];
    char* begin;                            // 24
    char* next;                             // 28
    char* end;                              // 32
    char data[4000];                        // 36
};

extern "C" {
extern float fMAX_OCCLUSION_TIME_ALLOWED;                          // time that the view may stay blocked
vector3 NewBruteForceOcclusionResolution__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior*);    // NewBruteForceOcclusionResolution
vector3 CalculateDesiredPositionVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior*);
float YawTo__6CActorCFRC7vector3(const CActor*, const vector3& point);
void Move__6CActorFR18CCollisionSubspace(CActor*, CCollisionSubspace&);

// 0x802111F4: DoNextPosition
void DoNextPosition__25CFreeFollowCameraBehaviorFf(CFreeFollowCameraBehavior* self, float time) {
    vector3 hint(0.0f, 0.0f, 0.0f);
    vector3 turned(0.0f, 0.0f, 0.0f);
    vector3 wanted = self->position;
    if (self->occludedTime > fMAX_OCCLUSION_TIME_ALLOWED) {
        self->unknown1676 = NewBruteForceOcclusionResolution__25CFreeFollowCameraBehaviorFv(self);
        if (self->unknown1676 == vector3(0.0f, 0.0f, 0.0f))
            return;
        const vector3& place = self->position;
        self->unknown1688 = self->unknown1692 = (self->unknown1676 - place).Length() / 5.0f;
        self->occludedTime = 0.0f;
    }
    if (self->unknown1688 > 0.0f) {
        self->unknown1688 -= time;
        const vector3& place = self->position;
        vector3 move = self->unknown1676 - place;
        float amount = 1.0f - self->unknown1688 / self->unknown1692;
        wanted += move * amount;
        if (move.Length() < 0.005)
            self->unknown1688 = 0.0f;
    } else {
        if (self->maintainingRelativeVector)
            wanted = CalculateDesiredPositionVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFv(self);
        else
            wanted = CalculateDesiredPosition__25CFreeFollowCameraBehaviorFf(self, time);
    }
    wanted += self->unknown1780;
    turned = MovementDueToYawChange__25CFreeFollowCameraBehaviorFff(self, time, self->yawSpeed);
    if (Camera__15CCameraBehaviorCFv(self)->IsCollidable() && self->CameraFocusActor()) {
        if (!CalculateTerrainAvoidanceHintVector__25CFreeFollowCameraBehaviorFR7vector3RC7vector3f(self, hint, wanted, time))
            hint.SetZero();
    }
    wanted += hint;
    if (GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor) {
        const float push = 0.1f;
        const CActor* leader = GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor;
        vector3 heading = leader->Velocity();
        heading.y = 0.0f;
        float speed = heading.Length();
        if (speed > 0.001f) {
            heading /= speed;
            vector3 direction = wanted - FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
            direction.Normalize();
            float amount = Greater(0.0f, direction.Dot(heading));
            const CActor* focus = GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor;
            float side = YawTo__6CActorCFRC7vector3(focus, FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self)) + direction) > 0.0f ? -1.0f : 1.0f;
            vector3 across = direction.Cross(vector3(0.0f, 1.0f, 0.0f));
            wanted += across * push * amount * side;
        }
    }
    vector3 movement = wanted;
    movement -= self->position;
    movement += turned;
    self->unknown1808 = 0;
    if ((self->unknown748 != 0.0f || self->unknown752 != 0.0f) && (self->yawFlags & 2))
        movement = AdjustMovementForOccludingGeometry__25CFreeFollowCameraBehaviorF7vector3(self, movement);
    if (self->IsCollidable() && self->unknown1688 <= 0.0f) {
        CCollision collision;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                self->level, collision, 0, kCollisionAvoidanceTypes, FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self)),
                movement + self->position - FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self)), 0.1f))
            return;
    }
    self->collisionCount = 0;
    vector3& total = self->movement;
    total += movement;
    vector3 before = self->position;                    // the original keeps this copy, nothing reads it
    self->lastMovement = movement;
    CCollisionSubspace subspace;
    subspace.begin = subspace.data;
    subspace.next = subspace.data;
    subspace.end = subspace.data + sizeof(subspace.data);
    Move__6CActorFR18CCollisionSubspace(self, subspace);
    if (self->debug) {
        char text[64];
        x_sprintf__FPcPCce(text, "FF Collisions : %d", self->collisionCount);
    }
}

vector3 FocusActorTrackingPosition__18CThirdPersonCameraFv(const CActor*);                 // position that the camera looks at

// 0x80211BE8: AdjustMovementForOccludingGeometry
vector3 AdjustMovementForOccludingGeometry__25CFreeFollowCameraBehaviorF7vector3(const CFreeFollowCameraBehavior* self, const vector3 movement) {
    const CThirdPersonCamera* camera = Camera__15CCameraBehaviorCFv(self);
    vector3 adjusted = movement;
    vector3 from = camera->LookatPoint();
    vector3 move = self->position;
    move += adjusted;
    move -= from;
    CCollision collision;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            self->level, collision, 0, kCollisionAvoidanceTypes, from, move, lbl_802A63D4)) {
        adjusted = SourcePosition__10CCollisionCFv(&collision);
        if (self->IsWithinRadius1((adjusted - camera->LookatPoint()).Length()))
            return movement;
        adjusted -= self->position;
    }
    return adjusted;
}

// 0x80211E08: UpdateLookatYBlend
void UpdateLookatYBlend__25CFreeFollowCameraBehaviorFf(CFreeFollowCameraBehavior* self, float time) {
    const CActor* focus = GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor;
    if (focus) {
        float y = 0.0f;
        NormalizedScreenCoordinates(Camera__15CCameraBehaviorCFv(self), FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self)), 0, &y, 1.0f, 1.0f);
        int outside = 1;
        if (y < 1.0f && y > -0.9f)
            outside = 0;
        float weight = y;
        weight *= weight;
        weight *= weight;
        if (outside) {
            self->desiredLookatBlend = Greater(weight * 0.5f, self->desiredLookatBlend);
            self->lookatBlendTime = 1.0f;
        } else if (self->lookatBlendTime <= 0.0f) {
            self->desiredLookatBlend = 0.01f;
        } else if (Absolute(focus->Velocity().y) < 0.001f) {
            self->lookatBlendTime -= time;
        }
    } else {
        self->desiredLookatBlend = 0.5f;
    }
    if (self->unknown1804 > 0.0f)
        self->desiredLookatBlend = self->unknown1804;
    FloatBlend__FffRffi(self->lookatBlend, self->desiredLookatBlend, self->lookatBlend, 0.03f, 1);
    self->lookatBlend = Greater(0.0f, Lesser(1.0f, self->lookatBlend));
}

// 0x80212000: AverageNonAttenuatedActorsToFollow
vector3 fn_80212000(CFreeFollowCameraBehavior* self) {
    vector3 center(0.0f, 0.0f, 0.0f);
    int count = 0;
    FollowMap::iterator it = self->followed.begin();
    for (; it != self->followed.end(); ++it) {
        ActorToFollowInfo* info = FollowInfo(it);
        if (!info->attenuated) {
            count++;
            center += info->position;
        }
    }
    if (count)
        center /= count;
    vector3 average = center;
    for (it = self->followed.begin(); it != self->followed.end(); ++it) {
        ActorToFollowInfo* info = FollowInfo(it);
        if (!info->attenuated) {
            vector3 offset = info->position;
            offset -= average;
            offset *= info->weight;
            average += offset;
        }
    }
    return average;
}

// 0x8021227C: CalculateCurrentDefaultLookatPosition
void CalculateCurrentDefaultLookatPosition__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    vector3 point = Camera__15CCameraBehaviorCFv(self)->LookatPoint();
    if (self->followed.size()) {
        if (self->CameraFocusActor()) {
            vector3 center = const_cast<CActor*>(self->CameraFocusActor())->FollowPosition();
            point = center;
            for (FollowMap::iterator it = self->followed.begin(); it != self->followed.end(); ++it) {
                ActorToFollowInfo* info = FollowInfo(it);
                if (!info->attenuated) {
                    vector3 offset = info->position;
                    offset -= center;
                    offset *= info->weight * 0.5f;
                    point += offset;
                }
            }
        } else {
            point = fn_80212000(self);
        }
    } else if (self->CameraFocusActor()) {
        point = FocusActorTrackingPosition__18CThirdPersonCameraFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self));
    }
    if (!(Camera__15CCameraBehaviorCFv(self)->cameraFlags & 16))
        FloatBlend__FffRffi(self->lookatPrevious.y, point.y, point.y, self->lookatBlend, 1);
    self->lookatPrevious = point;
}
}

struct CCollisionResponse {
    int unknown0;
    int unknown4[2];
    vector3 movement;                       // 12
    int handled;                            // 24
};

extern "C" {
extern const char lbl_8028A808[] = "FFollow(Ave)";

void HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse(CActor*, CActor&, CCollision&, CCollisionResponse&);
void GetBouncedMovement__10CCollisionCFR7vector3(const CCollision*, vector3&);
vector3 WorldDirection__6CActorCFRC7vector3(const CActor*, const vector3&);
extern CDebugI lbl_80309C0C;

// 0x8021256C: HandleCollisionToActor
void HandleCollisionToActor__25CFreeFollowCameraBehaviorFR6CActorR10CCollisionR18CCollisionResponse(CFreeFollowCameraBehavior* self, CActor& other, CCollision& collision, CCollisionResponse& response) {
    HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse(self, other, collision, response);
    vector3 movement;
    GetBouncedMovement__10CCollisionCFR7vector3(&collision, movement);
    const vector3& normal = collision.m_contact.m_normal;
    float along = movement.Dot(normal);
    movement += normal * (along * 0.0f - along);
    if (movement.Dot(self->lastMovement) >= 0.0f) {
        response.handled = 1;
        response.movement = movement;
    } else {
        response.handled = 1;
        response.movement.SetZero();
        response.unknown0 = 0;
    }
    self->collisionCount++;
    self->lastCollision = collision;
}

// 0x802126EC: UpdateYawSpeed
void UpdateYawSpeed__25CFreeFollowCameraBehaviorFff(CFreeFollowCameraBehavior* self, float time, float input) {
    float speed = 0.0f;
    if (self->yawWanted) {
        int turning = 1;
        vector3 offset = self->position;
        offset -= Camera__15CCameraBehaviorCFv(self)->LookatPoint();
        float yaw = x_ModAngle2__Ff(offset.Yaw());
        float difference = x_ModAngle2__Ff(x_ModAngle2__Ff(self->desiredYaw) - yaw);
        speed = 8.72664642f;
        if (Absolute(difference) < 0.05f) {
            self->yawWanted = 0;
            speed = 0.0f;
            turning = 0;
        } else if (Absolute(difference) < 1.57079637f) {
            speed *= FloatCosBlend__Fffff(0.0f, 1.0f, Absolute(difference), 1.57079637f);
            turning = 0;
        }
        if (difference < 0.0f)
            speed = -speed;
        FloatBlend__FffRffi(self->yawSpeed, speed, self->yawSpeed, turning ? 0.15f : 1.0f, static_cast<int>(time / lbl_8026D6B8));
        if ((self->yawFlags & 1) && TestForSpinBlocked__25CFreeFollowCameraBehaviorCFf(self, speed * 0.25f))
            self->yawWanted = 0;
    } else {
        if (Camera__15CCameraBehaviorCFv(self)->CanTurn() && self->CameraFocusActor() && !self->maintainingRelativeVector)
            speed = self->unknown748 * input;
        else
            speed = 0.0f;
        if (speed != 0.0f && TestForSpinBlocked__25CFreeFollowCameraBehaviorCFf(self, speed * 0.15f))
            speed = 0.0f;
        if (speed != 0.0f && self->yawSpeed == 0.0f)
            Camera__15CCameraBehaviorCFv(self)->TurnedByUser();
        FloatBlend__FffRffi(self->yawSpeed, speed, self->yawSpeed, 0.75f, static_cast<int>(time / lbl_8026D6B8));
    }
    if (self->debug)
        PrintToScreen(lbl_80309C0C, 10.0f, 360.0f, "Des. Yaw Spd : %6.3f", self->yawSpeed);
}
}

inline void CFreeFollowCameraBehavior::CalculateCommonDeltas() {
    toLookatPoint = Camera__15CCameraBehaviorCFv(this)->LookatPoint();
    toLookatPoint -= position;
    forward = toLookatPoint;
    forward.y = 0.0f;
    unknown744 = forward.Length();
}
inline void CFreeFollowCameraBehavior::UpdatePositionVerticalBlendSpeed() {
    const vector3& place = position;
    vector3 follow = PointToFollow__25CFreeFollowCameraBehaviorFv(this);
    desiredVerticalBlend = DesiredPositionVerticalBlendSpeed__25CFreeFollowCameraBehaviorCFf(this, place.y - follow.y);
    FloatBlend__FffRffi(verticalBlend, desiredVerticalBlend, verticalBlend, 0.1f, 1);
}

extern "C" {
extern const float lbl_8028A85C = 0.1f;

void EnableNoCameraCollisionFaceFlags(CCameraBehavior*);
void DisableNoCameraCollisionFaceFlags__15CCameraBehaviorFv(CCameraBehavior*);                 // DisableNoCameraCollisionFaceFlags
void Update__15CCameraBehaviorFf(CCameraBehavior*, float time);     // Update__15CCameraBehaviorFf
void HandleUserInducedMovementEnding__14CBlendedCameraFv(CActor* camera);                   // HandleUserInducedMovementEnding__14CBlendedCameraFv
void fn_80215500(CFreeFollowCameraBehavior*);
int fn_80215428(const CFreeFollowCameraBehavior*);  // JustFinishedUserInducedSpin
void fn_80213328(CFreeFollowCameraBehavior*);
void CalculateUserDesiredYOffset__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior*, float time);
extern float lbl_802A6438;                          // degrees that the user can turn in a second

// 0x80212A38: Update
void Update__25CFreeFollowCameraBehaviorFf(CFreeFollowCameraBehavior* self, float time) {
    float extra = self->unknown756 != 0.0f ? time - self->unknown756 : 0.0f;
    if (extra > 0.005f)
        time = self->unknown756 + extra * 0.05f;
    self->CalculateCommonDeltas();
    SetCollides__6CActorFi(self, Camera__15CCameraBehaviorCFv(self)->IsCollidable());
    EnableNoCameraCollisionFaceFlags(self);
    Update__15CCameraBehaviorFf(self, time);
    self->UpdatePositionVerticalBlendSpeed();
    self->MarkActorsToBeEnded();
    self->RemoveEndedActorsToKeepInView();
    UpdateActorsToKeepInViewWeights__25CFreeFollowCameraBehaviorFv(self);
    self->UpdateActorsToKeepInViewPositions();
    if (self->unknown1768)
        ActorsToKeepInViewDebugInfo__25CFreeFollowCameraBehaviorFv(self);
    self->BlendActorPullWeightTowardDesired();
    self->BlendAdditionalRadiusTowardsDesired();
    fn_80215500(self);
    if (self->debug)
        fs__FPCce("User Add. Rad. : %6.3f", self->unknown1816);
    UpdateLookatYBlend__25CFreeFollowCameraBehaviorFf(self, time);
    CalculateCurrentDefaultLookatPosition__25CFreeFollowCameraBehaviorFv(self);
    CalculateActorsToKeepInViewPull__25CFreeFollowCameraBehaviorFv(self);
    self->CalculateDesiredAdditionalRadius();
    self->CalculateCurrentFinalLookatPosition();
    if (GetThirdPersonCamera__15CCameraBehaviorCFv(self)->unknown1812 & 2) {
        const float near = 4.0f;
        vector3 offset = FocusActorPosition__18CThirdPersonCameraCFv(GetThirdPersonCamera__15CCameraBehaviorCFv(self)) - self->position;
        int close = offset.LengthSquared() < near;
        if (time != 0.0f) {
            int occluded = TestForOcclusion__25CFreeFollowCameraBehaviorCFv(self);
            if (self->unknown1688 <= 0.0f && (occluded || close)) {
                self->occludedTime += time;
                PrintToScreen(lbl_80309C0C, 10.0f, 320.0f, "Occluded time:%6.3f", self->occludedTime);
            } else {
                self->occludedTime = 0.0f;
            }
            if (!occluded) {
                if (!self->unknown1656[0])
                    self->unknown1656[0] = 1;
                else
                    self->unknown1656[0] = 0;
            }
            UpdateYawSpeed__25CFreeFollowCameraBehaviorFff(self, time, lbl_802A6438 * 0.0174532924f);
            CalculateUserDesiredYOffset__25CFreeFollowCameraBehaviorFv(self, time);
        }
        if (self->TimeScale() * self->unknown652 != 0.0f)
            DoNextPosition__25CFreeFollowCameraBehaviorFf(self, time);
        self->AdvanceRadii();
        self->AdvanceVerticalDifferenceRangeExtents();
        AddPositionToCamera__15CCameraBehaviorFRC7vector3Q214CBlendedCamera17ePositionPriorityiPc(self, self->position, 1, 0, "FFollow");
        if (fn_80215428(self))
            HandleUserInducedMovementEnding__14CBlendedCameraFv(Camera__15CCameraBehaviorCFv(self));
    }
    DisableNoCameraCollisionFaceFlags__15CCameraBehaviorFv(self);
    self->unknown1780 = LinearVector3Blend__FRC7vector3RC7vector3fi(self->unknown1780, self->unknown1792, 0.1f, 1);
    self->unknown1792.SetZero();
    self->unknown756 = time;
    self->unknown764 = self->yawSpeed;
    fn_80213328(self);
    AddLookAtPosition__14CBlendedCameraFRC7vector3fQ214CBlendedCamera17ePositionPriorityiPCc(Camera__15CCameraBehaviorCFv(self), self->lookatCurrent, 1.0f, 1, 0, lbl_8028A808);
    self->unknown1804 = 0.0f;
}

// 0x80213328: AdjustLookatToAvoidCameraFlip
void fn_80213328(CFreeFollowCameraBehavior* self) {
    if (GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor) {
        const vector3& place = self->position;
        const vector3& ahead = self->forward;
        vector3 lookat = self->lookatCurrent;
        lookat -= place;
        lookat.y = 0.0f;
        if (ahead.Dot(lookat) < 0.0f) {
            vector3 focus = static_cast<CActor*>(GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor)->position;
            focus.x -= place.x;
            focus.z -= place.z;
            focus.y = 0.0f;
            if (focus.Dot(ahead) > 0.0f)
                self->lookatCurrent = Camera__15CCameraBehaviorCFv(self)->LookatPoint();
        }
    }
}

// 0x802134AC: CalculateUserDesiredYOffset
void CalculateUserDesiredYOffset__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self, float time) {
    const float highest = 5.0f;
    const float lowest = -3.3f;
    const float speed = 10.0f;
    if (self->unknown752 != 0.0f && !self->unknown1808) {
        if (self->unknown752 < 0.0f) {
            float step = time * speed;
            self->unknown768 = Lesser(highest, self->unknown768 + step * Absolute(self->unknown752));
        } else {
            float step = time * speed;
            self->unknown768 = Greater(lowest, self->unknown768 - step * Absolute(self->unknown752));
        }
        Camera__15CCameraBehaviorCFv(self)->cameraFlags |= 64;
    }
    self->heightOffset = self->unknown768;
}

// 0x80213590: CalculateDesiredPositionVectorRelativeToFocusActor
vector3 CalculateDesiredPositionVectorRelativeToFocusActor__25CFreeFollowCameraBehaviorFv(CFreeFollowCameraBehavior* self) {
    const CActor* focus = GetThirdPersonCamera__15CCameraBehaviorCFv(self)->focusActor;
    self->UpdateDesiredTurn();
    self->UpdateDesiredYOffset();
    vector3 offset = self->position;
    offset -= focus->position;
    vector3 wanted = WorldDirection__6CActorCFRC7vector3(focus, self->relativeVector);
    wanted.RotateY(self->relativeTurn);
    // The game builds the end point and both colours, but the drawing itself is not in this version.
    if (self->debug) {
        vector3 end = focus->position;
        end += wanted;
        xcolor lineColor(255, 0, 0);
        xcolor pointColor(255, 0, 0);
    }
    vector3 current = offset;
    if (!current.Normalize())
        current = wanted;
    float cosine = current.Dot(wanted);
    float angle = x_acos__Ff(cosine);
    float amount = Greater(0.0f, Lesser(1.0f, 1.0f - Greater(0.0f, cosine)));
    vector3 axis = current.Cross(wanted);
    quaternion turn(axis, angle * (self->unknown1104 * amount));
    offset.SetLength(self->relativeDistance);
    vector3 position = turn * offset;
    position.y += self->relativeHeight;
    position += focus->position;
    return position;
}

extern const float lbl_8028A8F4 = 0.0f;
}
