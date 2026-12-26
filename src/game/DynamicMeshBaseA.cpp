// Vexx (GJXP51) - DynamicMeshBaseA
// Range: 0x80209018 - 0x8020C050.
#include "game/blend_backdrop_hud_types.hpp"
extern const char lbl_80289D80[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80289DAC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80289DC8[40] = "Filename not saved in release builds.";
struct MeshMaterial {
    int unknown0[5];
    unsigned int flags;             // 20
};
struct MaterialManager {
    char unknown0[5136];
    MeshMaterial* materials[1];     // 5136
    void SetFlags(int index, unsigned int flags) {
        if (index >= 0) {
            MeshMaterial* material = materials[index];
            if (material)
                material->flags |= flags;
        }
    }
    void ClearFlags(int index, unsigned int flags) {
        if (index >= 0) {
            MeshMaterial* material = materials[index];
            if (material)
                material->flags &= ~flags;
        }
    }
};
struct view;

extern "C" {
extern void* __vt__16CDynamicMeshBase[];
extern ResourceTable* gMorphResourceManager;
extern MaterialManager* _g_pMaterialManager;
extern int (*_STDIO_FileExists)(const char*);
void ReportSeriousError__5CGameFPCce(CGame*, const char*, ...);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
void GetDataFileName__5CGameCFPCcPc(const CGame*, const char*, char*);
view* ENG_GetActiveView__Fv();
int SphereInView__4viewFQ24view6systemRC7vector3f(view*, int, const vector3&, float);
int SphereOnViewFrustum__4viewFQ24view6systemRC7vector3f(view*, int, const vector3&, float);
void __dt__5CMeshFv(CDynamicMeshBase*, int);
float GetAnimationDuration__5CMeshCFi(const CMesh*, int index);
void Update__Q25Morph10CLayerDataFf(MorphLayer*, float time);
void Reset__Q25Morph11CMorphTableFv(MorphTable*);
void reserve__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUi(x_std::vector<HandleD>*, unsigned int);
HandleD LoadResource__40TResourceManager_Q25Morph12CMorphStream_FPCc(ResourceTable*, const char*);
void push_back__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRC39TResourceHandle_Q25Morph12CMorphStream_(x_std::vector<HandleD>*, const HandleD&);
int FindResource__40TResourceManager_Q25Morph12CMorphStream_CFPCc(ResourceTable*, const char*);
void Initialize__16CDynamicMeshBaseFv(CDynamicMeshBase*);
void SetInitialAnim__16CDynamicMeshBaseFv(CDynamicMeshBase*);
void SetupNextAnim__16CDynamicMeshBaseFf(CDynamicMeshBase*, float);
void UpdateMorphs__16CDynamicMeshBaseFf(CDynamicMeshBase*, float);
BlendCurve GetBlendEval__16CDynamicMeshBaseCFQ25CMesh10eBlendType(const CDynamicMeshBase*, int type);
float BlendEvalLinear__16CDynamicMeshBaseFf(float);
}

// 0x80209018
CDynamicMeshBase::CDynamicMeshBase(MeshResource* resource_) : CMesh(resource_), resource(resource_) {
    Initialize__16CDynamicMeshBaseFv(this);
    if (resource)
        reserve__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUi(&resource->morphs, 30);
}

extern "C" {
// 0x802091D4: destructor
void __dt__16CDynamicMeshBaseFv(CDynamicMeshBase* self, int flags) {
    *reinterpret_cast<void***>(&self->unknown40[48]) = __vt__16CDynamicMeshBase;
    delete[] self->poses[0];
    self->poses[1] = 0;
    self->poses[0] = 0;
    delete[] self->unknown524;
    self->unknown524 = 0;
    self->hotPoints = 0;
    delete[] self->hotPointMatrices;
    self->hotPointMatrices = 0;
    delete[] self->overrides;
    self->overrides = 0;
    delete self->morphTable;
    self->morphTable = 0;
    delete[] self->morphData;
    self->morphData = 0;
    delete[] self->morphLayers;
    self->morphLayers = 0;
    Initialize__16CDynamicMeshBaseFv(self);
    __dt__5CMeshFv(self, flags);
}

// 0x802092D4: Initialize
void Initialize__16CDynamicMeshBaseFv(CDynamicMeshBase* self) {
    self->options = 0;
    self->current = -1;
    self->count = 0;
    self->secondCurrent = -1;
    self->secondCount = 0;
    self->startTimes[0] = 0.0f;
    self->startTimes[1] = 0.0f;
    self->waitForEnd = 0;
    self->state = 0;
    self->loops[0] = 0;
    self->loops[1] = 0;
    self->started = 0;
    self->blendTime = 0.0f;
    self->blendLength = 0.0f;
    self->poseBlend = 1.0f;
    self->blending = 0;
    self->blend = 0.0f;
    self->curve = 0;
    self->time = 0.0f;
    self->lastTime = 0.0f;
    self->secondTime = 0.0f;
    self->secondLastTime = 0.0f;
    self->rootPosition.SetZero();
    self->lastRootPosition.SetZero();
    self->rootMovement.SetZero();
    self->rootRotation.SetIdentity();
    self->toPose = 1;
    self->poses[1] = 0;
    self->poses[0] = 0;
    self->fromPose = 0;
    self->unknown524 = 0;
    self->unknown528.SetZero();
    self->offset.SetZero();
    self->lastOffset.SetZero();
    self->root.SetIdentity();
    self->hotPointCount = 0;
    self->hotPoints = 0;
    self->hotPointMatrices = 0;
    self->control.index = -1;
    self->control.mode = 0;
    self->secondControl.index = -1;
    self->secondControl.mode = 0;
    self->current = 0;
    self->count = 1;
    self->requests[0].index = 0;
    self->current = -1;
    self->count = 0;
    self->startTimes[0] = 0.0f;
    self->startTimes[1] = 0.0f;
    self->secondCurrent = -1;
    self->secondCount = 0;
    self->curve = BlendEvalLinear__16CDynamicMeshBaseFf;
    self->overrides = 0;
    self->unknown528.Set(0.0f, 0.0f, 0.0f);
    self->speedRange[0] = 1.0f;
    self->speedRange[1] = 1.0f;
    self->secondSpeedRange[0] = 1.0f;
    self->secondSpeedRange[1] = 1.0f;
    self->unknown656 = 1.0f;
    self->unknown660 = 1.0f;
    self->morphTable = 0;
    self->morphData = 0;
    self->activeMorphs = 0;
    self->morphLayers = 0;
}

// 0x802094A4: InitBlendStream
void InitBlendStream__16CDynamicMeshBaseFv(CDynamicMeshBase* self) {
    int count = self->resource->boneCount;
    BonePose* poses = new BonePose[count * 2];
    self->poses[0] = poses;
    self->poses[1] = poses + count;
    for (int i = 0; i < count; ++i) {
        self->poses[0][i].rotation.SetIdentity();
        self->poses[0][i].translation.SetZero();
        self->poses[1][i].rotation.SetIdentity();
        self->poses[1][i].translation.SetZero();
    }
}

// 0x802095D0: GetHotPoint
void GetHotPoint__16CDynamicMeshBaseCFiR7matrix4(const CDynamicMeshBase* self, int index, matrix4& out) {
    const HotPoint& point = self->hotPoints[index];
    if (point.bone != -1) {
        out = self->hotPointMatrices[index];
        out.Translate(TransformByBindMatrix__Q24Anim9CSkeletonCFiRC7vector3(self->resource->Skeleton(), point.bone, point.offset));
    } else {
        out = self->hotPointMatrices[index];
    }
}

// 0x802097B8: GetCollisionHotPoint
void GetCollisionHotPoint__16CDynamicMeshBaseCFiR7matrix4(const CDynamicMeshBase* self, int index, matrix4& out) {
    const HotPoint& point = self->hotPoints[index];
    if (point.bone != -1) {
        GetBindMatrix__Q24Anim9CSkeletonCFiR7matrix4(self->resource->Skeleton(), point.bone, out);
        out.Translate(point.offset);
        MoveInto(out, self->hotPointMatrices[index]);
    } else {
        out = self->hotPointMatrices[index];
    }
}

// 0x802099C8: SetAnimation
void SetAnimation__16CDynamicMeshBaseFRC9CAnimData(CDynamicMeshBase* self, const AnimationRequest& request) {
    if (!self->AnimationCount())
        return;
    self->current = 0;
    self->count = 1;
    self->requests[0] = request;
    switch (request.mode) {
    case 2:
    case 3:
    case 6:
    case 7: {
        const AnimationStream* stream = self->Animation(request.index);
        self->startTimes[0] = stream->duration - 1.0f / stream->frameRate;
        break;
    }
    default:
        self->startTimes[0] = 0.0f;
        break;
    }
    self->secondCount = 0;
    if (!self->started) {
        self->secondRequests[0].blendCurve = 0;
        self->requests[0].blendCurve = 0;
        SetInitialAnim__16CDynamicMeshBaseFv(self);
        self->started = 1;
    }
}

// 0x80209B54: SetAnimation with a list. All but the last one wait for their end.
void SetAnimation__16CDynamicMeshBaseFRCQ25x_std50vector_9CAnimData_Q25x_std21allocator_9CAnimData__(CDynamicMeshBase* self, const x_std::vector<AnimationRequest>& list) {
    if (!self->AnimationCount())
        return;
    for (unsigned int i = 0; i < list.size(); ++i) {
        self->requests[i] = RequestAt(list, i);
        if (i < list.size() - 1) {
            self->requests[i].flags |= 1;
            switch (self->requests[i].mode) {
            case 0:
                self->requests[i].mode = 1;
                break;
            case 1:
                break;
            case 2:
                self->requests[i].mode = 3;
                break;
            case 3:
                break;
            case 4:
                self->requests[i].mode = 5;
                break;
            case 5:
                break;
            case 6:
                self->requests[i].mode = 7;
                break;
            }
        }
    }
    self->current = 0;
    self->count = list.size();
    self->startTimes[0] = 0.0f;
    self->secondCount = 0;
    if (!self->started) {
        self->secondRequests[0].blendCurve = 0;
        self->requests[0].blendCurve = 0;
    }
}

// 0x80209D04: SetInitialAnim
void SetInitialAnim__16CDynamicMeshBaseFv(CDynamicMeshBase* self) {
    if (self->current == -1)
        return;
    const AnimationStream* stream = self->Animation(self->requests[self->current].index);
    vector3 translation;
    GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, 0, translation);
    self->poses[0][0].translation = self->poses[1][0].translation = Point(translation);
    self->rootPosition = vector3(translation);
    {
        quaternion rotation;
        GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(stream, 0, 0, rotation);
        self->poses[0][0].rotation = self->poses[1][0].rotation = rotation;
    }
    self->rootRotation = self->poses[0][0].rotation;
    self->started = 1;
    SetupNextAnim__16CDynamicMeshBaseFf(self, 0.0f);
}

// 0x80209F10: Update. Gives the times of the playing animation before and after.
void Update__16CDynamicMeshBaseFf(CDynamicMeshBase* self, float time, float& before, float& after) {
    if (!self->AnimationCount() || (self->control.index == -1 && self->current == -1)) {
        before = after = 0.0f;
        return;
    }
    vector3 remove(0.0f, 0.0f, 0.0f);
    vector3 secondRemove(0.0f, 0.0f, 0.0f);
    if (self->control.index != -1)
        remove = self->control.remove;
    if (self->secondControl.index != -1)
        secondRemove = self->secondControl.remove;
    AnimationStream* secondStream = 0;
    bool changed = false;
    if (!self->waitForEnd && self->current != -1) {
        switch (self->started) {
        case 0:
            changed = true;
            SetupNextAnim__16CDynamicMeshBaseFf(self, 0.0f);
            self->poseBlend = 1.0f;
            break;
        case 1:
        case 2:
            SetupNextAnim__16CDynamicMeshBaseFf(self, 0.0f);
            changed = true;
            break;
        }
    }
    if (self->blending) {
        self->control.blend = self->blend;
        self->secondControl.blend = 1.0f - self->blend;
        float amount = self->curve(self->blend);
        self->control.weight = Lerp(self->speedRange[0], self->speedRange[1], amount);
        self->secondControl.weight = Lerp(self->secondSpeedRange[0], self->secondSpeedRange[1], amount);
    } else {
        self->secondControl.weight = 1.0f;
        self->control.weight = 1.0f;
    }
    self->lastTime = self->control.time;
    AnimationStream* stream = self->Animation(self->control.index);
    self->state = UpdateTime__Q24Anim15CSkeletonStreamCFRQ24Anim11CStreamDataf(stream, self->control, time);
    self->time = self->control.time;
    if (self->state == 1 || self->state == 2)
        ++self->loops[0];
    if (self->secondControl.index != -1) {
        self->secondLastTime = self->secondControl.time;
        secondStream = self->Animation(self->secondControl.index);
        UpdateTime__Q24Anim15CSkeletonStreamCFRQ24Anim11CStreamDataf(secondStream, self->secondControl, time);
        self->secondTime = self->secondControl.time;
    }
    switch (self->started) {
    case 0:
    case 1:
        self->poseBlend = 1.0f;
        break;
    case 2:
        self->blendTime += time;
        if (self->blendTime >= self->blendLength) {
            self->blendTime = self->blendLength;
            self->started = 1;
        }
        self->poseBlend = 0.0f;
        if (self->blendLength != 0.0f)
            self->poseBlend = self->curve(self->blendTime / self->blendLength);
        break;
    }
    if (changed) {
        self->lastOffset = self->offset;
        BonePose* pose = self->poses[self->toPose];
        vector3 translation;
        GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, 0, translation);
        vector3 start;
        start = vector3(translation);
        vector4& value = pose->translation;
        value.x = Lerp(value.x, start.x, remove.x);
        value.y = Lerp(value.y, start.y, remove.y);
        value.z = Lerp(value.z, start.z, remove.z);
    }
    AnimationStream* streams[2];
    StreamControl* controls[2];
    int count = 1;
    streams[0] = stream;
    controls[0] = &self->control;
    if (self->blending) {
        streams[1] = secondStream;
        controls[1] = &self->secondControl;
        count = 2;
    }
    EvaluateLocalRoot__Q24Anim9CSkeletonCFR7vector3R10quaternioniPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamf(self->resource->Skeleton(), self->rootPosition, self->rootRotation, count, streams, controls, self->poses[self->fromPose],
                self->poses[self->toPose], self->poseBlend);
    self->rootPosition.x *= self->control.keep.x;
    self->rootPosition.y *= self->control.keep.y;
    self->rootPosition.z *= self->control.keep.z;
    if (changed) {
        vector3 translation;
        GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, 0, translation);
        self->rootMovement = self->rootPosition - vector3(translation);
    } else if (self->state != 2) {
        if (self->state == 1) {
            vector3 translation;
            GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, stream->frameCount - 1, translation);
            self->rootMovement = vector3(translation) - self->lastRootPosition;
            GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, 0, translation);
            self->rootMovement += self->rootPosition - vector3(translation);
        } else {
            self->rootMovement = self->rootPosition - self->lastRootPosition;
        }
    }
    self->rootMovement.x *= self->control.remove.x;
    self->rootMovement.y *= self->control.remove.y;
    self->rootMovement.z *= self->control.remove.z;
    self->offset.x = self->rootPosition.x * (1.0f - self->control.remove.x);
    self->offset.y = self->rootPosition.y * (1.0f - self->control.remove.y);
    self->offset.z = self->rootPosition.z * (1.0f - self->control.remove.z);
    {
        vector3 translation;
        GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, 0, translation);
        vector3 start;
        start = vector3(translation);
        self->offset.x += start.x * self->control.remove.x;
        self->offset.y += start.y * self->control.remove.y;
        self->offset.z += start.z * self->control.remove.z;
        self->offset = Lerp(self->lastOffset, self->offset, self->poseBlend);
    }
    self->lastRootPosition = self->rootPosition;
    if (self->state)
        self->waitForEnd = 0;
    if (self->morphTable)
        UpdateMorphs__16CDynamicMeshBaseFf(self, time);
    if (!self->blending) {
        before = self->lastTime;
        after = self->time;
    } else if (self->blend < 0.5f) {
        before = self->lastTime;
        after = self->time;
    } else {
        before = self->secondLastTime;
        after = self->secondTime;
    }
}

