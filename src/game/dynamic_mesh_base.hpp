#ifndef GAME_DYNAMIC_MESH_BASE_HPP
#define GAME_DYNAMIC_MESH_BASE_HPP

// CDynamicMeshBase: a mesh with a skeleton, and the animations that play on it. Class and function names are from the PS2 build; member names are
// descriptive, from the functions that use them. Only for files that are built with -mps-float.
#include "game/paired_matrix.hpp"
#include "game/mesh_resource.hpp"
#include "game/resource_table.hpp"

#include "game/morph.hpp"

struct view;

// The turn and the place of a bone. INFERRED: the names of this structure and of vector4
struct vector4 {
    float x, y, z, w;
    vector4() {}
    vector4(float newX, float newY, float newZ, float newW) : x(newX), y(newY), z(newZ), w(newW) {}
    void Zero() { x = y = z = w = 0.0f; }
};

namespace Anim {
struct CVector3 {
    operator vector3() const { return vector3(x, y, z); }
    float x, y, z;
};
struct CEvaluatedStream {
    CEvaluatedStream() : m_rotation(0.0f, 0.0f, 0.0f, 1.0f), m_translation(0.0f, 0.0f, 0.0f, 0.0f) {}

    quaternion m_rotation;
    vector4 m_translation;  // 16
};

// A function that moves a bone in place of its animation
struct CBoneOverride {
    CBoneOverride() : m_isActive(0), m_bone(-1), m_context(0), m_function(0) {}

    int m_isActive;
    int m_bone;               // 4: -1 for none
    void* m_context;          // 8
    BoneOverride m_function;  // 12
};

// The movement of all bones. Anim.cpp has the whole class.
class CSkeletonStream {
public:
    int UpdateTime(CStreamData& data, float time) const;
    void GetRotateKey(int bone, int key, quaternion& rotation) const;
    void GetTranslateKey(int bone, int key, CVector3& translation) const;

    int unknown0[3];
    int m_keys;              // 12
    int unknown16[15];
    float m_duration;        // 76
    int m_framesPerSecond;   // 80
};

class CSkeleton {
public:
    void EvaluateLocalRoot(vector3& translation, quaternion& rotation, int count, const CSkeletonStream* const* streams, const CStreamData* const* data,
                           CEvaluatedStream* from, CEvaluatedStream* to, float blend) const;
    void Evaluate(matrix4* bones, const matrix4& root, int count, const CSkeletonStream* const* streams, const CStreamData* const* data,
                  CEvaluatedStream* from, CEvaluatedStream* to, float blend, CBoneOverride* overrides) const;
    void EvaluateZeroPose(matrix4* bones, const matrix4& root) const;
    void GetBindMatrix(int bone, matrix4& matrix) const;
    vector3 TransformByBindMatrix(int bone, const vector3& point) const;

    int m_boneCount;
    int unknown4[3];
};
}

// A point on a bone where things are attached
class CHotPointResource {
public:
    int m_bone;        // -1 for none
    vector3 m_offset;  // 4
};

// An animation to play. PlayerObject.cpp has it with a constructor.
class CAnimData {
public:
    enum { kWaitForEnd = 1, kKeepPhase = 2 };
    CAnimData() : m_animation(-1), m_mode(0), m_masks(0), m_speed(1.0f), m_blendType(0), m_blendTime(0.0f), m_flags(0) {}

    int m_animation;    // -1 for none
    int m_mode;         // 4
    int m_masks;        // 8: which axes of the movement of the root count
    float m_speed;      // 12
    int m_blendType;    // 16
    float m_blendTime;  // 20
    int m_flags;        // 24
};

typedef HandleC SkeletonHandle;
typedef HandleD MorphHandle;
template <class Handle> inline void* DataOf(const Handle& handle) { return handle.table->Data(handle.index); }
inline const SkeletonHandle& HandleAt(const x_std::vector<SkeletonHandle>& handles, unsigned int index) { return handles.first[index]; }
inline const MorphHandle& HandleAt(const x_std::vector<MorphHandle>& handles, unsigned int index) { return handles.first[index]; }

// The streamed animations of a mesh. Mesh.cpp has the functions that load them.
class CMesh::CAnimations {
public:
    const short& MorphIndex(int animation) const { return m_morphIndices.first[animation]; }

