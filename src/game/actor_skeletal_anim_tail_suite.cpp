// Skeletal animation streams, animation timers, widgets and geometry, 0x800EC998 - 0x800FB89C.
struct Matrix4;
struct AnimLinkToken;
struct Mesh {
    char field0[88];
    virtual void destroy();
    virtual void update(float seconds, float* from, float* to);
    virtual void render(const Matrix4& matrix, float alpha);
#define UNUSED4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
    UNUSED4(a) UNUSED4(b) UNUSED4(c) UNUSED4(d) UNUSED4(e) UNUSED4(f)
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
void fn_80229D70(int, int);
void fn_0x80229CF8(int, int);
void fn_80229EBC(int, int);
void fn_0x80229E44(int, int);
}
// Counted handles of a loaded resource.
struct FileToken {
    int file, reference;
    FileToken(const FileToken& other) : file(other.file), reference(other.reference) { fn_80229D70(reference, file); }
    void release() { fn_0x80229CF8(reference, file); }
    ~FileToken() { release(); }
};
struct StreamToken {
    int file, reference;
    StreamToken() {}
    StreamToken(const StreamToken& other) : file(other.file), reference(other.reference) { fn_80229EBC(reference, file); }
    ~StreamToken() { fn_0x80229E44(reference, file); }
};
struct StreamRequest { void* owner; StreamToken token; };
struct GeometryActor { char field0[40]; signed char type; char field29[11]; unsigned flags;
    int has(unsigned mask) const { if (!(flags & mask)) return 0; return 1; } };
struct Geometry {
    void* field0;
    Mesh* mesh;
    int material;
    FileToken file;
    const void* streamFiles;
    GeometryActor* actor;
    float multiplier;
    int multiplierMode;
    int field24, field28, field2C, field30;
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
extern const char lbl_802AF3B8[], lbl_802AF430[], lbl_802AF390[], lbl_802B1730[];
extern void* lbl_802A6280;
extern int lbl_802A6348;
class CAlphaManager { public: void SetBlinkingStatus(int status); };
class CVideoActor { public: void Initialize(); void ParseProperty(); void Render(); };
struct Substitution;
class CWidget { public: void AddTextSubstitution(Substitution*); void End(); void ParseProperty(); };
extern "C" {
void __dl__19CGameClassAllocatorPv(void*);
void* __nw__19CGameClassAllocatorUi(unsigned);
void __builtin_delete(void*);
void __builtin_vec_delete(void*);
void fn_801F7AD8(Mesh*);
void fn_0x80229CF8(int, int);
void fn_80229D70(int, int);
void fn_80229EBC(int, int);
void fn_0x80229E44(int, int);
void fn_800AAA80(FileToken*, void*, const char*, int, int, int);
void fn_80245D54(void*, FileToken, void (*)(void*), void*);
const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
void fn_8013046C(AnimTimer*);
void fn_80130488(AnimTimer*, int);
void fn_801304E4(AnimTimer*);
void fn_80130548(AnimTimer*);
void fn_801306B4(AnimTimer*, AnimLinkToken*, int);
void fn_80246228(void*);
void fn_80246200(void*, const struct Allocator&);
void UNREF__FRCi(const int&);
}
struct SkeletonStream {
    int bones, rotationSize, field8, frames;
    void* data;
    void* rotations;
    unsigned char ownsData;
    void* translations;
    int list20[2];
    short boneCount;
    int list2C[2];
    void* names;
    float field38, field3C;
    short blockFrames, field42;
    int field44, id;
    float field4C;
    int field50, format;
};
struct IffChunk { const char* name; };
struct GeometryResources;
struct DeletableMesh { char field0[76]; virtual void destroy(int flags); };
struct DeletableModel { char field0[128]; virtual void destroy(int flags); };
struct GeometryResources { DeletableMesh* mesh; DeletableModel* model; void* streams; };
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} void set(float a, float b, float c) { x = a; y = b; z = c; } void clear() { x = y = z = 0.0f; } };
struct MeshState {
    int field0, field4, field8;
    float fieldC;
    Vector3 field10, field1C, field28;
    float field34;
    int field38, field3C, field40;
    int field44[4];
    int field54;
    const void* methods;
};
extern "C" {
void fn_802458B4(void*);
void fn_80245974(void*);
void fn_80245988(void*, int);
void fn_802458C8(void*, int);
int fn_800FDF5C(int);
void GCNFreeSPUMemory__FP6VAGMEM(void*);
void SMEM_StackPushMarker__Fv();
void* SMEM_StackAlloc__Fi(int);
void SMEM_StackPopToMarker__Fv();
void fn_80143AA4(void*, const void*, int);
void fn_801FC040(const char*, ...);
void fn_800FD150(void*, int);
extern const char lbl_8026A814[];
}
struct Parser;
struct Allocator { Allocator() {} };
extern "C" const char* m_EmptyData__Q25x_std6string;
struct String;
extern "C" void Delete__Q25x_std6stringFv(String*);
struct String {
    const char* data;
    int length() const { return ((const int*)data)[-2]; }
    void destroy() { if (data != m_EmptyData__Q25x_std6string) Delete__Q25x_std6stringFv(this); }
};
struct GeometryHolder { void* field0; Mesh* mesh; };
struct Actor {
    char field0[41];
    signed char order;
    char field2A[10];
    unsigned options;
    char field38[88];
    GeometryHolder* geometry;
    char field94[460];
    const void* methods;
};
#define VIRTUALS8(n) UNUSED4(n##x) UNUSED4(n##y)
struct ScreenShake : Actor {
    int field264;
    int kind, field26C;
    float field270, field274, field278, field27C, field280, field284, field288, field28C, field290, field294, field298, field29C, field2A0, field2A4, field2A8, field2AC, field2B0;
};
struct SpringPoint {
    Vector3 position, velocity, force;
    float mass;
    int field28;
    void* operator new[](unsigned size);
};
struct SpringSystem {
    float field0, field4, field8, fieldC, field10;
    SpringPoint *first, *second, *current, *next;
    int count;
    void* springs;
    int springCount;
};
struct SpringManager : Actor {
    int field264;
    SpringSystem system;
    float field298, field29C, field2A0, field2A4;
    int field2A8, field2AC;
    float field2B0, field2B4, field2B8;
    int field2BC;
    int list[2];
};
struct VideoActor : Actor {
    int field264, field268;
    String fileName;
    int field270, field274;
};
struct WaterActor : Actor {
    int field264;
    Mesh* mesh;
    float field26C, field270, field274;
    int field278, field27C;
};
struct VideoPlayer {
    char field0[8];
    void (*finished)(Actor*);
    Actor* owner;
    int field10;
    char field14[8];
    char name[268];
    int state;
    struct Methods;
};
struct Material { char field0[20]; unsigned flags; };
struct MaterialManager { char field0[5136]; Material* materials[1]; };
extern "C" {
Actor* __ct__6CActorFv_800BA1C4(Actor*);
Actor* __ct__6CActorFPCcPCcPCc_800BA2D4(Actor*, const char*, const char*, const char*);
void __dt__6CActorFv(Actor*, int);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(Actor*, int);
void SetRendered__6CActorFi(Actor*, int);
void SetCollision__6CActorFfi(Actor*, float, int);
void SetCollides__6CActorFi(Actor*, int);
void Setup__6CActorFv(Actor*);
int fn_800C9194(Actor*, Parser*);
void fn_800C812C(Actor*);
int GetProperty__15CTextFileParserFPvPC9CProperty(Parser*, void*, const void*);
float x_frand__Fff(float, float);
void* __nw__FUi(unsigned);
void* __nwa__FUiPCci(unsigned);
void* fn_80244FA8(void*, const Allocator&);
void __as__Q25x_std6stringFPCc(String*, const char*);
int x_strncmp__FPCcT0i(const char*, const char*, int);
int fn_80084344(VideoPlayer*, const char*, float);
void LogWarning__5CGameFPCce(void*, const char*, ...);
extern void* _g_Game;
extern MaterialManager* _g_pMaterialManager;
extern VideoPlayer* lbl_802A4B48;
extern const char lbl_802AE000[], lbl_802AE318[], lbl_80269E1C[], lbl_802AE9B8[], lbl_8026A0B0[], lbl_8026A16C[], lbl_802AECD0[], lbl_8026A270[];
extern char lbl_802A6330[];
}
inline void* SpringPoint::operator new[](unsigned size) { return __nwa__FUiPCci(size); }
struct Widget;
struct WidgetMethods {
    char field0[608];
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void refresh();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101();
    virtual int activate();
    virtual int moveNext();
    virtual int movePrevious();
    virtual int accept();
    virtual void cancel();
    virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110();
    virtual void finalize();
};
struct AutoRepeat { float field0, delay; int field8, fieldC, count; float time, next; };
struct Substitution { int field0; String from, to; };
struct SubstitutionList {
    int allocator;
    Substitution **first, **last, **capacity;
    Substitution** const& begin() const { return first; }
    Substitution** const& end() const { return last; }
    bool empty() const { return !(end() > begin()); }
    int size() const { return last - first; }
    Substitution*& back() { return end()[-1]; }
    void pop();
};
struct DeletableSprite { char field0[76]; virtual void destroy(int flags); };
struct Widget {
    char field0[32];
    Widget *next, *previous;
    char field28[4];
    signed char field2C, field2D;
    unsigned char active;
    char field2F[21];
    unsigned options;
    char field48[52];
    Widget* parent;
    char field80[4];
    Widget* firstChild;
    char field88[4];
    int childCount;
    char field90[464];
    const void* methods;
    int field264, field268;
    int finalized;
    char field270[8];
    unsigned state;
    char field27C[16];
    int (*callback)(Widget*);
    char field290[24];
    String text;
    unsigned textId;
    int field2B0;
    int history;
    int field2B8;
    SubstitutionList substitutions;
    DeletableSprite* sprite;
    char field2D0[60];
    AutoRepeat* repeat;
    char field310[40];
    Widget* focus;
    String spriteName;
    int in(unsigned mask) const { if (!(state & mask)) return 0; return 1; }
    Widget* first() const { return childCount ? firstChild : 0; }
    Widget* before() const { return previous; }
    WidgetMethods* call() { return (WidgetMethods*)this; }
};
struct AlphaTri { char field0[4]; char points[96]; char normals[52]; int matrix; };
struct AlphaEntry { AlphaTri* tri; int fields[2]; float depth; };
struct MatrixData { float rows[4][4]; };
extern "C" {
void fn_80245328(void*, int);
int fn_80245528(void*, Substitution* const*);
void fn_80245598(SubstitutionList*);
void fn_800F2E98(Widget*);
void fn_800D6450(Widget*, int);
void End__6CActorFv(Widget*);
void fn_800F19EC(Widget*);
void fn_800F11B8(Widget*);
void fn_800F1674(Widget*);
void fn_800F3618(Widget*, Widget*);
Widget* fn_800F1DD0(Widget*, int, int);
void fn_80011B20(const MatrixData*, int);
void fn_80013D7C(int, const void*, const void*, const void*, const void*);
int x_printf__FPCce(const char*, ...);
extern const char lbl_802AEFE8[], lbl_802AF370[], lbl_8026A6D8[];
extern char lbl_802A633C[];
}
// The alpha manager sorts transparent triangles and draws them.
struct AlphaManager {
    int count, matrixCount, blinking, highest;
    AlphaEntry entries[2048];
    MatrixData matrices[256];
    int *order, *scratch, *depths;
    int depth, level;
    int savedCount[2], savedMatrixCount[2];
    virtual void systemDraw(const MatrixData& view);
};
struct AlphaState {
    int count, matrixCount, blinking, highest;
    AlphaEntry entries[2048];
    MatrixData matrices[256];
    int *order, *scratch, *depths;
    int depth, level;
    int savedCount[2], savedMatrixCount[2];
    const void* methods;
};
inline void SubstitutionList::pop() { fn_80245598(this); }

