// Vexx (GJXP51) - CDynamicMeshBase: a mesh with a skeleton, and the animations that play on it
// Range: 0x80209018 - 0x8020C94C (14644 bytes, 47 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80289D80-0x80289F38, so the constants must stay literals.
#include "game/dynamic_mesh_base.hpp"
#include "game/morph_expression_data.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80289D80[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80289DAC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80289DC8[40] = "Filename not saved in release builds.";

struct view {
    enum system { V_WORLD, V_CAMERA };
    int SphereInView(system space, const vector3& center, float radius);
    int SphereOnViewFrustum(system space, const vector3& center, float radius);
};

struct Material {
    int unknown0[5];
    unsigned int m_flags;  // 20
};
class CMaterialManager {
public:
    void SetFlags(int index, unsigned int flags) {
        if (index >= 0) {
            Material* material = m_materials[index];
            if (material)
                material->m_flags |= flags;
        }
    }
    void ClearFlags(int index, unsigned int flags) {
        if (index >= 0) {
            Material* material = m_materials[index];
            if (material)
                material->m_flags &= ~flags;
        }
    }

    char unknown0[5136];
    Material* m_materials[1];  // 5136
};

// The names of the files of one animation. Mesh.cpp has them too.
struct StreamFileNames {
    const char* m_skeleton;
    const char* m_morph;  // 4: an x_std::string
};
class CStreamFileNamesList {
public:
    int Size() const { return m_last - m_first; }
    const StreamFileNames& operator[](unsigned int i) const { return m_first[i]; }

    int m_allocator;
    const StreamFileNames *m_first, *m_last;
};

extern "C" {
extern void* _g_Game;
extern ResourceTable* gMorphResourceManager;
extern CMaterialManager* _g_pMaterialManager;
extern int (*_STDIO_FileExists)(const char* name);
void ReportSeriousError__5CGameFPCce(void* game, const char* format, ...);
void LogWarning__5CGameFPCce(void* game, const char* format, ...);
void GetDataFileName__5CGameCFPCcPc(void* game, const char* name, char* path);
view* ENG_GetActiveView__Fv();
int find__Q25x_std7stringsCFPCci(const void* names, const char* name, int start);
void reserve__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUi(x_std::vector<MorphHandle>*, unsigned int count);
void push_back__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRC39TResourceHandle_Q25Morph12CMorphStream_(x_std::vector<MorphHandle>*, const MorphHandle&);
MorphHandle LoadResource__40TResourceManager_Q25Morph12CMorphStream_FPCc(ResourceTable*, const char* name);
int FindResource__40TResourceManager_Q25Morph12CMorphStream_CFPCc(ResourceTable*, const char* name);
}

inline float Lerp(float a, float b, float t) { return a + t * (b - a); }
inline vector3 Lerp(const vector3& a, const vector3& b, float t) { return vector3(Lerp(a.x, b.x, t), Lerp(a.y, b.y, t), Lerp(a.z, b.z, t)); }
inline vector3 Lerp(const Anim::CVector3& a, const Anim::CVector3& b, float t) { return vector3(Lerp(a.x, b.x, t), Lerp(a.y, b.y, t), Lerp(a.z, b.z, t)); }
inline void Zero(vector3& v) { v.x = v.y = v.z = 0.0f; }
inline void Identity(quaternion& q) {
    q.x = q.y = q.z = 0.0f;
    q.w = 1.0f;
}
inline void Identity(matrix4& matrix) { matrix.Identity(); }
inline vector4 Point(const Anim::CVector3& v) { return vector4(v.x, v.y, v.z, 0.0f); }
// Changes the length to 1, if it is near 1 already
inline void Renormalize(quaternion& q) {
    float square = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    float scale = 2.043719f - square * 1.611413f + square * 0.56835127f * square;
    q.x *= scale;
    q.y *= scale;
    q.z *= scale;
    q.w *= scale;
}
inline void Blend(const quaternion& a, const quaternion& b, float t, quaternion& result) {
    if (a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w < 0.0f) {
        result.x = Lerp(a.x, -b.x, t);
        result.y = Lerp(a.y, -b.y, t);
        result.z = Lerp(a.z, -b.z, t);
        result.w = Lerp(a.w, -b.w, t);
    } else {
        result.x = Lerp(a.x, b.x, t);
        result.y = Lerp(a.y, b.y, t);
        result.z = Lerp(a.z, b.z, t);
        result.w = Lerp(a.w, b.w, t);
    }
}
// Moves a matrix along its own axes
inline void Translate(matrix4& m, const vector3& v) {
    m.M[3][0] += m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z;
    m.M[3][1] += m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z;
    m.M[3][2] += m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z;
    m.M[3][3] += m.M[0][3] * v.x + m.M[1][3] * v.y + m.M[2][3] * v.z;
}
matrix4 operator*(const matrix4& a, const matrix4& b);
inline void MoveInto(matrix4& matrix, const matrix4& parent) { matrix = parent * matrix; }
inline const CAnimData& RequestAt(const x_std::vector<CAnimData>& list, unsigned int index) { return list.first[index]; }
inline bool IsWaiting(const CDynamicMeshBase& mesh) { return mesh.m_current != -1; }
// The animation and the mode of the channel that has the larger share of the blend
inline int PlayingAnimation(const CDynamicMeshBase& mesh) {
    if (!mesh.m_isPair)
        return mesh.m_data.m_animation;
    if (mesh.m_pairBlend < 0.5f)
        return mesh.m_data.m_animation;
    return mesh.m_secondData.m_animation;
}
inline int PlayingMode(const CDynamicMeshBase& mesh) {
    if (!mesh.m_isPair)
        return mesh.m_data.m_mode;
    if (mesh.m_pairBlend < 0.5f)
        return mesh.m_data.m_mode;
    return mesh.m_secondData.m_mode;
}
inline int CurrentAnimation(const CDynamicMeshBase& mesh) {
    return IsWaiting(mesh) ? mesh.m_requests[mesh.m_current].m_animation : PlayingAnimation(mesh);
}

