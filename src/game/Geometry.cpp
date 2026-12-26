// Animated geometry, 0x800FA318 - 0x800FADE0.
// INFERRED: the file name, from the class.
#include "game/actor.hpp"
#include "game/mesh_resource.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026AB80[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026ABAC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026ABC8[] = "Filename not saved in release builds.";
}

class CAnimData {
public:
    int m_animation, m_playMode, m_flags;
    float m_speed;
    int m_blend;
    float m_duration;
    int unknown24;
};
class CStreamFileNamesList {
public:
    struct Names {            // INFERRED: the name. Two x_std::string
        const char* m_skeleton;
        const char* m_morph;
    };
    int Size() const { return m_last - m_first; }

    int m_allocator;          // an x_std::vector<Names>
    const Names* m_first;
    const Names* m_last;
    const Names* m_end;
};
// The part of the class that this file uses; collision_octree.hpp has all of it, on other math types.
class CCollisionOctree {
public:
    char unknown0[128];
    // 128: the method table
    virtual ~CCollisionOctree();
};
class CSplittingPlanes {
public:
    ~CSplittingPlanes();
};
class CMeshLoader {
public:
    static CMesh* CreateFromResource(CMeshResource* resource);
    static void Unload(CMesh* mesh);
};
// What a geometry file has
class CGeometryResources {
public:
    CGeometryResources();
    ~CGeometryResources();

    CMeshResource* m_mesh;
    CCollisionOctree* m_collision;  // 4
    CSplittingPlanes* m_planes;     // 8
};
// The parts of the class that this file uses
class CGeometryResourceManager {
public:
    void AddReference(unsigned int number) __asm__("AddReference__38TResourceManager_18CGeometryResources_FUi");
    void DelReference(unsigned int number) __asm__("DelReference__38TResourceManager_18CGeometryResources_FUi");
    CGeometry::CFile LoadResources(const char* fileName, int unknown, signed char kind, bool isAsynchronous);
    void SetResourceCallback(CGeometry::CFile file, void (*function)(void*), void* argument) __asm__("SetResourceCallback__38TResourceManager_18CGeometryResources_F37TResourceHandle_18CGeometryResources_PFPv_vPv");
    int IsLoaded(int number) __asm__("IsLoaded__38TResourceManager_18CGeometryResources_CFUi");  // INFERRED: the name

    char unknown0[72];
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual CGeometryResources* Resource(int number);  // 4: INFERRED, the name
};
extern CGeometryResourceManager* gGeometryResourceManager;
extern "C" {
void SetOwner__5CMeshFP9CGeometry(CMesh* mesh, CGeometry* geometry);   // calls AnimationsLoadedCallback when all animations are there
const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
}

inline CGeometry::CFile::CFile(const CFile& other) : m_number(other.m_number), m_manager(other.m_manager) { m_manager->AddReference(m_number); }
inline CGeometry::CFile::~CFile() { m_manager->DelReference(m_number); }
inline int CGeometry::CFile::IsLoaded() const { return m_manager->IsLoaded(m_number); }
inline CMeshResource* CGeometry::CFile::Mesh() const { return m_manager->Resource(m_number)->m_mesh; }

extern "C" {
// String of the inline functions that wait for a resource.
extern const char lbl_8026ABF0[] = "Blocking on an async load for CRC=%x.\n";
}

// CGeometry::AllResourcesAreLoaded of the PS2 build. Not a member here: the compiler would write a separate copy.
static inline void AllResourcesAreLoaded(CGeometry* self) {
    self->m_isLoaded = 1;
    if (self->m_actor) self->m_actor->HandleAllResourcesLoaded(self);
    if (self->m_loadedFunction) {
        self->m_loadedFunction(self->m_loadedArgument);
        self->m_loadedFunction = 0;
    }
    if (self->m_firstAnimation) {
        if (self->m_mesh) self->m_mesh->SetAnimation(*self->m_firstAnimation);
        delete self->m_firstAnimation;
    }
}

// 0x800FA318
void CGeometry::LoadFinished() {
    if (m_file.IsLoaded() && m_file.Mesh() && !m_mesh) {
        m_mesh = CMeshLoader::CreateFromResource(m_file.Mesh());
        if (m_actor) m_actor->HandleMeshLoaded(this);
        const CStreamFileNamesList* names = m_animations;
        if (names && names->Size()) {
            m_mesh->LoadStreams(names);
            SetOwner__5CMeshFP9CGeometry(m_mesh, this);
        } else AllResourcesAreLoaded(this);
    } else AllResourcesAreLoaded(this);
}

// 0x800FA544
CGeometryResources::CGeometryResources() : m_mesh(0), m_collision(0), m_planes(0) {}

// 0x800FA55C
CGeometryResources::~CGeometryResources() {
    delete m_mesh;
    delete m_collision;
    delete m_planes;
}

// 0x800FA5FC
CGeometry::CGeometry(const char* fileName, int unknown, signed char kind, const CStreamFileNamesList* animations)
    : m_file(gGeometryResourceManager->LoadResources(fileName, unknown, kind, false)), m_animations(animations), m_actor(0) {
    Initialize();
    gGeometryResourceManager->SetResourceCallback(m_file, LoadIsDoneCallback, this);
}