extern "C" {
Actor* fn_800ED340(ScreenShake* self, float a, unsigned kind, unsigned b, float c, float d, float e, float f, float g, float h);
void fn_800ED404(ScreenShake* self, int flags);
void fn_800ED434(ScreenShake* self, float a, unsigned kind, unsigned b, float c, float d, float e, float f, float g, float h);
Actor* fn_800EDE3C(const char* name, const char* a, const char* b);
Actor* fn_800EDE84(SpringManager* self, const char* name, const char* a, const char* b);
void fn_800EDFA0(SpringManager* self);
bool fn_800EE030(SpringManager* self, Parser* parser);
void fn_800EE098(SpringManager* self);
void fn_800EE2F8(SpringSystem* self, SpringPoint* points);
void fn_800EE678(SpringSystem* self, float seconds, SpringPoint* from, SpringPoint* at, SpringPoint* to);
void fn_800EE790(SpringSystem* self, int count);
SpringSystem* fn_800EE9B4(SpringSystem* self);
void fn_800EEA08(SpringSystem* self, int flags);
void fn_800EEA74(SpringSystem* self);
void fn_800EEABC(SpringSystem* self, float seconds);
void fn_800EECF4(Widget* self);
void fn_800EED28(void* self);
void fn_800EED48(void* self);
void fn_800EEF94(VideoActor* self, int flag);
Actor* fn_800EF094(const char* name, const char* a, const char* b);
Actor* fn_800EF0DC(VideoActor* self, const char* name, const char* a, const char* b);
void fn_800EF12C(VideoActor* self, int flags);
void fn_800EF1E4(VideoActor* self);
void fn_800EF274(Actor* self);
bool fn_800EF2A0(const VideoActor* self);
char* fn_800EF664();
Actor* fn_800EF670(const char* name, const char* a, const char* b);
Actor* fn_800EF6B8(WaterActor* self, const char* name, const char* a, const char* b);
void fn_800EF734(WaterActor* self, int flags);
bool fn_800EF79C(WaterActor* self, Parser* parser);
void* fn_800EFAD4(void* self, const char* name, const char* a, const char* b);
void fn_800F02DC(void* self);
void fn_800F054C(void* self);
void fn_800F11B8(Widget*);
void fn_800F1674(Widget*);
void fn_800F19EC(Widget*);
Widget* fn_800F1DD0(Widget*, int, int);
void fn_800F2E98(Widget*);
char* fn_800F3160();
void* fn_800F316C(const char* name, const char* a, const char* b);
void fn_800F31B4(Widget* self, int flags);
int fn_800F3278(Widget* self);
int fn_800F330C(Widget* self);
int fn_800F3350(Widget* self);
int fn_800F3394(Widget* self);
int fn_800F3410(Widget* self);
void fn_800F3494(Widget* self);
int fn_800F34C8();
bool fn_800F34D0(Widget* self);
int fn_800F3534();
void fn_800F353C(Widget* self);
Widget* fn_800F35E0(const Widget* self);
void fn_800F3618(Widget*, Widget*);
void fn_800F3708(Widget* self);
Widget* fn_800F3798(const Widget* self, unsigned skip);
void fn_800F37F0(Widget* self);
void fn_800F3820(Widget* self, const char* name);
void fn_800F388C(Widget* self);
void fn_800F3B58(AlphaManager* self, const MatrixData& view);
void fn_800F3DD0(AlphaState* self);
void fn_800F3E14(AlphaState* self);
void fn_800F3E3C(AlphaState* self, int flags);
void fn_800F3EC0(AlphaState* self, AlphaTri* tris, int a, int count, int b, float depth);
void fn_800F3F40(AlphaManager* self, const MatrixData& view);
int fn_800F3FD4(AlphaState* self, const MatrixData& matrix);
void fn_800F4070(AlphaState* self);
int fn_800F78C8(SkeletonStream* self, IffChunk& file);
int fn_800F807C(SkeletonStream* self, IffChunk& file);
int fn_800F8288(SkeletonStream* self, IffChunk& file);
SkeletonStream* fn_800F9048(SkeletonStream* self);
void fn_800F90F4(SkeletonStream* self, int flags);
int fn_800F919C(SkeletonStream* self, char* data);
int fn_800F9274(SkeletonStream* self, IffChunk& file);
void fn_800F9300(void* self);
void fn_800F9320(void* self);
int fn_800F9428(const int* self);
int fn_800F9430(const SkeletonStream* self, int block);
int fn_800F9464(const SkeletonStream* self, int block);
void fn_800F9D24(AnimTimer*, float);
AnimTimer* fn_800F9F5C(AnimTimer* self);
AnimTimer* fn_800F9FE8(AnimTimer* self, const AnimTimer* other);
void fn_800FA078(AnimTimer* self, int flags);
void fn_800FA0D0(AnimTimer* self);
void fn_800FA144(AnimTimer* self);
void fn_800FA194(AnimTimer* self, AnimLinkToken* link);
void fn_800FA248(void* part, void* value);
void fn_800FA260(AnimTimer* self);
void fn_800FA2F0(AnimTimer* self, float time);
void fn_800FA318(void*);
int* fn_800FA544(int* self);
void fn_800FA55C(GeometryResources* self, int flags);
Geometry* fn_800FA5FC(Geometry* self, const char* name, int flags, signed char type, const void* streams);
Geometry* fn_800FA6AC(Geometry* self, GeometryActor* actor, const char* name, const void* streams);
void fn_800FA784(Geometry* self, int flags);
void fn_800FA7E8(Geometry* self);
void fn_800FA820(void* geometry);
void fn_800FA918(Geometry* self, float seconds);
void fn_800FA960(Geometry* self, float seconds, float* from, float* to);
void fn_800FA9AC(Geometry* self, const Matrix4& matrix, float alpha);
void fn_800FA9EC(const Geometry* self, int index, Matrix4& result);
void fn_800FAA2C(const Geometry* self, int index, Matrix4& result);
void fn_800FAA6C(const Geometry* self, int index, Matrix4& result);
void fn_800FAAAC(const Geometry* self, Matrix4& result, int bone, float time, int flags);
void fn_800FAAEC(const Geometry* self);
void fn_800FAB2C(const Geometry* self, int bone, void* callback, const Matrix4& matrix, void* context, int flags);
void fn_800FAB6C(const Geometry* self, int bone);
void fn_800FABAC(const Geometry* self, int bone);
int fn_800FABEC(const Geometry* self, int bone);
void fn_800FAC34(Geometry* self, int material);
int fn_800FAC78(Geometry* self);
void fn_800FACCC(Geometry* self, float multiplier, int mode);
float fn_800FAD20(const float* self);
void fn_800FADD8(Geometry* self, Mesh* mesh);
void fn_800FB45C(int* self);
MeshState* fn_800FB484(MeshState* self);
void fn_800FB5E4(MeshState* self);
void fn_800FB650(StreamRequest* self);
void fn_800FB6C4(void* owner, StreamToken token);
void fn_800FB78C(FileToken* self);
void fn_800FB7C8(int, int reference);

// 0x800EC998 fn_800EC998
void fn_800EC998() {}

// 0x800ECABC fn_800ECABC
void fn_800ECABC() {}

// 0x800ECDD8 CScreenFlash::CScreenFlash
void fn_800ECDD8() {}

// 0x800ECEA4 fn_800ECEA4
void fn_800ECEA4() {}

// 0x800ECED4 CScreenFlash::Initialize
void fn_800ECED4() {}

// 0x800ECF78 CScreenShake::Update
void fn_800ECF78() {}

// 0x800ED340 CScreenShake::CScreenShake
Actor* fn_800ED340(ScreenShake* self, float a, unsigned kind, unsigned b, float c, float d, float e, float f, float g, float h) {
    __ct__6CActorFv_800BA1C4(self);
    self->methods = lbl_802AE000;
    fn_800ED434(self, a, kind, b, c, d, e, f, g, h);
    return self;
}

// 0x800ED404 CScreenShake::~CScreenShake
void fn_800ED404(ScreenShake* self, int flags) {
    self->methods = lbl_802AE000;
    __dt__6CActorFv(self, flags);
}

// 0x800ED434 CScreenShake::Initialize
void fn_800ED434(ScreenShake* self, float a, unsigned kind, unsigned b, float c, float d, float e, float f, float g, float h) {
    self->kind = kind;
    self->field26C = b;
    self->field274 = 0.0f;
    self->field278 = 0.0f;
    self->field270 = f;
    self->field28C = 0.1f;
    self->field290 = 0.1f;
    self->field294 = a;
    self->field2A0 = 0.0f;
    self->field298 = 0.0f;
    self->field29C = 0.0f;
    self->field2A8 = c;
    self->field2AC = d;
    self->field2B0 = e;
    if (self->kind == 0) {
        self->field284 = x_frand__Fff(0.0f, 0.5f);
        self->field288 = x_frand__Fff(0.0f, 0.5f);
        self->field27C = 0.0f;
        self->field280 = 0.0f;
    }
    self->order = -128;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}

// 0x800ED4F4 CSpringManager::SetupSprings
void fn_800ED4F4() {}

// 0x800ED738 CSpringManager::ApplyForcesToActors
void fn_800ED738() {}

// 0x800EDB64 CSpringManager::ApplyPassengerForcesToSprings
void fn_800EDB64() {}

// 0x800EDE3C fn_800EDE3C
Actor* fn_800EDE3C(const char* name, const char* a, const char* b) {
    return fn_800EDE84((SpringManager*)__nw__FUi(728), name, a, b);
}

// 0x800EDE84 CSpringManager::CSpringManager
Actor* fn_800EDE84(SpringManager* self, const char* name, const char* a, const char* b) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, a, b);
    self->methods = lbl_802AE318;
    fn_800EE9B4(&self->system);
    fn_80244FA8(self->list, Allocator());
    fn_800EDFA0(self);
    return self;
}

