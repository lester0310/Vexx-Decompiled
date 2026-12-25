// Vexx (GJXP51) - animated, simple and static meshes, and the water surface
// Range: 0x8020C050 - 0x8020D7F0
#include "game/resource_table.hpp"

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void SetZero() { x = y = z = 0.0f; }
    vector3& operator-=(const vector3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
};
struct vector4 {
    float x, y, z, w;
};
struct quaternion {
    float x, y, z, w;
    quaternion() {}
    void Set(float x_, float y_, float z_, float w_) {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
    }
    void SetZero() { x = y = z = w = 0.0f; }
    void SetIdentity() {
        x = y = z = 0.0f;
        w = 1.0f;
    }
};
inline quaternion operator*(const quaternion& a, const quaternion& b) {
    quaternion product;
    product.w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    product.x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    product.y = a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z;
    product.z = a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x;
    return product;
}
extern "C" {
float x_cos__Ff(float);
float x_sin__Ff(float);
}

struct matrix4 {
    float m[4][4];
    matrix4() {}
    void SetIdentity() {
        m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }
};

// Counted handle of an animation. The two counting calls are not inlined here.
struct AnimationHandle {
    unsigned int index;
    ResourceTable* table;
    AnimationHandle() {}
    ~AnimationHandle() { DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(table, index); }
    AnimationHandle& operator=(const AnimationHandle& other) {
        if (&other != this) {
            DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(table, index);
            table = other.table;
            index = other.index;
            AddReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(table, index);
        }
        return *this;
    }
    void* Get() const { return table->Data(index); }
};

// One animation to play.
struct AnimationRequest {
    int index;
    int mode;                       // 4
    int unknown8;
    float speed;                    // 12
    int unknown16;
    float time;                     // 20
    int unknown24;
    AnimationRequest() : index(-1), mode(0), unknown8(0), speed(1.0f), unknown16(0), time(0.0f), unknown24(0) {}
};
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
struct MeshData {
    int unknown0[12];
    void* skeleton;                 // 48
};
inline const AnimationHandle& At(const x_std::vector<AnimationHandle>& list, unsigned int index) { return list.first[index]; }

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

extern "C" {
int GetBindMatrix__Q24Anim9CSkeletonCFiR7matrix4(void* skeleton, int bone, matrix4& out);
int find__Q25x_std7stringsCFPCci(void* mesh, const char* name, int start);
}

class CMesh {
public:
    int unknown0;
    MeshData* data;                 // 4
    char unknown8[80];
    // 88: table of virtual functions
    virtual ~CMesh();
#define SLOT(n) virtual void Slot##n();
    SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14)
    SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20) SLOT(21)
    virtual int GetMode();          // 22
    SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34)
    SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39) SLOT(40)
    virtual void AllocateOverrides();   // 41
#undef SLOT
    void SetAnimation(const AnimationRequest& request);
    void* Skeleton() const { return data ? data->skeleton : 0; }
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