static inline signed char OrderOf(const CActor* actor) {
    if (actor) return actor->m_renderOrder;
    return 0;
}
static inline int HasKind(const CActor* actor, unsigned int kind) {
    if (!(actor->m_kinds & kind)) return 0;
    return 1;
}
// 0x800FA6AC
CGeometry::CGeometry(CActor* actor, const char* fileName, const CStreamFileNamesList* animations)
    : m_file(gGeometryResourceManager->LoadResources(fileName, actor && HasKind(actor, 2), OrderOf(actor), false)), m_animations(animations), m_actor(actor) {
    Initialize();
    gGeometryResourceManager->SetResourceCallback(m_file, LoadIsDoneCallback, this);
}

// 0x800FA784
CGeometry::~CGeometry() {
    CMeshLoader::Unload(m_mesh);
    Initialize();
}

// 0x800FA7E8
void CGeometry::Initialize() {
    m_material = -1;
    m_multiplier = 1.0f;
    m_isForOneAnimation = 1;
    m_mesh = 0;
    m_isLoaded = 0;
    m_firstAnimation = 0;
    m_loadedFunction = 0;
    m_loadedArgument = 0;
}

// 0x800FA820
void CGeometry::LoadIsDoneCallback(void* geometry) { static_cast<CGeometry*>(geometry)->LoadFinished(); }

// 0x800FA840
void CGeometry::AnimationsLoadedCallback() {
    if (m_actor) m_actor->HandleAnimationsLoaded(this);
    AllResourcesAreLoaded(this);
}

// 0x800FA918
void CGeometry::Update(float time) {
    if (m_mesh) m_mesh->Update(time, 0, 0);
}

// 0x800FA960
void CGeometry::Update(float time, float* from, float* to) {
    if (m_mesh) m_mesh->Update(time * m_multiplier, from, to);
}

// 0x800FA9AC
void CGeometry::Render(const matrix4* matrix, float alpha) {
    if (m_mesh) m_mesh->Render(*matrix, alpha);
}

// 0x800FA9EC
void CGeometry::GetBindMatrix(int bone, matrix4& matrix) const {
    if (m_mesh) m_mesh->GetBindMatrix(bone, matrix);
}

// 0x800FAA2C
void CGeometry::GetHotPoint(int number, matrix4& matrix) const {
    if (m_mesh) m_mesh->GetHotPoint(number, matrix);
}

// 0x800FAA6C
void CGeometry::GetCollisionHotPoint(int number, matrix4& matrix) const {
    if (m_mesh) m_mesh->GetCollisionHotPoint(number, matrix);
}

// 0x800FAAAC
void CGeometry::GetBoneMatrixAtGivenTime(matrix4& matrix, int bone, float time, int animation) const {
    if (m_mesh) m_mesh->GetBoneMatrixAtGivenTime(matrix, bone, time, animation);
}

// 0x800FAAEC
void CGeometry::InitializeBoneOverrideTable() const {
    if (m_mesh) m_mesh->InitializeBoneOverrideTable();
}

// 0x800FAB2C
void CGeometry::InitializeBoneOverride(int bone, BoneOverride function, void* context, int isActive) const {
    if (m_mesh) m_mesh->InitializeBoneOverride(bone, function, context, isActive);
}

// 0x800FAB6C
void CGeometry::DeactivateOverrideBone(int bone) const {
    if (m_mesh) m_mesh->DeactivateOverrideBone(bone);
}

// 0x800FABAC
void CGeometry::ActivateOverrideBone(int bone) const {
    if (m_mesh) m_mesh->ActivateOverrideBone(bone);
}

// 0x800FABEC
int CGeometry::IsOverrideBoneActive(int bone) const { return !m_mesh ? 0 : m_mesh->IsOverrideBoneActive(bone); }

// 0x800FAC34
void CGeometry::ForceMaterial(int material) {
    m_material = material;
    if (m_mesh) m_mesh->ForceMaterial(material);
}

// 0x800FAC78
int CGeometry::GetMaterial() {
    if (m_material == -1 && m_mesh) return m_mesh->GetMaterial();
    return m_material;
}

// 0x800FACCC
void CGeometry::SetAnimationMultiplier(float multiplier, int isForOneAnimation) {
    m_multiplier = *max__H1Zf_5x_stdRCX01T1_RCX01(multiplier, 0.0f);
    m_isForOneAnimation = isForOneAnimation;
}

// 0x800FAD20
float CGeometry::AnimationMultiplier() const { return m_multiplier; }

// 0x800FAD28
void CGeometry::SetAnimation(const CAnimData& animation) {
    if (m_mesh) m_mesh->SetAnimation(animation);
    else m_firstAnimation = new CAnimData(animation);
    if (m_isForOneAnimation) m_multiplier = 1.0f;
}

// 0x800FADD8
void CGeometry::ReplaceMesh(CMesh* mesh) { m_mesh = mesh; }