// 0x800EDEDC CSpringManager::~CSpringManager
void fn_800EDEDC() {}

// 0x800EDFA0 CSpringManager::Initialize
void fn_800EDFA0(SpringManager* self) {
    SetRendered__6CActorFi(self, 0);
    self->options = 1024;
    SetCollision__6CActorFfi(self, 0.0f, 0);
    SetCollides__6CActorFi(self, 0);
    self->field2AC = 1;
    self->field2B0 = 2.0f;
    self->field2B4 = 5.0f;
    self->field2B8 = 1.0f;
    self->field2BC = 12;
    self->field298 = 0.0f;
    self->field2A0 = 0.0f;
    self->field2A4 = 0.0f;
    self->field2A8 = 0;
    self->field29C = 0.0f;
    self->field2B0 = 0.0f;
    self->field2B4 = 0.0f;
    self->field2B8 = 0.0f;
}

// 0x800EE030 CSpringManager::ParseProperty
bool fn_800EE030(SpringManager* self, Parser* parser) {
    bool parsed = false;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80269E1C)) parsed = true;
    else if (fn_800C9194(self, parser)) parsed = true;
    return parsed;
}

// 0x800EE098 CSpringManager::Setup
void fn_800EE098(SpringManager* self) {
    self->options = 1024;
    Setup__6CActorFv(self);
    SetCollides__6CActorFi(self, 0);
    self->field2AC = 1;
}

