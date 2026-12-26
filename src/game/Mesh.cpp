// Vexx (GJXP51) - CMesh: a model with its animations, and CMeshResource: its loaded data
// Range: 0x800FADE0 - 0x800FBDA0 (4032 bytes, 66 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x8026AC24-0x8026AD88, so the constants must stay literals. The build compares the two method
// tables that the classes make with the retail ones (0x802AF430 and 0x802AF5B8). The virtual functions of CMesh are empty here: the classes made from it replace the ones that they need.
#include "game/mesh_resource.hpp"
#include "game/x_string_field.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026AC24[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026AC50[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026AC6C[] = "Filename not saved in release builds.";

class CSkeletonStream {
public:
    char unknown0[76];
    float m_duration;  // 76
};

struct ResourceEntry {
    char unknown0[12];
    void* m_resource;  // 12
};

class CSkeletonStreamManager {
public:
    char unknown0[72];
    // 72: table of virtual functions
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual CSkeletonStream* GetResource(unsigned int id);  // 4
};
class CMorphStreamManager;

class CAnimTimerBase {
public:
    int unknown0;
    virtual ~CAnimTimerBase();  // 4: table of virtual functions
};
class CAnimTimer : public CAnimTimerBase {
public:
    static void* operator new(unsigned int size) __asm__("__nw__19CGameClassAllocatorUi");
    CAnimTimer(const CAnimTimer& other);
    void LoopAtFrame(int frame);

    char unknown8[56];
};

struct VectorAllocator {
    VectorAllocator() {}
};

struct AnimationRequest;
struct MorphRequest;
struct SkeletonHandle;
struct MorphHandle;
struct SkeletonHandles;
struct MorphHandles;
struct MorphIndices;

extern "C" {
extern void* _g_Game;
extern CSkeletonStreamManager* _gAnimResourceManager;
extern CMorphStreamManager* gMorphResourceManager;
extern void* _g_pMaterialManager;
extern int (*_STDIO_FileExists)(const char* name);

const char* DataFileName__5CGameCFPCc(void* game, const char* name);
void GetDataFileName__5CGameCFPCcPc(void* game, const char* name, char* path);
void LogWarning__5CGameFPCce(void* game, const char* format, ...);
int AllTexturesLoaded__16CMaterialManagerFP13CMaterialList(void* manager, CMaterialList* materials);
void AnimationsLoadedCallback__9CGeometryFv(CGeometry* geometry);
void UNREF__FRCi(const int&);

int IsLoaded__42TResourceManager_Q24Anim15CSkeletonStream_CFUi(CSkeletonStreamManager* manager, int id);  // the load status of a stream; 1: loaded
ResourceEntry* GetResourceEntry__27TResourceManagerCFUi(CSkeletonStreamManager* manager, unsigned int id);
void AddReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(CSkeletonStreamManager* manager, int id);
void DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(CSkeletonStreamManager* manager, int id);
void AddReference__40TResourceManager_Q25Morph12CMorphStream_FUi(CMorphStreamManager* manager, int id);
void DelReference__40TResourceManager_Q25Morph12CMorphStream_FUi(CMorphStreamManager* manager, int id);

// The functions of the x_std vectors
void __ct__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FRCQ25x_std24allocator_P10CAnimTimer_(CMesh::CTimers*, const VectorAllocator&);
void __dt__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__Fv(CMesh::CTimers*, int flags);
void pop_back__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__Fv(CMesh::CTimers*);
void reserve__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FUi(CMesh::CTimers*, unsigned int count);
void push_back__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FRCP10CAnimTimer(CMesh::CTimers*, CAnimTimer* const& timer);
void __ct__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRCQ25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream__(SkeletonHandles*, const VectorAllocator&);
void __dt__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___Fv(SkeletonHandles*, int flags);
void reserve__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUi(SkeletonHandles*, int count);
void push_back__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRC41TResourceHandle_Q24Anim15CSkeletonStream_(SkeletonHandles*, const SkeletonHandle&);
void __ct__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRCQ25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream__(MorphHandles*, const VectorAllocator&);
void __dt__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___Fv(MorphHandles*, int flags);
void push_back__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRC39TResourceHandle_Q25Morph12CMorphStream_(MorphHandles*, const MorphHandle&);
void __ct__Q25x_std32vector_s_Q25x_std12allocator_s__FRCQ25x_std12allocator_s_(MorphIndices*, const VectorAllocator&);
void __dt__Q25x_std32vector_s_Q25x_std12allocator_s__Fv(MorphIndices*, int flags);
void reserve__Q25x_std32vector_s_Q25x_std12allocator_s__FUi(MorphIndices*, int count);
void push_back__Q25x_std32vector_s_Q25x_std12allocator_s__FRCs(MorphIndices*, const short& index);
void clear__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___Fv(CMesh::CAnimations*);  // clears the three vectors
}