    x_std::vector<SkeletonHandle> m_skeletons;
    x_std::vector<MorphHandle> m_morphs;   // 16
    x_std::vector<short> m_morphIndices;   // 32: for each animation the number of its morph stream, or -1
    int m_count;                           // 48
};

inline int CMesh::AnimationCount() const {
    int count = 0;
    if (m_animations)
        count = m_animations->m_count;
    return count;
}
inline const Anim::CSkeletonStream* CMesh::SkeletonStream(int animation) const {
    void* stream = 0;
    if (m_animations && animation != -1) {
        if (animation >= 0 && animation < m_animations->m_count)
            stream = DataOf(HandleAt(m_animations->m_skeletons, animation));
    }
    return static_cast<Anim::CSkeletonStream*>(stream);
}
inline const Morph::CMorphStream* CMesh::MorphStream(int animation) const {
    void* stream = 0;
    if (m_animations && animation != -1) {
        int morph = m_animations->MorphIndex(animation);
        if (morph != -1)
            stream = DataOf(HandleAt(m_animations->m_morphs, morph));
    }
    return static_cast<Morph::CMorphStream*>(stream);
}

// A material of a mesh, and how much of it shows
struct MaterialEntry {
    float m_visibility;
    int m_material;  // 4
    int unknown8;
    int m_next;      // 12: another part of the same material, -1 for none
};

inline MaterialEntry& EntryAt(x_std::vector<MaterialEntry>& entries, unsigned int index) { return entries.first[index]; }
inline const MaterialEntry& EntryAt(const x_std::vector<MaterialEntry>& entries, unsigned int index) { return entries.first[index]; }

class CSkinnedMeshResource : public CMeshResource {
public:
    x_std::vector<MaterialEntry>& Entries() { return reinterpret_cast<x_std::vector<MaterialEntry>&>(m_materials.m_entries); }
    const x_std::vector<MaterialEntry>& Entries() const { return reinterpret_cast<const x_std::vector<MaterialEntry>&>(m_materials.m_entries); }
    int MaterialOf(int part) const { return part >= 0 ? EntryAt(Entries(), part).m_material : -1; }
    int NextOf(int part) const { return EntryAt(Entries(), part).m_next; }
    const Morph::CMorphStream* MorphStream(int morph) const {
        void* stream = 0;
        if (morph >= 0 && morph < static_cast<int>(m_morphs.size()))
            stream = DataOf(HandleAt(m_morphs, morph));
        return static_cast<Morph::CMorphStream*>(stream);
    }

    Anim::CSkeleton m_skeleton;                // 80
    Morph::CMorphTargetsBase* m_morphTargets;  // 96
    x_std::vector<MorphHandle> m_morphs;       // 100: the expressions
};

class CDynamicMeshBase : public CMesh {
public:
    typedef float (*BlendCurve)(float);
    enum { kAlwaysVisible = 1, kStayAtOrigin = 2 };  // INFERRED: the names

    CDynamicMeshBase(CMeshResource* resource);
    void Initialize();
    void InitBlendStream();
    void SetInitialAnim();
    void SetupNextAnim(float time);
    void EvaluateSkeleton(matrix4* bones, const matrix4& matrix);
    void EvaluateHotPoints(const matrix4& root, const matrix4* bones);
    int GetFrustumClipTest(const matrix4& matrix, view* camera) const;
    void UpdateMorphs(float time);
    void EvaluateMorphs(int layer);
    void GetTranslationMasks(unsigned int masks, vector3& keep, vector3& remove);
    BlendCurve GetBlendEval(eBlendType type) const;
    static float BlendEvalLinear(float value);
    static float BlendEvalAccel(float value);
    static float BlendEvalDecel(float value);
    static float BlendEvalSlowInOut(float value);