// 0x8020A77C: SetupNextAnim
void SetupNextAnim__16CDynamicMeshBaseFf(CDynamicMeshBase* self, float) {
    const AnimationRequest& request = self->requests[self->current];
    int oldIndex = self->control.index;
    float oldTime = self->control.time;
    self->control.index = request.index;
    self->control.time = self->startTimes[0];
    self->startTimes[0] = 0.0f;
    self->control.mode = request.mode;
    GetTranslationMasks__16CDynamicMeshBaseFUiR7vector3R7vector3(self, request.masks, self->control.keep, self->control.remove);
    self->control.speed = request.speed;
    self->blendLength = request.blendTime;
    self->blendTime = 0.0f;
    self->curve = GetBlendEval__16CDynamicMeshBaseCFQ25CMesh10eBlendType(self, request.blendCurve);
    self->loops[0] = 0;
    self->control.blend = 0.0f;
    self->blending = 0;
    self->waitForEnd = request.flags & 1;
    if (self->secondCurrent != -1) {
        const AnimationRequest& other = self->secondRequests[self->secondCurrent];
        self->secondControl.index = other.index;
        self->secondControl.time = self->startTimes[1];
        self->startTimes[1] = 0.0f;
        self->secondControl.mode = other.mode;
        GetTranslationMasks__16CDynamicMeshBaseFUiR7vector3R7vector3(self, other.masks, self->secondControl.keep, self->secondControl.remove);
        self->secondControl.speed = other.speed;
        self->blendLength = other.blendTime;
        self->blendTime = 0.0f;
        self->curve = GetBlendEval__16CDynamicMeshBaseCFQ25CMesh10eBlendType(self, other.blendCurve);
        self->loops[1] = 0;
        self->secondControl.blend = 1.0f - self->control.blend;
        self->speedRange[0] = 1.0f;
        float duration = self->Animation(self->control.index)->duration;
        float ratio = duration / self->Animation(self->secondControl.index)->duration;
        self->speedRange[1] = ratio;
        self->secondSpeedRange[0] = 1.0f / ratio;
        self->secondSpeedRange[1] = 1.0f;
        self->blending = 1;
    }
    if (request.flags & 2) {
        float phase = oldTime / self->Animation(oldIndex)->duration;
        self->control.time = self->Animation(self->control.index)->duration * phase;
        if (self->blending)
            self->secondControl.time = self->Animation(self->secondControl.index)->duration * phase;
    }
    if (++self->current == self->count)
        self->current = -1;
    self->secondCurrent = -1;
    if (request.blendCurve == 0 || request.blendTime == 0.0f)
        self->started = 1;
    else
        self->started = 2;
    switch (self->control.mode) {
    case 0:
    case 1:
    case 4:
    case 5:
        self->control.forward = 1;
        break;
    case 2:
    case 3:
    case 6:
    case 7:
        self->control.forward = -1;
        break;
    }
    self->fromPose ^= 1;
    self->toPose ^= 1;
    self->SetAnimation(request);
}