inline CMesh::CTimers::CTimers() { __ct__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FRCQ25x_std24allocator_P10CAnimTimer_(this, VectorAllocator()); }
inline CMesh::CTimers::~CTimers() { __dt__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__Fv(this, 2); }
inline void CMesh::CTimers::PopBack() { pop_back__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__Fv(this); }
inline void CMesh::CTimers::Reserve(unsigned int count) { reserve__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FUi(this, count); }
inline void CMesh::CTimers::PushBack(CAnimTimer* const& timer) { push_back__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FRCP10CAnimTimer(this, timer); }

// Counted handles of a loaded resource
struct SkeletonHandle {
    int id;
    CSkeletonStreamManager* manager;

    SkeletonHandle(const SkeletonHandle& other) : id(other.id), manager(other.manager) {
        AddReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(manager, id);
    }
    ~SkeletonHandle() { DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(manager, id); }
    bool operator==(const SkeletonHandle& other) const { return manager == other.manager && id == other.id; }
    int IsLoaded() const { return IsLoaded__42TResourceManager_Q24Anim15CSkeletonStream_CFUi(manager, id); }
};
struct MorphHandle {
    int id;
    CMorphStreamManager* manager;

    MorphHandle(const MorphHandle& other) : id(other.id), manager(other.manager) {
        AddReference__40TResourceManager_Q25Morph12CMorphStream_FUi(manager, id);
    }
    ~MorphHandle() { DelReference__40TResourceManager_Q25Morph12CMorphStream_FUi(manager, id); }
};

struct SkeletonHandles {
    int allocator;
    SkeletonHandle *first, *last;
    int limit;

    SkeletonHandles() {
        __ct__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRCQ25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream__(this, VectorAllocator());
    }
    ~SkeletonHandles() { __dt__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___Fv(this, 2); }
    int Size() const { return last - first; }
    const SkeletonHandle& operator[](unsigned int i) const { return first[i]; }
    const SkeletonHandle& At(int i) const { return first[i]; }
    const SkeletonHandle& Back() const { return last[-1]; }
};
struct MorphHandles {
    int allocator;
    MorphHandle *first, *last;
    int limit;

    MorphHandles() {
        __ct__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRCQ25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream__(this, VectorAllocator());
    }
    ~MorphHandles() { __dt__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___Fv(this, 2); }
    int Size() const { return last - first; }
    const MorphHandle& Back() const { return last[-1]; }
};
struct MorphIndices {
    int words[4];

    MorphIndices() { __ct__Q25x_std32vector_s_Q25x_std12allocator_s__FRCQ25x_std12allocator_s_(this, VectorAllocator()); }
    ~MorphIndices() { __dt__Q25x_std32vector_s_Q25x_std12allocator_s__Fv(this, 2); }
};

extern "C" void Clear__Q25CMesh11CAnimationsFv(CMesh::CAnimations* self);

class CMesh::CAnimations {
public:
    CAnimations() { Clear__Q25CMesh11CAnimationsFv(this); }
    ~CAnimations() {
        m_count = 0;
        Clear__Q25CMesh11CAnimationsFv(this);
    }
    int Load(const CStreamFileNamesList* names, CMesh* mesh);
    int AreLoaded() const {
        for (int i = 0; i < m_count; ++i)
            if (i >= m_skeletons.Size() || m_skeletons.At(i).IsLoaded() != 1) return 0;
        return 1;
    }

    SkeletonHandles m_skeletons;
    MorphHandles m_morphs;        // 16
    MorphIndices m_morphIndices;  // 32: for each animation the number of its morph stream, or -1
    int m_count;                  // 48
    int unknown52, unknown56;
};

// The names of the files of one animation: the movement of the bones, and the changes of the shape
struct StreamFileNames {
    const char* skeleton;
    x_std::string morph;

