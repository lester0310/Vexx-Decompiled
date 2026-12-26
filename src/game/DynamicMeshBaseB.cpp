// Vexx (GJXP51) - DynamicMeshBaseB
// Range: 0x8020C050 - 0x8020C94C.
#include "game/mesh_base_types.hpp"
struct vector4 {
    float x, y, z, w;
};

extern "C" {
float x_cos__Ff(float);
float x_sin__Ff(float);
}
// Queue of animations and the one that is playing.
struct AnimationChannel {
    int current;                    // -1: none waiting
    int count;                      // 4
    AnimationRequest requests[3];   // 8
    int playing;                    // 92
    int unknown96[3];
    int playingMode;                // 108
    int unknown112[10];
    bool Waiting() const { return current != -1; }
};
struct HotPoint {
    int bone;                       // -1: none
    int unknown4[3];
};
struct MeshEffect {
    int active;
    float time;                     // 4
    int unknown8;
    int kind;                       // 12
    vector3 position;               // 16
    float size;                     // 28
    void Start(int kind_, float x, float y, float z, float size_) {
        time = 0.0f;
        kind = kind_;
        position.x = x;
        position.y = y;
        position.z = z;
        size = size_;
        active = 1;
    }
};
struct MeshEffectInfo {
    int kind;
    int unknown4;
    vector3 position;               // 8
    float size;                     // 20
};
struct MeshOverride {
    int enabled;
    int index;                      // 4
    int unknown8;
    int unknown12;
};
struct AnimationData {
    int unknown0[2];
    int frameRate;                  // 8
};

struct MeshResource {
    char unknown0[80];
    char skeleton[20];              // 80
    x_std::vector<AnimationHandle> animations;  // 100
    const AnimationData* Animation(int index) const {
        const AnimationData* animation = 0;
        if (index >= 0 && index < static_cast<int>(animations.size()))
            animation = static_cast<AnimationData*>(At(animations, index).Get());
        return animation;
    }
};

class CDynamicMeshBase : public CMesh {
public:
    MeshResource* resource;         // 92
    int unknown96;
    AnimationChannel channels[2];   // 100, 252
    float times[2];                 // 404
    int unknown412;
    int state;                      // 416
    int unknown420[2];
    int started;                    // 428
    int unknown432[3];
    int blending;                   // 444
    float blend;                    // 448
    int unknown452;
    vector3 unknown456;
    vector3 unknown468;
    vector3 unknown480;
    vector4 unknown492;
    char unknown508[168];
    MeshEffect* effects;            // 676
    int unknown680[4];
    int hotPointCount;              // 696
    HotPoint* hotPoints;            // 700
    matrix4* hotPointMatrices;      // 704
    MeshOverride* overrides;        // 708

    // Mode of the channel that has the larger share of the blend.
    int PlayingMode() const {
        if (!blending)
            return channels[0].playingMode;
        if (blend < 0.5f)
            return channels[0].playingMode;
        return channels[1].playingMode;
    }
};