// 0x8020ABB4: GetBoneMatrixAtGivenTime
void GetBoneMatrixAtGivenTime__16CDynamicMeshBaseCFR7matrix4ifi(CDynamicMeshBase* self, matrix4& out, int bone, float time, int animation) {
    if (self->AnimationCount() <= 0)
        ReportSeriousError__5CGameFPCce(_g_Game, "Animation missing");
    StreamControl control;
    control.fraction = 0.0f;
    control.mode = 0;
    control.time = time;
    control.index = animation;
    AnimationStream* stream = self->Animation(animation);
    float duration = stream->duration;
    if (control.time >= duration)
        control.time -= duration;
    float position = control.time * stream->frameRate;
    short frame = static_cast<short>(position);
    int frames = stream->frameCount;
    control.frame = (frame + frames) % frames;
    control.nextFrame = (control.frame + 1 + frames) % frames;
    control.fraction = position - static_cast<int>(position);
    vector3 a, b;
    GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, control.frame, a);
    GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, control.nextFrame, b);
    vector3 translation = Lerp(a, b, control.fraction);
    quaternion c, d;
    GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(stream, 0, control.frame, c);
    GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(stream, 0, control.nextFrame, d);
    quaternion rotation;
    Blend(c, d, control.fraction, rotation);
    rotation.Renormalize();
    out.AddTranslation(translation);
    matrix4* bones = new matrix4[self->resource->boneCount];
    BonePose* poses = new BonePose[self->resource->boneCount];
    poses[0].rotation = rotation;
    poses[0].translation.SetZero();
    AnimationStream* streams[] = {stream};
    StreamControl* controls[] = {&control};
    Evaluate__Q24Anim9CSkeletonCFP7matrix4RC7matrix4iPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamfPQ24Anim13CBoneOverride(self->resource->Skeleton(), bones, out, 1, streams, controls, poses, 0, 1.0f, 0);
    matrix4 local;
    matrix4 world = bones[bone];
    self->GetBoneMatrix(bone, local);
    out.SetIdentity();
    out.SetTranslation(local.GetTranslation());
    out = world * out;
    delete[] bones;
    bones = 0;
    delete[] poses;
    poses = 0;
}