    const char* MorphName() const { return *morph.c_str() ? morph.c_str() : 0; }
};
class CStreamFileNamesList {
public:
    int Size() const { return m_last - m_first; }
    const StreamFileNames& operator[](unsigned int i) const { return m_first[i]; }

    int m_allocator;
    const StreamFileNames *m_first, *m_last;
};

class CAnimData {
public:
    int m_number;
};

// What the callbacks get when a file has arrived
struct AnimationRequest {
    CMesh* mesh;
    SkeletonHandle handle;
    AnimationRequest(CMesh* m, SkeletonHandle h) : mesh(m), handle(h) {}
};
struct MorphRequest {
    CMesh* mesh;
    int index;
    MorphRequest(CMesh* m, int i) : mesh(m), index(i) {}
};

extern "C" {
void LoadedMeshAnimation__5CMeshFPv(AnimationRequest* request);
void LoadedAnAnimation__5CMeshF41TResourceHandle_Q24Anim15CSkeletonStream_(CMesh* mesh, SkeletonHandle handle);
void LoadedMeshMorph__5CMeshFPv(MorphRequest* request);
void LoadedAMorph__5CMeshF39TResourceHandle_Q25Morph12CMorphStream_(CMesh* mesh, int index);
SkeletonHandle LoadResource__42TResourceManager_Q24Anim15CSkeletonStream_FPCc(CSkeletonStreamManager* manager, const char* name);
void SetResourceCallback__42TResourceManager_Q24Anim15CSkeletonStream_F41TResourceHandle_Q24Anim15CSkeletonStream_PFPv_vPv(CSkeletonStreamManager* manager, SkeletonHandle handle, void (*loaded)(AnimationRequest*), void* context);
int FindResource__40TResourceManager_Q25Morph12CMorphStream_CFPCc(CMorphStreamManager* manager, const char* name);
MorphHandle LoadResource__40TResourceManager_Q25Morph12CMorphStream_FPCc(CMorphStreamManager* manager, const char* name);
void SetResourceCallback__40TResourceManager_Q25Morph12CMorphStream_F39TResourceHandle_Q25Morph12CMorphStream_PFPv_vPv(CMorphStreamManager* manager, MorphHandle handle, void (*loaded)(MorphRequest*), void* context);
}

static inline int FileExists(const char* name) { return _STDIO_FileExists(name); }
static inline float Absolute(float a) {
    if (a < 0.0f) a = -a;
    return a;
}

static inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }
static inline void SetIdentity(quaternion& q) {
    q.x = q.y = q.z = 0.0f;
    q.w = 1.0f;
}

// 0x800FADE0 (876 bytes): starts to load the animations. The callbacks tell the mesh when they have arrived.
int CMesh::CAnimations::Load(const CStreamFileNamesList* names, CMesh* mesh) {
    if (names && names->Size()) {
        m_count = names->Size();
        reserve__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUi(&m_skeletons, m_count);
        reserve__Q25x_std32vector_s_Q25x_std12allocator_s__FUi(&m_morphIndices, m_count);
        int i;
        for (i = 0; i < m_count; ++i) {}
        reserve__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUi(&m_skeletons, m_count);
        for (i = 0; i < m_count; ++i) {
            char path[264];
            const char* file = DataFileName__5CGameCFPCc(_g_Game, (*names)[i].skeleton);
            push_back__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRC41TResourceHandle_Q24Anim15CSkeletonStream_(&m_skeletons, LoadResource__42TResourceManager_Q24Anim15CSkeletonStream_FPCc(_gAnimResourceManager, file));
            // One callback is enough for a file that is used twice.
            bool found = false;
            for (unsigned int j = 0; j < (unsigned int)(m_skeletons.Size() - 1); ++j) {
                if (m_skeletons[j] == m_skeletons[m_skeletons.Size() - 1]) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                AnimationRequest* request = new AnimationRequest(mesh, m_skeletons.Back());
                SetResourceCallback__42TResourceManager_Q24Anim15CSkeletonStream_F41TResourceHandle_Q24Anim15CSkeletonStream_PFPv_vPv(_gAnimResourceManager, m_skeletons.Back(), LoadedMeshAnimation__5CMeshFPv, request);
            }
            if ((*names)[i].morph.length()) {
                const char* morph = DataFileName__5CGameCFPCc(_g_Game, (*names)[i].MorphName());
                GetDataFileName__5CGameCFPCcPc(_g_Game, morph, path);
                if (FindResource__40TResourceManager_Q25Morph12CMorphStream_CFPCc(gMorphResourceManager, path) || FileExists(path)) {
                    push_back__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRC39TResourceHandle_Q25Morph12CMorphStream_(&m_morphs, LoadResource__40TResourceManager_Q25Morph12CMorphStream_FPCc(gMorphResourceManager, path));
                    push_back__Q25x_std32vector_s_Q25x_std12allocator_s__FRCs(&m_morphIndices, m_morphs.Size() - 1);
                    MorphRequest* request = new MorphRequest(mesh, i);
                    SetResourceCallback__40TResourceManager_Q25Morph12CMorphStream_F39TResourceHandle_Q25Morph12CMorphStream_PFPv_vPv(gMorphResourceManager, m_morphs.Back(), LoadedMeshMorph__5CMeshFPv, request);
                } else {
                    LogWarning__5CGameFPCce(_g_Game, "Could not load MorphStream: '%s' [%d]\n", path, i);
                    push_back__Q25x_std32vector_s_Q25x_std12allocator_s__FRCs(&m_morphIndices, -1);
                }
            } else push_back__Q25x_std32vector_s_Q25x_std12allocator_s__FRCs(&m_morphIndices, -1);
        }
    }
    return 1;
}

