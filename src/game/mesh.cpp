// Mesh, 0x800FADE0 - 0x800FB89C.
struct Geometry;
extern "C" {
void AddReference__38TResourceManager_18CGeometryResources_FUi(int, int);
void DelReference__38TResourceManager_18CGeometryResources_FUi(int, int);
void AddReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(int, int);
void DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(int, int);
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
struct StreamToken {
    int file, reference;
    StreamToken() {}
    StreamToken(const StreamToken& other) : file(other.file), reference(other.reference) { AddReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(reference, file); }
    ~StreamToken() { DelReference__42TResourceManager_Q24Anim15CSkeletonStream_FUi(reference, file); }
};
struct StreamRequest { void* owner; StreamToken token; };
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
extern "C" {
void* __nw__19CGameClassAllocatorUi(unsigned);
void __builtin_delete(void*);
void fn_80246228(void*);
void __ct__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FRCQ25x_std24allocator_P10CAnimTimer_(void*, const struct Allocator&);
void UNREF__FRCi(const int&);
}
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
struct Allocator { Allocator() {} };
extern "C" {
void LogWarning__5CGameFPCce(void*, const char*, ...);
extern void* _g_Game;
}
struct ByteColor { unsigned char r, g, b, a; ByteColor() {} ByteColor(int x, int y, int z, int w) { a = w; r = x; g = y; b = z; } ByteColor(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { a = w; b = z; g = y; r = x; } void set(int x, int y, int z, int w) { a = w; r = x; g = y; b = z; } void setRgba(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { r = x; g = y; b = z; a = w; } void fromFloats(float x, float y, float z, float w) { r = (int)(x * 255.0f); g = (int)(y * 255.0f); b = (int)(z * 255.0f); a = (int)(w * 255.0f); } ByteColor(unsigned char x, unsigned char y, unsigned char z, unsigned char w, void*) { r = x; g = y; b = z; a = w; } };
struct MeshBuilder { int field0; AnimTimer **first, **last; int limit; MeshBuilder() { __ct__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FRCQ25x_std24allocator_P10CAnimTimer_(this, Allocator()); } inline ~MeshBuilder();
    AnimTimer** begin() const { return first; }
    AnimTimer** end() const { return last; }
    AnimTimer* back() const { return last[-1]; }
    inline void popBack();
    inline void reserve(unsigned count);
    inline void pushBack(AnimTimer* const& timer);
};
struct MeshResource;
struct MeshObject { char field0[16]; Vector3 points[3]; char field34[16]; MeshBuilder list; int field54; virtual void destroy(int flags); MeshObject(); MeshObject(const MeshResource* resource); ~MeshObject(); };
extern "C" {
const char* DataFileName__5CGameCFPCc(void*, const char*);
void GetDataFileName__5CGameCFPCcPc(void*, const char*, char*);
}
struct MemoryPool {
    char field0[20];
    virtual void method8();
    virtual void* allocate(unsigned size, const char* file, int line);
    virtual void release(void* handle);
    virtual void method32();
    virtual void* resolve(void* handle);
};
struct AnimResourceManager { char field0[40]; MemoryPool* pool; };
extern "C" {
extern AnimResourceManager* _gAnimResourceManager;
}
inline float absolute(float a) { if (a < 0.0f) a = -a; return a; }
struct DestroyedTimer { int field0; virtual void destroy(int flags); };
struct TimerVector { int field0; AnimTimer **first, **last; int limit; int size() const { return last - first; } AnimTimer* at(unsigned i) const { return first[i]; } AnimTimer* const& operator[](unsigned i) const { return first[i]; } AnimTimer* const& operator()(unsigned i) const { return *(i + first); } };
struct MeshResource { char field0[32]; int skeleton; char field24[20]; TimerVector timers; };
extern "C" {
int fn_80246160(int manager, int file);
void fn_800FA840(Geometry* self);
void Initialize__5CMeshFv(MeshState* self);
void fn_800FB45C(int* self);
void __dt__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___Fv(void* vector, int flags);
void __dt__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___Fv(void* vector, int flags);
void fn_80245B58(void* vector, int flags);
void __dt__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__Fv(void* vector, int flags);
void __ct__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRCQ25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream__(void* vector, const Allocator&);
void __ct__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRCQ25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream__(void* vector, const Allocator&);
void fn_80245D2C(void* vector, const Allocator&);
void pop_back__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__Fv(void* vector);
void reserve__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FUi(void* vector, unsigned count);
void push_back__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FRCP10CAnimTimer(void* vector, AnimTimer* const& timer);
AnimTimer* __ct__10CAnimTimerFRC10CAnimTimer(AnimTimer* self, const AnimTimer* other);
}
inline MeshBuilder::~MeshBuilder() { __dt__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__Fv(this, 2); }
inline void MeshBuilder::popBack() { pop_back__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__Fv(this); }
inline void MeshBuilder::reserve(unsigned count) { reserve__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FUi(this, count); }
inline void MeshBuilder::pushBack(AnimTimer* const& timer) { push_back__Q25x_std56vector_P10CAnimTimer_Q25x_std24allocator_P10CAnimTimer__FRCP10CAnimTimer(this, timer); }
struct StreamHandle { int file, reference; int isLoaded() const { return fn_80246160(reference, file); } };
struct StreamVector {
    int field0;
    StreamToken *first, *last;
    int limit;
    StreamVector() { __ct__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRCQ25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream__(this, Allocator()); }
    ~StreamVector() { __dt__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___Fv(this, 2); }
    int size() const { return last - first; }
    const StreamToken& operator[](unsigned i) const { return first[i]; }
    const StreamHandle& at(int i) const { return ((const StreamHandle*)first)[i]; }
};
struct MorphToken;
struct MorphVector { int field0; MorphToken *first, *last; int limit; inline int size() const; inline const MorphToken& back() const; MorphVector() { __ct__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRCQ25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream__(this, Allocator()); } ~MorphVector() { __dt__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___Fv(this, 2); } };
struct IndexVector { int fields[4]; IndexVector() { fn_80245D2C(this, Allocator()); } ~IndexVector() { fn_80245B58(this, 2); } };
struct MeshAnimations {
    StreamVector streams;
    MorphVector morphs;
    IndexVector morphIndex;
    int count, field34, field38;
    MeshAnimations() { fn_800FB45C((int*)this); }
    ~MeshAnimations() { count = 0; fn_800FB45C((int*)this); }
    int loaded() const {
        for (int i = 0; i < count; ++i)
            if (i >= streams.size() || streams.at(i).isLoaded() != 1) return 0;
        return 1;
    }
};
struct StreamName { const char* skeleton; const char* morph; int hasMorph() const { return ((const int*)morph)[-2]; } const char* morphName() const { return *morph ? morph : 0; } };
struct StreamNames { int field0; const StreamName *first, *last; int size() const { return last - first; } const StreamName& operator[](unsigned i) const { return first[i]; } };
extern "C" {
void DelReference__40TResourceManager_Q25Morph12CMorphStream_FUi(int, int);
void AddReference__40TResourceManager_Q25Morph12CMorphStream_FUi(int, int);
}
struct MorphToken {
    int file, reference;
    MorphToken(const MorphToken& other) : file(other.file), reference(other.reference) { AddReference__40TResourceManager_Q25Morph12CMorphStream_FUi(reference, file); }
    ~MorphToken() { DelReference__40TResourceManager_Q25Morph12CMorphStream_FUi(reference, file); }
};
struct AnimationRequest {
    MeshState* mesh;
    StreamToken token;
    AnimationRequest(MeshState* m, StreamToken t) : mesh(m), token(t) {}
};
struct MorphRequest { MeshState* mesh; int index; MorphRequest(MeshState* m, int i) : mesh(m), index(i) {} };
extern "C" {
int Load__Q25CMesh11CAnimationsFPC20CStreamFileNamesListP5CMesh(MeshAnimations* self, const StreamNames* names, MeshState* mesh);
void fn_800FB650(StreamRequest* self);
void fn_800FB78C(FileToken* self);
extern int gMorphResourceManager;
extern int (*_STDIO_FileExists)(const char*);
void reserve__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUi(StreamVector* self, int count);
void reserve__Q25x_std32vector_s_Q25x_std12allocator_s__FUi(IndexVector* self, int count);
StreamToken LoadResource__42TResourceManager_Q24Anim15CSkeletonStream_FPCc(AnimResourceManager* manager, const char* name);
void push_back__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRC41TResourceHandle_Q24Anim15CSkeletonStream_(StreamVector* self, const StreamToken& token);
void SetResourceCallback__42TResourceManager_Q24Anim15CSkeletonStream_F41TResourceHandle_Q24Anim15CSkeletonStream_PFPv_vPv(AnimResourceManager* manager, StreamToken token, void (*loaded)(StreamRequest*), void* context);
int FindResource__40TResourceManager_Q25Morph12CMorphStream_CFPCc(int manager, const char* name);
MorphToken LoadResource__40TResourceManager_Q25Morph12CMorphStream_FPCc(int manager, const char* name);
void push_back__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRC39TResourceHandle_Q25Morph12CMorphStream_(MorphVector* self, const MorphToken& token);
void push_back__Q25x_std32vector_s_Q25x_std12allocator_s__FRCs(IndexVector* self, const short& index);
void SetResourceCallback__40TResourceManager_Q25Morph12CMorphStream_F39TResourceHandle_Q25Morph12CMorphStream_PFPv_vPv(int manager, MorphToken token, void (*loaded)(FileToken*), void* context);
void fn_800FB7C8(int, int reference);
}

// 0x800FADE0 CMesh::CAnimations::Load
inline int MorphVector::size() const { return last - first; }
inline const MorphToken& MorphVector::back() const { return last[-1]; }
static inline int fileExists(const char* name) { return _STDIO_FileExists(name); }
static inline bool same(const StreamToken& a, const StreamToken& b) { return a.reference == b.reference && a.file == b.file; }
int Load__Q25CMesh11CAnimationsFPC20CStreamFileNamesListP5CMesh(MeshAnimations* self, const StreamNames* names, MeshState* mesh) {
    if (names && names->size()) {
        self->count = names->size();
        reserve__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUi(&self->streams, self->count);
        reserve__Q25x_std32vector_s_Q25x_std12allocator_s__FUi(&self->morphIndex, self->count);
        int i;
        for (i = 0; i < self->count; ++i) {}
        reserve__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FUi(&self->streams, self->count);
        for (i = 0; i < self->count; ++i) {
            char path[264];
            const char* file = DataFileName__5CGameCFPCc(_g_Game, (*names)[i].skeleton);
            push_back__Q25x_std116vector_41TResourceHandle_Q24Anim15CSkeletonStream__Q25x_std54allocator_41TResourceHandle_Q24Anim15CSkeletonStream___FRC41TResourceHandle_Q24Anim15CSkeletonStream_(&self->streams, LoadResource__42TResourceManager_Q24Anim15CSkeletonStream_FPCc(_gAnimResourceManager, file));
            bool found = false;
            for (unsigned j = 0; j < (unsigned)(self->streams.size() - 1); ++j) {
                if (same(self->streams[j], self->streams[self->streams.size() - 1])) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                AnimationRequest* request = new AnimationRequest(mesh, self->streams.last[-1]);
                SetResourceCallback__42TResourceManager_Q24Anim15CSkeletonStream_F41TResourceHandle_Q24Anim15CSkeletonStream_PFPv_vPv(_gAnimResourceManager, self->streams.last[-1], fn_800FB650, request);
            }
            if ((*names)[i].hasMorph()) {
                const char* morph = DataFileName__5CGameCFPCc(_g_Game, (*names)[i].morphName());
                GetDataFileName__5CGameCFPCcPc(_g_Game, morph, path);
                if (FindResource__40TResourceManager_Q25Morph12CMorphStream_CFPCc(gMorphResourceManager, path) || fileExists(path)) {
                    push_back__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___FRC39TResourceHandle_Q25Morph12CMorphStream_(&self->morphs, LoadResource__40TResourceManager_Q25Morph12CMorphStream_FPCc(gMorphResourceManager, path));
                    push_back__Q25x_std32vector_s_Q25x_std12allocator_s__FRCs(&self->morphIndex, self->morphs.size() - 1);
                    MorphRequest* request = new MorphRequest(mesh, i);
                    SetResourceCallback__40TResourceManager_Q25Morph12CMorphStream_F39TResourceHandle_Q25Morph12CMorphStream_PFPv_vPv(gMorphResourceManager, self->morphs.back(), fn_800FB78C, request);
                } else {
                    LogWarning__5CGameFPCce(_g_Game, "Could not load MorphStream: '%s' [%d]\n", path, i);
                    push_back__Q25x_std32vector_s_Q25x_std12allocator_s__FRCs(&self->morphIndex, -1);
                }
            } else push_back__Q25x_std32vector_s_Q25x_std12allocator_s__FRCs(&self->morphIndex, -1);
        }
    }
    return 1;
}

// 0x800FB14C CMesh::CMesh
MeshObject::MeshObject(const MeshResource* resource) {
    Initialize__5CMeshFv((MeshState*)this);
    ((MeshState*)this)->field0 = resource->skeleton;
    unsigned count = resource->timers.size();
    list.reserve(count);
    for (unsigned i = 0; i < count; ++i) {
        AnimTimer* timer = resource->timers[i];
        if (timer) list.pushBack(__ct__10CAnimTimerFRC10CAnimTimer((AnimTimer*)__nw__19CGameClassAllocatorUi(64), timer));
        else list.pushBack((AnimTimer*)timer);
    }
}
extern "C" {

// 0x800FB240 LoadStreams__5CMeshFPC20CStreamFileNamesList
static inline void clearAnimations(MeshState* self) {
    delete self->animations;
    self->animations = 0;
}
void LoadStreams__5CMeshFPC20CStreamFileNamesList(MeshState* self, const StreamNames* streams) {
    clearAnimations(self);
    self->animations = new MeshAnimations;
    Load__Q25CMesh11CAnimationsFPC20CStreamFileNamesListP5CMesh(self->animations, streams, self);
    if (self->animations && !self->animations->loaded()) self->ready = 0;
}

// 0x800FB380 CMesh::SetBounds
void SetBounds__5CMeshFPC7vector3(MeshState* self, const Vector3* bounds) {
    float width = absolute(bounds[0].x);
    float height = bounds[1].x;
    if (absolute(bounds[0].y) > width) width = absolute(bounds[0].y);
    if (absolute(bounds[0].z) > width) width = absolute(bounds[0].z);
    if (bounds[1].y > height) height = bounds[1].y;
    if (bounds[1].z > height) height = bounds[1].z;
    self->field34 = width + height;
    for (int i = 0; i < 3; ++i) (&self->field10)[i] = bounds[i];
}

// 0x800FB45C fn_800FB45C
void fn_800FB45C(int* self) {
    self[12] = 0;
    fn_80246228(self);
}
}

// 0x800FB484 CMesh::CMesh
MeshObject::MeshObject() { Initialize__5CMeshFv((MeshState*)this); }

// 0x800FB4DC CMesh::~CMesh
MeshObject::~MeshObject() {
    clearAnimations((MeshState*)this);
    while (list.end() > list.begin()) {
        DestroyedTimer* timer = (DestroyedTimer*)list.back();
        if (timer) timer->destroy(3);
        list.popBack();
    }
    Initialize__5CMeshFv((MeshState*)this);
}
extern "C" {

// String of the inline functions that wait for a resource.
extern const char lbl_8026ACC0[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_8026ACE8[] = "rb";

// 0x800FB5E4 CMesh::Initialize
void Initialize__5CMeshFv(MeshState* self) {
    self->field0 = 0;
    self->animations = 0;
    self->field8 = 0;
    self->geometry = 0;
    self->fieldC = 0.0f;
    self->ready = 1;
    self->field54 = -1;
    self->field10.clear();
    self->field1C.clear();
    self->field28.clear();
    self->field34 = 0.0f;
    self->field3C = 1;
}

// 0x800FB650 fn_800FB650
void fn_800FB6C4(void* owner, StreamToken token);
void fn_800FB650(StreamRequest* self) {
    void* owner = self->owner;
    fn_800FB6C4(owner, self->token);
    delete self;
}

// 0x800FB6C4 fn_800FB6C4
void fn_800FB6C4(void* owner, StreamToken token) {
    MeshState* self = (MeshState*)owner;
    if (self->animations && self->animations->loaded()) {
        self->ready = 1;
        if (self->geometry) fn_800FA840(self->geometry);
    }
}

// 0x800FB78C fn_800FB78C
void fn_800FB78C(FileToken* self) {
    fn_800FB7C8(self->file, self->reference);
    __builtin_delete(self);
}

// 0x800FB7C8 fn_800FB7C8
void fn_800FB7C8(int, int reference) { UNREF__FRCi(reference); }

// 0x800FB7F0 fn_800FB7F0
void fn_800FB7F0(MeshState* self, Geometry* geometry) {
    self->geometry = geometry;
    if (self->animations && self->animations->loaded()) fn_800FA840(self->geometry);
}
}