// 0x80209018
CDynamicMeshBase::CDynamicMeshBase(CMeshResource* resource) : CMesh(resource), m_resource(static_cast<CDynamicMeshResourceBase*>(resource)) {
    Initialize();
    if (m_resource)
        reserve__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUi(&m_resource->m_morphs, 30);
}

// 0x802091D4
CDynamicMeshBase::~CDynamicMeshBase() {
    delete[] m_poses[0];
    m_poses[1] = 0;
    m_poses[0] = 0;
    delete[] m_matrices;
    m_matrices = 0;
    m_hotPoints = 0;
    delete[] m_hotPointMatrices;
    m_hotPointMatrices = 0;
    delete[] m_overrides;
    m_overrides = 0;
    delete m_morphTable;
    m_morphTable = 0;
    delete[] m_morphData;
    m_morphData = 0;
    delete[] m_morphLayers;
    m_morphLayers = 0;
    Initialize();
}

// 0x802092D4: Initialize
void CDynamicMeshBase::Initialize() {
    m_options = 0;
    m_current = -1;
    m_count = 0;
    m_secondCurrent = -1;
    m_secondCount = 0;
    m_startTimes[0] = 0.0f;
    m_startTimes[1] = 0.0f;
    m_waitForEnd = 0;
    m_state = 0;
    m_loops[0] = 0;
    m_loops[1] = 0;
    m_started = 0;
    m_blendTime = 0.0f;
    m_blendLength = 0.0f;
    m_poseBlend = 1.0f;
    m_isPair = 0;
    m_pairBlend = 0.0f;
    m_curve = 0;
    m_time = 0.0f;
    m_lastTime = 0.0f;
    m_secondTime = 0.0f;
    m_secondLastTime = 0.0f;
    Zero(m_rootPosition);
    Zero(m_lastRootPosition);
    Zero(m_rootMovement);
    Identity(m_rootRotation);
    m_toPose = 1;
    m_poses[1] = 0;
    m_poses[0] = 0;
    m_fromPose = 0;
    m_matrices = 0;
    Zero(unknown528);
    Zero(m_offset);
    Zero(m_lastOffset);
    Identity(m_root);
    m_hotPointCount = 0;
    m_hotPoints = 0;
    m_hotPointMatrices = 0;
    m_data.m_animation = -1;
    m_data.m_mode = 0;
    m_secondData.m_animation = -1;
    m_secondData.m_mode = 0;
    m_current = 0;
    m_count = 1;
    m_requests[0].m_animation = 0;
    m_current = -1;
    m_count = 0;
    m_startTimes[0] = 0.0f;
    m_startTimes[1] = 0.0f;
    m_secondCurrent = -1;
    m_secondCount = 0;
    m_curve = BlendEvalLinear;
    m_overrides = 0;
    unknown528.Set(0.0f, 0.0f, 0.0f);
    m_speedRange[0] = 1.0f;
    m_speedRange[1] = 1.0f;
    m_secondSpeedRange[0] = 1.0f;
    m_secondSpeedRange[1] = 1.0f;
    unknown656 = 1.0f;
    unknown660 = 1.0f;
    m_morphTable = 0;
    m_morphData = 0;
    m_activeMorphs = 0;
    m_morphLayers = 0;
}

// 0x802094A4: InitBlendStream
void CDynamicMeshBase::InitBlendStream() {
    int count = m_resource->m_skeleton.m_boneCount;
    Anim::CEvaluatedStream* poses = new Anim::CEvaluatedStream[count * 2];
    m_poses[0] = poses;
    m_poses[1] = poses + count;
    for (int i = 0; i < count; ++i) {
        Identity(m_poses[0][i].m_rotation);
        m_poses[0][i].m_translation.Zero();
        Identity(m_poses[1][i].m_rotation);
        m_poses[1][i].m_translation.Zero();
    }
}