// 0x800FB14C (244 bytes): the mesh gets its own copies of the timers.
CMesh::CMesh(CMeshResource* resource) {
    Initialize();
    m_kind = resource->m_materials.m_meshKind;
    unsigned int count = resource->m_timers.Size();
    m_timers.Reserve(count);
    for (unsigned int i = 0; i < count; ++i) {
        CAnimTimer* timer = resource->m_timers.At(i);
        if (timer) m_timers.PushBack(new CAnimTimer(*timer));
        else m_timers.PushBack(0);
    }
}

// Not a member: GCC would keep a separate copy of an inline member next to the method table, and retail has none.
static inline void ClearAnimations(CMesh* mesh) {
    delete mesh->m_animations;
    mesh->m_animations = 0;
}

// 0x800FB240 (320 bytes)
void CMesh::LoadStreams(const CStreamFileNamesList* names) {
    ClearAnimations(this);
    m_animations = new CAnimations;
    m_animations->Load(names, this);
    if (m_animations && !m_animations->AreLoaded()) m_isReady = 0;
}

// 0x800FB380 (220 bytes)
void CMesh::SetBounds(const vector3* bounds) {
    float low = Absolute(bounds[0].x);
    float high = bounds[1].x;
    if (Absolute(bounds[0].y) > low) low = Absolute(bounds[0].y);
    if (Absolute(bounds[0].z) > low) low = Absolute(bounds[0].z);
    if (bounds[1].y > high) high = bounds[1].y;
    if (bounds[1].z > high) high = bounds[1].z;
    m_size = low + high;
    for (int i = 0; i < 3; ++i) m_bounds[i] = bounds[i];
}

// 0x800FB45C (40 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
extern "C" void Clear__Q25CMesh11CAnimationsFv(CMesh::CAnimations* self) {
    self->m_count = 0;
    clear__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___Fv(self);
}

// 0x800FB484 (88 bytes)
CMesh::CMesh() { Initialize(); }

// 0x800FB4DC (264 bytes)
CMesh::~CMesh() {
    ClearAnimations(this);
    while (m_timers.End() > m_timers.Begin()) {
        delete m_timers.Back();
        m_timers.PopBack();
    }
    Initialize();
}