    virtual ~CDynamicMeshBase();
    virtual void Update(float time, float* from, float* to);
    virtual void SetMaterialVisibility(int material, float visibility);
    virtual int GetLocalMaterialIndexByName(const char* name) const;
    virtual void SetAnimation(const CAnimData& animation);
    virtual void SetAnimation(const void* animations);
    virtual void SetAnimationPair(const CAnimData& first, const CAnimData& second);
    virtual void SetAnimationPairDelta(float delta);
    virtual int GetCurrentAnimation() const;
    virtual float GetCurrentAnimationDuration() const;
    virtual int GetCurrentAnimationPlayMode() const;
    virtual float GetCurrentAnimationTime() const;
    virtual void SetCurrentAnimationTime(float time);
    virtual void SetHotPoints(const CHotPointResource* points, int count);
    virtual void GetHotPoint(int number, matrix4& matrix) const;
    virtual void GetCollisionHotPoint(int number, matrix4& matrix) const;
    virtual void GetBindMatrix(int bone, matrix4& matrix) const;
    virtual void GetBoneMatrixAtGivenTime(matrix4& matrix, int bone, float time, int animation) const;
    virtual int GetAnimReachedEnd() const;
    virtual int GetAnimLooped() const;
    virtual void LoadMorphExpressionStreams(const CStreamFileNamesList* names);
    virtual int SetMorphLayerAnimation(const CMorphExpressionData& morph);
    virtual int GetMorphSampleRate(int morph) const;
    virtual void GetAbsoluteRootTranslate(vector3& translation) const;
    virtual void GetRelativeRootTranslate(vector3& translation) const;
    virtual void GetAbsoluteRootRotate(quaternion& rotation) const;
    virtual void InitializeBoneOverrideTable() const;
    virtual void InitializeBoneOverride(int bone, BoneOverride function, void* context, int isActive) const;
    virtual void DeactivateOverrideBone(int bone) const;
    virtual void ActivateOverrideBone(int bone) const;
    virtual int IsOverrideBoneActive(int bone) const;

    CSkinnedMeshResource* m_resource;         // 92
    int m_options;                            // 96
    // The animations that wait and the one that plays, for each of the two channels. The second one is for the other animation of a pair.
    int m_current;                            // 100: -1: none waits
    int m_count;                              // 104
    CAnimData m_requests[3];                  // 108
    Anim::CStreamData m_data;                 // 192
    int m_secondCurrent;                      // 252
    int m_secondCount;                        // 256
    CAnimData m_secondRequests[3];            // 260
    Anim::CStreamData m_secondData;           // 344
    float m_startTimes[2];                    // 404: for each channel
    int m_waitForEnd;                         // 412
    int m_state;                              // 416: of the first channel: 1 and 2 when it started again, 3 and 4 at the end
    int m_loops[2];                           // 420
    int m_started;                            // 428: 2 while it blends from the last pose
    float m_blendTime;                        // 432
    float m_blendLength;                      // 436
    float m_poseBlend;                        // 440
    int m_isPair;                             // 444: both channels play
    float m_pairBlend;                        // 448: 0 for the first animation, 1 for the second
    BlendCurve m_curve;                       // 452
    vector3 m_rootPosition;                   // 456
    vector3 m_lastRootPosition;               // 468
    vector3 m_rootMovement;                   // 480
    quaternion m_rootRotation;                // 492
    Anim::CEvaluatedStream* m_poses[2];       // 508: of all bones
    int m_fromPose;                           // 516
    int m_toPose;                             // 520
    matrix4* m_matrices;                      // 524: CDynamicMesh makes them
    vector3 unknown528;
    vector3 m_offset;                         // 540
    vector3 m_lastOffset;                     // 552
    int unknown564[3];
    matrix4 m_root;                           // 576
    float m_speedRange[2];                    // 640: the speeds of a pair, so that both animations take the same time
    float m_secondSpeedRange[2];              // 648
    float unknown656;
    float unknown660;
    Morph::CMorphTable* m_morphTable;         // 664
    Anim::CStreamData* m_morphData;           // 668
    int m_activeMorphs;                       // 672
    Morph::CLayerData* m_morphLayers;         // 676
    float m_lastTime;                         // 680
    float m_time;                             // 684
    float m_secondLastTime;                   // 688
    float m_secondTime;                       // 692
    int m_hotPointCount;                      // 696
    const CHotPointResource* m_hotPoints;     // 700
    matrix4* m_hotPointMatrices;              // 704
    mutable Anim::CBoneOverride* m_overrides; // 708: one for each bone
};

#ifdef TARGET_GC
typedef char CDynamicMeshBase_size[sizeof(CDynamicMeshBase) == 712 ? 1 : -1];
#endif

#endif