// 0x800EE0E0 CSpringManager::RegisterActor
void fn_800EE0E0() {}

// 0x800EE210 CSpringManager::Update
void fn_800EE210() {}

// 0x800EE2F4 fn_800EE2F4
void fn_800EE2F4() {}

// 0x800EE2F8 CSpringSystem::ApplyForces
void fn_800EE2F8(SpringSystem* self, SpringPoint* points) {}

// 0x800EE678 CSpringSystem::Integrate
void fn_800EE678(SpringSystem* self, float seconds, SpringPoint* from, SpringPoint* at, SpringPoint* to) {}

// 0x800EE790 CSpringSystem::BuildChain
void fn_800EE790(SpringSystem* self, int count) {
    self->count = count;
    self->first = new SpringPoint[count];
    self->second = new SpringPoint[self->count];
    SpringPoint* points = self->first;
    for (int i = 0; i < self->count; ++i) {
        points[i].velocity.clear();
        points[i].force.clear();
        points[i].mass = 1.0f;
    }
}

// 0x800EE864 fn_800EE864
void fn_800EE864() {}

// 0x800EE9B4 CSpringSystem::CSpringSystem
SpringSystem* fn_800EE9B4(SpringSystem* self) {
    self->first = 0;
    self->second = 0;
    self->springs = 0;
    self->count = 0;
    self->springCount = 0;
    self->fieldC = 0.4f;
    self->field0 = 0.0f;
    self->field4 = -0.02f;
    self->field8 = 0.0f;
    self->field10 = 5.0f;
    return self;
}

// 0x800EEA08 CSpringSystem::~CSpringSystem
void fn_800EEA08(SpringSystem* self, int flags) {
    if (self->first) __builtin_vec_delete(self->first);
    if (self->second) __builtin_vec_delete(self->second);
    if (self->springs) __builtin_vec_delete(self->springs);
    if (flags & 1) __builtin_delete(self);
}

// 0x800EEA74 CSpringSystem::ResetForces
void fn_800EEA74(SpringSystem* self) {
    for (int i = 0; i < self->count; ++i) self->current[i].force.set(0.0f, 0.0f, 0.0f);
}

// 0x800EEABC CSpringSystem::Update
void fn_800EE2F8(SpringSystem* self, SpringPoint* points);
void fn_800EE678(SpringSystem* self, float seconds, SpringPoint* from, SpringPoint* at, SpringPoint* to);
void fn_800EEABC(SpringSystem* self, float seconds) {
    fn_800EE2F8(self, self->current);
    fn_800EE678(self, seconds, self->current, self->current, self->next);
    SpringPoint* previous = self->current;
    self->current = self->next;
    self->next = previous;
}

// 0x800EEB20 CTextMessage::CTextMessage
void fn_800EEB20() {}

// 0x800EEC48 CTextMessage::~CTextMessage
void fn_800EEC48() {}

// 0x800EECF4 fn_800EECF4
void fn_800EECF4(Widget* self) { self->call()->refresh(); }

// 0x800EED28 fn_800EED28
void fn_800F054C(void* self);
void fn_800EED28(void* self) { fn_800F054C(self); }

// 0x800EED48 fn_800EED48
void fn_800F02DC(void* self);
void fn_800EED48(void* self) { fn_800F02DC(self); }

}
// 0x800EED68 CVideoActor::ParseProperty
void CVideoActor::ParseProperty() {}
extern "C" {

// 0x800EEEC4 CVideoActor::Setup
void fn_800EEEC4() {}

// 0x800EEF94 CVideoActor::Begin
void fn_800EEF94(VideoActor* self, int flag) {}

// 0x800EF094 CVideoActor::Make
Actor* fn_800EF094(const char* name, const char* a, const char* b) {
    return fn_800EF0DC((VideoActor*)__nw__FUi(632), name, a, b);
}

// 0x800EF0DC CVideoActor::CVideoActor
Actor* fn_800EF0DC(VideoActor* self, const char* name, const char* a, const char* b) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, a, b);
    self->methods = lbl_802AE9B8;
    self->fileName.data = m_EmptyData__Q25x_std6string;
    ((CVideoActor*)self)->Initialize();
    return self;
}

// 0x800EF12C CVideoActor::~CVideoActor
void fn_800EEF94(VideoActor* self, int flag);
void fn_800EF12C(VideoActor* self, int flags) {
    self->methods = lbl_802AE9B8;
    fn_800EEF94(self, 1);
    ((CVideoActor*)self)->Initialize();
    self->fileName.destroy();
    __dt__6CActorFv(self, flags);
}

}
// 0x800EF19C CVideoActor::Initialize
void CVideoActor::Initialize() {
    VideoActor* self = (VideoActor*)this;
    self->field268 = 0;
    __as__Q25x_std6stringFPCc(&self->fileName, lbl_8026A0B0);
    self->field274 = 0;
    self->field270 = 0;
}
extern "C" {

// 0x800EF1E4 CVideoActor::HandleEndOfVideoStream
void fn_800EF1E4(VideoActor* self) {
    if (self->fileName.length()) {
        if (lbl_802A4B48 && fn_80084344(lbl_802A4B48, self->fileName.data, 1.0f)) {
            lbl_802A4B48->finished = fn_800EF274;
            lbl_802A4B48->owner = self;
        } else LogWarning__5CGameFPCce(_g_Game, lbl_8026A16C, self->fileName.data);
    }
}

// 0x800EF274 fn_800EF274
void fn_800EF274(Actor* self) {
    if (self) fn_800EEF94((VideoActor*)self, 0);
}

// 0x800EF2A0 fn_800EF2A0
bool fn_800EF2A0(const VideoActor* self) {
    bool playing = false;
    VideoPlayer* player = lbl_802A4B48;
    if (player && (Actor*)self == player->owner) {
        const char* file = self->fileName.data;
        int length = ((int*)file)[-2];
        if (length) playing = !x_strncmp__FPCcT0i(file, player->name, length - 3);
    }
    return playing;
}

}
// 0x800EF304 CVideoActor::Render
void CVideoActor::Render() {
    VideoActor* self = (VideoActor*)this;
    if (lbl_802A4B48 && lbl_802A4B48->state == 1 && (self->fileName.length() || lbl_802A4B48->field10)) fn_800C812C(self);
}
extern "C" {

// 0x800EF35C CWaterActor::Setup
void fn_800EF35C() {}

// 0x800EF4FC fn_800EF4FC
void fn_800EF4FC() {}

// 0x800EF664 fn_800EF664
char* fn_800EF664() { return lbl_802A6330; }

// 0x800EF670 CWaterActor::Make
Actor* fn_800EF670(const char* name, const char* a, const char* b) {
    return fn_800EF6B8((WaterActor*)__nw__FUi(640), name, a, b);
}

// 0x800EF6B8 CWaterActor::CWaterActor
Actor* fn_800EF6B8(WaterActor* self, const char* name, const char* a, const char* b) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, a, b);
    self->methods = lbl_802AECD0;
    self->mesh = 0;
    self->field27C = 0;
    self->field26C = 0.0f;
    self->field270 = 0.0f;
    self->field278 = 0;
    self->field274 = 0.0f;
    SetCollision__6CActorFfi(self, 0.0f, 0);
    SetCollides__6CActorFi(self, 0);
    return self;
}

