// Vexx (GJXP51) - SimpleAnimations
// Range: 0x8020C94C - 0x8020D2E4.
#include "game/mesh_base_types.hpp"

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

// The turn that every animation gets at its root. The type has no constructor, because the static initializer of this file is written out below.
struct QuaternionValue {
    operator const quaternion&() const { return reinterpret_cast<const quaternion&>(*this); }
    void Set(float x_, float y_, float z_, float w_) {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
    }
    float x, y, z, w;
};

extern "C" {
QuaternionValue BindRotation;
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
    self->rotation = static_cast<const quaternion&>(BindRotation) * self->rotation;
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
        newRotation = static_cast<const quaternion&>(BindRotation) * newRotation;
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
inline CAnimationInfo*& Back(AnimationInfos& list) { return list.last[-1]; }
inline bool IsEmpty(const AnimationInfos& list) { return !(list.last > list.first); }

extern "C" {
extern void* _g_Game;
const char* DataFileName__5CGameCFPCc(const void* game, const char* name);
void __builtin_delete(void*);
void BuildDummySkeleton__Q24Anim9CSkeletonFRC10quaternion(DummySkeleton*, const quaternion&);
void __dt__Q24Anim9CSkeletonFv(DummySkeleton*, int);
void pop_back__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__Fv(AnimationInfos*);
void __dt__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__Fv(AnimationInfos*, int);
void resize__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__FUiPQ217CSimpleAnimations14CAnimationInfo(AnimationInfos*, unsigned int, CAnimationInfo*);
void reserve__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__FUi(AnimationInfos*, unsigned int);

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
void __sinit_SimpleAnimations_cpp(int initialize, int priority) {
    if (priority == 65535 && initialize)
        BindRotation.Set(-0.5f, 0.5f, 0.5f, 0.5f);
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
void fn_8020D248(CSimpleAnimations* self, int count) { reserve__Q25x_std106vector_PQ217CSimpleAnimations14CAnimationInfo_Q25x_std49allocator_PQ217CSimpleAnimations14CAnimationInfo__FUi(&self->animations, count + 1); }

// 0x8020D270: constructor of CAnimationInfo
CAnimationInfo* __ct__Q217CSimpleAnimations14CAnimationInfoFPCc(CAnimationInfo* self, const char* name) {
    LoadResource__42TResourceManager_Q24Anim15CSkeletonStream_FPCc(&self->handle, _gAnimResourceManager, name);
    self->name.data = static_cast<char*>(m_EmptyData);
    return self;
}

// 0x8020D2B8
void _GLOBAL__I_SimpleAnimations_cpp() { __sinit_SimpleAnimations_cpp(1, 65535); }
}
