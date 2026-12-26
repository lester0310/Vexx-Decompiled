// Animated geometry, 0x800FA318 - 0x800FADE0.
// INFERRED: the file name, from the class.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026AB80[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026ABAC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026ABC8[] = "Filename not saved in release builds.";
}
struct Matrix4;
struct AnimationData { int id, first, last; float speed; int mode; float blend; int flags; };
struct Geometry;
struct Mesh {
    char field0[88];
    virtual void destroy();
    virtual void update(float seconds, float* from, float* to);
    virtual void render(const Matrix4& matrix, float alpha);
#define UNUSED4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
    virtual void a0(); virtual void a1(); virtual void a2();
    virtual int materialIndex(int part);
    UNUSED4(b) UNUSED4(c)
    virtual void setAnimation(const AnimationData& data);
    virtual void d1(); virtual void d2(); virtual void d3();
    UNUSED4(e)
    virtual void f0(); virtual void f1();
    virtual void loadAnimations(const void* streams);
    virtual void f3();
    virtual void hotPoint(int index, Matrix4& result) const;
    virtual void collisionHotPoint(int index, Matrix4& result) const;
    virtual void bindMatrix(int index, Matrix4& result) const;
    virtual void boneMatrixAtTime(Matrix4& result, int bone, float time, int flags) const;
    UNUSED4(g) UNUSED4(h)
    virtual void g8();
    virtual void initializeOverrideTable() const;
    virtual void initializeOverride(int bone, void* callback, const Matrix4& matrix, void* context, int flags) const;
    virtual void deactivateOverride(int bone) const;
    virtual void activateOverride(int bone) const;
    virtual int isOverrideActive(int bone) const;
    virtual void forceMaterial(int material);
    virtual int material();
};
extern "C" {
void AddReference__38TResourceManager_18CGeometryResources_FUi(int, int);
void DelReference__38TResourceManager_18CGeometryResources_FUi(int, int);
}
// Counted handles of a loaded resource.
struct FileToken {
    int file, reference;
    FileToken(const FileToken& other) : file(other.file), reference(other.reference) { AddReference__38TResourceManager_18CGeometryResources_FUi(reference, file); }
    void release() { DelReference__38TResourceManager_18CGeometryResources_FUi(reference, file); }
    inline int isLoaded() const;
    inline void* get() const;
    ~FileToken() { release(); }
};
struct GeometryActor { char field0[40]; signed char type; char field29[11]; unsigned flags; char field38[552];
    int has(unsigned mask) const { if (!(flags & mask)) return 0; return 1; }
#define UNUSED10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
    UNUSED10(a) UNUSED10(b) UNUSED10(c) UNUSED10(d) UNUSED10(e)
    virtual void geometryLoaded(Geometry* geometry);
    virtual void animationsLoaded(Geometry* geometry);
    virtual void geometryReady(Geometry* geometry);
};
struct Geometry {
    void* field0;
    Mesh* mesh;
    int material;
    FileToken file;
    const void* streamFiles;
    GeometryActor* actor;
    float multiplier;
    int multiplierMode;
    int finished;
    AnimationData* animation;
    void (*callback)(void*);
    void* context;
    const void* methods;
};
// The animation timer.
struct AnimTimer {
    AnimTimer* next;
    const void* methods;
    int field8;
    int frame;
    float rate, field14;
    int frameCount;
    float time, duration;
    int looping, loopFrame, loopStart, field30;
    float field34, field38, field3C;
};
extern const char __vt__9CGeometry[], __vt__5CMesh[], __vt__10CAnimTimer[], __vt__14CAnimLinkToken[];
extern void* gGeometryResourceManager;
extern "C" {
void __dl__19CGameClassAllocatorPv(void*);
void __builtin_delete(void*);
void Unload__11CMeshLoaderFP5CMesh(Mesh*);
void LoadResources__24CGeometryResourceManagerFPCciScb(FileToken*, void*, const char*, int, int, int);
void SetResourceCallback__38TResourceManager_18CGeometryResources_F37TResourceHandle_18CGeometryResources_PFPv_vPv(void*, FileToken, void (*)(void*), void*);
const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
}
struct DeletableMesh { char field0[76]; virtual void destroy(int flags); };
struct DeletableModel { char field0[128]; virtual void destroy(int flags); };
struct GeometryResources { DeletableMesh* mesh; DeletableModel* model; void* streams; };
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} void set(float a, float b, float c) { x = a; y = b; z = c; } void clear() { x = y = z = 0.0f; } void add(const Vector3& v, float s) { set(x + v.x * s, y + v.y * s, z + v.z * s); } void add(const Vector3& v) { set(x + v.x, y + v.y, z + v.z); } };
struct MeshAnimations;
struct AnimTimerList { int field0; AnimTimer **first, **last; int limit; };
struct MeshState {
    int field0;
    MeshAnimations* animations;
    int field8;
    float fieldC;
    Vector3 field10, field1C, field28;
    float field34;
    int ready, field3C;
    Geometry* geometry;
    AnimTimerList timers;
    int field54;
    const void* methods;
};
extern "C" {
void __dt__16CSplittingPlanesFv(void*, int);
}
struct FileManager { char field0[72]; virtual void a(); virtual void b(); virtual void c(); virtual void** resource(int file); };
extern "C" {
int fn_80245E58(int manager, int file);
Mesh* CreateFromResource__11CMeshLoaderFP13CMeshResource(void* model);
void fn_800FB7F0(MeshState* self, Geometry* geometry);
}
inline int FileToken::isLoaded() const { return fn_80245E58(reference, file); }
inline void* FileToken::get() const { return *((FileManager*)reference)->resource(file); }
struct StreamName { const char* skeleton; const char* morph; int hasMorph() const { return ((const int*)morph)[-2]; } const char* morphName() const { return *morph ? morph : 0; } };
struct StreamNames { int field0; const StreamName *first, *last; int size() const { return last - first; } const StreamName& operator[](unsigned i) const { return first[i]; } };
extern "C" {
void Initialize__9CGeometryFv(Geometry* self);
void fn_800FA820(void* geometry);

// String of the inline functions that wait for a resource.
extern const char lbl_8026ABF0[] = "Blocking on an async load for CRC=%x.\n";

// 0x800FA318 fn_800FA318
static inline void finish(Geometry* self) {
    self->finished = 1;
    if (self->actor) self->actor->geometryReady(self);
    if (self->callback) {
        self->callback(self->context);
        self->callback = 0;
    }
    if (self->animation) {
        if (self->mesh) self->mesh->setAnimation(*self->animation);
        delete self->animation;
    }
}
void fn_800FA318(void* geometry) {
    Geometry* self = (Geometry*)geometry;
    if (self->file.isLoaded() && self->file.get() && !self->mesh) {
        self->mesh = CreateFromResource__11CMeshLoaderFP13CMeshResource(self->file.get());
        if (self->actor) self->actor->geometryLoaded(self);
        const StreamNames* names = (const StreamNames*)self->streamFiles;
        if (names && names->size()) {
            self->mesh->loadAnimations(names);
            fn_800FB7F0((MeshState*)self->mesh, self);
        } else finish(self);
    } else finish(self);
}

// 0x800FA544 CGeometryResources::CGeometryResources
int* __ct__18CGeometryResourcesFv(int* self) {
    self[2] = self[1] = self[0] = 0;
    return self;
}

// 0x800FA55C CGeometryResources::~CGeometryResources
void __dt__18CGeometryResourcesFv(GeometryResources* self, int flags) {
    if (self->mesh) self->mesh->destroy(3);
    if (self->model) self->model->destroy(3);
    if (self->streams) __dt__16CSplittingPlanesFv(self->streams, 3);
    if (flags & 1) __builtin_delete(self);
}

// 0x800FA5FC CGeometry::CGeometry
Geometry* __ct__9CGeometryFPCciScPC20CStreamFileNamesList(Geometry* self, const char* name, int flags, signed char type, const void* streams) {
    self->methods = __vt__9CGeometry;
    LoadResources__24CGeometryResourceManagerFPCciScb(&self->file, gGeometryResourceManager, name, flags, type, 0);
    self->streamFiles = streams;
    self->actor = 0;
    Initialize__9CGeometryFv(self);
    SetResourceCallback__38TResourceManager_18CGeometryResources_F37TResourceHandle_18CGeometryResources_PFPv_vPv(gGeometryResourceManager, self->file, fn_800FA820, self);
    return self;
}

// 0x800FA6AC CGeometry::CGeometry
static inline signed char typeOf(const GeometryActor* actor) {
    if (actor) return actor->type;
    return 0;
}
Geometry* __ct__9CGeometryFP6CActorPCcPC20CStreamFileNamesList(Geometry* self, GeometryActor* actor, const char* name, const void* streams) {
    self->methods = __vt__9CGeometry;
    LoadResources__24CGeometryResourceManagerFPCciScb(&self->file, gGeometryResourceManager, name, actor && actor->has(2), typeOf(actor), 0);
    self->streamFiles = streams;
    self->actor = actor;
    Initialize__9CGeometryFv(self);
    SetResourceCallback__38TResourceManager_18CGeometryResources_F37TResourceHandle_18CGeometryResources_PFPv_vPv(gGeometryResourceManager, self->file, fn_800FA820, self);
    return self;
}

// 0x800FA784 CGeometry::~CGeometry
void __dt__9CGeometryFv(Geometry* self, int flags) {
    self->methods = __vt__9CGeometry;
    Unload__11CMeshLoaderFP5CMesh(self->mesh);
    Initialize__9CGeometryFv(self);
    self->file.release();
    if (flags & 1) __dl__19CGameClassAllocatorPv(self);
}

// 0x800FA7E8 CGeometry::Initialize
void Initialize__9CGeometryFv(Geometry* self) {
    self->material = -1;
    self->multiplier = 1.0f;
    self->multiplierMode = 1;
    self->mesh = 0;
    self->finished = 0;
    self->animation = 0;
    self->callback = 0;
    self->context = 0;
}

// 0x800FA820 CGeometry::FileLoaded
void fn_800FA318(void*);
void fn_800FA820(void* geometry) { fn_800FA318(geometry); }

// 0x800FA840 fn_800FA840
void fn_800FA840(Geometry* self) {
    if (self->actor) self->actor->animationsLoaded(self);
    finish(self);
}

// 0x800FA918 CGeometry::Update
void Update__9CGeometryFf(Geometry* self, float seconds) {
    if (self->mesh) self->mesh->update(seconds, 0, 0);
}

// 0x800FA960 CGeometry::Update
void Update__9CGeometryFfPfPf(Geometry* self, float seconds, float* from, float* to) {
    if (self->mesh) self->mesh->update(seconds * self->multiplier, from, to);
}

// 0x800FA9AC CGeometry::Render
void Render__9CGeometryFPC7matrix4f(Geometry* self, const Matrix4& matrix, float alpha) {
    if (self->mesh) self->mesh->render(matrix, alpha);
}

// 0x800FA9EC CGeometry::GetBindMatrix
void GetBindMatrix__9CGeometryCFiR7matrix4(const Geometry* self, int index, Matrix4& result) {
    if (self->mesh) self->mesh->bindMatrix(index, result);
}

// 0x800FAA2C CGeometry::GetHotPoint
void GetHotPoint__9CGeometryCFiR7matrix4(const Geometry* self, int index, Matrix4& result) {
    if (self->mesh) self->mesh->hotPoint(index, result);
}

// 0x800FAA6C CGeometry::GetCollisionHotPoint
void GetCollisionHotPoint__9CGeometryCFiR7matrix4(const Geometry* self, int index, Matrix4& result) {
    if (self->mesh) self->mesh->collisionHotPoint(index, result);
}

// 0x800FAAAC CGeometry::GetBoneMatrixAtGivenTime
void GetBoneMatrixAtGivenTime__9CGeometryCFR7matrix4ifi(const Geometry* self, Matrix4& result, int bone, float time, int flags) {
    if (self->mesh) self->mesh->boneMatrixAtTime(result, bone, time, flags);
}

// 0x800FAAEC CGeometry::InitializeBoneOverrideTable
void InitializeBoneOverrideTable__9CGeometryCFv(const Geometry* self) {
    if (self->mesh) self->mesh->initializeOverrideTable();
}

// 0x800FAB2C CGeometry::InitializeBoneOverride
void InitializeBoneOverride__9CGeometryCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(const Geometry* self, int bone, void* callback, const Matrix4& matrix, void* context, int flags) {
    if (self->mesh) self->mesh->initializeOverride(bone, callback, matrix, context, flags);
}

// 0x800FAB6C CGeometry::DeactivateOverrideBone
void DeactivateOverrideBone__9CGeometryCFi(const Geometry* self, int bone) {
    if (self->mesh) self->mesh->deactivateOverride(bone);
}

// 0x800FABAC CGeometry::ActivateOverrideBone
void ActivateOverrideBone__9CGeometryCFi(const Geometry* self, int bone) {
    if (self->mesh) self->mesh->activateOverride(bone);
}

// 0x800FABEC CGeometry::IsOverrideBoneActive
int IsOverrideBoneActive__9CGeometryCFi(const Geometry* self, int bone) {
    return !self->mesh ? 0 : self->mesh->isOverrideActive(bone);
}

// 0x800FAC34 CGeometry::ForceMaterial
void ForceMaterial__9CGeometryFi(Geometry* self, int material) {
    self->material = material;
    if (self->mesh) self->mesh->forceMaterial(material);
}

// 0x800FAC78 CGeometry::GetMaterial
int GetMaterial__9CGeometryFv(Geometry* self) {
    if (self->material == -1 && self->mesh) return self->mesh->material();
    return self->material;
}

// 0x800FACCC CGeometry::SetAnimationMultiplier
void SetAnimationMultiplier__9CGeometryFfi(Geometry* self, float multiplier, int mode) {
    self->multiplier = *max__H1Zf_5x_stdRCX01T1_RCX01(multiplier, 0.0f);
    self->multiplierMode = mode;
}

// 0x800FAD20 CGeometry::AnimationMultiplier
float AnimationMultiplier__9CGeometryCFv(const float* self) {
    return self[7];
}

// 0x800FAD28 CGeometry::SetAnimation
void SetAnimation__9CGeometryFRC9CAnimData(Geometry* self, const AnimationData& data) {
    if (self->mesh) self->mesh->setAnimation(data);
    else self->animation = new AnimationData(data);
    if (self->multiplierMode) self->multiplier = 1.0f;
}

// 0x800FADD8 CGeometry::ReplaceMesh
void ReplaceMesh__9CGeometryFP5CMesh(Geometry* self, Mesh* mesh) { self->mesh = mesh; }
}