// 0x800EF734 CWaterActor::~CWaterActor
void fn_800EF734(WaterActor* self, int flags) {
    self->methods = lbl_802AECD0;
    if (self->mesh) {
        fn_801F7AD8(self->geometry->mesh);
        fn_800FADD8((Geometry*)self->geometry, self->mesh);
    }
    __dt__6CActorFv(self, flags);
}

// 0x800EF79C CWaterActor::ParseProperty
bool fn_800EF79C(WaterActor* self, Parser* parser) {
    return GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8026A270) || fn_800C9194(self, parser);
}

// 0x800EF804 CWidget::Initialize
void fn_800EF804() {}

// 0x800EF9AC CWidget::CWidget
void fn_800EF9AC() {}

// 0x800EFAD4 CWidget::CWidget
void* fn_800EFAD4(void* self, const char* name, const char* a, const char* b) {}

// 0x800EFB64 CWidget::HandleUp
void fn_800EFB64() {}

// 0x800EFC64 CWidget::HandleDown
void fn_800EFC64() {}

// 0x800EFD64 CWidget::HandleLeft
void fn_800EFD64() {}

// 0x800EFE54 fn_800EFE54
void fn_800EFE54() {}

// 0x800EFF44 fn_800EFF44
void fn_800EFF44() {}

// 0x800F00BC fn_800F00BC
void fn_800F00BC() {}

// 0x800F01C4 CWidget::RenderBackgroundFill
void fn_800F01C4() {}

// 0x800F02DC CWidget::Render
void fn_800F02DC(void* self) {}

// 0x800F054C fn_800F054C
void fn_800F054C(void* self) {}

// 0x800F0698 fn_800F0698
void fn_800F0698() {}

// 0x800F07F0 CWidget::FinalText
void fn_800F07F0() {}

// 0x800F08A0 CWidget::RenderText
void fn_800F08A0() {}

// 0x800F0EC0 CWidget::RenderSprite
void fn_800F0EC0() {}

// 0x800F11B8 CWidget::FinalizeX
void fn_800F11B8(Widget*) {}

// 0x800F1674 CWidget::FinalizeY
void fn_800F1674(Widget*) {}

// 0x800F19EC CWidget::FinalizeMiscellaneous
void fn_800F19EC(Widget*) {}

// 0x800F1C08 CWidget::ContentNaturalSize
void fn_800F1C08() {}

// 0x800F1DD0 CWidget::FindFocusAfter
Widget* fn_800F1DD0(Widget*, int, int) {}

// 0x800F1EDC CWidget::FindFocusBefore
void fn_800F1EDC() {}

// 0x800F1FF4 CWidget::FindFocusRight
void fn_800F1FF4() {}

// 0x800F2268 CWidget::FindFocusLeft
void fn_800F2268() {}

// 0x800F24EC CWidget::FindFocusAbove
void fn_800F24EC() {}