// 0x802095D0: GetHotPoint
void CDynamicMeshBase::GetHotPoint(int index, matrix4& out) const {
    const CHotPointResource& point = m_hotPoints[index];
    if (point.m_bone != -1) {
        out = m_hotPointMatrices[index];
        Translate(out, m_resource->m_skeleton.TransformByBindMatrix(point.m_bone, point.m_offset));
    } else {
        out = m_hotPointMatrices[index];
    }
}

// 0x802097B8: GetCollisionHotPoint
void CDynamicMeshBase::GetCollisionHotPoint(int index, matrix4& out) const {
    const CHotPointResource& point = m_hotPoints[index];
    if (point.m_bone != -1) {
        m_resource->m_skeleton.GetBindMatrix(point.m_bone, out);
        Translate(out, point.m_offset);
        MoveInto(out, m_hotPointMatrices[index]);
    } else {
        out = m_hotPointMatrices[index];
    }
}

// 0x802099C8: SetAnimation
void CDynamicMeshBase::SetAnimation(const CAnimData& request) {
    if (!AnimationCount())
        return;
    m_current = 0;
    m_count = 1;
    m_requests[0] = request;
    switch (request.m_mode) {
    case 2:
    case 3:
    case 6:
    case 7: {
        const Anim::CSkeletonStream* stream = SkeletonStream(request.m_animation);
        m_startTimes[0] = stream->m_duration - 1.0f / stream->m_framesPerSecond;
        break;
    }
    default:
        m_startTimes[0] = 0.0f;
        break;
    }
    m_secondCount = 0;
    if (!m_started) {
        m_secondRequests[0].m_blendType = 0;
        m_requests[0].m_blendType = 0;
        SetInitialAnim();
        m_started = 1;
    }
}

// 0x80209B54: SetAnimation with a list. All but the last one wait for their end.
void CDynamicMeshBase::SetAnimation(const void* animations) {
    const x_std::vector<CAnimData>& list = *static_cast<const x_std::vector<CAnimData>*>(animations);
    if (!AnimationCount())
        return;
    for (unsigned int i = 0; i < list.size(); ++i) {
        m_requests[i] = RequestAt(list, i);
        if (i < list.size() - 1) {
            m_requests[i].m_flags |= 1;
            switch (m_requests[i].m_mode) {
            case 0:
                m_requests[i].m_mode = 1;
                break;
            case 1:
                break;
            case 2:
                m_requests[i].m_mode = 3;
                break;
            case 3:
                break;
            case 4:
                m_requests[i].m_mode = 5;
                break;
            case 5:
                break;
            case 6:
                m_requests[i].m_mode = 7;
                break;
            }
        }
    }
    m_current = 0;
    m_count = list.size();
    m_startTimes[0] = 0.0f;
    m_secondCount = 0;
    if (!m_started) {
        m_secondRequests[0].m_blendType = 0;
        m_requests[0].m_blendType = 0;
    }
}

// 0x80209D04: SetInitialAnim
void CDynamicMeshBase::SetInitialAnim() {
    if (m_current == -1)
        return;
    const Anim::CSkeletonStream* stream = SkeletonStream(m_requests[m_current].m_animation);
    Anim::CVector3 translation;
    stream->GetTranslateKey(0, 0, translation);
    m_poses[0][0].m_translation = m_poses[1][0].m_translation = Point(translation);
    m_rootPosition = vector3(translation);
    {
        quaternion rotation;
        stream->GetRotateKey(0, 0, rotation);
        m_poses[0][0].m_rotation = m_poses[1][0].m_rotation = rotation;
    }
    m_rootRotation = m_poses[0][0].m_rotation;
    m_started = 1;
    SetupNextAnim(0.0f);
}