// Strings of the inline functions that wait for a resource, not used in this build
extern const char lbl_8026ACC0[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_8026ACE8[] = "rb";

// 0x800FB5E4 (108 bytes)
void CMesh::Initialize() {
    m_kind = 0;
    m_animations = 0;
    m_currentAnimation = 0;
    m_geometry = 0;
    unknown12 = 0.0f;
    m_isReady = 1;
    m_forcedMaterial = -1;
    Clear(m_bounds[0]);
    Clear(m_bounds[1]);
    Clear(m_bounds[2]);
    m_size = 0.0f;
    m_shadowType = 1;
}

extern "C" {
// 0x800FB650 (116 bytes): called when the file of an animation has arrived
void LoadedMeshAnimation__5CMeshFPv(AnimationRequest* request) {
    CMesh* mesh = request->mesh;
    LoadedAnAnimation__5CMeshF41TResourceHandle_Q24Anim15CSkeletonStream_(mesh, request->handle);
    delete request;
}

// 0x800FB6C4 (200 bytes): the mesh is ready after its last animation.
void LoadedAnAnimation__5CMeshF41TResourceHandle_Q24Anim15CSkeletonStream_(CMesh* mesh, SkeletonHandle) {
    if (mesh->m_animations && mesh->m_animations->AreLoaded()) {
        mesh->m_isReady = 1;
        if (mesh->m_geometry) AnimationsLoadedCallback__9CGeometryFv(mesh->m_geometry);
    }
}

// 0x800FB78C (60 bytes): called when a morph file has arrived
void LoadedMeshMorph__5CMeshFPv(MorphRequest* request) {
    LoadedAMorph__5CMeshF39TResourceHandle_Q25Morph12CMorphStream_(request->mesh, request->index);
    delete request;
}

// 0x800FB7C8 (40 bytes)
void LoadedAMorph__5CMeshF39TResourceHandle_Q25Morph12CMorphStream_(CMesh*, int index) { UNREF__FRCi(index); }

// 0x800FB7F0 (172 bytes): the geometry learns at once when all animations are there already.
void SetOwner__5CMeshFP9CGeometry(CMesh* mesh, CGeometry* geometry) {
    mesh->m_geometry = geometry;
    if (mesh->m_animations && mesh->m_animations->AreLoaded()) AnimationsLoadedCallback__9CGeometryFv(mesh->m_geometry);
}
}

// 0x800FB89C - 0x800FBB04: the virtual functions of a mesh that has no such feature
void CMesh::Update(float, float*, float*) {}
int CMesh::HasGeometry() const { return 0; }
int CMesh::GetFace(int, vector3* bounds) {
    bounds[0].x = bounds[0].y = bounds[0].z = 0.0f;
    bounds[1].x = bounds[1].y = bounds[1].z = 0.0f;
    bounds[2].x = bounds[2].y = bounds[2].z = 0.0f;
    return 1;
}
int CMesh::GetMaterialCount() const { return 0; }
int CMesh::GetMaterial(int) const { return -1; }
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CMesh::GetPartMaterial(int) { return -1; }

// 0x800FB8FC (116 bytes)
void CMesh::SetAnimation(const CAnimData& animation) {
    int number = animation.m_number;
    if (number < 0) return;
    int count = 0;
    if (m_animations) count = m_animations->m_count;
    if (number >= count) return;
    if (m_animations) {
        const SkeletonHandle& handle = m_animations->m_skeletons.At(number);
        m_currentAnimation = GetResourceEntry__27TResourceManagerCFUi(handle.manager, handle.id)->m_resource;
    }
}

void CMesh::SetAnimation(const void*) {}
void CMesh::SetAnimationPair(const CAnimData&, const CAnimData&) {}
void CMesh::SetAnimationPairDelta(float) {}
int CMesh::GetCurrentAnimation() const { return -1; }
float CMesh::GetCurrentAnimationTime() const { return -1.0f; }
float CMesh::GetCurrentAnimationDuration() const { return -1.0f; }
int CMesh::GetCurrentAnimationPlayMode() const { return 0; }

// 0x800FB9A4 (128 bytes)
float CMesh::GetAnimationDuration(int number) const {
    CAnimations* animations = m_animations;
    float duration = -1.0f;
    if (animations) {
        CSkeletonStream* stream = 0;
        if (number != -1) {
            if (number >= 0 && number < animations->m_count) {
                const SkeletonHandle& handle = animations->m_skeletons.At(number);
                stream = handle.manager->GetResource(handle.id);
            }
        }
        // As in retail: a wrong number reads through a null pointer here.
        duration = stream->m_duration;
    }
    return duration;
}

// 0x800FBA24 (28 bytes)
void* CMesh::GetCurrentAnimationFile() const {
    if (m_animations) return m_currentAnimation;
    return 0;
}

void CMesh::SetCurrentAnimationTime(float) {}
void CMesh::SetAnimationSpeedScaler(float) {}
void CMesh::SetHotPoints(const CHotPointResource*, int) {}
void CMesh::GetBindMatrix(int, matrix4&) const {}
void CMesh::GetHotPoint(int, matrix4&) const {}
void CMesh::GetCollisionHotPoint(int, matrix4&) const {}
void CMesh::GetBoneMatrixAtGivenTime(matrix4&, int, float, int) const {}
int CMesh::GetAnimReachedEnd() const { return 0; }
int CMesh::GetAnimLooped() const { return 0; }
void CMesh::LoadMorphStreams(const CStreamFileNamesList*) {}
void CMesh::LoadMorphExpressionStreams(const CStreamFileNamesList*) {}
int CMesh::SetMorphLayerAnimation(const CMorphExpressionData&) { return -1; }
int CMesh::GetMorphSampleRate(int) const { return 30; }
void CMesh::GetAbsoluteRootTranslate(vector3& translation) const { translation.x = translation.y = translation.z = 0.0f; }
void CMesh::GetRelativeRootTranslate(vector3& translation) const { translation.x = translation.y = translation.z = 0.0f; }
void CMesh::GetAbsoluteRootRotate(quaternion& rotation) const {
    SetIdentity(rotation);
}
void CMesh::SetShadowType(int type) { m_shadowType = type; }
int CMesh::GetShadowType() { return m_shadowType; }
void CMesh::InitializeBoneOverrideTable() const {}
void CMesh::InitializeBoneOverride(int, BoneOverride, void*, int) const {}
void CMesh::DeactivateOverrideBone(int) const {}
void CMesh::ActivateOverrideBone(int) const {}
int CMesh::IsOverrideBoneActive(int) const { return 1; }
void CMesh::ShowSubspaces(int, const int*) {}
void CMesh::HideSubspaces(int, const int*) {}
int CMesh::GetNRenderTargetMaterials() { return 0; }
int CMesh::GetRenderTargetMaterialN(int) { return 0; }
void CMesh::SetMaterialNToRenderTargetAtN(int, int) {}
void CMesh::ForceMaterial(int material) { m_forcedMaterial = material; }
int CMesh::GetMaterial() { return 0; }
void CMesh::SetMaterialVisibility(int, float) {}
int CMesh::GetLocalMaterialIndexByName(const char*) const { return -1; }

// 0x800FBB38 (88 bytes)
void CMesh::SetMaterialPlayAndHoldAtFrame(int material, int frame) {
    if (material < 0) return;
    CTimers& timers = m_timers;
    if (material < timers.Size() && timers.At(material)) timers.At(material)->LoopAtFrame(frame);
}

// A constant that only a function removed by the linker used. INFERRED: its type.
extern const float lbl_8026AD10 = 0.0f;

// 0x800FBB90 (84 bytes)
CMeshResource::CMeshResource() : m_isReady(0), m_callback(0) {}

// 0x800FBBE4 (192 bytes)
CMeshResource::~CMeshResource() {
    m_materials.DeleteAllMaterials();
    while (m_timers.End() > m_timers.Begin()) {
        delete m_timers.Back();
        m_timers.PopBack();
    }
}

// 0x800FBCA4 (112 bytes)
void CMeshResource::LoadedATexture() {
    if (AllTexturesLoaded__16CMaterialManagerFP13CMaterialList(_g_pMaterialManager, &m_materials)) {
        m_isReady = 1;
        if (m_callback) {
            m_callback(m_arguments[0], m_arguments[1], m_arguments[2]);
            m_callback = 0;
        }
    }
}

// 0x800FBD14 (140 bytes): calls the function at once when all textures are there already.
void CMeshResource::SetReadyCallback(ReadyCallback callback, unsigned int first, unsigned int second, unsigned int third) {
    if (AllTexturesLoaded__16CMaterialManagerFP13CMaterialList(_g_pMaterialManager, &m_materials)) m_isReady = 1;
    if (m_isReady != 1) {
        m_callback = callback;
        m_arguments[0] = first;
        m_arguments[1] = second;
        m_arguments[2] = third;
    } else {
        callback(first, second, third);
    }
}

// Strings of the inline functions in x_debug.hpp, not used in this build. No code reads them: they are of a source file
// between this one and Morph.cpp that left no code
extern const char lbl_8026AD14[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026AD40[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026AD5C[] = "Filename not saved in release builds.";
