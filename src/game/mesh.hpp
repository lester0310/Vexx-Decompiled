#ifndef GAME_MESH_HPP
#define GAME_MESH_HPP

// CMesh: a model with its animations. Class and function names are from the PS2 build. Member names are descriptive, from the
// functions that use them.
#include "game/actor_math.hpp"

class CAnimData;
class CAnimTimer;
class CGeometry;
class CHotPointResource;
class CMeshResource;
class CMorphExpressionData;
class CSkeletonStream;
class CStreamFileNamesList;
namespace Anim {
class CSkeletonStream;
}
namespace Morph {
class CMorphStream;
}
// Called for a bone in place of its animation: gives the matrix of the bone
typedef const matrix4& (*BoneOverride)(const matrix4*, const matrix4*, const vector3&, int bone, void* context);

class CMesh {
public:
    enum eBlendType { kDefaultBlend };
    class CAnimations;

    // The timers of the animated materials, one for each material; 0 where a material has none. An x_std::vector.
    class CTimers {
    public:
        inline CTimers();
        inline ~CTimers();
        int Size() const { return m_last - m_first; }
        CAnimTimer* const& At(unsigned int i) const { return m_first[i]; }
        CAnimTimer** Begin() const { return m_first; }
        CAnimTimer** End() const { return m_last; }
        CAnimTimer* Back() const { return m_last[-1]; }
        inline void PopBack();
        inline void Reserve(unsigned int count);
        inline void PushBack(CAnimTimer* const& timer);

        int m_allocator;
        CAnimTimer** m_first;
        CAnimTimer** m_last;
        CAnimTimer** m_end;
    };

    CMesh();
    CMesh(CMeshResource* resource);
    void Initialize();
    void SetBounds(const vector3* bounds);
    int GetShadowType();
    void SetShadowType(int type);
    void* GetCurrentAnimationFile() const;
    float GetAnimationDuration(int number) const;
    void SetMaterialPlayAndHoldAtFrame(int material, int frame);
    // Defined in dynamic_mesh_base.hpp
    inline int AnimationCount() const;
    inline const Anim::CSkeletonStream* SkeletonStream(int animation) const;   // 0 for none
    inline const Morph::CMorphStream* MorphStream(int animation) const;        // 0 for none

    int m_kind;                  // 0: 2 for a mesh with a skeleton
    CAnimations* m_animations;   // 4: the streamed animations
    void* m_currentAnimation;    // 8
    float unknown12;
    vector3 m_bounds[3];         // 16: low corner, high corner and one more
    float m_size;                // 52: the largest part of the low corner plus the largest part of the high corner
    int m_isReady;               // 56: all animations are loaded
    int m_shadowType;            // 60
    CGeometry* m_geometry;       // 64
    CTimers m_timers;            // 68
    int m_forcedMaterial;        // 84: -1 for none

    // 88: the virtual functions, in the order of the method table (0x802AF430)
    virtual ~CMesh();                                                      // 1
    virtual void Update(float time, float* from, float* to);               // 2
    virtual void Render(const matrix4& matrix, float alpha) = 0;           // 3
    virtual int HasGeometry() const;                                             // 4
    virtual int fn_800FB8A8(int part, vector3* bounds);                    // 5: the bounds of a part
    virtual int GetMaterialCount() const;                                             // 6
    virtual int GetMaterial(int part) const;                                     // 7: a material
    virtual int fn_800FB8F4(int part);                                     // 8: the index of a material, -1 for none
    virtual void ShowSubspaces(int count, const int* subspaces);           // 9
    virtual void HideSubspaces(int count, const int* subspaces);           // 10
    virtual void SetMaterialVisibility(int material, float visibility);    // 11
    virtual int GetLocalMaterialIndexByName(const char* name) const;       // 12
    virtual int GetNRenderTargetMaterials();                               // 13
    virtual int GetRenderTargetMaterialN(int number);                      // 14
    virtual void SetMaterialNToRenderTargetAtN(int material, int number);  // 15
    virtual void SetAnimation(const CAnimData& animation);                 // 16
    virtual void SetAnimation(const void* animations);                     // 17: an x_std::vector of CAnimData
    virtual void SetAnimationPair(const CAnimData& first, const CAnimData& second);  // 18
    virtual void SetAnimationPairDelta(float delta);                       // 19
    virtual int GetCurrentAnimation() const;                               // 20
    virtual float GetCurrentAnimationDuration() const;                     // 21
    virtual int GetCurrentAnimationPlayMode() const;                       // 22
    virtual float GetCurrentAnimationTime() const;                         // 23
    virtual void SetCurrentAnimationTime(float time);                      // 24
    virtual void SetAnimationSpeedScaler(float scale);                     // 25
    virtual void LoadStreams(const CStreamFileNamesList* names);           // 26
    virtual void SetHotPoints(const CHotPointResource* points, int count); // 27
    virtual void GetHotPoint(int number, matrix4& matrix) const;           // 28
    virtual void GetCollisionHotPoint(int number, matrix4& matrix) const;  // 29
    virtual void GetBindMatrix(int bone, matrix4& matrix) const;           // 30
    virtual void GetBoneMatrixAtGivenTime(matrix4& matrix, int bone, float time, int animation) const;  // 31
    virtual int GetAnimReachedEnd() const;                                 // 32
    virtual int GetAnimLooped() const;                                     // 33
    virtual void LoadMorphStreams(const CStreamFileNamesList* names);      // 34
    virtual void LoadMorphExpressionStreams(const CStreamFileNamesList* names);  // 35
    virtual int SetMorphLayerAnimation(const CMorphExpressionData& morph); // 36
    virtual int GetMorphSampleRate(int morph) const;                       // 37
    virtual void GetAbsoluteRootTranslate(vector3& translation) const;     // 38
    virtual void GetRelativeRootTranslate(vector3& translation) const;     // 39
    virtual void GetAbsoluteRootRotate(quaternion& rotation) const;        // 40
    virtual void InitializeBoneOverrideTable() const;                      // 41
    virtual void InitializeBoneOverride(int bone, BoneOverride function, void* context, int isActive) const;  // 42
    virtual void DeactivateOverrideBone(int bone) const;                   // 43
    virtual void ActivateOverrideBone(int bone) const;                     // 44
    virtual int IsOverrideBoneActive(int bone) const;                      // 45
    virtual void ForceMaterial(int material);                              // 46
    virtual int GetMaterial();                                             // 47
};

#endif