// 0x80209F10: Update. Gives the times of the playing animation before and after.
void CDynamicMeshBase::Update(float time, float* before, float* after) {
    if (!AnimationCount() || (m_data.m_animation == -1 && m_current == -1)) {
        *before = *after = 0.0f;
        return;
    }
    vector3 remove(0.0f, 0.0f, 0.0f);
    vector3 secondRemove(0.0f, 0.0f, 0.0f);
    if (m_data.m_animation != -1)
        remove = m_data.m_remove;
    if (m_secondData.m_animation != -1)
        secondRemove = m_secondData.m_remove;
    const Anim::CSkeletonStream* secondStream = 0;
    bool changed = false;
    if (!m_waitForEnd && m_current != -1) {
        switch (m_started) {
        case 0:
            changed = true;
            SetupNextAnim(0.0f);
            m_poseBlend = 1.0f;
            break;
        case 1:
        case 2:
            SetupNextAnim(0.0f);
            changed = true;
            break;
        }
    }
    if (m_isPair) {
        m_data.m_weight = m_pairBlend;
        m_secondData.m_weight = 1.0f - m_pairBlend;
        float amount = m_curve(m_pairBlend);
        m_data.m_speedScale = Lerp(m_speedRange[0], m_speedRange[1], amount);
        m_secondData.m_speedScale = Lerp(m_secondSpeedRange[0], m_secondSpeedRange[1], amount);
    } else {
        m_secondData.m_speedScale = 1.0f;
        m_data.m_speedScale = 1.0f;
    }
    m_lastTime = m_data.m_time;
    const Anim::CSkeletonStream* stream = SkeletonStream(m_data.m_animation);
    m_state = stream->UpdateTime(m_data, time);
    m_time = m_data.m_time;
    if (m_state == 1 || m_state == 2)
        ++m_loops[0];
    if (m_secondData.m_animation != -1) {
        m_secondLastTime = m_secondData.m_time;
        secondStream = SkeletonStream(m_secondData.m_animation);
        secondStream->UpdateTime(m_secondData, time);
        m_secondTime = m_secondData.m_time;
    }
    switch (m_started) {
    case 0:
    case 1:
        m_poseBlend = 1.0f;
        break;
    case 2:
        m_blendTime += time;
        if (m_blendTime >= m_blendLength) {
            m_blendTime = m_blendLength;
            m_started = 1;
        }
        m_poseBlend = 0.0f;
        if (m_blendLength != 0.0f)
            m_poseBlend = m_curve(m_blendTime / m_blendLength);
        break;
    }
    if (changed) {
        m_lastOffset = m_offset;
        Anim::CEvaluatedStream* pose = m_poses[m_toPose];
        Anim::CVector3 translation;
        stream->GetTranslateKey(0, 0, translation);
        vector3 start;
        start = vector3(translation);
        vector4& value = pose->m_translation;
        value.x = Lerp(value.x, start.x, remove.x);
        value.y = Lerp(value.y, start.y, remove.y);
        value.z = Lerp(value.z, start.z, remove.z);
    }
    const Anim::CSkeletonStream* streams[2];
    const Anim::CStreamData* controls[2];
    int count = 1;
    streams[0] = stream;
    controls[0] = &m_data;
    if (m_isPair) {
        streams[1] = secondStream;
        controls[1] = &m_secondData;
        count = 2;
    }
    m_resource->m_skeleton.EvaluateLocalRoot(m_rootPosition, m_rootRotation, count, streams, controls, m_poses[m_fromPose],
                m_poses[m_toPose], m_poseBlend);
    m_rootPosition.x *= m_data.m_keep.x;
    m_rootPosition.y *= m_data.m_keep.y;
    m_rootPosition.z *= m_data.m_keep.z;
    if (changed) {
        Anim::CVector3 translation;
        stream->GetTranslateKey(0, 0, translation);
        m_rootMovement = m_rootPosition - vector3(translation);
    } else if (m_state != 2) {
        if (m_state == 1) {
            Anim::CVector3 translation;
            stream->GetTranslateKey(0, stream->m_keys - 1, translation);
            m_rootMovement = vector3(translation) - m_lastRootPosition;
            stream->GetTranslateKey(0, 0, translation);
            m_rootMovement += m_rootPosition - vector3(translation);
        } else {
            m_rootMovement = m_rootPosition - m_lastRootPosition;
        }
    }
    m_rootMovement.x *= m_data.m_remove.x;
    m_rootMovement.y *= m_data.m_remove.y;
    m_rootMovement.z *= m_data.m_remove.z;
    m_offset.x = m_rootPosition.x * (1.0f - m_data.m_remove.x);
    m_offset.y = m_rootPosition.y * (1.0f - m_data.m_remove.y);
    m_offset.z = m_rootPosition.z * (1.0f - m_data.m_remove.z);
    {
        Anim::CVector3 translation;
        stream->GetTranslateKey(0, 0, translation);
        vector3 start;
        start = vector3(translation);
        m_offset.x += start.x * m_data.m_remove.x;
        m_offset.y += start.y * m_data.m_remove.y;
        m_offset.z += start.z * m_data.m_remove.z;
        m_offset = Lerp(m_lastOffset, m_offset, m_poseBlend);
    }
    m_lastRootPosition = m_rootPosition;
    if (m_state)
        m_waitForEnd = 0;
    if (m_morphTable)
        UpdateMorphs(time);
    if (!m_isPair) {
        *before = m_lastTime;
        *after = m_time;
    } else if (m_pairBlend < 0.5f) {
        *before = m_lastTime;
        *after = m_time;
    } else {
        *before = m_secondLastTime;
        *after = m_secondTime;
    }
}