// 0x8020B34C: EvaluateSkeleton
void EvaluateSkeleton__16CDynamicMeshBaseFP7matrix4RC7matrix4(CDynamicMeshBase* self, matrix4* bones) {
    self->root.SetIdentity();
    if (!(self->options & 2))
        self->root.Translate(self->offset);
    if (self->AnimationCount()) {
        switch (self->started) {
        case 0:
            fn_800F6FA8(self->resource->Skeleton(), bones, self->root);
            self->control.index = 0;
            self->started = 1;
            break;
        case 1:
        case 2: {
            AnimationStream* streams[2];
            StreamControl* controls[2];
            streams[0] = self->Animation(self->control.index);
            controls[0] = &self->control;
            int count = 1;
            if (self->blending) {
                streams[1] = self->Animation(self->secondControl.index);
                controls[1] = &self->secondControl;
                count = 2;
            }
            Evaluate__Q24Anim9CSkeletonCFP7matrix4RC7matrix4iPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamfPQ24Anim13CBoneOverride(self->resource->Skeleton(), bones, self->root, count, streams, controls, self->poses[self->fromPose],
                        self->poses[self->toPose], self->poseBlend, self->overrides);
            break;
        }
        }
    } else {
        ReportSeriousError__5CGameFPCce(_g_Game, "Animation missing");
        fn_800F6FA8(self->resource->Skeleton(), bones, self->root);
    }
    EvaluateHotPoints__16CDynamicMeshBaseFRC7matrix4PC7matrix4(self, self->root, bones);
}