extern "C" {
// 0x8020C050: mode of the animation that is playing or waiting
int GetCurrentAnimationPlayMode__16CDynamicMeshBaseCFv(const CDynamicMeshBase* self) {
    if (self->channels[0].Waiting())
        return self->channels[0].requests[self->channels[0].current].mode;
    return self->PlayingMode();
}

// 0x8020C0AC
void GetAbsoluteRootRotate__16CDynamicMeshBaseCFR10quaternion(const CDynamicMeshBase* self, vector4& out) { out = self->unknown492; }

// 0x8020C0D4
void GetAbsoluteRootTranslate__16CDynamicMeshBaseCFR7vector3(const CDynamicMeshBase* self, vector3& out) { out = self->unknown456; }

// 0x8020C0F4
void GetRelativeRootTranslate__16CDynamicMeshBaseCFR7vector3(const CDynamicMeshBase* self, vector3& out) { out = self->unknown480; }

// 0x8020C114
bool GetAnimReachedEnd__16CDynamicMeshBaseCFv(CDynamicMeshBase* self) {
    if (self->channels[0].Waiting())
        return false;
    bool finished = false;
    if ((self->GetMode() == 3 && self->state == 4) || self->state == 3)
        finished = true;
    return finished;
}

// 0x8020C1A4
bool GetAnimLooped__16CDynamicMeshBaseCFv(const CDynamicMeshBase* self) { return self->state == 1 || self->state == 2; }

// 0x8020C1BC
void SetHotPoints__16CDynamicMeshBaseFPC17CHotPointResourcei(CDynamicMeshBase* self, HotPoint* points, int count) {
    if (count) {
        self->hotPointCount = count;
        self->hotPoints = points;
        delete[] self->hotPointMatrices;
        self->hotPointMatrices = 0;
        self->hotPointMatrices = new matrix4[self->hotPointCount];
        for (int i = 0; i < count; ++i)
            self->hotPointMatrices[i].SetIdentity();
    }
}

// 0x8020C2A4
int GetBindMatrix__16CDynamicMeshBaseCFiR7matrix4(CDynamicMeshBase* self, int bone, matrix4& out) { return GetBindMatrix__Q24Anim9CSkeletonCFiR7matrix4(self->resource->skeleton, bone, out); }

// 0x8020C2CC: starts one animation on each channel
void SetAnimationPair__16CDynamicMeshBaseFRC9CAnimDataRC9CAnimData(CDynamicMeshBase* self, const AnimationRequest& first, const AnimationRequest& second) {
    if (!self->Skeleton())
        return;
    self->channels[0].current = 0;
    self->channels[0].count = 1;
    self->channels[0].requests[0] = first;
    self->times[0] = 0.0f;
    self->channels[1].current = 0;
    self->channels[1].count = 1;
    self->channels[1].requests[0] = second;
    self->times[1] = 0.0f;
    if (!self->started) {
        self->channels[1].requests[0].unknown16 = 0;
        self->channels[0].requests[0].unknown16 = 0;
        self->started = 1;
    }
}

// 0x8020C3A4: changes the blend between the two channels
void SetAnimationPairDelta__16CDynamicMeshBaseFf(CDynamicMeshBase* self, float blend) {
    if (self->blending && self->blend != blend) {
        int second = blend < 0.5f ? 0 : 1;
        int wasSecond = self->blend < 0.5f ? 0 : 1;
        if (second != wasSecond) {
            AnimationRequest request;
            if (!self->channels[0].Waiting()) {
                if (!second)
                    request.index = self->channels[0].playing;
                else
                    request.index = self->channels[1].playing;
            } else {
                request.index = self->channels[0].requests[self->channels[0].current].index;
            }
            self->SetAnimation(request);
        }
    }
    self->blend = blend;
}

// 0x8020C4B4: GetTranslationMasks
void GetTranslationMasks__16CDynamicMeshBaseFUiR7vector3R7vector3(CDynamicMeshBase*, unsigned int flags, vector3& keep, vector3& remove) {
    keep.Set(flags & 1 ? 0.0f : 1.0f, flags & 2 ? 0.0f : 1.0f, flags & 4 ? 0.0f : 1.0f);
    remove.Set(flags & 8 ? 1.0f : 0.0f, flags & 16 ? 1.0f : 0.0f, flags & 32 ? 1.0f : 0.0f);
}

// 0x8020C578: EvaluateHotPoints
void EvaluateHotPoints__16CDynamicMeshBaseFRC7matrix4PC7matrix4(CDynamicMeshBase* self, const matrix4&, const matrix4* bones) {
    if (self->hotPoints) {
        const HotPoint* point = self->hotPoints;
        for (int i = 0; i < self->hotPointCount; ++i, ++point) {
            if (point->bone != -1)
                self->hotPointMatrices[i] = bones[point->bone];
        }
    }
}

typedef float (*BlendCurve)(float);
float BlendEvalLinear__16CDynamicMeshBaseFf(float);
float BlendEvalAccel__16CDynamicMeshBaseFf(float);
float fn_8020C6C4(float);
float BlendEvalSlowInOut__16CDynamicMeshBaseFf(float);

// 0x8020C63C: GetBlendEval
BlendCurve GetBlendEval__16CDynamicMeshBaseCFQ25CMesh10eBlendType(const CDynamicMeshBase*, int type) {
    BlendCurve curve = BlendEvalLinear__16CDynamicMeshBaseFf;
    switch (type) {
    case 1:
        break;
    case 2:
        curve = BlendEvalAccel__16CDynamicMeshBaseFf;
        break;
    case 3:
        curve = fn_8020C6C4;
        break;
    case 4:
        curve = BlendEvalSlowInOut__16CDynamicMeshBaseFf;
        break;
    }
    return curve;
}

// 0x8020C688: the four blend curves: straight, slow start, slow end, slow at both ends
float BlendEvalLinear__16CDynamicMeshBaseFf(float value) { return value; }

// 0x8020C68C
float BlendEvalAccel__16CDynamicMeshBaseFf(float value) { return 1.0f - x_cos__Ff(value * 1.5707964f); }

// 0x8020C6C4
float fn_8020C6C4(float value) { return x_sin__Ff(value * 1.5707964f); }

// 0x8020C6F0
float BlendEvalSlowInOut__16CDynamicMeshBaseFf(float value) { return (x_cos__Ff((1.0f - value) * 3.1415927f) + 1.0f) * 0.5f; }

// 0x8020C740
void InitializeBoneOverride__16CDynamicMeshBaseCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(CDynamicMeshBase* self, int index, int unknown12, int unknown8, int enabled) {
    if (!self->overrides)
        self->AllocateOverrides();
    self->overrides[index].unknown12 = unknown12;
    self->overrides[index].index = index;
    self->overrides[index].enabled = enabled;
    self->overrides[index].unknown8 = unknown8;
}

// 0x8020C7CC
void DeactivateOverrideBone__16CDynamicMeshBaseCFi(CDynamicMeshBase* self, int index) { self->overrides[index].enabled = 0; }

// 0x8020C7E0
void ActivateOverrideBone__16CDynamicMeshBaseCFi(CDynamicMeshBase* self, int index) { self->overrides[index].enabled = 1; }

// 0x8020C7F4
int IsOverrideBoneActive__16CDynamicMeshBaseCFi(const CDynamicMeshBase* self, int index) { return self->overrides[index].enabled; }

// 0x8020C804
int GetLocalMaterialIndexByName__16CDynamicMeshBaseCFPCc(CDynamicMeshBase* self, const char* name) {
    return find__Q25x_std7stringsCFPCci(self->resource, name, 0);
}

// Two constants that no code of the game reads.
extern const float lbl_80289F2C[2] = {0.0f, 0.0f};

// 0x8020C82C: takes a free effect and returns its number
int SetMorphLayerAnimation__16CDynamicMeshBaseFRC20CMorphExpressionData(CDynamicMeshBase* self, const MeshEffectInfo& info) {
    int result = -1;
    if (self->effects) {
        const MeshEffect* free = self->effects;
        int i;
        for (i = 0; i <= 5; ++i, ++free) {
            if (!free->active)
                break;
        }
        if (i <= 5) {
            self->effects[i].Start(info.kind, info.position.x, info.position.y, info.position.z, info.size);
            result = i;
        }
    }
    return result;
}

// 0x8020C8C0: frame rate of an animation
int GetMorphSampleRate__16CDynamicMeshBaseCFi(const CDynamicMeshBase* self, int index) {
    int rate = 30;
    const AnimationData* animation = self->resource->Animation(index);
    if (animation)
        rate = animation->frameRate;
    return rate;
}
}