// 0x8020A77C: SetupNextAnim
void CDynamicMeshBase::SetupNextAnim(float) {
    const CAnimData& request = m_requests[m_current];
    int oldIndex = m_data.m_animation;
    float oldTime = m_data.m_time;
    m_data.m_animation = request.m_animation;
    m_data.m_time = m_startTimes[0];
    m_startTimes[0] = 0.0f;
    m_data.m_mode = request.m_mode;
    GetTranslationMasks(request.m_masks, m_data.m_keep, m_data.m_remove);
    m_data.m_speed = request.m_speed;
    m_blendLength = request.m_blendTime;
    m_blendTime = 0.0f;
    m_curve = GetBlendEval(static_cast<eBlendType>(request.m_blendType));
    m_loops[0] = 0;
    m_data.m_weight = 0.0f;
    m_isPair = 0;
    m_waitForEnd = request.m_flags & 1;
    if (m_secondCurrent != -1) {
        const CAnimData& other = m_secondRequests[m_secondCurrent];
        m_secondData.m_animation = other.m_animation;
        m_secondData.m_time = m_startTimes[1];
        m_startTimes[1] = 0.0f;
        m_secondData.m_mode = other.m_mode;
        GetTranslationMasks(other.m_masks, m_secondData.m_keep, m_secondData.m_remove);
        m_secondData.m_speed = other.m_speed;
        m_blendLength = other.m_blendTime;
        m_blendTime = 0.0f;
        m_curve = GetBlendEval(static_cast<eBlendType>(other.m_blendType));
        m_loops[1] = 0;
        m_secondData.m_weight = 1.0f - m_data.m_weight;
        m_speedRange[0] = 1.0f;
        float duration = SkeletonStream(m_data.m_animation)->m_duration;
        float ratio = duration / SkeletonStream(m_secondData.m_animation)->m_duration;
        m_speedRange[1] = ratio;
        m_secondSpeedRange[0] = 1.0f / ratio;
        m_secondSpeedRange[1] = 1.0f;
        m_isPair = 1;
    }
    if (request.m_flags & 2) {
        float phase = oldTime / SkeletonStream(oldIndex)->m_duration;
        m_data.m_time = SkeletonStream(m_data.m_animation)->m_duration * phase;
        if (m_isPair)
            m_secondData.m_time = SkeletonStream(m_secondData.m_animation)->m_duration * phase;
    }
    if (++m_current == m_count)
        m_current = -1;
    m_secondCurrent = -1;
    if (request.m_blendType == 0 || request.m_blendTime == 0.0f)
        m_started = 1;
    else
        m_started = 2;
    switch (m_data.m_mode) {
    case 0:
    case 1:
    case 4:
    case 5:
        m_data.m_direction = 1;
        break;
    case 2:
    case 3:
    case 6:
    case 7:
        m_data.m_direction = -1;
        break;
    }
    m_fromPose ^= 1;
    m_toPose ^= 1;
    CMesh::SetAnimation(request);
}

// 0x8020ABB4: GetBoneMatrixAtGivenTime
void CDynamicMeshBase::GetBoneMatrixAtGivenTime(matrix4& out, int bone, float time, int animation) const {
    if (AnimationCount() <= 0)
        ReportSeriousError__5CGameFPCce(_g_Game, "Animation missing");
    Anim::CStreamData data;
    data.m_fraction = 0.0f;
    data.m_mode = 0;
    data.m_time = time;
    data.m_animation = animation;
    const Anim::CSkeletonStream* stream = SkeletonStream(animation);
    float duration = stream->m_duration;
    if (data.m_time >= duration)
        data.m_time -= duration;
    float position = data.m_time * stream->m_framesPerSecond;
    short frame = static_cast<short>(position);
    int frames = stream->m_keys;
    data.m_firstKey = (frame + frames) % frames;
    data.m_secondKey = (data.m_firstKey + 1 + frames) % frames;
    data.m_fraction = position - static_cast<int>(position);
    Anim::CVector3 a, b;
    stream->GetTranslateKey(0, data.m_firstKey, a);
    stream->GetTranslateKey(0, data.m_secondKey, b);
    vector3 translation = Lerp(a, b, data.m_fraction);
    quaternion c, d;
    stream->GetRotateKey(0, data.m_firstKey, c);
    stream->GetRotateKey(0, data.m_secondKey, d);
    quaternion rotation;
    Blend(c, d, data.m_fraction, rotation);
    Renormalize(rotation);
    out.AddTranslate(vector3(translation.x, translation.y, translation.z));
    matrix4* bones = new matrix4[m_resource->m_skeleton.m_boneCount];
    Anim::CEvaluatedStream* poses = new Anim::CEvaluatedStream[m_resource->m_skeleton.m_boneCount];
    poses[0].m_rotation = rotation;
    poses[0].m_translation.Zero();
    const Anim::CSkeletonStream* streams[] = {stream};
    const Anim::CStreamData* controls[] = {&data};
    m_resource->m_skeleton.Evaluate(bones, out, 1, streams, controls, poses, 0, 1.0f, 0);
    matrix4 local;
    matrix4 world = bones[bone];
    GetBindMatrix(bone, local);
    Identity(out);
    out.SetTranslation(local.GetTranslation());
    out = MultiplyAffine(world, out);
    delete[] bones;
    bones = 0;
    delete[] poses;
    poses = 0;
}