// 0x800F2770 CWidget::FindFocusBelow
void fn_800F2770() {}

}
// 0x800F29F4 CWidget::ParseProperty
void CWidget::ParseProperty() {}
extern "C" {

// 0x800F2E98 CWidget::LoadSprite
void fn_800F2E98(Widget*) {}

// 0x800F30F4 fn_800F30F4
void fn_800F30F4() {}

// 0x800F3160 fn_800F3160
char* fn_800F3160() { return lbl_802A633C; }

// 0x800F316C CWidget::Make
void* fn_800EFAD4(void* self, const char* name, const char* a, const char* b);
void* fn_800F316C(const char* name, const char* a, const char* b) {
    return fn_800EFAD4(__nw__FUi(832), name, a, b);
}

// 0x800F31B4 CWidget::~CWidget
void fn_800F31B4(Widget* self, int flags) {
    self->methods = lbl_802AEFE8;
    __builtin_delete(self->repeat);
    self->repeat = 0;
    fn_800F388C(self);
    self->spriteName.destroy();
    if (self->sprite) self->sprite->destroy(3);
    fn_80245328(&self->substitutions, 2);
    self->text.destroy();
    __dt__6CActorFv((Actor*)self, flags);
}

// 0x800F3278 CWidget::Activate
int fn_800F3278(Widget* self) {
    int handled = 0;
    if (self->callback) self->callback(self);
    else if (self->focus) handled = self->focus->call()->activate();
    if (self->in(0x40000)) fn_800F3494(self);
    return handled;
}

// 0x800F330C fn_800F330C
int fn_800F330C(Widget* self) {
    int handled = 0;
    if (self->focus) handled = self->focus->call()->moveNext();
    return handled;
}

// 0x800F3350 fn_800F3350
int fn_800F3350(Widget* self) {
    int handled = 0;
    if (self->focus) handled = self->focus->call()->movePrevious();
    return handled;
}

// 0x800F3394 fn_800F3394
int fn_800F3394(Widget* self) {
    int handled = 0;
    if (self->focus) handled = self->focus->call()->accept();
    if (self->in(0x20000)) fn_800F3494(self);
    return handled;
}

// 0x800F3410 fn_800F3410
int fn_800F3410(Widget* self) {
    if (self->parent) self->parent->call()->cancel();
    if (self->in(0x80000)) self->call()->refresh();
    return 1;
}

// 0x800F3494 fn_800F3494
void fn_800F3494(Widget* self) { self->call()->cancel(); }

// 0x800F34C8 fn_800F34C8
int fn_800F34C8() { return 0; }

// 0x800F34D0 CWidget::HandleGotFocus
bool fn_800F34D0(Widget* self) {
    bool handled = false;
    if (fn_800F1DD0(self, 0, 0)) {
        fn_800F3618(self, fn_800F1DD0(self, 0, 0));
        handled = true;
    }
    return handled;
}

// 0x800F3534 CWidget::HandleLosingFocus
int fn_800F3534() { return 0; }

// 0x800F353C CWidget::Setup
void fn_800F353C(Widget* self) {
    Setup__6CActorFv((Actor*)self);
    fn_800D6450(self, 114);
    self->options |= 0x2000;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType((Actor*)self, 0x80000);
    self->state |= 0x100000;
    fn_800F2E98(self);
}

}
// 0x800F35A0 CWidget::End
void CWidget::End() {
    Widget* self = (Widget*)this;
    if (self->parent && self->parent->focus == self) self->parent->focus = 0;
    End__6CActorFv(self);
}
extern "C" {

// 0x800F35E0 CWidget::FocusedLeaf
Widget* fn_800F35E0(const Widget* self) {
    Widget* leaf = self->focus;
    while (leaf && leaf->focus) leaf = leaf->focus;
    return leaf;
}

// 0x800F3618 CWidget::ChangeFocus
void fn_800F3618(Widget*, Widget*) {}

// 0x800F3708 CWidget::Finalize
void fn_800F3708(Widget* self) {
    if (self->active) {
        fn_800F19EC(self);
        fn_800F11B8(self);
        fn_800F1674(self);
        self->finalized = 1;
        for (Widget* child = self->first(); child; child = child->next) child->call()->finalize();
    }
}

// 0x800F3798 CWidget::PreviousActiveSibling
Widget* fn_800F3798(const Widget* self, unsigned skip) {
    Widget* found = 0;
    for (Widget* sibling = self->previous; !found && sibling; sibling = sibling->previous)
        if (sibling->active && !sibling->in(skip)) found = sibling;
    return found;
}

// 0x800F37F0 CWidget::RestartAutoRepeat
void fn_800F37F0(Widget* self) {
    if (self->repeat) {
        self->repeat->count = 0;
        self->repeat->time = self->repeat->delay;
        self->repeat->next = self->repeat->time;
    }
}

// 0x800F3820 CWidget::SetSprite
void fn_800F3820(Widget* self, const char* name) {
    __as__Q25x_std6stringFPCc(&self->spriteName, name);
    fn_800F2E98(self);
}

}
// 0x800F3858 CWidget::AddTextSubstitution
void CWidget::AddTextSubstitution(Substitution* substitution) {
    if (substitution) fn_80245528(&((Widget*)this)->substitutions, &substitution);
}
extern "C" {

// 0x800F388C CWidget::ClearSubstitutions
static inline void destroy(Substitution* substitution) {
    if (substitution) {
        substitution->to.destroy();
        substitution->from.destroy();
        __builtin_delete(substitution);
    }
}
static inline void clear(SubstitutionList& list) {
    while (list.end() > list.begin()) {
        destroy(list.end()[-1]);
        fn_80245598(&list);
    }
}
void fn_800F388C(Widget* self) { clear(self->substitutions); }

// 0x800F392C fn_800F392C
void fn_800F392C() {}

// 0x800F3958 CPS2FogManager::CPS2FogManager
void fn_800F3958() {}

// 0x800F3A08 fn_800F3A08
void fn_800F3A08() {}

// 0x800F3B58 fn_800F3B58
void fn_800F3B58(AlphaManager* self, const MatrixData& view) {}

// 0x800F3DD0 fn_800F3DD0
void fn_800F3DD0(AlphaState* self) {
    if (++self->depth <= 1) {
        self->level = self->depth;
        self->savedCount[self->level] = self->count;
        self->savedMatrixCount[self->level] = self->matrixCount;
    }
}

// 0x800F3E14 fn_800F3E14
void fn_800F3E14(AlphaState* self) {
    if (self->depth > 0) {
        --self->depth;
        if (self->depth <= 1) self->level = self->depth;
    }
}

// 0x800F3E3C CAlphaManager::~CAlphaManager
void fn_800F3E3C(AlphaState* self, int flags) {
    self->methods = lbl_802AF370;
    if (self->depths) __builtin_vec_delete(self->depths);
    if (self->order) __builtin_vec_delete(self->order);
    if (self->scratch) __builtin_vec_delete(self->scratch);
    if (flags & 1) __builtin_delete(self);
}

}
// 0x800F3EB8 CAlphaManager::SetBlinkingStatus
void CAlphaManager::SetBlinkingStatus(int status) {
    reinterpret_cast<int*>(this)[2] = status;
}
extern "C" {

// 0x800F3EC0 CAlphaManager::AddAlphaTris
void fn_800F3EC0(AlphaState* self, AlphaTri* tris, int a, int count, int b, float depth) {
    if (count + self->count < 2048) {
        for (int i = 0; i < count; ++i) {
            AlphaEntry& entry = self->entries[self->count];
            entry.tri = tris++;
            entry.fields[0] = a;
            entry.fields[1] = b;
            entry.depth = depth;
            ++self->count;
        }
    } else x_printf__FPCce(lbl_8026A6D8);
}

// 0x800F3F40 CAlphaManager::Render
void fn_800F3B58(AlphaManager* self, const MatrixData& view);
void fn_800F3F40(AlphaManager* self, const MatrixData& view) {
    if (self->count > self->highest) self->highest = self->count;
    fn_800F3B58(self, view);
    self->systemDraw(view);
    self->count = self->savedCount[self->level];
    self->matrixCount = self->savedMatrixCount[self->level];
}

// 0x800F3FD4 CAlphaManager::AddMatrix
int fn_800F3FD4(AlphaState* self, const MatrixData& matrix) {
    int index = self->matrixCount;
    if (index > 255) return 0;
    self->matrices[index] = matrix;
    ++self->matrixCount;
    return index;
}

// 0x800F4070 CAlphaManager::SystemDraw
void fn_800F4070(AlphaState* self) {
    int matrix = -1;
    for (int i = self->savedCount[self->level]; i < self->count; ++i) {
        AlphaTri* tri = self->entries[self->order[i * 2 + 1]].tri;
        if (matrix != tri->matrix) {
            matrix = tri->matrix;
            fn_80011B20(&self->matrices[matrix], 0);
        }
        fn_80013D7C(3, tri->field0 + 4, tri->field0 + 40, tri->field0 + 52, tri->field0 + 100);
    }
    fn_80011B20(0, 0);
}

// 0x800F413C Anim::CSkeleton::~CSkeleton
void fn_800F413C() {}

// 0x800F4260 fn_800F4260
void fn_800F4260() {}

// 0x800F452C Anim::CSkeleton::Load
void fn_800F452C() {}

// 0x800F4938 Anim::CSkeleton::BuildDummySkeleton
void fn_800F4938() {}

// 0x800F4B08 Anim::CSkeleton::EvaluateLocalRoot
void fn_800F4B08() {}

// 0x800F5454 Anim::CSkeleton::Evaluate
void fn_800F5454() {}

// 0x800F6FA8 fn_800F6FA8
void fn_800F6FA8() {}

// 0x800F78C8 Anim::CSkeletonStream::LoadHeaderInformation
int fn_800F78C8(SkeletonStream* self, IffChunk& file) {}

// 0x800F7AF0 Anim::CSkeletonStream::LoadPackedDOF
void fn_800F7AF0() {}

// 0x800F7EE4 Anim::CSkeletonStream::LoadUnpackedDOF
void fn_800F7EE4() {}

// 0x800F807C Anim::CSkeletonStream::LoadUncompressed
int fn_800F807C(SkeletonStream* self, IffChunk& file) {}

// 0x800F8288 Anim::CSkeletonStream::LoadDeltaCompressed
int fn_800F8288(SkeletonStream* self, IffChunk& file) {}

// 0x800F8400 Anim::CSkeletonStream::UncompressBlock
void fn_800F8400() {}

// 0x800F8548 Anim::CSkeletonStream::UpdateTime
void fn_800F8548() {}

// 0x800F873C Anim::CSkeletonStream::GetRotateKey
void fn_800F873C() {}

// 0x800F8950 Anim::CSkeletonStream::GetRotateKeysPtr
void fn_800F8950() {}

// 0x800F8BA8 Anim::CSkeletonStream::GetTranslateKey
void fn_800F8BA8() {}

// 0x800F8DA0 Anim::CSkeletonStream::EvaluateRoot
void fn_800F8DA0() {}

// 0x800F8F8C fn_800F8F8C
void fn_800F8F8C() {}

// 0x800F9048 Anim::CSkeletonStream::CSkeletonStream
SkeletonStream* fn_800F9048(SkeletonStream* self) {
    self->bones = 0;
    self->rotationSize = 0;
    self->field8 = -1;
    self->frames = 0;
    self->data = 0;
    self->rotations = 0;
    self->ownsData = 1;
    self->translations = 0;
    fn_802458B4(self->list20);
    self->boneCount = 0;
    fn_80245974(self->list2C);
    self->names = 0;
    self->field38 = 0.0f;
    self->field3C = 0.0f;
    self->blockFrames = 0;
    self->field42 = 0;
    self->field44 = 0;
    self->id = 0;
    self->field4C = 0.0f;
    self->field50 = 0;
    self->format = 0;
    self->id = fn_800FDF5C(lbl_802A6348);
    return self;
}

// 0x800F90F4 Anim::CSkeletonStream::~CSkeletonStream
void fn_800F90F4(SkeletonStream* self, int flags) {
    if (self->names) __builtin_vec_delete(self->names);
    self->names = 0;
    if (self->ownsData == 1) {
        if (self->data) GCNFreeSPUMemory__FP6VAGMEM(self->data);
        if (self->translations) GCNFreeSPUMemory__FP6VAGMEM(self->translations);
        if (self->rotations) GCNFreeSPUMemory__FP6VAGMEM(self->rotations);
    }
    fn_80245988(self->list2C, 2);
    fn_802458C8(self->list20, 2);
    if (flags & 1) __builtin_delete(self);
}

// 0x800F919C Anim::CSkeletonStream::SetData
int fn_800F919C(SkeletonStream* self, char* data) {
    char* at = data;
    self->ownsData = 0;
    switch (self->format) {
    case 0:
        self->data = data;
        at += self->frames * self->rotationSize * 8;
        self->translations = at;
        at += self->frames * self->boneCount * 12;
        break;
    case 1:
        SMEM_StackPushMarker__Fv();
        at = (char*)SMEM_StackAlloc__Fi(32);
        fn_80143AA4(at, data, 32);
        self->blockFrames = *(short*)at;
        at += 2;
        self->field42 = *(short*)at;
        at += 2;
        self->field38 = *(float*)at;
        at += 4;
        self->field3C = *(float*)at;
        at += 4;
        self->field44 = *(int*)at;
        at = data + 16;
        SMEM_StackPopToMarker__Fv();
        self->rotations = at;
        at += self->field44;
        break;
    }
    return at - data;
}

// 0x800F9274 Anim::CSkeletonStream::Load
int fn_800F78C8(SkeletonStream* self, IffChunk& file);
int fn_800F807C(SkeletonStream* self, IffChunk& file);
int fn_800F8288(SkeletonStream* self, IffChunk& file);
int fn_800F9274(SkeletonStream* self, IffChunk& file) {
    int result = fn_800F78C8(self, file);
    if (result == 1) {
        switch (self->format) {
        case 0: return fn_800F807C(self, file);
        case 1: return fn_800F8288(self, file);
        default:
            fn_801FC040(lbl_8026A814, file.name, self->format);
            return 0;
        }
    }
    return result;
}

// 0x800F9300 fn_800F9300
void fn_800F9320(void* self);
void fn_800F9300(void* self) { fn_800F9320(self); }

// 0x800F9320 Anim::CSkeletonStream::UncompressedCacheMiss
void fn_800F9320(void* self) {}

// 0x800F9428 fn_800F9428
int fn_800F9428(const int* self) {
    return self[18];
}

// 0x800F9430 Anim::CSkeletonStream::GetBlockTranslationBufferSize
int fn_800F9430(const SkeletonStream* self, int block) {
    int frames = self->blockFrames;
    if ((block + 1) * frames - 1 >= self->frames) frames = self->frames - block * frames;
    int size = frames * 12;
    return self->boneCount * size;
}

// 0x800F9464 Anim::CSkeletonStream::GetBlockRotationBufferSize
int fn_800F9464(const SkeletonStream* self, int block) {
    int frames = (block + 1) * self->blockFrames - 1 < self->frames ? self->blockFrames : self->frames - block * self->blockFrames;
    int size = frames * 16;
    size = self->rotationSize * size;
    return size;
}

// 0x800F94A4 AnimationCompressor::DecompressS16
void fn_800F94A4() {}

// 0x800F9750 AnimationCompressor::DecompressBlock
void fn_800F9750() {}

// 0x800F9D24 fn_800F9D24
void fn_800F9D24(AnimTimer*, float) {}

// 0x800F9F5C CAnimTimer::CAnimTimer
AnimTimer* fn_800F9F5C(AnimTimer* self) {
    fn_8013046C(self);
    self->methods = lbl_802AF390;
    self->frame = 0;
    self->rate = 24.0f;
    self->field14 = -1.0f;
    self->frameCount = 0;
    self->time = 0.0f;
    self->duration = 0.0f;
    self->looping = 0;
    self->loopFrame = 0;
    self->loopStart = 0;
    self->field30 = 0;
    self->field34 = 0.0f;
    self->field38 = 0.0f;
    self->field3C = 0.0f;
    return self;
}

// 0x800F9FE8 CAnimTimer::CAnimTimer
AnimTimer* fn_800F9FE8(AnimTimer* self, const AnimTimer* other) {
    self->methods = lbl_802B1730;
    self->next = other->next;
    self->methods = lbl_802AF390;
    self->frame = other->frame;
    self->rate = other->rate;
    self->field14 = other->field14;
    self->frameCount = other->frameCount;
    self->time = other->time;
    self->duration = other->duration;
    self->looping = other->looping;
    self->loopFrame = other->loopFrame;
    self->loopStart = other->loopStart;
    self->field30 = other->field30;
    self->field34 = other->field34;
    self->field38 = other->field38;
    self->field3C = other->field3C;
    return self;
}

// 0x800FA078 CAnimTimer::~CAnimTimer
void fn_800FA078(AnimTimer* self, int flags) {
    self->methods = lbl_802AF390;
    fn_800FA144(self);
    fn_80130488(self, 0);
    if (flags & 1) __dl__19CGameClassAllocatorPv(self);
}

// 0x800FA0D0 CAnimTimer::Init
void fn_800FA0D0(AnimTimer* self) {
    self->frame = 0;
    self->rate = 24.0f;
    self->frameCount = 0;
    self->duration = 0.0f;
    self->field14 = -1.0f;
    self->field30 = 0;
    self->field3C = 0.0f;
    self->field38 = 0.0f;
    self->field34 = 0.0f;
    self->time = 0.0f;
    self->looping = 0;
    self->loopFrame = 0;
    self->loopStart = 0;
    fn_801304E4(self);
}

// 0x800FA144 CAnimTimer::Clear
void fn_800FA144(AnimTimer* self) {
    self->rate = 0.0f;
    self->field14 = 0.0f;
    self->frameCount = 0;
    self->duration = 0.0f;
    self->field30 = 0;
    self->field34 = 0.0f;
    self->field38 = 0.0f;
    self->field3C = 0.0f;
    fn_80130548(self);
}

// 0x800FA194 CAnimTimer::AddLink
static inline void construct(AnimTimer* self) {
    fn_8013046C(self);
    self->methods = lbl_802AF390;
    self->frame = 0;
    self->rate = 24.0f;
    self->field14 = -1.0f;
    self->frameCount = 0;
    self->time = 0.0f;
    self->duration = 0.0f;
    self->looping = 0;
    self->loopFrame = 0;
    self->loopStart = 0;
    self->field30 = 0;
    self->field34 = 0.0f;
    self->field38 = 0.0f;
    self->field3C = 0.0f;
}
void fn_800FA194(AnimTimer* self, AnimLinkToken* link) {
    if (!self->next) {
        AnimTimer* timer = (AnimTimer*)__nw__19CGameClassAllocatorUi(sizeof(AnimTimer));
        construct(timer);
        self->next = timer;
    }
    fn_801306B4(self->next, link, 100);
}

// 0x800FA248 CAnimTimer::LoopAtFrame
void fn_800FA248(void* part, void* value) {
    void** fields = static_cast<void**>(part);
    void* previous = fields[3];
    fields[10] = value;
    fields[11] = previous;
    static_cast<int*>(part)[9] = 1;
}

// 0x800FA260 CAnimTimer::UpdateDuration
void fn_800FA260(AnimTimer* self) {
    float frames = self->looping ? self->loopFrame : self->frameCount;
    if (self->rate > 0.0001f) self->duration = frames / self->rate;
    else self->duration = 0.0f;
    if (self->frameCount > 0) self->time = 1.0f / self->rate;
}

// 0x800FA2F0 fn_800FA2F0
void fn_800F9D24(AnimTimer*, float);
void fn_800FA2F0(AnimTimer* self, float time) { fn_800F9D24(self, time - self->time); }

// 0x800FA318 fn_800FA318
void fn_800FA318(void*) {}

// 0x800FA544 CGeometryResources::CGeometryResources
int* fn_800FA544(int* self) {
    self[2] = self[1] = self[0] = 0;
    return self;
}

// 0x800FA55C CGeometryResources::~CGeometryResources
void fn_800FA55C(GeometryResources* self, int flags) {
    if (self->mesh) self->mesh->destroy(3);
    if (self->model) self->model->destroy(3);
    if (self->streams) fn_800FD150(self->streams, 3);
    if (flags & 1) __builtin_delete(self);
}

// 0x800FA5FC CGeometry::CGeometry
Geometry* fn_800FA5FC(Geometry* self, const char* name, int flags, signed char type, const void* streams) {
    self->methods = lbl_802AF3B8;
    fn_800AAA80(&self->file, lbl_802A6280, name, flags, type, 0);
    self->streamFiles = streams;
    self->actor = 0;
    fn_800FA7E8(self);
    fn_80245D54(lbl_802A6280, self->file, fn_800FA820, self);
    return self;
}

// 0x800FA6AC CGeometry::CGeometry
static inline signed char typeOf(const GeometryActor* actor) {
    if (actor) return actor->type;
    return 0;
}
Geometry* fn_800FA6AC(Geometry* self, GeometryActor* actor, const char* name, const void* streams) {
    self->methods = lbl_802AF3B8;
    fn_800AAA80(&self->file, lbl_802A6280, name, actor && actor->has(2), typeOf(actor), 0);
    self->streamFiles = streams;
    self->actor = actor;
    fn_800FA7E8(self);
    fn_80245D54(lbl_802A6280, self->file, fn_800FA820, self);
    return self;
}

// 0x800FA784 CGeometry::~CGeometry
void fn_800FA784(Geometry* self, int flags) {
    self->methods = lbl_802AF3B8;
    fn_801F7AD8(self->mesh);
    fn_800FA7E8(self);
    self->file.release();
    if (flags & 1) __dl__19CGameClassAllocatorPv(self);
}

// 0x800FA7E8 CGeometry::Initialize
void fn_800FA7E8(Geometry* self) {
    self->material = -1;
    self->multiplier = 1.0f;
    self->multiplierMode = 1;
    self->mesh = 0;
    self->field24 = 0;
    self->field28 = 0;
    self->field2C = 0;
    self->field30 = 0;
}

// 0x800FA820 CGeometry::FileLoaded
void fn_800FA318(void*);
void fn_800FA820(void* geometry) { fn_800FA318(geometry); }

// 0x800FA840 fn_800FA840
void fn_800FA840() {}

// 0x800FA918 CGeometry::Update
void fn_800FA918(Geometry* self, float seconds) {
    if (self->mesh) self->mesh->update(seconds, 0, 0);
}

// 0x800FA960 CGeometry::Update
void fn_800FA960(Geometry* self, float seconds, float* from, float* to) {
    if (self->mesh) self->mesh->update(seconds * self->multiplier, from, to);
}

// 0x800FA9AC CGeometry::Render
void fn_800FA9AC(Geometry* self, const Matrix4& matrix, float alpha) {
    if (self->mesh) self->mesh->render(matrix, alpha);
}

// 0x800FA9EC CGeometry::GetBindMatrix
void fn_800FA9EC(const Geometry* self, int index, Matrix4& result) {
    if (self->mesh) self->mesh->bindMatrix(index, result);
}

// 0x800FAA2C CGeometry::GetHotPoint
void fn_800FAA2C(const Geometry* self, int index, Matrix4& result) {
    if (self->mesh) self->mesh->hotPoint(index, result);
}

// 0x800FAA6C CGeometry::GetCollisionHotPoint
void fn_800FAA6C(const Geometry* self, int index, Matrix4& result) {
    if (self->mesh) self->mesh->collisionHotPoint(index, result);
}

// 0x800FAAAC CGeometry::GetBoneMatrixAtGivenTime
void fn_800FAAAC(const Geometry* self, Matrix4& result, int bone, float time, int flags) {
    if (self->mesh) self->mesh->boneMatrixAtTime(result, bone, time, flags);
}

// 0x800FAAEC CGeometry::InitializeBoneOverrideTable
void fn_800FAAEC(const Geometry* self) {
    if (self->mesh) self->mesh->initializeOverrideTable();
}

// 0x800FAB2C CGeometry::InitializeBoneOverride
void fn_800FAB2C(const Geometry* self, int bone, void* callback, const Matrix4& matrix, void* context, int flags) {
    if (self->mesh) self->mesh->initializeOverride(bone, callback, matrix, context, flags);
}

// 0x800FAB6C CGeometry::DeactivateOverrideBone
void fn_800FAB6C(const Geometry* self, int bone) {
    if (self->mesh) self->mesh->deactivateOverride(bone);
}

// 0x800FABAC CGeometry::ActivateOverrideBone
void fn_800FABAC(const Geometry* self, int bone) {
    if (self->mesh) self->mesh->activateOverride(bone);
}

// 0x800FABEC CGeometry::IsOverrideBoneActive
int fn_800FABEC(const Geometry* self, int bone) {
    return !self->mesh ? 0 : self->mesh->isOverrideActive(bone);
}

// 0x800FAC34 CGeometry::ForceMaterial
void fn_800FAC34(Geometry* self, int material) {
    self->material = material;
    if (self->mesh) self->mesh->forceMaterial(material);
}

// 0x800FAC78 CGeometry::GetMaterial
int fn_800FAC78(Geometry* self) {
    if (self->material == -1 && self->mesh) return self->mesh->material();
    return self->material;
}

// 0x800FACCC CGeometry::SetAnimationMultiplier
void fn_800FACCC(Geometry* self, float multiplier, int mode) {
    self->multiplier = *max__H1Zf_5x_stdRCX01T1_RCX01(multiplier, 0.0f);
    self->multiplierMode = mode;
}

// 0x800FAD20 CGeometry::AnimationMultiplier
float fn_800FAD20(const float* self) {
    return self[7];
}

// 0x800FAD28 CGeometry::SetAnimation
void fn_800FAD28() {}

// 0x800FADD8 CGeometry::ReplaceMesh
void fn_800FADD8(Geometry* self, Mesh* mesh) { self->mesh = mesh; }

// 0x800FADE0 CMesh::CAnimations::Load
void fn_800FADE0() {}

// 0x800FB14C CMesh::CMesh
void fn_800FB14C() {}

// 0x800FB240 fn_800FB240
void fn_800FB240() {}

// 0x800FB380 CMesh::SetBounds
void fn_800FB380() {}

// 0x800FB45C fn_800FB45C
void fn_800FB45C(int* self) {
    self[12] = 0;
    fn_80246228(self);
}

// 0x800FB484 CMesh::CMesh
MeshState* fn_800FB484(MeshState* self) {
    self->methods = lbl_802AF430;
    fn_80246200(self->field44, Allocator());
    fn_800FB5E4(self);
    return self;
}

// 0x800FB4DC CMesh::~CMesh
void fn_800FB4DC() {}

// 0x800FB5E4 CMesh::Initialize
void fn_800FB5E4(MeshState* self) {
    self->field0 = 0;
    self->field4 = 0;
    self->field8 = 0;
    self->field40 = 0;
    self->fieldC = 0.0f;
    self->field38 = 1;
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
void fn_800FB6C4(void* owner, StreamToken token) {}

// 0x800FB78C fn_800FB78C
void fn_800FB78C(FileToken* self) {
    fn_800FB7C8(self->file, self->reference);
    __builtin_delete(self);
}

// 0x800FB7C8 fn_800FB7C8
void fn_800FB7C8(int, int reference) { UNREF__FRCi(reference); }

// 0x800FB7F0 fn_800FB7F0
void fn_800FB7F0() {}
}