// Strings of the inline functions in x_debug.hpp. Retail has them once for every original source file; this unit joins four.
extern const char lbl_80289F38[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80289F64[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80289F80[40] = "Filename not saved in release builds.";

// Position in an animation stream.
struct StreamControl {
    int index;                      // -1: none
    float time;                     // 4
    float speed;                    // 8
    float weight;                   // 12
    int mode;                       // 16
    short forward;                  // 20
    short unknown22;
    short unknown24;
    float unknown28;
    float unknown32;
    vector3 scale;                  // 36
    vector3 offset;                 // 48
    StreamControl()
        : index(-1), time(0.0f), speed(1.0f), weight(1.0f), mode(0), forward(1), unknown22(0), unknown24(0), unknown28(0.0f),
          unknown32(1.0f), scale(1.0f, 1.0f, 1.0f), offset(0.0f, 0.0f, 0.0f) {}
};

extern "C" {
extern quaternion lbl_8031F484;
extern ResourceTable* _gAnimResourceManager;
int UpdateTime__Q24Anim15CSkeletonStreamCFRQ24Anim11CStreamDataf(const void* stream, StreamControl& control, float time);
void EvaluateRoot__Q24Anim15CSkeletonStreamCFR10quaternionR7vector3RCQ24Anim11CStreamData(const void* stream, quaternion& rotation, vector3& translation, const StreamControl& control);
void LoadResource__42TResourceManager_Q24Anim15CSkeletonStream_FPCc(AnimationHandle*, ResourceTable*, const char*);
}

class CSimpleAnimation {
public:
    const void* skeleton;
    const void* stream;             // 4
    StreamControl control;          // 8
    vector3 translation;            // 68
    quaternion rotation;            // 80
    float speed;                    // 96

    CSimpleAnimation();
    bool IsSetup() const { return skeleton != 0; }
    int Update(vector3& movement, quaternion& turn, float time);
};

// 0x8020C94C
CSimpleAnimation::CSimpleAnimation() {
    skeleton = 0;
    stream = 0;
    speed = 1.0f;
    translation.SetZero();
    rotation.SetZero();
}

extern "C" {
// 0x8020C9EC: Setup
void Setup__16CSimpleAnimationFPCQ24Anim9CSkeletonPCQ24Anim15CSkeletonStreamfQ24Anim9ePlayMode(CSimpleAnimation* self, const void* skeleton, const void* stream, float speed, int mode) {
    self->skeleton = skeleton;
    self->stream = stream;
    self->control = StreamControl();
    self->control.mode = mode;
    EvaluateRoot__Q24Anim15CSkeletonStreamCFR10quaternionR7vector3RCQ24Anim11CStreamData(self->stream, self->rotation, self->translation, self->control);
    self->rotation = lbl_8031F484 * self->rotation;
    self->speed = speed;
}
}

// 0x8020CBE4: advances the animation; gives the change of the root since the last call
int CSimpleAnimation::Update(vector3& movement, quaternion& turn, float time) {
    int result = 0;
    time *= speed;
    if (IsSetup()) {
        quaternion newRotation;
        vector3 newTranslation;
        result = UpdateTime__Q24Anim15CSkeletonStreamCFRQ24Anim11CStreamDataf(stream, control, time);
        EvaluateRoot__Q24Anim15CSkeletonStreamCFR10quaternionR7vector3RCQ24Anim11CStreamData(stream, newRotation, newTranslation, control);
        newRotation = lbl_8031F484 * newRotation;
        movement = newTranslation;
        movement -= translation;
        quaternion inverse = rotation;
        inverse.w = -inverse.w;
        turn = inverse * newRotation;
        translation = newTranslation;
        rotation = newRotation;
    }
    return result;
}

// An x_std::string.
extern "C" void __as__Q25x_std6stringFPCc(struct AnimationName*, const char*);
struct AnimationName {
    char* data;
    AnimationName() : data(static_cast<char*>(m_EmptyData)) {}
    ~AnimationName() { reinterpret_cast<Text*>(this)->Free(); }
    AnimationName& operator=(const AnimationName& other) {
        __as__Q25x_std6stringFRCQ25x_std6string(reinterpret_cast<NameText*>(this), reinterpret_cast<const NameText&>(other));
        return *this;
    }
    void Assign(const char* text) { __as__Q25x_std6stringFPCc(this, text); }
    unsigned int Length() const { return reinterpret_cast<const unsigned int*>(data)[-2]; }
};
struct CAnimationInfo {
    AnimationHandle handle;
    AnimationName name;             // 8
};
struct DummySkeleton {
    int unknown0;
    int unknown4;
    int unknown8;
    int unknown12;
    DummySkeleton() {
        unknown0 = 0;
        unknown4 = 0;
        unknown8 = 0;
        unknown12 = 0;
    }
};
typedef x_std::vector<CAnimationInfo*> AnimationInfos;
inline CAnimationInfo*& Item(AnimationInfos& list, unsigned int index) { return list.first[index]; }
inline CAnimationInfo*& Back(AnimationInfos& list) { return list.last[-1]; }
inline bool IsEmpty(const AnimationInfos& list) { return !(list.last > list.first); }
// The same list, with its constructor in another file.
struct AnimationInfoList : AnimationInfos {
    AnimationInfoList(const x_std::allocator& allocator);
};
class CSimpleAnimations {
public:
    DummySkeleton skeleton;
    AnimationInfoList animations;   // 16

    CSimpleAnimations();
    bool Has(int index) const { return index > 0 && index < animations.size(); }
};

extern "C" {
extern void* _g_Game;
const char* DataFileName__5CGameCFPCc(const void* game, const char* name);
void __builtin_delete(void*);
void BuildDummySkeleton__Q24Anim9CSkeletonFRC10quaternion(DummySkeleton*, const quaternion&);
void __dt__Q24Anim9CSkeletonFv(DummySkeleton*, int);
void pop_back__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__Fv(AnimationInfos*);
void __dt__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__Fv(AnimationInfos*, int);
void resize__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__FUiPQ217CSimpleAnimations14CAnimationInfo(AnimationInfos*, unsigned int, CAnimationInfo*);
void fn_802564B0(AnimationInfos*, unsigned int);
CAnimationInfo* __ct__Q217CSimpleAnimations14CAnimationInfoFPCc(CAnimationInfo* self, const char* name);

// 0x8020CEB0: Start
int Start__17CSimpleAnimationsFiR16CSimpleAnimationfQ24Anim9ePlayMode(CSimpleAnimations* self, int index, CSimpleAnimation& animation, float speed, int mode) {
    int result = 0;
    if (self->Has(index)) {
        CAnimationInfo* info = Item(self->animations, index);
        if (info->name.Length()) {
            {
                AnimationHandle loaded;
                LoadResource__42TResourceManager_Q24Anim15CSkeletonStream_FPCc(&loaded, _gAnimResourceManager, info->name.data);
                info->handle = loaded;
            }
            Setup__16CSimpleAnimationFPCQ24Anim9CSkeletonPCQ24Anim15CSkeletonStreamfQ24Anim9ePlayMode(&animation, self, info->handle.Get(), speed, mode);
            result = 1;
        }
    }
    return result;
}

// Strings of the inline functions of the resource tables.
extern const char lbl_80289FB8[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_80289FE0[] = "rb";

// 0x8020CFC8: sets the constant quaternion below
void fn_8020CFC8(int initialize, int priority) {
    if (priority == 65535 && initialize)
        lbl_8031F484.Set(-0.5f, 0.5f, 0.5f, 0.5f);
}

// 0x8020D00C: destructor of CSimpleAnimation
void __dt__16CSimpleAnimationFv(CSimpleAnimation* self, int flags) {
    if (flags & 1)
        __builtin_delete(self);
}

}

// 0x8020D034
CSimpleAnimations::CSimpleAnimations() : animations(x_std::allocator()) {
    quaternion identity;
    identity.SetIdentity();
    BuildDummySkeleton__Q24Anim9CSkeletonFRC10quaternion(&skeleton, identity);
}

extern "C" {
// 0x8020D0B0: destructor
void __dt__17CSimpleAnimationsFv(CSimpleAnimations* self, int flags) {
    while (!IsEmpty(self->animations)) {
        delete Back(self->animations);
        pop_back__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__Fv(&self->animations);
    }
    __dt__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__Fv(&self->animations, 2);
    __dt__Q24Anim9CSkeletonFv(&self->skeleton, 2);
    if (flags & 1)
        __builtin_delete(self);
}

// 0x8020D174: Add
void Add__17CSimpleAnimationsFiPCc(CSimpleAnimations* self, unsigned int index, const char* name) {
    AnimationName path;
    path.Assign(DataFileName__5CGameCFPCc(_g_Game, name));
    AnimationInfos& list = self->animations;
    if (index >= list.size())
        resize__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__FUiPQ217CSimpleAnimations14CAnimationInfo(&list, index + 1, 0);
    if (!Item(list, index)) {
        CAnimationInfo* info = __ct__Q217CSimpleAnimations14CAnimationInfoFPCc(static_cast<CAnimationInfo*>(::operator new(sizeof(CAnimationInfo))), path.data);
        Item(list, index) = info;
        info->name = path;
    }
}

// 0x8020D248: makes room
void fn_8020D248(CSimpleAnimations* self, int count) { fn_802564B0(&self->animations, count + 1); }

// 0x8020D270: constructor of CAnimationInfo
CAnimationInfo* __ct__Q217CSimpleAnimations14CAnimationInfoFPCc(CAnimationInfo* self, const char* name) {
    LoadResource__42TResourceManager_Q24Anim15CSkeletonStream_FPCc(&self->handle, _gAnimResourceManager, name);
    self->name.data = static_cast<char*>(m_EmptyData);
    return self;
}

// 0x8020D2B8
void fn_8020D2B8() { fn_8020CFC8(1, 65535); }
}

extern const char lbl_80289FF4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028A020[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028A03C[40] = "Filename not saved in release builds.";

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
struct SubMesh {
    int unknown0;
    int material;                   // 4
    int unknown8;
    int next;                       // 12, -1: last
};
inline const SubMesh& Part(const x_std::vector<SubMesh>& parts, unsigned int index) { return parts.first[index]; }

struct StaticMeshResource {
    int unknown0[4];
    x_std::vector<SubMesh> parts;   // 16
    int MaterialOf(int index) const { return index >= 0 ? Part(parts, index).material : -1; }
    int NextOf(int index) const { return Part(parts, index).next; }
};
class CStaticMeshBase : public CMesh {
public:
    StaticMeshResource* resource;   // 92
};

extern "C" {
extern MaterialManager* _g_pMaterialManager;
extern void* __vt__15CStaticMeshBase[];
void __ct__5CMeshFP13CMeshResource(CStaticMeshBase*, StaticMeshResource*);

// 0x8020D2E4: turns the glow of a chain of parts on or off
void SetMaterialVisibility__15CStaticMeshBaseFif(CStaticMeshBase* self, int part, float amount) {
    if (part < 0)
        return;
    StaticMeshResource* resource = self->resource;
    if (!resource)
        return;
    if (amount > 0.0f) {
        for (; part != -1; part = resource->NextOf(part))
            _g_pMaterialManager->SetFlags(resource->MaterialOf(part), 0x800);
    } else {
        for (; part != -1; part = resource->NextOf(part))
            _g_pMaterialManager->ClearFlags(resource->MaterialOf(part), 0x800);
    }
}

// 0x8020D410: constructor
CStaticMeshBase* __ct__15CStaticMeshBaseFP13CMeshResource(CStaticMeshBase* self, StaticMeshResource* resource) {
    __ct__5CMeshFP13CMeshResource(self, resource);
    self->resource = resource;
    *reinterpret_cast<void***>(&self->unknown8[80]) = __vt__15CStaticMeshBase;
    return self;
}

// 0x8020D454
int GetLocalMaterialIndexByName__15CStaticMeshBaseCFPCc(CStaticMeshBase* self, const char* name) {
    return self->resource ? find__Q25x_std7stringsCFPCci(self->resource, name, 0) : -1;
}
}

extern const char lbl_8028A068[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_8028A090[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028A0BC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028A0D8[40] = "Filename not saved in release builds.";

// These three are also read by the water mesh resource at 0x801FB0C8.
extern const float lbl_8028A100 = 1.0f;
extern const float lbl_8028A104 = 0.5f;
// Height of the water at each phase: a cosine.
extern const float s_SineTable__22CWaterMeshBaseResource[256] = {
    1.0f, 0.999699f, 0.998795f, 0.99729f, 0.995185f, 0.99248f, 0.989177f, 0.985278f,
    0.980785f, 0.975702f, 0.970031f, 0.963776f, 0.95694f, 0.949528f, 0.941544f, 0.932993f,
    0.92388f, 0.91421f, 0.903989f, 0.893224f, 0.881921f, 0.870087f, 0.857729f, 0.844854f,
    0.83147f, 0.817585f, 0.803207f, 0.788346f, 0.77301f, 0.757209f, 0.740951f, 0.724247f,
    0.707107f, 0.68954f, 0.671559f, 0.653173f, 0.634393f, 0.615231f, 0.595699f, 0.575808f,
    0.55557f, 0.534997f, 0.514103f, 0.492898f, 0.471397f, 0.449611f, 0.427555f, 0.405241f,
    0.382684f, 0.359895f, 0.33689f, 0.313682f, 0.290285f, 0.266713f, 0.242981f, 0.219102f,
    0.195091f, 0.170962f, 0.146731f, 0.122411f, 0.0980178f, 0.0735653f, 0.0490685f, 0.0245421f,
    0.0f, -0.0245403f, -0.0490667f, -0.0735635f, -0.098016f, -0.12241f, -0.146729f, -0.170961f,
    -0.195089f, -0.2191f, -0.242979f, -0.266711f, -0.290283f, -0.31368f, -0.336888f, -0.359894f,
    -0.382682f, -0.40524f, -0.427554f, -0.44961f, -0.471395f, -0.492897f, -0.514102f, -0.534997f,
    -0.555569f, -0.575807f, -0.595698f, -0.615231f, -0.634392f, -0.653172f, -0.671558f, -0.68954f,
    -0.707106f, -0.724247f, -0.740951f, -0.757209f, -0.77301f, -0.788346f, -0.803207f, -0.817585f,
    -0.83147f, -0.844854f, -0.857729f, -0.870087f, -0.881921f, -0.893224f, -0.903989f, -0.91421f,
    -0.92388f, -0.932993f, -0.941544f, -0.949528f, -0.956941f, -0.963776f, -0.970031f, -0.975702f,
    -0.980785f, -0.985278f, -0.989177f, -0.99248f, -0.995185f, -0.997291f, -0.998796f, -0.999699f,
    -1.0f, -0.999699f, -0.998795f, -0.99729f, -0.995185f, -0.992479f, -0.989176f, -0.985277f,
    -0.980785f, -0.975702f, -0.970031f, -0.963775f, -0.95694f, -0.949527f, -0.941543f, -0.932992f,
    -0.923879f, -0.914209f, -0.903988f, -0.893223f, -0.88192f, -0.870086f, -0.857727f, -0.844852f,
    -0.831468f, -0.817583f, -0.803206f, -0.788344f, -0.773008f, -0.757207f, -0.740949f, -0.724245f,
    -0.707104f, -0.689538f, -0.671556f, -0.65317f, -0.63439f, -0.615229f, -0.595696f, -0.575805f,
    -0.555567f, -0.534994f, -0.514099f, -0.492894f, -0.471393f, -0.449607f, -0.427551f, -0.405237f,
    -0.382679f, -0.359891f, -0.336885f, -0.313677f, -0.29028f, -0.266708f, -0.242975f, -0.219096f,
    -0.195085f, -0.170957f, -0.146725f, -0.122405f, -0.0980117f, -0.0735591f, -0.0490621f, -0.0245356f,
    0.0f, 0.024547f, 0.0490735f, 0.0735705f, 0.0980231f, 0.122417f, 0.146737f, 0.170968f,
    0.195096f, 0.219107f, 0.242986f, 0.266719f, 0.290291f, 0.313688f, 0.336896f, 0.359901f,
    0.38269f, 0.405248f, 0.427561f, 0.449618f, 0.471403f, 0.492904f, 0.514109f, 0.535004f,
    0.555576f, 0.575814f, 0.595705f, 0.615238f, 0.634399f, 0.653179f, 0.671565f, 0.689546f,
    0.707112f, 0.724253f, 0.740957f, 0.757214f, 0.773016f, 0.788352f, 0.803213f, 0.81759f,
    0.831474f, 0.844858f, 0.857733f, 0.870091f, 0.881925f, 0.893228f, 0.903993f, 0.914213f,
    0.923883f, 0.932996f, 0.941547f, 0.949531f, 0.956943f, 0.963779f, 0.970034f, 0.975704f,
    0.980787f, 0.985279f, 0.989178f, 0.992481f, 0.995186f, 0.997291f, 0.998796f, 0.999699f};

struct WaterVertex {
    vector3 normal;
    float height;                   // 12
    WaterVertex() {}
};
class CWaterMeshBaseResource {
public:
    char unknown0[28];
    unsigned char phases[256];      // 28: 16 rows of 16
    int unknown284;
    float speed;                    // 288
    int unknown292[5];
    // 312: table of virtual functions
#define SLOT(n) virtual void Slot##n();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14)
#undef SLOT
    virtual void SetVertices(const WaterVertex* vertices);

    void UpdateWaterPosition(float time);
};

extern "C" {
const unsigned char& fn_8025662C(const unsigned char&, const unsigned char&);
void* x_memcpy_pointer(void*, const void*, int);
float x_1oversqrt__Ff(float);

// 0x8020D48C: UpdateWaterPosition. The grid is 17 by 17; its last row and column repeat the first ones.
void UpdateWaterPosition__22CWaterMeshBaseResourceFf(CWaterMeshBaseResource* self, float time) {
    unsigned char step = fn_8025662C(1, static_cast<unsigned char>(time * self->speed * 256.0f));
    WaterVertex grid[17 * 17];
    int row, column;
    unsigned char* phase = self->phases;
    for (int i = 0; i < 256; ++i)
        *phase++ += step;

    // Every second point has its own phase.
    WaterVertex* vertex = grid;
    phase = self->phases;
    for (row = 0; row < 16; row += 2) {
        for (column = 0; column < 16; column += 2) {
            vertex[column].height = s_SineTable__22CWaterMeshBaseResource[*phase];
            phase += 2;
        }
        vertex[16].height = vertex[0].height;
        phase += 16;
        vertex += 34;
    }
    for (column = 0; column < 17; column += 2)
        vertex[column].height = grid[column].height;

    // The points between two of them on a row or a column.
    vertex = grid;
    for (row = 0; row < 16; ++row) {
        for (column = 1; column < 16; column += 2) {
            vertex[1].height = (vertex[0].height + vertex[2].height) * 0.5f;
            vertex += 2;
        }
        ++vertex;
        ++row;
        const WaterVertex* first = vertex;
        for (column = 0; column < 16; column += 2) {
            vertex[0].height = (vertex[-17].height + vertex[17].height) * 0.5f;
            vertex += 2;
        }
        vertex->height = first->height;
        ++vertex;
    }
    for (column = 1; column < 17; column += 2)
        vertex[column].height = grid[column].height;

    // The points between four of them.
    vertex = grid + 17;
    for (row = 1; row < 16; row += 2) {
        for (column = 1; column < 16; column += 2)
            vertex[column].height = (vertex[column - 18].height + vertex[column - 16].height + vertex[column + 16].height + vertex[column + 18].height) * 0.25f;
        vertex += 34;
    }

    WaterVertex* line = grid;
    int previousRow = 16 * 17;
    int nextRow;
    for (row = 0; row < 16 * 17; previousRow = row, row = nextRow) {
        nextRow = row + 17;
        int previousColumn = 16;
        int nextColumn;
        for (column = 0; column < 16; previousColumn = column, column = nextColumn) {
            nextColumn = column + 1;
            float x = grid[column + nextRow].height - grid[column + previousRow].height;
            float z = grid[nextColumn + row].height - grid[previousColumn + row].height;
            float scale = x_1oversqrt__Ff(x * x + z * z + 1.0f);
            line[column].normal.x = scale * x;
            line[column].normal.y = scale;
            line[column].normal.z = scale * z;
        }
        line[column] = line[0];
        line += 17;
    }
    x_memcpy_pointer(line, grid, 17 * sizeof(WaterVertex));
    self->SetVertices(grid);
}
}