// 0x8020B34C: EvaluateSkeleton
void CDynamicMeshBase::EvaluateSkeleton(matrix4* bones, const matrix4&) {
    Identity(m_root);
    if (!(m_options & 2))
        Translate(m_root, m_offset);
    if (AnimationCount()) {
        switch (m_started) {
        case 0:
            m_resource->m_skeleton.EvaluateZeroPose(bones, m_root);
            m_data.m_animation = 0;
            m_started = 1;
            break;
        case 1:
        case 2: {
            const Anim::CSkeletonStream* streams[2];
            const Anim::CStreamData* controls[2];
            streams[0] = SkeletonStream(m_data.m_animation);
            controls[0] = &m_data;
            int count = 1;
            if (m_isPair) {
                streams[1] = SkeletonStream(m_secondData.m_animation);
                controls[1] = &m_secondData;
                count = 2;
            }
            m_resource->m_skeleton.Evaluate(bones, m_root, count, streams, controls, m_poses[m_fromPose],
                        m_poses[m_toPose], m_poseBlend, m_overrides);
            break;
        }
        }
    } else {
        ReportSeriousError__5CGameFPCce(_g_Game, "Animation missing");
        m_resource->m_skeleton.EvaluateZeroPose(bones, m_root);
    }
    EvaluateHotPoints(m_root, bones);
}

// 0x8020B668: GetFrustumClipTest. 0: outside, 1: cut by the edge, 2: inside
int CDynamicMeshBase::GetFrustumClipTest(const matrix4& matrix, view* camera) const {
    if (m_options & 1)
        return 2;
    float radius;
    {
        vector3 size = matrix.TransformNoTranslate(m_bounds[1]);
        radius = size.Length() * 0.5f;
    }
    if (radius == 0.0f)
        return 2;
    vector3 point = matrix * m_bounds[0];
    if (!camera)
        camera = ENG_GetActiveView__Fv();
    if (!camera->SphereInView(view::V_WORLD, point, radius))
        return 0;
    if (camera->SphereOnViewFrustum(view::V_WORLD, point, radius))
        return 2;
    return 1;
}

// 0x8020B820: InitializeBoneOverrideTable
void CDynamicMeshBase::InitializeBoneOverrideTable() const {
    if (!m_overrides) {
        m_overrides = new Anim::CBoneOverride[m_resource->m_skeleton.m_boneCount];
        for (int i = 0; i < m_resource->m_skeleton.m_boneCount; ++i) {
            DeactivateOverrideBone(i);
            m_overrides[i].m_function = 0;
        }
    }
}

// 0x8020B8FC: SetMaterialVisibility
void CDynamicMeshBase::SetMaterialVisibility(int part, float amount) {
    if (part < 0)
        return;
    CDynamicMeshResourceBase* resource = m_resource;
    EntryAt(resource->Entries(), part).m_visibility = amount;
    if (amount > 0.0f) {
        for (; part != -1; part = resource->NextOf(part))
            _g_pMaterialManager->SetFlags(resource->MaterialOf(part), 0x800);
    } else {
        for (; part != -1; part = resource->NextOf(part))
            _g_pMaterialManager->ClearFlags(resource->MaterialOf(part), 0x800);
    }
}

// 0x8020BA30: LoadMorphExpressionStreams
void CDynamicMeshBase::LoadMorphExpressionStreams(const CStreamFileNamesList* files) {
    if (!files)
        return;
    int count = files->Size();
    if (!count)
        return;
    reserve__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FUi(&m_resource->m_morphs, m_resource->m_morphs.size() + count);
    Iff file(0);
    for (int i = 0; i < count; ++i) {
        char path[260];
        GetDataFileName__5CGameCFPCcPc(_g_Game, (*files)[i].m_morph, path);
        if (FindResource__40TResourceManager_Q25Morph12CMorphStream_CFPCc(gMorphResourceManager, path) || _STDIO_FileExists(path))
            push_back__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRC39TResourceHandle_Q25Morph12CMorphStream_(&m_resource->m_morphs, LoadResource__40TResourceManager_Q25Morph12CMorphStream_FPCc(gMorphResourceManager, path));
        else
            LogWarning__5CGameFPCce(_g_Game, "Could not load MorphExpression: '%s' [%d]\n", path, i);
    }
    if (m_resource->m_morphs.size())
        m_morphLayers = new Morph::CLayerData[8];
}

// 0x8020BBEC: UpdateMorphs
void CDynamicMeshBase::UpdateMorphs(float time) {
    const Morph::CMorphStream* stream = MorphStream(m_data.m_animation);
    if (stream && m_morphData->m_weight > 0.0f)
        stream->UpdateKeys(*m_morphData, m_data.m_time);
    m_activeMorphs = 0;
    if (m_morphLayers) {
        Morph::CLayerData* layer = m_morphLayers;
        for (int i = 0; i < 6; ++i, ++layer) {
            if (layer->m_isActive) {
                layer->Update(time);
                ++m_activeMorphs;
            }
        }
    }
}