// 0x8020B668: GetFrustumClipTest. 0: outside, 1: cut by the edge, 2: inside
int GetFrustumClipTest__16CDynamicMeshBaseFRC7matrix4P4view(const CDynamicMeshBase* self, const matrix4& matrix, view* camera) {
    if (self->options & 1)
        return 2;
    float radius;
    {
        vector3 size = matrix.Rotate(self->size);
        radius = size.Length() * 0.5f;
    }
    if (radius == 0.0f)
        return 2;
    vector3 point = matrix.Transform(self->center);
    if (!camera)
        camera = ENG_GetActiveView__Fv();
    if (!SphereInView__4viewFQ24view6systemRC7vector3f(camera, 0, point, radius))
        return 0;
    if (SphereOnViewFrustum__4viewFQ24view6systemRC7vector3f(camera, 0, point, radius))
        return 2;
    return 1;
}

// 0x8020B820: InitializeBoneOverrideTable
void InitializeBoneOverrideTable__16CDynamicMeshBaseCFv(CDynamicMeshBase* self) {
    if (!self->overrides) {
        self->overrides = new MeshOverride[self->resource->boneCount];
        for (int i = 0; i < self->resource->boneCount; ++i) {
            self->ResetOverride(i);
            self->overrides[i].unknown12 = 0;
        }
    }
}