// 0x8020BCF0: EvaluateMorphs
void CDynamicMeshBase::EvaluateMorphs(int layerNumber) {
    CDynamicMeshResourceBase* resource = m_resource;
    m_morphTable->Reset();
    const Morph::CMorphStream* stream = MorphStream(m_data.m_animation);
    if (stream && m_morphData->m_weight > 0.0f)
        stream->Evaluate(*m_morphTable, *resource->m_morphTargets, *m_morphData, layerNumber);
    m_activeMorphs = 0;
    if (m_morphLayers) {
        Morph::CLayerData* layer = m_morphLayers;
        for (int i = 0; i < 6; ++i, ++layer) {
            if (layer->m_isActive && layer->m_weight > 0.0f)
                m_resource->MorphStream(layer->m_morph)->Evaluate(*m_morphTable, *resource->m_morphTargets, layer->m_weight, layerNumber);
        }
    }
}

extern const char lbl_80289EB4[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_80289EDC[] = "rb";

// 0x8020BE70: GetCurrentAnimation
int CDynamicMeshBase::GetCurrentAnimation() const {
    if (IsWaiting(*this))
        return m_requests[m_current].m_animation;
    if (!m_isPair)
        return m_data.m_animation;
    if (m_pairBlend < 0.5f)
        return m_data.m_animation;
    return m_secondData.m_animation;
}

// 0x8020BED4: GetCurrentAnimationTime
float CDynamicMeshBase::GetCurrentAnimationTime() const {
    if (!AnimationCount())
        return 0.0f;
    if (IsWaiting(*this))
        return m_startTimes[0];
    if (!m_isPair)
        return m_data.m_time;
    if (m_pairBlend < 0.5f)
        return m_data.m_time;
    return m_secondData.m_time;
}

// 0x8020BF58: SetCurrentAnimationTime
void CDynamicMeshBase::SetCurrentAnimationTime(float time) {
    float duration = GetAnimationDuration(m_data.m_animation);
    while (time >= duration)
        time -= duration;
    if (IsWaiting(*this))
        m_startTimes[0] = time;
    else
        m_data.m_time = time;
}

// 0x8020BFD8: GetCurrentAnimationDuration
float CDynamicMeshBase::GetCurrentAnimationDuration() const { return GetAnimationDuration(CurrentAnimation(*this)); }

// 0x8020C050: mode of the animation that is playing or waiting
int CDynamicMeshBase::GetCurrentAnimationPlayMode() const {
    if (IsWaiting(*this))
        return m_requests[m_current].m_mode;
    return PlayingMode(*this);
}

// 0x8020C0AC
void CDynamicMeshBase::GetAbsoluteRootRotate(quaternion& out) const { out = m_rootRotation; }

// 0x8020C0D4
void CDynamicMeshBase::GetAbsoluteRootTranslate(vector3& out) const { out = m_rootPosition; }

// 0x8020C0F4
void CDynamicMeshBase::GetRelativeRootTranslate(vector3& out) const { out = m_rootMovement; }

// 0x8020C114
int CDynamicMeshBase::GetAnimReachedEnd() const {
    if (IsWaiting(*this))
        return false;
    int finished = false;
    if ((GetCurrentAnimationPlayMode() == 3 && m_state == 4) || m_state == 3)
        finished = true;
    return finished;
}

// 0x8020C1A4
int CDynamicMeshBase::GetAnimLooped() const { return m_state == 1 || m_state == 2; }

// 0x8020C1BC
void CDynamicMeshBase::SetHotPoints(const CHotPointResource* points, int count) {
    if (count) {
        m_hotPointCount = count;
        m_hotPoints = points;
        delete[] m_hotPointMatrices;
        m_hotPointMatrices = 0;
        m_hotPointMatrices = new matrix4[m_hotPointCount];
        for (int i = 0; i < count; ++i)
            Identity(m_hotPointMatrices[i]);
    }
}

// 0x8020C2A4
void CDynamicMeshBase::GetBindMatrix(int bone, matrix4& out) const { m_resource->m_skeleton.GetBindMatrix(bone, out); }

// 0x8020C2CC: starts one animation on each channel
void CDynamicMeshBase::SetAnimationPair(const CAnimData& first, const CAnimData& second) {
    if (!AnimationCount())
        return;
    m_current = 0;
    m_count = 1;
    m_requests[0] = first;
    m_startTimes[0] = 0.0f;
    m_secondCurrent = 0;
    m_secondCount = 1;
    m_secondRequests[0] = second;
    m_startTimes[1] = 0.0f;
    if (!m_started) {
        m_secondRequests[0].m_blendType = 0;
        m_requests[0].m_blendType = 0;
        m_started = 1;
    }
}

// 0x8020C3A4: changes the blend between the two channels
void CDynamicMeshBase::SetAnimationPairDelta(float blend) {
    if (m_isPair && m_pairBlend != blend) {
        int second = blend < 0.5f ? 0 : 1;
        int wasSecond = m_pairBlend < 0.5f ? 0 : 1;
        if (second != wasSecond) {
            CAnimData request;
            if (!IsWaiting(*this)) {
                if (!second)
                    request.m_animation = m_data.m_animation;
                else
                    request.m_animation = m_secondData.m_animation;
            } else {
                request.m_animation = m_requests[m_current].m_animation;
            }
            CMesh::SetAnimation(request);
        }
    }
    m_pairBlend = blend;
}

// 0x8020C4B4: GetTranslationMasks
void CDynamicMeshBase::GetTranslationMasks(unsigned int flags, vector3& keep, vector3& remove) {
    keep.Set(flags & 1 ? 0.0f : 1.0f, flags & 2 ? 0.0f : 1.0f, flags & 4 ? 0.0f : 1.0f);
    remove.Set(flags & 8 ? 1.0f : 0.0f, flags & 16 ? 1.0f : 0.0f, flags & 32 ? 1.0f : 0.0f);
}

// 0x8020C578: EvaluateHotPoints
void CDynamicMeshBase::EvaluateHotPoints(const matrix4&, const matrix4* bones) {
    if (m_hotPoints) {
        const CHotPointResource* point = m_hotPoints;
        for (int i = 0; i < m_hotPointCount; ++i, ++point) {
            if (point->m_bone != -1)
                m_hotPointMatrices[i] = bones[point->m_bone];
        }
    }
}

// 0x8020C63C: GetBlendEval
CDynamicMeshBase::BlendCurve CDynamicMeshBase::GetBlendEval(eBlendType type) const {
    BlendCurve curve = BlendEvalLinear;
    switch (type) {
    case 1:
        break;
    case 2:
        curve = BlendEvalAccel;
        break;
    case 3:
        curve = BlendEvalDecel;
        break;
    case 4:
        curve = BlendEvalSlowInOut;
        break;
    }
    return curve;
}

// 0x8020C688: the four blend curves: straight, slow start, slow end, slow at both ends
float CDynamicMeshBase::BlendEvalLinear(float value) { return value; }

// 0x8020C68C
float CDynamicMeshBase::BlendEvalAccel(float value) { return 1.0f - x_cos__Ff(value * 1.5707964f); }

// 0x8020C6C4
float CDynamicMeshBase::BlendEvalDecel(float value) { return x_sin__Ff(value * 1.5707964f); }

// 0x8020C6F0
float CDynamicMeshBase::BlendEvalSlowInOut(float value) { return (x_cos__Ff((1.0f - value) * 3.1415927f) + 1.0f) * 0.5f; }

// 0x8020C740
void CDynamicMeshBase::InitializeBoneOverride(int bone, BoneOverride function, void* context, int isActive) const {
    if (!m_overrides)
        InitializeBoneOverrideTable();
    m_overrides[bone].m_function = function;
    m_overrides[bone].m_bone = bone;
    m_overrides[bone].m_isActive = isActive;
    m_overrides[bone].m_context = context;
}

// 0x8020C7CC
void CDynamicMeshBase::DeactivateOverrideBone(int bone) const { m_overrides[bone].m_isActive = 0; }

// 0x8020C7E0
void CDynamicMeshBase::ActivateOverrideBone(int bone) const { m_overrides[bone].m_isActive = 1; }

// 0x8020C7F4
int CDynamicMeshBase::IsOverrideBoneActive(int bone) const { return m_overrides[bone].m_isActive; }

// 0x8020C804
int CDynamicMeshBase::GetLocalMaterialIndexByName(const char* name) const {
    return find__Q25x_std7stringsCFPCci(m_resource, name, 0);
}

// Two constants that no code of the game reads.
extern const float lbl_80289F2C[2] = {0.0f, 0.0f};

// 0x8020C82C: gives the expression to a layer that is free, and the number of the layer; -1: none is free
int CDynamicMeshBase::SetMorphLayerAnimation(const CMorphExpressionData& morph) {
    int result = -1;
    if (m_morphLayers) {
        const Morph::CLayerData* layer = m_morphLayers;
        int i;
        for (i = 0; i <= 5; ++i, ++layer) {
            if (!layer->m_isActive)
                break;
        }
        if (i <= 5) {
            m_morphLayers[i].Start(morph.m_morph, morph.m_strength, morph.m_times[0], morph.m_times[1], morph.m_times[2]);
            result = i;
        }
    }
    return result;
}

// 0x8020C8C0: the frames per second of an expression
int CDynamicMeshBase::GetMorphSampleRate(int morph) const {
    int rate = 30;
    const Morph::CMorphStream* stream = m_resource->MorphStream(morph);
    if (stream)
        rate = stream->m_framesPerSecond;
    return rate;
}