// 0x8020B8FC: SetMaterialVisibility
void SetMaterialVisibility__16CDynamicMeshBaseFif(CDynamicMeshBase* self, int part, float amount) {
    if (part < 0)
        return;
    MeshResource* resource = self->resource;
    Part(resource->parts, part).visibility = amount;
    if (amount > 0.0f) {
        for (; part != -1; part = resource->NextOf(part))
            _g_pMaterialManager->SetFlags(resource->MaterialOf(part), 0x800);
    } else {
        for (; part != -1; part = resource->NextOf(part))
            _g_pMaterialManager->ClearFlags(resource->MaterialOf(part), 0x800);
    }
}
}

struct Iff {
    char data[1060];
    Iff(int mode);
    ~Iff();
};

extern "C" {
// 0x8020BA30: LoadMorphExpressionStreams
void LoadMorphExpressionStreams__16CDynamicMeshBaseFPC20CStreamFileNamesList(CDynamicMeshBase* self, const x_std::vector<StreamFileName>* files) {
    if (!files)
        return;
    int count = files->size();
    if (!count)
        return;
    reserve__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUi(&self->resource->morphs, self->resource->morphs.size() + count);
    Iff file(0);
    for (int i = 0; i < count; ++i) {
        char path[260];
        GetDataFileName__5CGameCFPCcPc(_g_Game, FileAt(*files, i).name, path);
        if (FindResource__40TResourceManager_Q25Morph12CMorphStream_CFPCc(gMorphResourceManager, path) || _STDIO_FileExists(path))
            push_back__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRC39TResourceHandle_Q25Morph12CMorphStream_(&self->resource->morphs, LoadResource__40TResourceManager_Q25Morph12CMorphStream_FPCc(gMorphResourceManager, path));
        else
            LogWarning__5CGameFPCce(_g_Game, "Could not load MorphExpression: '%s' [%d]\n", path, i);
    }
    if (self->resource->morphs.size())
        self->morphLayers = new MorphLayer[8];
}

// 0x8020BBEC: UpdateMorphs
void UpdateMorphs__16CDynamicMeshBaseFf(CDynamicMeshBase* self, float time) {
    void* stream = self->MorphOf(self->control.index);
    if (stream && self->morphData->weight > 0.0f)
        UpdateKeys__Q25Morph12CMorphStreamCFRQ24Anim11CStreamDataf(stream, self->morphData, self->control.time);
    self->activeMorphs = 0;
    if (self->morphLayers) {
        MorphLayer* layer = self->morphLayers;
        for (int i = 0; i < 6; ++i, ++layer) {
            if (layer->active) {
                Update__Q25Morph10CLayerDataFf(layer, time);
                ++self->activeMorphs;
            }
        }
    }
}

// 0x8020BCF0: EvaluateMorphs
void EvaluateMorphs__16CDynamicMeshBaseFi(CDynamicMeshBase* self, int target) {
    MeshResource* resource = self->resource;
    Reset__Q25Morph11CMorphTableFv(self->morphTable);
    void* stream = self->MorphOf(self->control.index);
    if (stream && self->morphData->weight > 0.0f)
        Evaluate__Q25Morph12CMorphStreamCFRQ25Morph11CMorphTableRCQ25Morph17CMorphTargetsBaseRCQ24Anim11CStreamDatai(stream, self->morphTable, resource->morphTargets, self->morphData, target);
    self->activeMorphs = 0;
    if (self->morphLayers) {
        MorphLayer* layer = self->morphLayers;
        for (int i = 0; i < 6; ++i, ++layer) {
            if (layer->active && layer->weight > 0.0f)
                Evaluate__Q25Morph12CMorphStreamCFRQ25Morph11CMorphTableRCQ25Morph17CMorphTargetsBasefi(MorphAt(layer->stream, self->resource), self->morphTable, resource->morphTargets, layer->weight, target);
        }
    }
}

extern const char lbl_80289EB4[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_80289EDC[] = "rb";

// 0x8020BE70: GetCurrentAnimation
int GetCurrentAnimation__16CDynamicMeshBaseCFv(const CDynamicMeshBase* self) {
    if (self->Waiting())
        return self->requests[self->current].index;
    if (!self->blending)
        return self->control.index;
    if (self->blend < 0.5f)
        return self->control.index;
    return self->secondControl.index;
}

// 0x8020BED4: GetCurrentAnimationTime
float GetCurrentAnimationTime__16CDynamicMeshBaseCFv(const CDynamicMeshBase* self) {
    if (!self->AnimationCount())
        return 0.0f;
    if (self->Waiting())
        return self->startTimes[0];
    if (!self->blending)
        return self->control.time;
    if (self->blend < 0.5f)
        return self->control.time;
    return self->secondControl.time;
}

// 0x8020BF58: SetCurrentAnimationTime
void SetCurrentAnimationTime__16CDynamicMeshBaseFf(CDynamicMeshBase* self, float time) {
    float duration = GetAnimationDuration__5CMeshCFi(self, self->control.index);
    while (time >= duration)
        time -= duration;
    if (self->Waiting())
        self->startTimes[0] = time;
    else
        self->control.time = time;
}

// 0x8020BFD8: GetCurrentAnimationDuration
float GetCurrentAnimationDuration__16CDynamicMeshBaseCFv(const CDynamicMeshBase* self) { return GetAnimationDuration__5CMeshCFi(self, self->CurrentAnimation()); }
}
