// Skeletal animation streams, animation timers, widgets and geometry, 0x800EC998 - 0x800FB89C.
struct Matrix4;
struct AnimLinkToken;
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
    inline int isLoaded() const;
    inline void* get() const;
    ~FileToken() { release(); }
};
struct StreamToken {
    int file, reference;
    StreamToken() {}
    StreamToken(const StreamToken& other) : file(other.file), reference(other.reference) { fn_80229EBC(reference, file); }
    ~StreamToken() { fn_0x80229E44(reference, file); }
};
struct StreamRequest { void* owner; StreamToken token; };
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
extern const char lbl_802AF3B8[], lbl_802AF430[], lbl_802AF390[], lbl_802B1730[];
extern void* lbl_802A6280;
extern int lbl_802A6348;
class CAlphaManager { public: void SetBlinkingStatus(int status); };
struct Parser;
class CVideoActor { public: void Initialize(); bool ParseProperty(Parser*); void Render(); };
struct Substitution;
class CWidget { public: void AddTextSubstitution(Substitution*); void End(); bool ParseProperty(Parser*); };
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
struct SkeletonStream;
struct IffChunk { const char* name; };
struct GeometryResources;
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
struct ActorPhysics { char field0[28]; Vector3 velocity;  void setVelocity(const Vector3& value) { velocity = value; } };
struct ActorPassengers { char field0[32]; int count; };
struct Actor {
    char field0[41];
    signed char order;
    char field2A[8];
    unsigned char matrixDirty;
    unsigned options;
    char field38[16];
    Vector3 position;
    int field54;
    struct ActorLevel* level;
    char field5C[24];
    const char* name;
    int field78;
    Actor* parent;
    char field80[16];
    GeometryHolder* geometry;
    Vector3 size;
    char fieldA0[116];
    ActorPhysics* physics;
    int field118;
    Vector3 delta;
    char field128[96];
    float world[16];
    char field1C8[64];
    ActorPassengers* passengers;
    char field20C[84];
    const void* methods;
    inline void setVelocity(const Vector3& value);
    void setDelta(const Vector3& value) { delta = value; }
    int passengerCount() const { int count = 0; if (passengers) count = passengers->count; return count; }
    inline void refreshMatrix();
};
struct ActorCamera : Actor { int field264; int view[1]; };
struct ActorLevel { char field0[52]; Vector3 gravity; char field40[300]; ActorCamera* camera; };
#define VIRTUALS8(n) UNUSED4(n##x) UNUSED4(n##y)
struct ScreenShake : Actor {
    int field264;
    int kind, axes;
    float field270, shiftX, shiftY, currentX, currentY, limitX, limitY, speedX, speedY, duration, field298, field29C, elapsed, field2A4, nearScale, farScale, range;
};
struct SpringPoint {
    Vector3 position, velocity, force;
    float mass;
    int field28;
    void* operator new[](unsigned size);
    void addForce(const Vector3& v) { force.add(v); }
};
struct SpringSystem {
    Vector3 pull;
    float fieldC, field10;
    SpringPoint *first, *second, *current, *next;
    int count;
    void* springs;
    int springCount;
    const Vector3& position(int i) const { return current[i].position; }
    inline void connect();
    void setMass(int i, float mass) { if (mass < 0.0001f) first[i].mass = 0.0f; else first[i].mass = 1.0f / mass; }
    float mass(int i) const { return current[i].mass == 0.0f ? 0.0f : 1.0f / current[i].mass; }
    void setDamping(int i, float damping) { *(float*)&first[i].field28 = damping; }
    void setPosition(int i, Vector3 position) { first[i].position = position; }
    void setForce(int i, const Vector3& force) { current[i].force = force; }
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
    int field264, priority;
    String fileName;
    int field270, field274;
};
struct WaterActor : Actor {
    int field264;
    Mesh* mesh;
    float field26C, field270, field274;
    int field278;
    unsigned field27C;
};
struct VideoPlayer {
    char field0[8];
    void (*finished)(Actor*);
    Actor* owner;
    int field10;
    char field14[8];
    char name[268];
    int state;
    void notify(Actor* actor, void (*callback)(Actor*)) { finished = callback; owner = actor; }
    struct Methods;
};
struct Material { char field0[20]; unsigned flags; };
struct MaterialManager { char field0[5136]; Material* materials[1]; Material* get(int i) const { return materials[i]; } void mark(int i, unsigned flag) { if (i >= 0) { Material* material = materials[i]; if (material) material->flags |= flag; } } };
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
struct Layer;
struct Widget;
struct WidgetChildren { Widget *firstChild, *lastChild; int count; Widget* first() const { return count ? firstChild : 0; } Widget* last() const { return count ? lastChild : 0; } };
struct ByteColor { unsigned char r, g, b, a; ByteColor() {} ByteColor(int x, int y, int z, int w) { a = w; r = x; g = y; b = z; } ByteColor(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { a = w; b = z; g = y; r = x; } void set(int x, int y, int z, int w) { a = w; r = x; g = y; b = z; } void setRgba(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { r = x; g = y; b = z; a = w; } void fromFloats(float x, float y, float z, float w) { r = (int)(x * 255.0f); g = (int)(y * 255.0f); b = (int)(z * 255.0f); a = (int)(w * 255.0f); } ByteColor(unsigned char x, unsigned char y, unsigned char z, unsigned char w, void*) { r = x; g = y; b = z; a = w; } };
struct Vector2 { float x, y; Vector2() {} inline Vector2(float a, float b); void copy(float a, float b) { x = a; y = b; } float& X() { return x; } float& Y() { return y; } };
struct Widget;
extern "C" {
int fn_800D2424(void*);
int fn_800D2454(void*);
void* fn_802454F4(void*, float, float);
}
inline Vector2::Vector2(float a, float b) { fn_802454F4(this, a, b); }
struct LayerActor { char field0[860]; virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void finish(); };
struct Widget;
struct Point3 { float x, y, z; };
struct WidgetMethods {
    char field0[608];
    virtual const void* type();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void refresh();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual int up();
    virtual int down();
    virtual int left();
    virtual int right();
    virtual int activate();
    virtual int moveNext();
    virtual int movePrevious();
    virtual int accept();
    virtual void cancel();
    virtual int buttonsPressed(unsigned pressed, unsigned held);
    virtual int buttonsReleased(unsigned released, unsigned held);
    virtual int gotFocus();
    virtual int losingFocus();
    virtual void finalize();
};
struct AutoRepeat { unsigned field0; float delay, factor, least; int count; float time, next; };
struct Substitution { int field0; String from, to; };
struct SubstitutionList {
    int allocator;
    Substitution **first, **last, **capacity;
    Substitution** const& begin() const { return first; }
    Substitution** const& end() const { return last; }
    bool empty() const { return !(end() > begin()); }
    bool any() const { return last > first; }
    bool none() const { return last <= first; }
    int filled() const { return last > first; }
    int size() const { return last - first; }
    Substitution*& back() { return end()[-1]; }
    void pop();
};
struct SpriteImage { int id, width, height; };
struct DeletableSprite {
    int field0; SpriteImage* images; int field8, fieldC, image, field14; char field18[40]; int field40; char field44[8];
    virtual void destroy(int flags); virtual void s2(); virtual void s3();
    virtual int load(int flags, const char* name);
    virtual void move(float x, float y);
    virtual void resize(float x, float y);
    const SpriteImage& at(int i) const { return images[i]; }
    const SpriteImage& current() const { return at(image); }
    bool valid() const { bool ok = false; if (image >= 0 && current().id != -1) ok = true; return ok; }
    void size(int* w, int* h) const {
        bool ok = valid();
        *w = 1;
        *h = 1;
        if (ok) { *w = current().width; *h = current().height; }
    }
};
struct Widget {
    char field0[32];
    Widget *next, *previous;
    char field28[4];
    signed char field2C, field2D;
    unsigned char active;
    char field2F[21];
    unsigned options;
    float left, top, front; char field54[4];
    Layer* layer;
    char field5C[23];
    signed char drawOrder;
    char field74[8];
    Widget* parent;
    char field80[4];
    WidgetChildren children;
    char field90[4];
    union { struct { float scaleX, scaleY, scaleZ; }; Point3 size3; };
    char fieldA0[392];
    int inputMode;
    char field22C[52];
    const void* methods;
    int field264, field268;
    int finalized, field270;
    float age;
    unsigned state;
    int field27C; unsigned char players; char field281[3]; int alignX, alignY;
    int (*callback)(Widget*);
    Vector2 size;
    Vector2 position, anchor;
    String text;
    unsigned textId;
    int field2B0;
    int history;
    int field2B8;
    SubstitutionList substitutions;
    DeletableSprite* sprite;
    float letterX, letterY, shadowX, shadowY; Vector2 shown;
    float margins[4];
    int style;
    ByteColor background, color, shade, shadow;
    AutoRepeat* repeat;
    float x, y, width, height, alpha; Vector2 scale;
    int font;
    ByteColor textColor, shadeColor;
    Widget* focus;
    String spriteName;
    bool in(unsigned mask) const { return (state & mask) != 0; }
    bool isB(unsigned mask) const { return (state & mask) != 0; }
    int isC(unsigned mask) const { int r = 0; if (state & mask) r = 1; return r; }
    Widget* first() const { return children.first(); }
    int focusable() const { int can = 0; if (active && in(1)) can = 1; return can; }
    int usesInput1() { int uses = 0; if (inputMode && fn_800D2424(this)) uses = 1; return uses; }
    int usesInput2() { int uses = 0; if (inputMode && fn_800D2454(this)) uses = 1; return uses; }
    int accepts(int player) const { int r = 0; if (!player || !players || ((players >> (player - 1)) & 1)) r = 1; return r; }
    const Point3& Scale() const { return size3; }
    Widget* after() const { return next; }
    int hasSprite() const { int has = 1; if (!sprite) has = 0; return has; }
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
Widget* fn_800F1DD0(Widget*, Widget*, int);
void fn_80011B20(const MatrixData*, int);
void fn_80013D7C(int, const void*, const void*, const void*, const void*);
int x_printf__FPCce(const char*, ...);
extern const char lbl_802AEFE8[], lbl_802AF370[], lbl_8026A6D8[];
extern char lbl_802A633C[];
}
// A color counts as unset while its red, green and blue are zero.
inline int unset(ByteColor color) { return color.r == 0 && color.g == 0 && color.b == 0; }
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
struct Layer { char field0[172]; WidgetChildren* actors; char fieldB0[256]; float brightness; char field1B4[8]; Widget* root; };
struct ScreenFlash {
    char field0[88];
    Layer* layer;
    char field5C[516];
    const void* methods;
    int field264;
    int phase;
    float total, fadeOutStart, fadeIn, hold, fadeOut;
    float red, green, blue, strength, level, elapsed, field298;
    const void* camera;
};
struct RegisteredActor { void* operator new(unsigned size) { return __nw__FUi(size); }
    Actor* actor; int point; float field8, fieldC;
    RegisteredActor(Actor* a, int p, float x, float y) : actor(a), point(p), field8(x), fieldC(y) {} };
struct RegisteredNode { RegisteredNode *next, *previous; RegisteredActor* value; };
struct RegisteredIterator { RegisteredNode* node; RegisteredIterator() {} };
struct Spring { void* operator new[](unsigned size); int first, second; float length, strength, damping; int type; };
struct JoystickState { char field0[24]; unsigned held; char field1C[4]; unsigned pressed, released; char field28[44]; };
struct Joystick { int field0, index; Joystick() {} Joystick(int i) : index(i) {}
    unsigned held() const; unsigned pressed() const; unsigned released() const; };
extern "C" {
void fn_800ECED4(ScreenFlash*, float, float, float, float, float, float, float, float);
int empty__Q25x_std102list(void*);
void* fn_80082E20(void*);
void* __ct__12CHistoryItemFv(void*);
void* fn_80245500(void*, const Allocator&);
void fn_800D3F98(Actor*, float);
void fn_800EF804(Widget*);
Mesh* fn_800D2ACC(void*);
Mesh* fn_801F7AA8();
void fn_800D2FEC(void*, float, float, float);
void fn_800BCCFC(void*);
void Update__6CActorFf(void*, float);
int fn_800D2424(void*);
int fn_800D2454(void*);
const Joystick& fn_800D5F8C(void*);
void fn_800F0698(Widget*, float, Joystick);
Widget* fn_800F1EDC(Widget*, Widget*, int);
void fn_800843C0(VideoPlayer*);
void x_memcpy_pointer(void*, const void*, int);
float x_sqrt__Ff(float);
extern JoystickState lbl_8031FB30[];
extern const char lbl_802ADCE8[], lbl_802AE630[], lbl_8026A0B4[], lbl_8026A0BC[], lbl_8026A0D4[], lbl_8026A124[];
}
inline unsigned Joystick::held() const { return lbl_8031FB30[index].held; }
inline unsigned Joystick::pressed() const { return lbl_8031FB30[index].pressed; }
inline unsigned Joystick::released() const { return lbl_8031FB30[index].released; }
inline void* Spring::operator new[](unsigned size) { return __nwa__FUiPCci(size); }
static inline float larger(float a, float b) { return b >= a ? b : a; }
// The object as its constructors build it.
extern "C" void fn_800F35A8();
struct ActorPart { char field0[608];
    ActorPart() { __ct__6CActorFv_800BA1C4((Actor*)this); }
    ActorPart(const char* a, const char* b, const char* c) { __ct__6CActorFPCcPCcPCc_800BA2D4((Actor*)this, a, b, c); } };
struct OwnedString { const char* data; OwnedString() : data(m_EmptyData__Q25x_std6string) {} };
struct TextId { int fields[2]; TextId() { fn_80082E20(this); } };
struct HistoryItem { int fields[2]; HistoryItem() { __ct__12CHistoryItemFv(this); } };
struct OwnedList { int fields[4]; OwnedList() { fn_80245500(this, Allocator()); } };
struct OwnedSprite { void* sprite; OwnedSprite() : sprite(0) {} };
struct WidgetObject : ActorPart {
    const void* methods;
    char field264[68];
    OwnedString text;
    TextId textId;
    HistoryItem history;
    OwnedList substitutions;
    OwnedSprite sprite;
    char field2D0[24];
    Vector2 margins[2];
    char field2F8[68];
    OwnedString spriteName;
    WidgetObject(unsigned state, const char* text);
    WidgetObject(const char* a, const char* b, const char* c);
    Widget* self() { return (Widget*)this; }
};
struct MatrixObject { float rows[4][4]; MatrixObject() {} };
struct AlphaObject {
    int count, matrixCount, blinking, highest;
    AlphaEntry entries[2048];
    MatrixObject matrices[256];
    int *order, *scratch, *depths;
    int depth, level;
    int savedCount[2], savedMatrixCount[2];
    virtual void systemDraw(const MatrixData& view);
    AlphaObject();
};
struct AnimTimer;
struct MeshBuilder { int field0; AnimTimer **first, **last; int limit; MeshBuilder() { fn_80246200(this, Allocator()); } inline ~MeshBuilder();
    AnimTimer** begin() const { return first; }
    AnimTimer** end() const { return last; }
    AnimTimer* back() const { return last[-1]; }
    inline void popBack();
    inline void reserve(unsigned count);
    inline void pushBack(AnimTimer* const& timer);
};
struct MeshResource;
struct MeshObject { char field0[16]; Vector3 points[3]; char field34[16]; MeshBuilder list; int field54; virtual void destroy(int flags); MeshObject(); MeshObject(const MeshResource* resource); ~MeshObject(); };
struct TextMessage { char field0[608]; const void* methods; };
struct FontMetrics { char field0[524]; float lineHeight; };
struct Font { char field0[16]; FontMetrics* metrics; };
struct FontManager { int field0; Font** fonts; Font*& get(int i) const { return fonts[i]; } inline Font* find(int i); };
struct LevelStack { int field0; Layer **first, **last; Layer* top() const { return last > first ? last[-1] : 0; }
    int isTop(const Layer* layer) const {
        return layer == top();
    } };
struct Game { char field0[8]; LevelStack levels; char field14[144]; FontManager* fontManager; char fieldA8[8]; void* histories; char fieldB4[16]; void* texts; char fieldC8[16]; void* language; };
struct TypeInfo { const TypeInfo* parent; };
struct ActorMethods { char field0[8]; short adjust; TypeInfo* (*type)(void*); };
struct DeepIterator { Widget* node; DeepIterator(Widget* widget) : node(widget) {} DeepIterator(const WidgetChildren& list) : node(list.first()) {}
    bool operator!=(const DeepIterator& other) const { return node != other.node; }
    bool more() const { return node != 0; } Widget* get() const { return node; }
    DeepIterator& operator++();
    void next(); };
static inline DeepIterator beginOf(const WidgetChildren* list) { return DeepIterator(list->first()); }
static inline DeepIterator endOf(const WidgetChildren* list) { return DeepIterator((Widget*)0); }
struct ListIterator { Widget* node; ListIterator(Widget* widget) : node(widget) {} void next() { node = node->next; } void previous() { node = node->previous; } bool more() const { return node != 0; } Widget* get() const { return node; } };
union TextNumber { unsigned id; struct { unsigned short group, index; } part; };
extern "C" struct Font* fn_802454E8(FontManager*);
inline Font* FontManager::find(int i) { if (!i) return fn_802454E8(this); return get(i); }
#define GAME (*(Game**)&_g_Game)
struct Class_CGame;
class CGame { public: int ScreenWidth(); int ScreenHeight(); };
extern "C" {
char* x_strchr__FPCcc(const char*, int);
float fn_800B2B70(Font*, const char*, int);
float fn_800B2A1C(Font*, const char*);
float fn_800D6A94(void*);
char* fn_800F07F0(const Widget*);
Vector2 fn_800F1C08(const Widget*, int);
Widget* fn_800F3798(const Widget*, unsigned);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const TypeInfo*, const TypeInfo*);
void __pp__Q210CActorTree18CConstDeepIteratorFv(DeepIterator*);
int fn_8004671C(void*, int);
char* fn_80082BD8(void*, unsigned);
char* fn_80083B70(const void*, const char*);
extern ByteColor lbl_8030A0A8, lbl_8030A0AC, lbl_8030A0B0;
}
inline void DeepIterator::next() { __pp__Q210CActorTree18CConstDeepIteratorFv(this); }
inline DeepIterator& DeepIterator::operator++() { __pp__Q210CActorTree18CConstDeepIteratorFv(this); return *this; }
static inline unsigned short groupOf(unsigned id) { return id >> 16; }
static inline unsigned short indexOf(unsigned id) { return id; }
static inline unsigned makeId(unsigned short group, unsigned short index) { return (group << 16) | index; }
static inline int isWidget(Widget* actor) {
    int result = 0;
    const TypeInfo* own = (const TypeInfo*)actor->call()->type();
    const TypeInfo* type = (const TypeInfo*)lbl_802A633C;
    if (type == own || (own && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(type, own->parent))) result = 1;
    return result;
}
static inline Widget* asWidget(Widget* actor) { if (actor && isWidget(actor)) return actor; return 0; }
struct ActorList;
struct RegisteredList { int fields[2]; };
struct SortEntry { int depth, index; };
inline Vector3 operator+(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline Vector3 operator*(const Vector3& a, float b) { return Vector3(a.x * b, a.y * b, a.z * b); }
struct RegisteredIt { RegisteredNode* node;
    bool operator!=(const RegisteredIt& other) const { return node != other.node; }
    RegisteredActor*& operator*() const { return node->value; }
    RegisteredIt& operator++() { node = node->next; return *this; } };
struct TextMessageList { int allocator; Widget **first, **last, **capacity; };
extern "C" {
void fn_80245098(void*, RegisteredActor* const*);
RegisteredIt fn_80244F84(void*, ...);
RegisteredIt fn_80244F94(void*, ...);
RegisteredIt fn_80245128(void*, RegisteredIt, RegisteredActor* const*, ...);
void fn_80244FF0(void*, int);
void fn_800EEA08(SpringSystem*, int);
Widget** fn_80245260(Widget**, Widget**, Widget* const*);
void fn_80245294(void*, Widget**);
void fn_802451C4(void*, int);
extern TextMessageList* lbl_802A6328;
void fn_800FADD8(Geometry*, Mesh*);
const MatrixData* Refresh__6CActorCFv(void*);
void fn_80011F2C(int);
void fn_80013184(ByteColor, ByteColor, ByteColor, ByteColor, float, float, float, float, float);
void fn_800F01C4(Widget*);
void fn_800F0EC0(Widget*, int);
void fn_800F08A0(Widget*, const char*, ByteColor, float, float, ByteColor);
void fn_800C9084(Widget*);
Font* fn_802454E8(FontManager*);
void fn_800B26CC(Font*, const char*, int, int, int, int, float, float, float, float);
void fn_80130224(DeletableSprite*, float);
void fn_801302F4(DeletableSprite*, float, float, float, float);
void* fn_8012FF64(void*, int);
void __ct__Q25x_std6stringFRCQ25x_std6string(String*, const String*);
void __ct__Q25x_std6stringFPCc(String*, const char*);
void __apl__Q25x_std6stringFc(String*, char);
unsigned find_last_of__Q25x_std6stringCFPCcUi(const String*, const char*, unsigned);
void insert__Q25x_std6stringFUiPCc(String*, unsigned, const char*);
void insert__Q25x_std6stringFUiUic(String*, unsigned, unsigned, char);
extern unsigned npos__Q25x_std6string;
struct Language { char field0[8]; const char* name; };
const Language* fn_80126BEC(void*);
const char* DataFileName__5CGameCFPCc(void*, const char*);
extern int (*_STDIO_FileExists)(const char*);
extern int lbl_8030A908, lbl_802A6338;
void SMEM_StackPopToMarker__Fv();
}
struct PrintParameters {
    int flags; float x, y; int count; ByteColor color; float scaleX, scaleY; int field1C[5]; const void* layer; ByteColor shade; int field38[2];
};
struct ColorText {
    ByteColor color;
};
struct Parser {
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual const char* value(); virtual int is(const char* name);
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void read(float* value); virtual void read(unsigned* value);
    void read(ByteColor& color);
};
struct Substitution;
extern "C" {
void fn_800B2334(Font*, const char*, const PrintParameters*);
void fn_800825F8(String*);
int fn_800827C4(void*, Parser*, const char*, const char*);
int fn_80083B38(Parser*);
int fn_80083AB0(Parser*);
Substitution* fn_80083A3C(void*);
void fn_80083A60(Substitution*, Parser*);
int fn_80124384(FontManager*, const char*);
int fn_80045EFC(void*, Parser*, const char*, const char*);
int x_strlen__FPCc(const char*);
const char* ClassName__6CActorCFv(const void*);
void GetDataFileName__5CGameCFPCcPc(void*, const char*, char*);
extern const char lbl_8026A44C[], lbl_8026A478[], lbl_8026A4B8[], lbl_8026A5A8[], lbl_8026A5B0[], lbl_8026A5B8[], lbl_8026A5C0[], lbl_8026A5C8[], lbl_8026A5D0[], lbl_8026A5D8[], lbl_8026A5E0[], lbl_8026A5E8[], lbl_8026A5F0[];
}
// A color in one word, red in the low byte.
struct PackedColor : ByteColor {
    PackedColor(unsigned v) { r = v; g = v >> 8; b = v >> 16; a = v >> 24; }
};
inline void Parser::read(ByteColor& color) {
    unsigned packed;
    read(&packed);
    color = PackedColor(packed);
}
struct ActorMethodsAt608 {
    char field0[608];
#define UNUSED16(a) UNUSED4(a##w) UNUSED4(a##x) UNUSED4(a##y) UNUSED4(a##z)
    UNUSED16(a) UNUSED16(b) UNUSED16(c) UNUSED4(d) virtual void d4(); virtual void d5();
    virtual void finish();
    UNUSED16(e) UNUSED16(f) UNUSED4(g) UNUSED4(h) virtual void h4();
    virtual void refresh(const MatrixData* parent);
};
struct DrawManager { char field0[12496]; int state; };
struct DrawMethods { char field0[12620]; UNUSED4(a) UNUSED4(b) virtual void c1(); virtual void begin(int state, float value, int, int); };
struct WaterMesh { char field0[88]; UNUSED16(a) UNUSED16(b) UNUSED16(c) virtual void create(Actor* owner, int columns, int rows); virtual void setMaterial(int material);
    virtual void c1(); virtual void c2(); virtual void disturb(const Vector3& point, float strength); };
struct Contact { char field0[24]; Vector3 point; };
extern "C" {
void GetViewport__C4viewRiN31(const void*, int&, int&, int&, int&);
void ENG_GetResolution__FRiRi(int&, int&);
float x_sin__Ff(float);
float x_cos__Ff(float);
float x_atan2__Fff(float, float);
float x_frand__Fff(float, float);
ActorCamera* Camera__6CLevelCFi(const ActorLevel*, int);
int fn_80050A00(const ActorLevel*);
void fn_800EE864(SpringSystem*);
void fn_800DDAAC(ActorCamera*, float, float);
int size__Q25x_std102list(const void*);
void SetRotations__6CActorFRC7radian3(Actor*, const Vector3&);
void AddPhysics__6CActorFv(Actor*);
}
inline void Actor::refreshMatrix() {
    if (matrixDirty) {
        ((ActorMethodsAt608*)this)->refresh(parent ? Refresh__6CActorCFv(parent) : 0);
        matrixDirty = 0;
    }
}
inline float dot(const Vector3& a, const Vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float distanceSquared(const Vector3& a, const Vector3& b) { Vector3 away = b - a; return dot(away, away); }
inline float squareLength(const Vector3& a) { return dot(a, a); }
inline float square(float a) { return a * a; }
inline float distanceBetween(const Vector3& a, const Vector3& b) { Vector3 away(a.x - b.x, a.y - b.y, a.z - b.z); return away.x * away.x + away.y * away.y + away.z * away.z; }
inline float length(const Vector3& a) { return x_sqrt__Ff(dot(a, a)); }
inline Vector3 operator/(const Vector3& a, float b) { return a * (1.0f / b); }
inline Vector3& operator+=(Vector3& a, const Vector3& b) { a.set(a.x + b.x, a.y + b.y, a.z + b.z); return a; }
inline Vector3& operator-=(Vector3& a, const Vector3& b) { a.set(a.x - b.x, a.y - b.y, a.z - b.z); return a; }
inline Vector3 operator-(const Vector3& a) { return Vector3(-a.x, -a.y, -a.z); }
inline Vector3& operator*=(Vector3& a, float b) { a.x *= b; a.y *= b; a.z *= b; return a; }
inline void Actor::setVelocity(const Vector3& value) { if (!physics) AddPhysics__6CActorFv(this); physics->setVelocity(value); }
inline void SpringSystem::connect() {
    fn_800EE864(this);
    x_memcpy_pointer(second, first, count * sizeof(SpringPoint));
}
struct Quaternion {
    float x, y, z, w;
    Quaternion() {}
    Quaternion(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    void set(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
    inline void normalize();
};
struct ShortQuaternion { short x, y, z, w; ShortQuaternion() {} };
struct Matrix16 {
    float m[16];
    inline void setRotation(const Quaternion& q);
    inline void translate(const Vector3& v);
    inline void invert();
    inline Vector3 transform(const Vector3& v) const;
};
struct Bone {
    unsigned name;
    short parent, flags, sibling, child;
    int pad;
    Vector3 offset;
    int pad2;
    Matrix16 inverseBind;
    ~Bone() {}
    const Matrix16& getInverseBind() const { return inverseBind; }
    Bone() { name = 0; parent = -1; flags = 0; sibling = -1; child = -1; }
};
struct MemoryPool {
    char field0[20];
    virtual void method8();
    virtual void* allocate(unsigned size, const char* file, int line);
    virtual void release(void* handle);
    virtual void method32();
    virtual void* resolve(void* handle);
};
struct AnimResourceManager { char field0[40]; MemoryPool* pool; };
struct Skeleton { int count; void* bones; int streams; void* handles; };
struct StreamData {
    int field0;
    float time, speed, rate;
    int mode;
    short field20, first, second, field26;
    float fraction, blend;
};
struct UncompressedFrame { Quaternion* rotations; Vector3* translations; UncompressedFrame() : rotations(0), translations(0) {} };
struct PoolBlock { void* handle; int size; PoolBlock() {} PoolBlock(void* h, int n) : handle(h), size(n) {} };
struct CacheMissInfo { PoolBlock rotations, translations; };
struct BitInStream {
    int position, remaining, field8;
    unsigned char* at;
    int field10[2];
    int peek(int bits) const {
        switch ((unsigned)(bits + position) / 8) {
        case 0: return at[0];
        case 1: return at[0] | at[1] << 8;
        case 2: return at[0] | at[1] << 8 | at[2] << 16;
        default: return 0;
        }
    }
    int peek4() const {
        switch ((unsigned)(position + 4) / 8) {
        case 0: return at[0];
        case 1: return at[0] | at[1] << 8;
        default: return 0;
        }
    }
    void skip(int bits) {
        int end = bits + position;
        at += end >> 3;
        position = end & 7;
        remaining -= bits;
        position &= 7;
    }
    int read(int bits, int mask) {
        int value = peek(bits) >> position & mask;
        skip(bits);
        return value;
    }
    int read4() {
        int value = peek4() >> position & 15;
        skip(4);
        return value;
    }
    int read3() {
        int value = peek(3) >> position & 7;
        skip(3);
        return value;
    }
};
extern "C" {
extern MemoryPool* lbl_802A7E48;
extern AnimResourceManager* _gAnimResourceManager;
extern int lbl_802A6340;
extern const char g_kSkelId__4Anim[], g_kBonesId__4Anim[], g_kBlockByteIndex__4Anim[];
extern const char lbl_8026AA58[], lbl_8026AA60[], lbl_8026AA68[], lbl_8026AA70[], lbl_8026AA78[], lbl_8026AA8C[], lbl_8026AA9C[];
extern const char lbl_8026A7A4[], lbl_8026A8AC[], lbl_8026A8D4[], lbl_8026A858[], lbl_8026A8D8[], lbl_8026A904[], lbl_8026A934[];
int seekForm__3IffFPCci(IffChunk&, const char*, int);
int seekChunk__3IffFPCci(IffChunk&, const char*, int);
void exitChunk__3IffFv(IffChunk&);
void exitForm__3IffPointer(IffChunk&);
void readF32_pointer(IffChunk&, float*, int);
void readS32_pointer(IffChunk&, int*, int);
void readU8_pointer(IffChunk&, void*, int);
void readS32__3IffFPii(IffChunk&, void*, int);
void fn_800B402C(IffChunk&, unsigned*, int);
void fn_800B3FC0(IffChunk&, short*, int);
int CPrecisePathFollower__IsEmpty(const MemoryPool*);
unsigned* fn_80239EFC(MemoryPool*);
void* fn_80143708(int size, int, const char* name, int);
void fn_801439DC(const void* from, void* to, int size, int);
BitInStream* fn_8012D97C(BitInStream*, const void*, int bits);
}
inline void* operator new(unsigned, void* at) { return at; }
struct OwnedPointer { void* pointer; ~OwnedPointer() { if (pointer) __builtin_vec_delete(pointer); pointer = 0; } };
template<class T> inline void destroyArray(MemoryPool* pool, void* handle, unsigned count) {
    if (handle) {
        T* items = (T*)pool->resolve(handle);
        for (; count > 0; --count) items[count - 1].~T();
        pool->release(handle);
    }
}
inline void destroyPointers(MemoryPool* pool, void* handle, unsigned count) {
    if (handle) {
        OwnedPointer* items = (OwnedPointer*)pool->resolve(handle);
        for (; count > 0; --count) { OwnedPointer& it = items[count - 1]; if (it.pointer) __builtin_vec_delete(it.pointer); it.pointer = 0; }
        pool->release(handle);
    }
}
template<class T> inline void* createArray(MemoryPool* pool, unsigned count, const char* file, int line) {
    unsigned size = count * sizeof(T);
    void* handle = pool->allocate(size, file, line);
    if (!CPrecisePathFollower__IsEmpty(pool)) *fn_80239EFC(pool) += size;
    T* items = (T*)pool->resolve(handle);
    for (unsigned i = 0; i < count; ++i) new (&items[i]) T;
    return handle;
}
template<class T> struct CacheArray {
    void* handle;
    int count;
    void allocate(unsigned size) {
        void* items = createArray<T>(_gAnimResourceManager->pool, size, lbl_8026A8AC, 98);
        handle = items;
        count = size;
    }
    T* at(int i) const { if (count == -1) return (T*)handle + i; return (T*)_gAnimResourceManager->pool->resolve(handle) + i; }
    T* get() const { if (count == -1) return (T*)handle; return (T*)_gAnimResourceManager->pool->resolve(handle); }
};
struct SkeletonStream {
    int flags, bones, field8, frames;
    void* rotations;
    void* blocks;
    unsigned char ownsData;
    void* translations;
    CacheArray<short> translationIndex;
    short translated;
    CacheArray<int> blockOffsets;
    unsigned char* tracks;
    float rotationScale, translationScale;
    short blockFrames, compressed;
    int blockSize, id;
    float duration;
    int rate, format;
};
inline void* alignDown(const void* p) { return (void*)((unsigned)p & ~31); }
inline void* alignUp(const void* p) { return (void*)(((unsigned)p + 31) & ~31); }
inline int alignUp(int size) { return (size + 31) & ~31; }
inline const char* alignedSource(const char* p) { if (p != alignUp(p)) return (const char*)alignDown(p - 1); return p; }
inline float absolute(float a) { if (a < 0.0f) a = -a; return a; }
inline void Quaternion::normalize() {
    float square = x * x + y * y + z * z + w * w;
    float scale = 2.043719f - square * 1.611413f + square * 0.5683513f * square;
    set(x * scale, y * scale, z * scale, w * scale);
}
struct AlignedVector3 : Vector3 { float w; AlignedVector3() {} AlignedVector3(float a, float b, float c) : Vector3(a, b, c) {} };
inline AlignedVector3 lerp(const Vector3& a, const Vector3& b, float t) { return AlignedVector3(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y), a.z + t * (b.z - a.z)); }
inline void blend(Quaternion& out, const Quaternion& a, const Quaternion& b, float t) {
    if (a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w < 0.0f)
        out.set(a.x + t * (-b.x - a.x), a.y + t * (-b.y - a.y), a.z + t * (-b.z - a.z), a.w + t * (-b.w - a.w));
    else out.set(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y), a.z + t * (b.z - a.z), a.w + t * (b.w - a.w));
}
inline void Matrix16::setRotation(const Quaternion& q) {
    float x2 = q.x + q.x, y2 = q.y + q.y, z2 = q.z + q.z;
    float wx = x2 * q.w, wy = y2 * q.w, wz = z2 * q.w;
    float xx = x2 * q.x, xy = y2 * q.x, xz = z2 * q.x;
    float yy = y2 * q.y, yz = z2 * q.y, zz = z2 * q.z;
    m[0] = 1.0f - (yy + zz);
    m[4] = xy - wz;
    m[8] = xz + wy;
    m[1] = xy + wz;
    m[5] = 1.0f - (xx + zz);
    m[9] = yz - wx;
    m[2] = xz - wy;
    m[6] = yz + wx;
    m[10] = 1.0f - (xx + yy);
    m[3] = m[7] = m[11] = 0.0f;
    m[12] = m[13] = m[14] = 0.0f;
    m[15] = 1.0f;
}
inline void Matrix16::translate(const Vector3& v) {
    m[12] = m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12];
    m[13] = m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13];
    m[14] = m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14];
    m[15] = m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15];
}
inline Vector3 Matrix16::transform(const Vector3& v) const {
    return Vector3(m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12], m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13], m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]);
}
inline void Matrix16::invert() {
    Matrix16 c = *this;
    float xx = m[5] * m[10] - m[6] * m[9];
    float xy = m[4] * m[10] - m[6] * m[8];
    float xz = m[4] * m[9] - m[5] * m[8];
    float determinant = m[0] * xx - m[1] * xy + m[2] * xz;
    if (!(absolute(determinant) < 0.0001f)) {
        determinant = 1.0f / determinant;
        m[0] = determinant * xx;
        m[1] = -determinant * (c.m[1] * c.m[10] - c.m[2] * c.m[9]);
        m[2] = determinant * (c.m[1] * c.m[6] - c.m[2] * c.m[5]);
        m[3] = 0.0f;
        m[4] = -determinant * xy;
        m[5] = determinant * (c.m[0] * c.m[10] - c.m[2] * c.m[8]);
        m[6] = -determinant * (c.m[0] * c.m[6] - c.m[2] * c.m[4]);
        m[7] = 0.0f;
        m[8] = determinant * xz;
        m[9] = -determinant * (c.m[0] * c.m[9] - c.m[1] * c.m[8]);
        m[10] = determinant * (c.m[0] * c.m[5] - c.m[1] * c.m[4]);
        m[11] = 0.0f;
        m[12] = -(c.m[12] * m[0] + c.m[13] * m[4] + c.m[14] * m[8]);
        m[13] = -(c.m[12] * m[1] + c.m[13] * m[5] + c.m[14] * m[9]);
        m[14] = -(c.m[12] * m[2] + c.m[13] * m[6] + c.m[14] * m[10]);
        m[15] = 1.0f;
    }
}
inline void readCompressed(void* const to, const char* from, const int size) {
    const char* aligned = alignedSource(from);
    int offset = from - aligned;
    char* buffer = new char[alignUp(size + offset)];
    fn_80143AA4(buffer, aligned, 32);
    x_memcpy_pointer(to, buffer + offset, size);
    delete[] buffer;
}
extern "C" {
int fn_800F7AF0(SkeletonStream* self, IffChunk& file);
int fn_800F7EE4(SkeletonStream* self, IffChunk& file);
void fn_800F4260(const Skeleton* self, int bone, Matrix16& result);
void fn_800F873C(const SkeletonStream* self, int bone, int frame, Quaternion& result);
void fn_800F8BA8(const SkeletonStream* self, int bone, int frame, Vector3& result);
void fn_800F8400(const SkeletonStream* self, int block, Quaternion* rotations, Vector3* translations);
int fn_800F9750(BitInStream&, int bones, int translated, int frames, float, float, const unsigned char* tracks, Quaternion*, Vector3*);
void fn_800F9300(SkeletonStream* self, int block, MemoryPool& pool, CacheMissInfo& info);
void fn_800FD594(int manager, int id, int block, int frame, int bones, int translated, void (*miss)(SkeletonStream*, int, MemoryPool&, CacheMissInfo&), const SkeletonStream*, UncompressedFrame&);
}
extern "C" {
int fn_80245BF4(BitInStream* stream, int bits);
AnimTimer* fn_8013031C(AnimTimer* link);
float x_sin__Ff(float);
float x_fmod__Fff(float, float);
int x_rand__Fv();
extern const float lbl_8026AB04;
}
struct FileManager { char field0[72]; virtual void a(); virtual void b(); virtual void c(); virtual void** resource(int file); };
struct DestroyedTimer { int field0; virtual void destroy(int flags); };
struct TimerVector { int field0; AnimTimer **first, **last; int limit; int size() const { return last - first; } AnimTimer* at(unsigned i) const { return first[i]; } AnimTimer* const& operator[](unsigned i) const { return first[i]; } AnimTimer* const& operator()(unsigned i) const { return *(i + first); } };
struct MeshResource { char field0[32]; int skeleton; char field24[20]; TimerVector timers; };
extern "C" {
int fn_80245E58(int manager, int file);
int fn_80246160(int manager, int file);
Mesh* fn_801F7B18(void* model);
void fn_800FA840(Geometry* self);
void fn_800FB7F0(MeshState* self, Geometry* geometry);
void fn_800FB5E4(MeshState* self);
void fn_800FB45C(int* self);
void fn_0x80229F10(void* vector, int flags);
void fn_0x8022A05C(void* vector, int flags);
void fn_80245B58(void* vector, int flags);
void fn_802460C4(void* vector, int flags);
void fn_0x8022A4AC(void* vector, const Allocator&);
void fn_0x8022A4D4(void* vector, const Allocator&);
void fn_80245D2C(void* vector, const Allocator&);
void fn_80246260(void* vector);
void fn_8022E744(void* vector, unsigned count);
void fn_8022F188(void* vector, AnimTimer* const& timer);
AnimTimer* fn_800F9FE8(AnimTimer* self, const AnimTimer* other);
}
inline MeshBuilder::~MeshBuilder() { fn_802460C4(this, 2); }
inline void MeshBuilder::popBack() { fn_80246260(this); }
inline void MeshBuilder::reserve(unsigned count) { fn_8022E744(this, count); }
inline void MeshBuilder::pushBack(AnimTimer* const& timer) { fn_8022F188(this, timer); }
inline int FileToken::isLoaded() const { return fn_80245E58(reference, file); }
inline void* FileToken::get() const { return *((FileManager*)reference)->resource(file); }
struct StreamHandle { int file, reference; int isLoaded() const { return fn_80246160(reference, file); } };
struct StreamVector {
    int field0;
    StreamToken *first, *last;
    int limit;
    StreamVector() { fn_0x8022A4AC(this, Allocator()); }
    ~StreamVector() { fn_0x80229F10(this, 2); }
    int size() const { return last - first; }
    const StreamToken& operator[](unsigned i) const { return first[i]; }
    const StreamHandle& at(int i) const { return ((const StreamHandle*)first)[i]; }
};
struct MorphToken;
struct MorphVector { int field0; MorphToken *first, *last; int limit; inline int size() const; inline const MorphToken& back() const; MorphVector() { fn_0x8022A4D4(this, Allocator()); } ~MorphVector() { fn_0x8022A05C(this, 2); } };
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
void fn_0x80229F90(int, int);
void fn_8022A008(int, int);
}
struct MorphToken {
    int file, reference;
    MorphToken(const MorphToken& other) : file(other.file), reference(other.reference) { fn_8022A008(reference, file); }
    ~MorphToken() { fn_0x80229F90(reference, file); }
};
struct AnimationRequest {
    MeshState* mesh;
    StreamToken token;
    AnimationRequest(MeshState* m, StreamToken t) : mesh(m), token(t) {}
};
struct MorphRequest { MeshState* mesh; int index; MorphRequest(MeshState* m, int i) : mesh(m), index(i) {} };
extern "C" {
int fn_800FADE0(MeshAnimations* self, const StreamNames* names, MeshState* mesh);
void fn_800FB650(StreamRequest* self);
void fn_800FB78C(FileToken* self);
extern int lbl_802A6288;
extern int (*_STDIO_FileExists)(const char*);
extern const char lbl_8026AC94[];
void fn_802291C0(StreamVector* self, int count);
void fn_80245A34(IndexVector* self, int count);
StreamToken fn_802290EC(AnimResourceManager* manager, const char* name);
void fn_8022A714(StreamVector* self, const StreamToken& token);
void fn_80245EBC(AnimResourceManager* manager, StreamToken token, void (*loaded)(StreamRequest*), void* context);
int fn_802461C4(int manager, const char* name);
MorphToken fn_80229600(int manager, const char* name);
void fn_8022A79C(MorphVector* self, const MorphToken& token);
void fn_80245CBC(IndexVector* self, const short& index);
void fn_80245FC0(int manager, MorphToken token, void (*loaded)(FileToken*), void* context);
}
struct DepthEntry { int depth, index; };
struct AlphaSource { char field0[136]; Vector3 center; };
extern "C" void fn_800F3A08(AlphaState* self, SortEntry* entries, int count);

extern "C" {
void fn_800EC998(ScreenFlash* self, float seconds);
void fn_800ECABC(ScreenFlash* self);
ScreenFlash* fn_800ECDD8(ScreenFlash* self, float red, float green, float blue, float strength, float hold, float fadeIn, float fadeOut, float h, const void* camera);
void fn_800ECEA4(ScreenFlash* self, int flags);
void fn_800ECED4(ScreenFlash* self, float red, float green, float blue, float strength, float hold, float fadeIn, float fadeOut, float h);
void fn_800ECF78(ScreenShake* self, float seconds);
Actor* fn_800ED340(ScreenShake* self, float a, unsigned kind, unsigned b, float c, float d, float e, float f, float g, float h);
void fn_800ED404(ScreenShake* self, int flags);
void fn_800ED434(ScreenShake* self, float a, unsigned kind, unsigned b, float c, float d, float e, float f, float g, float h);
void fn_800ED4F4(SpringManager* self);
void fn_800ED738(SpringManager* self);
void fn_800EDB64(SpringManager* self);
Actor* fn_800EDE3C(const char* name, const char* a, const char* b);
Actor* fn_800EDE84(SpringManager* self, const char* name, const char* a, const char* b);
void fn_800EDEDC(SpringManager* self, int flags);
void fn_800EDFA0(SpringManager* self);
bool fn_800EE030(SpringManager* self, Parser* parser);
void fn_800EE098(SpringManager* self);
void fn_800EE0E0(SpringManager* self, Actor* actor, int point, float x, float y);
void fn_800EE210(SpringManager* self, float seconds);
void fn_800EE2F8(SpringSystem* self, SpringPoint* points);
void fn_800EE678(SpringSystem* self, float seconds, SpringPoint* from, SpringPoint* rate, SpringPoint* to);
void fn_800EE790(SpringSystem* self, int count);
void fn_800EE864(SpringSystem* self);
SpringSystem* fn_800EE9B4(SpringSystem* self);
void fn_800EEA08(SpringSystem* self, int flags);
void fn_800EEA74(SpringSystem* self);
void fn_800EEABC(SpringSystem* self, float seconds);
Widget* fn_800EEB20(Widget* self, const char* text, float seconds, float scale, int color, float x, int horizontal, float y, int vertical);
void fn_800EEC48(Widget* self, int flags);
void fn_800EECF4(Widget* self);
void fn_800EED28(Widget* self, float seconds);
void fn_800EED48(Widget* self);
void fn_800EEEC4(VideoActor* self);
void fn_800EEF94(VideoActor* self, int stop);
Actor* fn_800EF094(const char* name, const char* a, const char* b);
Actor* fn_800EF0DC(VideoActor* self, const char* name, const char* a, const char* b);
void fn_800EF12C(VideoActor* self, int flags);
void fn_800EF1E4(VideoActor* self);
void fn_800EF274(Actor* self);
bool fn_800EF2A0(const VideoActor* self);
void fn_800EF35C(WaterActor* self);
int fn_800EF4FC(WaterActor* self, int, const Contact* contact);
char* fn_800EF664();
Actor* fn_800EF670(const char* name, const char* a, const char* b);
Actor* fn_800EF6B8(WaterActor* self, const char* name, const char* a, const char* b);
void fn_800EF734(WaterActor* self, int flags);
bool fn_800EF79C(WaterActor* self, Parser* parser);
void fn_800EF804(Widget* self);
int fn_800EFB64(Widget* self);
int fn_800EFC64(Widget* self);
int fn_800EFD64(Widget* self);
int fn_800EFE54(Widget* self);
int fn_800EFF44(Widget* self, unsigned pressed, unsigned held);
void fn_800F00BC(Widget* self);
void fn_800F01C4(Widget* self);
void fn_800F02DC(Widget* self);
void fn_800F054C(Widget* self, float seconds);
void fn_800F0698(Widget* self, float seconds, Joystick joystick);
char* fn_800F07F0(const Widget* self);
void fn_800F08A0(Widget* self, const char* text, ByteColor color, float shiftX, float shiftY, ByteColor shade);
void fn_800F0EC0(Widget* self, int hasText);
void fn_800F11B8(Widget* self);
void fn_800F1674(Widget* self);
void fn_800F19EC(Widget* self);
Vector2 fn_800F1C08(const Widget* self, int font);
Widget* fn_800F1DD0(Widget* self, Widget* from, int wrap);
Widget* fn_800F1EDC(Widget* self, Widget* from, int wrap);
Widget* fn_800F1FF4(Widget* self, float tolerance, int wrap, int player);
Widget* fn_800F2268(Widget* self, float tolerance, int wrap, int player);
Widget* fn_800F24EC(Widget* self, float tolerance, int wrap, int player);
Widget* fn_800F2770(Widget* self, float tolerance, int wrap, int player);
void fn_800F2E98(Widget* self);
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
void fn_800F3618(Widget* self, Widget* target);
void fn_800F3708(Widget* self);
Widget* fn_800F3798(const Widget* self, unsigned skip);
void fn_800F37F0(Widget* self);
void fn_800F3820(Widget* self, const char* name);
void fn_800F388C(Widget* self);
void fn_800F3A08(AlphaState* self, SortEntry* entries, int count);
void fn_800F3B58(AlphaManager* self, const MatrixData& view);
void fn_800F3DD0(AlphaState* self);
void fn_800F3E14(AlphaState* self);
void fn_800F3E3C(AlphaState* self, int flags);
void fn_800F3EC0(AlphaState* self, AlphaTri* tris, int a, int count, int b, float depth);
void fn_800F3F40(AlphaManager* self, const MatrixData& view);
int fn_800F3FD4(AlphaState* self, const MatrixData& matrix);
void fn_800F4070(AlphaState* self);
void fn_800F413C(Skeleton* self, int flags);
void fn_800F4260(const Skeleton* self, int bone, Matrix16& result);
int fn_800F452C(Skeleton* self, IffChunk& file);
void fn_800F4938(Skeleton* self, const Quaternion& rotation);
int fn_800F78C8(SkeletonStream* self, IffChunk& file);
int fn_800F7AF0(SkeletonStream* self, IffChunk& file);
int fn_800F7EE4(SkeletonStream* self, IffChunk& file);
int fn_800F807C(SkeletonStream* self, IffChunk& file);
int fn_800F8288(SkeletonStream* self, IffChunk& file);
void fn_800F8400(const SkeletonStream* self, int block, Quaternion* rotations, Vector3* translations);
int fn_800F8548(const SkeletonStream* self, StreamData& data, float seconds);
void fn_800F873C(const SkeletonStream* self, int bone, int frame, Quaternion& result);
Quaternion* fn_800F8950(const SkeletonStream* self, int frame);
void fn_800F8BA8(const SkeletonStream* self, int bone, int frame, Vector3& result);
void fn_800F8DA0(const SkeletonStream* self, Quaternion& rotation, Vector3& position, const StreamData& data);
Vector3 fn_800F8F8C(const Skeleton* self, int bone, const Vector3& position);
SkeletonStream* fn_800F9048(SkeletonStream* self);
void fn_800F90F4(SkeletonStream* self, int flags);
int fn_800F919C(SkeletonStream* self, char* data);
int fn_800F9274(SkeletonStream* self, IffChunk& file);
void fn_800F9300(SkeletonStream* self, int block, MemoryPool& pool, CacheMissInfo& info);
void fn_800F9320(SkeletonStream* self, int block, MemoryPool& pool, CacheMissInfo& info);
int fn_800F9428(const SkeletonStream* self);
int fn_800F9430(const SkeletonStream* self, int block);
int fn_800F9464(const SkeletonStream* self, int block);
int fn_800F94A4(BitInStream& stream, int count, short* out);
int fn_800F9750(BitInStream& stream, int bones, int translated, int frames, float rotationScale, float translationScale, const unsigned char* tracks, Quaternion* rotations, Vector3* translations);
float fn_800F9D24(const AnimTimer* self, float seconds);
AnimTimer* fn_800F9F5C(AnimTimer* self);
AnimTimer* fn_800F9FE8(AnimTimer* self, const AnimTimer* other);
void fn_800FA078(AnimTimer* self, int flags);
void fn_800FA0D0(AnimTimer* self);
void fn_800FA144(AnimTimer* self);
void fn_800FA194(AnimTimer* self, AnimLinkToken* link);
void fn_800FA248(void* part, void* value);
void fn_800FA260(AnimTimer* self);
float fn_800FA2F0(const AnimTimer* self, float time);
void fn_800FA318(void* geometry);
int* fn_800FA544(int* self);
void fn_800FA55C(GeometryResources* self, int flags);
Geometry* fn_800FA5FC(Geometry* self, const char* name, int flags, signed char type, const void* streams);
Geometry* fn_800FA6AC(Geometry* self, GeometryActor* actor, const char* name, const void* streams);
void fn_800FA784(Geometry* self, int flags);
void fn_800FA7E8(Geometry* self);
void fn_800FA820(void* geometry);
void fn_800FA840(Geometry* self);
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
void fn_800FAD28(Geometry* self, const AnimationData& data);
void fn_800FADD8(Geometry* self, Mesh* mesh);
void fn_800FB240(MeshState* self, const StreamNames* streams);
void fn_800FB380(MeshState* self, const Vector3* bounds);
void fn_800FB45C(int* self);
void fn_800FB5E4(MeshState* self);
void fn_800FB650(StreamRequest* self);
void fn_800FB6C4(void* owner, StreamToken token);
void fn_800FB78C(FileToken* self);
void fn_800FB7C8(int, int reference);
void fn_800FB7F0(MeshState* self, Geometry* geometry);

// 0x800EC998 fn_800EC998
void fn_800EC998(ScreenFlash* self, float seconds) {
    if (self->phase) {
        self->elapsed += seconds;
        switch (self->phase) {
        case 1:
            if (self->elapsed >= self->fadeIn) {
                self->phase = 2;
                self->level = self->strength;
            } else self->level = self->strength * (self->elapsed / self->fadeIn);
            break;
        case 2:
            if (self->elapsed >= self->fadeOutStart) self->phase = 3;
            break;
        case 3:
        default:
            if (self->elapsed >= self->total) {
                self->phase = 0;
                self->level = 0.0f;
                ((WidgetMethods*)self)->refresh();
            } else self->level = self->strength * ((self->fadeOut - (self->elapsed - self->fadeOutStart)) / self->fadeOut);
            break;
        }
        self->layer->brightness = 1.0f - self->level;
    }
}

// 0x800ECABC fn_800ECABC
void fn_800ECABC(ScreenFlash* self) {
    ActorCamera* camera = ((Actor*)self)->level->camera;
    if ((camera || !self->camera) && self->phase && (!self->camera || camera == self->camera)) {
        float level = self->level;
        if (self->field298 > 0.0f) {
            float range = self->field298 * self->field298;
            float distance = distanceBetween(camera->position, ((Actor*)self)->position);
            if (!(distance <= range)) return;
            level *= (range - distance) / range;
        }
        int left, top, right, bottom;
        if (camera) {
            camera->refreshMatrix();
            GetViewport__C4viewRiN31(camera->view, left, top, right, bottom);
        } else {
            int width, height;
            ENG_GetResolution__FRiRi(width, height);
            left = 0;
            right = width;
            top = 0;
            bottom = height;
        }
        float width = right - left;
        float height = bottom - top;
                ByteColor color(self->red * 255.0f, self->green * 255.0f, self->blue * 255.0f, level * 255.0f, 0);
        float depth = 0.0f;
        ((DrawMethods*)_g_pMaterialManager)->begin(((DrawManager*)_g_pMaterialManager)->state, depth, 0, 0);
        fn_80011F2C(0x05553533);
        fn_80013184(color, color, color, color, left, top, depth, width, height);
        fn_80011F2C(0x05335335);
    }
}

// 0x800ECDD8 CScreenFlash::CScreenFlash
ScreenFlash* fn_800ECDD8(ScreenFlash* self, float red, float green, float blue, float strength, float hold, float fadeIn, float fadeOut, float h, const void* camera) {
    __ct__6CActorFv_800BA1C4((Actor*)self);
    self->methods = lbl_802ADCE8;
    fn_800ECED4(self, red, green, blue, strength, hold, fadeIn, fadeOut, h);
    self->camera = camera;
    return self;
}

// 0x800ECEA4 fn_800ECEA4
void fn_800ECEA4(ScreenFlash* self, int flags) {
    self->methods = lbl_802ADCE8;
    __dt__6CActorFv((Actor*)self, flags);
}

// 0x800ECED4 CScreenFlash::Initialize
void fn_800ECED4(ScreenFlash* self, float red, float green, float blue, float strength, float hold, float fadeIn, float fadeOut, float h) {
    self->red = red;
    self->green = green;
    self->blue = blue;
    self->strength = strength;
    self->fadeIn = fadeIn;
    self->hold = hold;
    self->fadeOut = fadeOut;
    self->total = fadeIn + hold + fadeOut;
    self->fadeOutStart = fadeIn + hold;
    self->field298 = h;
    self->elapsed = 0.0f;
    if (fadeIn == 0.0f) {
        self->phase = 2;
        self->level = strength;
    } else {
        self->phase = 1;
        self->level = 0.0f;
    }
    fn_800D6450((Widget*)self, 118);
    self->camera = 0;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType((Actor*)self, 0x80000);
}

// 0x800ECF78 CScreenShake::Update
void fn_800ECF78(ScreenShake* self, float seconds) {
    if (self->duration >= 0.0f && self->elapsed >= self->duration) {
        ((WidgetMethods*)self)->refresh();
        return;
    }
    float scale = self->duration > 0.0f ? (self->duration - self->elapsed) / self->duration : 1.0f;
    switch (self->kind) {
    case 0: {
        float step = seconds / (1.0f / 60.0f) * self->field270;
        if (self->axes & 1) {
            self->currentX += self->speedX * step;
            if ((self->currentX > self->limitX && self->speedX > 0.0f) || (self->currentX < -self->limitX && self->speedX < 0.0f)) {
                self->speedX = -self->speedX;
                self->limitX = x_frand__Fff(0.0f, 0.5f);
            }
            self->shiftX = self->currentX;
        }
        if (self->axes & 2) {
            self->currentY += self->speedY * step;
            if ((self->currentY > self->limitY && self->speedY > 0.0f) || (self->currentY < -self->limitY && self->speedY < 0.0f)) {
                self->speedY = -self->speedY;
                self->limitY = x_frand__Fff(0.0f, 0.5f);
            }
            self->shiftY = self->currentY;
        }
        break;
    }
    case 1: {
        float angle = self->elapsed * self->field270;
        angle = (angle - (int)angle) * 3.14159265f * 4.0f;
        if (self->axes & 1) self->shiftX = x_sin__Ff(angle) / 4.0f;
        if (self->axes & 2) self->shiftY = x_cos__Ff(angle) / 4.0f;
        break;
    }
    }
    self->elapsed += seconds;
    if (self->duration >= 0.0f && self->elapsed >= self->duration) {
        self->shiftX = 0.0f;
        self->shiftY = 0.0f;
    }
    for (int i = 0; i < fn_80050A00(self->level); ++i) {
        ActorCamera* camera = Camera__6CLevelCFi(self->level, i);
        bool reached = true;
        if (self->range != 0.0f) {
            float range = self->range * self->range;
            float distance = distanceSquared(camera->position, self->position);
            if (distance <= range) {
                float value = self->nearScale;
                if (self->farScale != value) {
                    if (self->farScale < value) value = self->farScale + (value - self->farScale) * ((range - distance) / range);
                    else value = value + (self->farScale - value) * (distance / range);
                }
                scale *= value;
            } else reached = false;
        } else scale *= self->nearScale;
        if (reached) {
            self->shiftX *= scale;
            self->shiftY *= scale;
            fn_800DDAAC(camera, self->shiftX, self->shiftY);
        }
    }
}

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
    self->axes = b;
    self->shiftX = 0.0f;
    self->shiftY = 0.0f;
    self->field270 = f;
    self->speedX = 0.1f;
    self->speedY = 0.1f;
    self->duration = a;
    self->elapsed = 0.0f;
    self->field298 = 0.0f;
    self->field29C = 0.0f;
    self->nearScale = c;
    self->farScale = d;
    self->range = e;
    if (self->kind == 0) {
        self->limitX = x_frand__Fff(0.0f, 0.5f);
        self->limitY = x_frand__Fff(0.0f, 0.5f);
        self->currentX = 0.0f;
        self->currentY = 0.0f;
    }
    self->order = -128;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}

// 0x800ED4F4 CSpringManager::SetupSprings
void fn_800ED4F4(SpringManager* self) {
    self->field2AC = 0;
    fn_800EE790(&self->system, size__Q25x_std102list(self->list));
    RegisteredIt it;
    for (it = fn_80244F84(self->list); it != fn_80244F94(self->list); ++it) {
        RegisteredActor* registered = *it;
        float mass = registered->fieldC;
        if (mass == -1.0f) mass = self->field2A4;
        self->system.setMass(registered->point, mass);
        float damping = (*it)->field8;
        if (damping == -1.0f) damping = self->field2A0;
        self->system.setDamping((*it)->point, damping);
        self->system.setPosition((*it)->point, (*it)->actor->position);
    }
    self->system.connect();
    self->system.fieldC = self->field298;
    self->system.pull = self->level->gravity * self->field29C / 60.0f;
    self->system.field10 = self->field2B4;
}

// 0x800ED738 CSpringManager::ApplyForcesToActors
static inline float pitchOf(const Vector3& v) { float flat = x_sqrt__Ff(v.x * v.x + v.z * v.z); return -x_atan2__Fff(v.y, flat); }
void fn_800ED738(SpringManager* self) {
    RegisteredIt it;
    for (it = fn_80244F84(self->list); it != fn_80244F94(self->list); ++it) {
        Vector3 before, position, after, along;
        float pitch = 0.0f, yaw = 0.0f, flat;
        int neighbours = 0;
        unsigned point = (*it)->point;
        Actor* actor = (*it)->actor;
        position = self->system.position(point);
        actor->setDelta(position - actor->position);
        if (point) {
            before = self->system.position(point - 1);
            neighbours |= 1;
        }
        if (point + 1 < (unsigned)size__Q25x_std102list(self->list)) {
            after = self->system.position(point + 1);
            neighbours |= 2;
        }
        switch (neighbours) {
        case 1:
            along = position - before;
            pitch = pitchOf(along);
            yaw = -x_atan2__Fff(along.x, along.z);
            break;
        case 2:
            along = after - position;
            pitch = pitchOf(along);
            yaw = -x_atan2__Fff(along.x, along.z);
            break;
        case 3: {
            along = position - before;
            float pitchBefore = pitchOf(along);
            float yawBefore = x_atan2__Fff(along.x, along.z);
            along = after - position;
            float pitchAfter = pitchOf(along);
            float yawAfter = x_atan2__Fff(along.x, along.z);
            pitch = (pitchBefore + pitchAfter) / 2.0f;
            yaw = (-yawBefore - yawAfter) / 2.0f;
            break;
        }
        }
        Vector3 rotations(pitch, -yaw, 0.0f);
        SetRotations__6CActorFRC7radian3(actor, rotations);
        actor->setVelocity(Vector3(0.0f, 0.0f, 0.0f));
    }
}

// 0x800EDB64 CSpringManager::ApplyPassengerForcesToSprings
void fn_800EDB64(SpringManager* self) {
    RegisteredIt it;
    for (it = fn_80244F84(self->list); it != fn_80244F94(self->list); ++it) {
        Actor* actor = (*it)->actor;
        Vector3 force;
        force.clear();
        unsigned point = (*it)->point;
        if (actor->passengerCount()) {
            float mass = self->system.mass(point);
            if (mass != 0.0f) {
                force.set(0.0f, -self->field2B8, 0.0f);
                if (point > 1) self->system.setForce(point - 2, force * 0.3f);
                if (point) self->system.setForce(point - 1, force * 0.7f);
                self->system.setForce(point, force);
                if (point < (unsigned)size__Q25x_std102list(self->list) - 1) self->system.setForce(point + 1, force * 0.7f);
                if (point < (unsigned)size__Q25x_std102list(self->list) - 2) self->system.setForce(point + 2, force * 0.3f);
            }
        }
    }
}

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
void fn_800EDEDC(SpringManager* self, int flags) {
    self->methods = lbl_802AE318;
    RegisteredIt it;
    for (it = fn_80244F84(self->list); it != fn_80244F94(self->list); ++it) __builtin_delete(*it);
    fn_80244FF0(self->list, 2);
    fn_800EEA08(&self->system, 2);
    __dt__6CActorFv(self, flags);
}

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
void fn_800EE0E0(SpringManager* self, Actor* actor, int point, float x, float y) {
    if (self->field2AC) {
        RegisteredActor* added = new RegisteredActor(actor, point, x, y);
        if (empty__Q25x_std102list(self->list)) fn_80245098(self->list, &added);
        else {
            RegisteredIt it;
            for (it = fn_80244F84(self->list); it != fn_80244F94(self->list); ++it)
                if ((*it)->point > added->point) break;
            fn_80245128(self->list, it, &added);
        }
    }
}

// 0x800EE210 CSpringManager::Update
void fn_800ED4F4(SpringManager*);
void fn_800EDB64(SpringManager*);
void fn_800ED738(SpringManager*);
void fn_800EEA74(SpringSystem*);
void fn_800EEABC(SpringSystem*, float);
void fn_800EE210(SpringManager* self, float seconds) {
    if (self->field2AC) fn_800ED4F4(self);
    if (seconds > 0.033333335f) seconds = 0.033333335f;
    seconds *= self->field2B0;
    seconds *= 3.0f;
    for (int i = 0; i < self->field2BC; ++i) {
        fn_800EEA74(&self->system);
        fn_800EDB64(self);
        fn_800EEABC(&self->system, seconds / self->field2BC);
    }
    fn_800ED738(self);
}

// 0x800EE2F4 fn_800EE2F4
void fn_800EE2F4() {}

// 0x800EE2F8 CSpringSystem::ApplyForces
void fn_800EE2F8(SpringSystem* self, SpringPoint* points) {
    Vector3 force, velocity, along;
    int i;
    for (i = 0; i < self->count; ++i) {
        if (points[i].mass != 0.0f) points[i].force.add(self->pull, 1.0f / points[i].mass);
        points[i].force += points[i].velocity * -self->fieldC;
    }
    for (i = 0; i < self->springCount; ++i) {
#define SPRING ((Spring*)self->springs)[i]
        SpringPoint& first = points[SPRING.first];
        SpringPoint& second = points[SPRING.second];
        along = first.position - second.position;
        float distance = length(along);
        float strength = distance - SPRING.length;
        velocity = first.velocity - second.velocity;
        strength = -(strength * SPRING.strength + dot(velocity, along) * SPRING.damping / distance);
        force = along / distance;
        force = force * strength;
        force *= self->field10;
        first.force = first.force + force;
        second.force = second.force - force;
    }
}

// 0x800EE678 CSpringSystem::Integrate
void fn_800EE678(SpringSystem* self, float seconds, SpringPoint* from, SpringPoint* rate, SpringPoint* to) {
    for (int i = 0; i < self->count; ++i) {
        to[i].velocity = from[i].velocity + rate[i].force * (seconds * from[i].mass);
        to[i].mass = from[i].mass;
        to[i].position = from[i].position + rate[i].velocity * seconds;
    }
}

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
static inline void addSpring(SpringSystem* self, int first, int second, float strength, float damping, int type) {
    Spring* spring = ::new Spring[self->springCount + 1];
    if (self->springs) {
        x_memcpy_pointer(spring, self->springs, self->springCount * sizeof(Spring));
        if (self->springs) __builtin_vec_delete(self->springs);
    }
    self->springs = spring;
    spring += self->springCount++;
    spring->type = type;
    spring->strength = strength;
    spring->damping = damping;
    spring->first = first;
    spring->second = second;
    Vector3 away = self->current[first].position - self->current[second].position;
    spring->length = x_sqrt__Ff(away.x * away.x + away.y * away.y + away.z * away.z);
}
void fn_800EE864(SpringSystem* self) {
    self->current = self->first;
    self->next = self->second;
    for (int i = 0; i < self->count - 1; ++i) addSpring(self, i, i + 1, 8.4f, *(float*)&self->first[i].field28, 1);
}

// 0x800EE9B4 CSpringSystem::CSpringSystem
SpringSystem* fn_800EE9B4(SpringSystem* self) {
    self->first = 0;
    self->second = 0;
    self->springs = 0;
    self->count = 0;
    self->springCount = 0;
    self->fieldC = 0.4f;
    self->pull.x = 0.0f;
    self->pull.y = -0.02f;
    self->pull.z = 0.0f;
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
void* fn_800EF9AC(void*, unsigned, const char*);
Widget* fn_800EEB20(Widget* self, const char* text, float seconds, float scale, int color, float x, int horizontal, float y, int vertical) {
    fn_800EF9AC(self, 0x400000, text);
    self->methods = lbl_802AE630;
    if (seconds >= 0.0f) fn_800D3F98((Actor*)self, seconds);
    float across, down;
    switch (horizontal) {
    case 0:
    default: across = -0.5f; break;
    case 1: across = 0.0f; break;
    case 2: across = -1.0f; break;
    }
    switch (vertical) {
    case 0:
    default: down = -0.5f; break;
    case 1: down = 0.0f; break;
    case 2: down = -1.0f; break;
    }
    self->letterX = scale;
    self->letterY = scale;
    self->position.x = x;
    self->position.y = across;
    self->anchor.x = y;
    self->anchor.y = down;
    self->style = color;
    return self;
}

// 0x800EEC48 CTextMessage::~CTextMessage
void fn_800EEC48(Widget* self, int flags) {
    self->methods = lbl_802AE630;
    if (lbl_802A6328) {
        Widget* message = self;
        Widget** found = fn_80245260(lbl_802A6328->first, lbl_802A6328->last, &message);
        if (found != lbl_802A6328->last) fn_80245294(lbl_802A6328, found);
        if (lbl_802A6328->last <= lbl_802A6328->first) {
            if (lbl_802A6328) fn_802451C4(lbl_802A6328, 3);
            lbl_802A6328 = 0;
        }
    }
    fn_800F31B4(self, flags);
}

// 0x800EECF4 fn_800EECF4
void fn_800EECF4(Widget* self) { self->call()->refresh(); }

// 0x800EED28 fn_800EED28
void fn_800F054C(Widget* self, float seconds);
void fn_800EED28(Widget* self, float seconds) { fn_800F054C(self, seconds); }

// 0x800EED48 fn_800EED48
void fn_800F02DC(Widget* self);
void fn_800EED48(Widget* self) { fn_800F02DC(self); }

}
// 0x800EED68 CVideoActor::ParseProperty
bool CVideoActor::ParseProperty(Parser* parser) {
    VideoActor* self = (VideoActor*)this;
    bool parsed = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8026A0D4);
    if (!parsed) parsed = fn_800C9194(self, parser);
    else if (parser->is(lbl_8026A0B4)) {
        int priority = self->priority;
        if (priority < -128 || priority > 126) {
            if (priority < -128) self->priority = -128;
            else if (priority > 126) self->priority = 127;
            LogWarning__5CGameFPCce(_g_Game, lbl_8026A124, self->name, ClassName__6CActorCFv(self), priority, self->priority);
        }
        fn_800D6450((Widget*)self, (signed char)self->priority);
    } else if (parser->is(lbl_8026A0BC)) {
        if (self->fileName.length()) {
            char name[512];
            GetDataFileName__5CGameCFPCcPc(_g_Game, self->fileName.data, name);
            __as__Q25x_std6stringFPCc(&self->fileName, name);
        }
    }
    return parsed;
}
extern "C" {

// 0x800EEEC4 CVideoActor::Setup
struct PlayerMethods { char field0[300]; virtual void p1(); virtual void prepare(int on); };
void fn_800EEEC4(VideoActor* self) {
    Setup__6CActorFv(self);
    if (lbl_802A4B48 && _g_pMaterialManager && self->geometry && self->geometry->mesh) {
        ((PlayerMethods*)lbl_802A4B48)->prepare(1);
        int index = self->geometry->mesh->materialIndex(0);
        _g_pMaterialManager->mark(index, 0x1000);
    }
}

// 0x800EEF94 CVideoActor::Begin
void fn_800EF274(Actor*);
void fn_800EEF94(VideoActor* self, int stop) {
    if (fn_800EF2A0(self) && lbl_802A4B48) {
        if (!stop && (self->field270 == -1 || --self->field270 >= 0)) {
            fn_80084344(lbl_802A4B48, self->fileName.data, 1.0f);
            lbl_802A4B48->notify(self, fn_800EF274);
        } else {
            lbl_802A4B48->notify(0, 0);
            fn_800843C0(lbl_802A4B48);
            LayerActor* target = ((LayerActor**)self)[22];
            if (target) target->finish();
            if (self->field274) ((WidgetMethods*)self)->refresh();
        }
    }
}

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
    self->priority = 0;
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
void fn_800EF35C(WaterActor* self) {
    Setup__6CActorFv(self);
    if (fn_800D2ACC(self)) {
        Mesh* water = fn_801F7AA8();
        if (water) {
            if (self->size.z > self->size.x) ((WaterMesh*)water)->create(self, (int)(self->field27C * self->size.x / self->size.z + 0.5f), self->field27C);
            else ((WaterMesh*)water)->create(self, self->field27C, (int)(self->field27C * self->size.z / self->size.x + 0.5f));
            self->mesh = fn_800D2ACC(self);
            ((WaterMesh*)water)->setMaterial(self->mesh->materialIndex(0));
            fn_800FADD8((Geometry*)self->geometry, water);
        }
        SetCollides__6CActorFi(self, 0);
    } else SetCollides__6CActorFi(self, 0);
}

// 0x800EF4FC fn_800EF4FC
static inline void transform(const float* m, const Vector3* from, Vector3* to, int count) {
    float m00 = m[0], m10 = m[4], m20 = m[8], m30 = m[12];
    float m01 = m[1], m11 = m[5], m21 = m[9], m31 = m[13];
    float m02 = m[2], m12 = m[6], m22 = m[10], m32 = m[14];
    int i = 0;
    do {
        float x = from[i].x, y = from[i].y, z = from[i].z;
        to[i].set(m00 * x + m10 * y + m20 * z + m30, m01 * x + m11 * y + m21 * z + m31, m02 * x + m12 * y + m22 * z + m32);
    } while (++i < count);
}
int fn_800EF4FC(WaterActor* self, int, const Contact* contact) {
    Mesh* mesh = fn_800D2ACC(self);
    if (mesh && *(int*)mesh->field0 == 3) {
        Vector3 point;
        self->refreshMatrix();
        transform(self->world, &contact->point, &point, 1);
        ((WaterMesh*)mesh)->disturb(point, self->field274);
    }
    return 0;
}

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
void SuppressParticles__6CActorFi(void*, int);
void fn_800EF804(Widget* self) {
    self->field268 = 0;
    self->field270 = 0;
    self->finalized = 0;
    self->age = 0.0f;
    self->state = 0;
    self->alignX = 0;
    self->alignY = 0;
    self->letterX = 1.0f;
    self->letterY = 1.0f;
    self->focus = 0;
    self->style = 0;
    self->repeat = 0;
    self->callback = 0;
    self->size.x = 0.0f;
    self->size.y = 0.0f;
    self->shown.x = 1.0f;
    self->shown.y = 1.0f;
    self->position = Vector2(0.0f, 0.0f);
    self->anchor = Vector2(0.0f, 0.0f);
    self->field27C = 0;
    self->players = 0;
    self->shadowY = 0.0f;
    self->shadowX = 0.0f;
    self->margins[0] = 0.0f;
    self->margins[1] = 0.0f;
    self->margins[2] = 0.0f;
    self->margins[3] = 0.0f;
    self->y = 0.0f;
    self->x = 0.0f;
    self->height = 0.0f;
    self->width = 0.0f;
    self->alpha = 0.0f;
    self->scale.y = 0.0f;
    self->scale.x = 0.0f;
    self->font = 0;
    self->textColor = ByteColor(0, 0, 0, 255);
    self->shadeColor = ByteColor(0, 0, 0, 255);
    self->color.set(0, 0, 0, 0);
    self->shade.set(0, 0, 0, 0);
    self->shadow.set(0, 0, 0, 255);
    self->background.set(0, 0, 0, 0);
    self->drawOrder = 2;
    SuppressParticles__6CActorFi(self, 0);
}

}
// 0x800EF9AC CWidget::CWidget
WidgetObject::WidgetObject(unsigned state, const char* text) : ActorPart(0, 0, 0), methods(lbl_802AEFE8) {
    Widget* widget = self();
    fn_800EF804(widget);
    widget->state = state;
    __as__Q25x_std6stringFPCc(&widget->text, text);
    if (state & 2) {
        widget->size.x = 0.84f;
        widget->size.y = 0.8f;
        widget->position.x = 0.08f;
        widget->position.y = 0.0f;
        widget->anchor.x = 0.1f;
        widget->anchor.y = 0.0f;
    }
    if (state & 8) {
        widget->size.x = 0.9f;
        widget->position.x = 0.05f;
        widget->position.y = 0.0f;
    }
}
extern "C" {

}
// 0x800EFAD4 CWidget::CWidget
WidgetObject::WidgetObject(const char* a, const char* b, const char* c) : ActorPart(a, b, c), methods(lbl_802AEFE8) {
    fn_800EF804(self());
}
extern "C" {

// 0x800EFB64 CWidget::HandleUp
int fn_800EFB64(Widget* self) {
    int handled = 0;
    if (self->in(1) && self->in(0xA000)) {
        if (self->focus) handled = self->focus->call()->up();
        if (!handled && self->finalized) {
            int wrap = self->in(0x8000);
            Widget* next = fn_800F1EDC(self, self->focus, wrap);
            if (next) {
                handled = 1;
                fn_800F3618(self, next);
            }
        }
    } else if (self->focus) handled = self->focus->call()->up();
    return handled;
}

// 0x800EFC64 CWidget::HandleDown
int fn_800EFC64(Widget* self) {
    int handled = 0;
    if (self->in(1) && self->in(0xA000)) {
        if (self->focus) handled = self->focus->call()->down();
        if (!handled && self->finalized) {
            int wrap = self->in(0x8000);
            Widget* next = fn_800F1DD0(self, self->focus, wrap);
            if (next) {
                handled = 1;
                fn_800F3618(self, next);
            }
        }
    } else if (self->focus) handled = self->focus->call()->down();
    return handled;
}

// 0x800EFD64 CWidget::HandleLeft
int fn_800EFD64(Widget* self) {
    int handled = 0;
    if (self->in(0x14000)) {
        if (self->focus) handled = self->focus->call()->left();
        if (!handled && self->finalized) {
            int wrap = self->in(0x10000);
            Widget* next = fn_800F1EDC(self, self->focus, wrap);
            if (next) {
                handled = 1;
                fn_800F3618(self, next);
            }
        }
    } else if (self->focus) handled = self->focus->call()->left();
    return handled;
}

// 0x800EFE54 fn_800EFE54
int fn_800EFE54(Widget* self) {
    int handled = 0;
    if (self->in(0x14000)) {
        if (self->focus) handled = self->focus->call()->right();
        if (!handled && self->finalized) {
            int wrap = self->in(0x10000);
            Widget* next = fn_800F1DD0(self, self->focus, wrap);
            if (next) {
                handled = 1;
                fn_800F3618(self, next);
            }
        }
    } else if (self->focus) handled = self->focus->call()->right();
    return handled;
}

// 0x800EFF44 fn_800EFF44
static inline int test(unsigned value, unsigned mask) { if (!(value & mask)) return 0; return 1; }
int fn_800EFF44(Widget* self, unsigned pressed, unsigned held) {
    int handled = 0;
    if (pressed & 0x100) handled = self->call()->moveNext();
    else if (pressed & 0x1000) handled = self->call()->activate();
    else if (pressed & 0x200) handled = self->call()->movePrevious();
    else if (pressed & 0x400) handled = self->call()->accept();
    else {
        int up = test(pressed, 0x440001), down = test(pressed, 0x880004), left = test(pressed, 0x110038), right = test(pressed, 0x2200C2);
        if (up) handled = self->call()->up();
        if (down) handled = self->call()->down();
        if (left) handled = self->call()->left();
        if (right) handled = self->call()->right();
    }
    return handled;
}

// 0x800F00BC fn_800F00BC
void fn_800F00BC(Widget* self) {
    Widget* root = self->layer->root;
    if (self->isB(0x800000)) {
        self->size.copy(self->scaleX, self->scaleY);
        self->size.x /= 64.0f;
        self->size.y /= 48.0f;
        fn_800D2FEC(self, 1.0f, 1.0f, 1.0f);
    } else if (root && !self->isB(0x400000)) {
        self->size.copy(self->scaleX, self->scaleY);
        self->size.x /= root->scaleX;
        self->size.y /= root->scaleY;
        fn_800D2FEC(self, 1.0f, 1.0f, 1.0f);
    }
    fn_800BCCFC(self);
}

// 0x800F01C4 CWidget::RenderBackgroundFill
static inline float clamp(float value, float low, float high) { return value <= low ? low : value >= high ? high : value; }
void fn_800F01C4(Widget* self) {
    ByteColor color = self->background;
    color.a = (int)clamp((int)color.a * fn_800D6A94(self), 0.0f, 255.0f);
    if (color.a) {
        fn_80011F2C(color.a == 255 ? 0x05555533 : 0x05553533);
        fn_80013184(color, color, color, color, self->x, self->y, 0.0f, self->width, self->height);
    }
}

// 0x800F02DC CWidget::Render
void fn_800F02DC(Widget* self) {
    if (self->active) {
        if (!self->finalized) self->call()->finalize();
        if (self->background.a) fn_800F01C4(self);
        char* text = fn_800F07F0(self);
        fn_800F0EC0(self, text != 0);
        if (self->shadowX != 0.0f || self->shadowY != 0.0f) fn_800F08A0(self, text, self->shadow, self->shadowX, self->shadowY, lbl_8030A0B0);
        fn_800F08A0(self, text, self->textColor, 0.0f, 0.0f, self->shadeColor);
        if (self->children.count) fn_800C9084(self);
        if (!self->parent && self->focus && GAME->levels.isTop(self->layer)) {
            Widget* leaf = fn_800F35E0(self);
            if (leaf) {
                float x = leaf->x - leaf->scale.x * 10.0f;
                float y = leaf->y;
                fn_800B26CC(GAME->fontManager->find(leaf->font), ">", 0, 0, 0, 0, x, y, leaf->scale.x, leaf->scale.y);
            }
        }
        if (lbl_8030A908 && lbl_802A6338) {
            fn_80011F2C(0x05555553);
            fn_80013184(lbl_8030A0A8, lbl_8030A0A8, lbl_8030A0A8, lbl_8030A0A8, self->x, self->y, 0.0f, self->width, self->height);
        }
    }
}

// 0x800F054C fn_800F054C
void fn_800F054C(Widget* self, float seconds) {
    if (self->active) {
        self->shown.x = self->scaleX;
        self->shown.y = self->scaleY;
        self->age += seconds;
        if (self->usesInput1() && !self->parent) fn_800F0698(self, seconds, fn_800D5F8C(self));
        else if (self->usesInput2() && !self->parent) {
            for (int i = 0; i <= 7; ++i) fn_800F0698(self, seconds, Joystick(i));
        }
        Update__6CActorFf(self, seconds);
        if (!self->parent) self->call()->finalize();
    }
}

// 0x800F0698 fn_800F0698
void fn_800F37F0(Widget*);
void fn_800F0698(Widget* self, float seconds, Joystick joystick) {
    unsigned pressed = joystick.pressed();
    unsigned released = joystick.released();
    unsigned held = joystick.held();
    if (self->repeat) {
        if (self->repeat->count != held) {
            fn_800F37F0(self);
            self->repeat->count = held;
        } else if (self->repeat->time > 0.0f) {
            self->repeat->next -= seconds;
            if (self->repeat->next <= 0.0f) {
                self->repeat->time = larger(self->repeat->factor * self->repeat->time, self->repeat->least);
                self->repeat->next = self->repeat->time;
                pressed |= self->repeat->field0 & held;
            }
        } else self->repeat->time = 0.0f;
    }
    if (pressed) self->call()->buttonsPressed(pressed, held);
    if (released) self->call()->buttonsReleased(released, held);
}

// 0x800F07F0 CWidget::FinalText
char* fn_800F07F0(const Widget* self) {
    const char* text;
    if (self->text.length()) text = self->text.data;
    else {
        TextNumber id;
        id.id = self->textId;
        text = 0;
        if (id.id) {
            if (self->history) id.id = (id.id & 0xFFFF0000) | indexOf(indexOf(id.id) + fn_8004671C(GAME->histories, self->history));
            text = fn_80082BD8(GAME->texts, id.id);
        }
    }
    if (self->substitutions.filled()) text = fn_80083B70(&self->substitutions, text);
    return (char*)text;
}

// 0x800F08A0 CWidget::RenderText
static inline float textPositionX(float x, int align, const char* text, int count, float scale, float width, int font) {
    if (count < 0) count = x_strlen__FPCc(text);
    Font* face = GAME->fontManager->get(font);
    float position = x;
    if (face) {
        int extra = (int)(width - fn_800B2B70(face, text, count) * scale);
        switch (align) {
        case 0: break;
        case 1: position += extra / 2; break;
        case 2: break;
        case 3: position += extra; break;
        }
    }
    return position;
}
void fn_800F08A0(Widget* self, const char* text, ByteColor color, float shiftX, float shiftY, ByteColor shade) {
    Font* font = GAME->fontManager->find(self->font);
    if (text && *text && font) {
        float scaleX = self->scale.x * self->letterX;
        float scaleY = self->scale.y * self->letterY;
        float x = self->x + shiftX * scaleX;
        float y = self->y + shiftY * scaleY;
        bool alignsX = self->alignX != 0 && self->alignX != 2;
        bool alignsY = self->alignY != 0 && self->alignY != 2;
        float lineHeight = font->metrics->lineHeight;
        ByteColor face = color;
        ByteColor edge = shade;
        face.a = (int)(fn_800D6A94(self) * 255.99f);
        edge.a = (int)(fn_800D6A94(self) * 255.99f);
        if (alignsY) {
            int lines = 1;
            if (self->in(0x100000)) {
                const char* end = x_strchr__FPCcc(text, '\n');
                while (end) {
                    end = x_strchr__FPCcc(end + 1, '\n');
                    ++lines;
                }
            }
            int extra = (int)(self->height - lines * lineHeight * scaleY);
            switch (self->alignY) {
            case 0: break;
            case 1: y += extra / 2; break;
            case 2: break;
            case 3: y += extra; break;
            }
        }
        PrintParameters parameters;
        parameters.flags = 37;
        parameters.layer = self->layer;
        parameters.color = face;
        parameters.scaleX = scaleX;
        parameters.scaleY = scaleY;
        if (!unset(edge)) {
            parameters.flags |= 64;
            parameters.shade = edge;
        }
        if (self->in(0x100000)) {
            float step = font->metrics->lineHeight * scaleY;
            const char* line = text;
            const char* end = x_strchr__FPCcc(line, '\n');
            parameters.flags |= 2;
            while (end) {
                int count = end - line;
#define COUNT count
                
                float left = alignsX ? textPositionX(x, self->alignX, line, end - line, scaleX, self->width, self->font) : x;
                parameters.x = left;

                parameters.y = y;
                parameters.count = COUNT;
                fn_800B2334(font, line, &parameters);
                y += step;
                line = end + 1;
                end = x_strchr__FPCcc(line, '\n');
            }
            
                float left = alignsX ? textPositionX(x, self->alignX, line, -1, scaleX, self->width, self->font) : x;
                parameters.x = left;

            parameters.y = y;
            parameters.flags &= ~2;
            fn_800B2334(font, line, &parameters);
        } else {
            
                float left = alignsX ? textPositionX(x, self->alignX, text, -1, scaleX, self->width, self->font) : x;
                parameters.x = left;

            parameters.y = y;
            fn_800B2334(font, text, &parameters);
        }
    }
}

// 0x800F0EC0 CWidget::RenderSprite
void fn_800F0EC0(Widget* self, int hasText) {
    if (self->hasSprite()) {
        int screenWidth = ((CGame*)_g_Game)->ScreenWidth();
        int screenHeight = ((CGame*)_g_Game)->ScreenHeight();
        float x = self->x, y = self->y;
        int w = 1, h = 1;
        self->sprite->size(&w, &h);
        float width = w * self->scale.x, height = h * self->scale.y;
        switch (hasText ? 0 : self->alignX) {
        case 1: x += (self->width - width) * 0.5f; break;
        case 2: break;
        case 3: x += self->width - width; break;
        case 0: width = self->width; break;
        }
        switch (hasText ? 0 : self->alignY) {
        case 1: y += (self->height - height) * 0.5f; break;
        case 2: break;
        case 3: y += self->height - height; break;
        case 0: height = self->height; break;
        }
        self->sprite->move(x / screenWidth, y / screenHeight);
        self->sprite->resize(width / w, height / h);
        fn_80130224(self->sprite, self->alpha);
    }
}

// 0x800F11B8 CWidget::FinalizeX
void fn_800F11B8(Widget* self) {
    int screen = ((CGame*)_g_Game)->ScreenWidth();
    Widget* parent = self->parent;
    Widget* root = self->layer->root;
    if (self->in(0x800000)) {
        self->position.x = (self->left + 32.0f) * 0.015625f;
        self->anchor.x = (24.0f - self->top) / 48.0f;
        self->position.y = -0.5f;
        self->anchor.y = -0.5f;
    } else if (root && !self->in(0x400000)) {
        self->position.x = (root->Scale().x * 0.5f + (self->left - root->left)) / root->Scale().x;
        self->position.y = -0.5f;
        self->anchor.x = (root->Scale().y * 0.5f + (-self->top - root->top)) / root->Scale().y;
        self->anchor.y = -0.5f;
    }
    self->width = 0.0f;
    bool fixed = self->size.x != 0.0f;
    Widget* sizeBase = self->in(0x100) ? fn_800F3798(self, 0x1000) : parent;
    Widget* base = self->in(0x10) ? fn_800F3798(self, 0x1000) : parent;
    float x = base ? base->x : 0.0f;
    if (self->in(0x40)) {
        x = self->position.x;
        self->x = x;
    } else if (!base && self->in(0x10) && parent) {
        x = fn_800F1C08(parent, parent->font).x * parent->scale.x + parent->x;
    } else if (self->in(4)) {
        Widget* before = fn_800F3798(self, 0x1000);
        if (before) x = before->x + before->width;
    }
    float extent = parent && !base ? 0.0f : !base ? (float)screen : base->width;
    if (!self->in(0x40)) self->x = self->width * self->position.y + (extent * self->position.x + x);
    if (fixed) {
        float size = self->size.x * (!sizeBase ? (float)screen : sizeBase->width);
        self->width = size * self->shown.x;
    }
    else {
        float right = self->x + fn_800F1C08(self, self->font).x;
        for (Widget* child = self->first(); child; child = child->next) {
            if (child->active && !child->in(0x1000)) {
                child->call()->finalize();
                if (self->in(0x400)) right = *max__H1Zf_5x_stdRCX01T1_RCX01(right, self->x + child->width);
                else right = *max__H1Zf_5x_stdRCX01T1_RCX01(right, child->x + child->width);
            }
        }
        self->width = right - self->x;
        if (!self->in(0x200000)) self->width *= self->scale.x;
    }
    if (!self->in(0x40)) self->x = self->width * self->position.y + (extent * self->position.x + x);
}

// 0x800F1674 CWidget::FinalizeY
void fn_800F1674(Widget* self) {
    int screen = ((CGame*)_g_Game)->ScreenHeight();
    Widget* parent = self->parent;
    self->height = 0.0f;
    bool fixed = self->size.y != 0.0f;
    Widget* sizeBase = self->in(0x200) ? fn_800F3798(self, 0x1000) : parent;
    Widget* base = self->in(0x20) ? fn_800F3798(self, 0x1000) : parent;
    float y = base ? base->y : 0.0f;
    if (self->in(0x80)) {
        y = self->anchor.x;
        self->y = y;
    } else if (!base && self->in(0x20) && parent) {
        y = fn_800F1C08(parent, parent->font).y * parent->scale.y + parent->y;
    } else if (self->in(8)) {
        Widget* before = fn_800F3798(self, 0x1000);
        if (before) y = before->y + before->height;
    }
    float extent = parent && !base ? 0.0f : !base ? (float)screen : base->height;
    if (!self->in(0x80)) self->y = self->height * self->anchor.y + (extent * self->anchor.x + y);
    if (fixed) {
        float size = self->size.y * (!sizeBase ? (float)screen : sizeBase->height);
        self->height = size * self->shown.y;
    }
    else {
        float bottom = self->y + fn_800F1C08(self, self->font).y;
        for (Widget* child = self->first(); child; child = child->next) {
            if (child->active && !child->in(0x1000)) {
                child->call()->finalize();
                bottom = *max__H1Zf_5x_stdRCX01T1_RCX01(bottom, child->y + child->height);
            }
        }
        self->height = (bottom - self->y) * self->scale.y;
    }
    if (!self->in(0x80)) self->y = self->height * self->anchor.y + (extent * self->anchor.x + y);
}

// 0x800F19EC CWidget::FinalizeMiscellaneous
void fn_800F19EC(Widget* self) {
    Widget* parent = self->parent;
    self->scale = self->shown;
    self->font = self->style;
    self->alpha = fn_800D6A94(self);
    self->textColor = self->color;
    self->shadeColor = self->shade;
    if (!parent) {
        if (self->children.count > 0) {
            self->size.x = self->size.x == 0.0f && !self->in(0x400) ? 1.0f : self->size.x;
            self->size.y = self->size.y == 0.0f ? 1.0f : self->size.y;
        }
        if (unset(self->textColor)) self->textColor = lbl_8030A0AC;
        if (unset(self->shadeColor)) self->textColor = lbl_8030A0AC;
    } else {
        if (!self->font) self->font = parent->font;
        self->alpha *= parent->alpha;
        self->scale.x *= parent->scale.x;
        self->scale.y *= parent->scale.y;
        if (unset(self->textColor)) self->textColor = parent->textColor;
        if (unset(self->shadeColor)) self->shadeColor = parent->shadeColor;
    }
    if (!self->font) self->font = 1;
}

// 0x800F1C08 CWidget::ContentNaturalSize
Vector2 fn_800F1C08(const Widget* self, int font) {
    Vector2 size;
    size.x = 0.0f;
    size.y = 0.0f;
    const char* text = fn_800F07F0(self);
    if (font && text && *text) {
        if (self->in(0x100000)) {
            Font* face = GAME->fontManager->get(font);
            const char* line = text;
            float width = 0.0f;
            for (const char* end = x_strchr__FPCcc(line, 10); end; end = x_strchr__FPCcc(line, 10)) {
                width = larger(fn_800B2B70(face, line, end - line), width);
                size.y += face->metrics->lineHeight;
                line = end + 1;
            }
            size.x = larger(fn_800B2A1C(face, line), width);
            size.y += face->metrics->lineHeight;
        } else {
            Font* face = GAME->fontManager->get(font);
            size.x += fn_800B2A1C(face, text);
            size.y += face->metrics->lineHeight;
        }
    }
    size.x *= self->letterX;
    size.y *= self->letterY;
    return size;
}

// 0x800F1DD0 CWidget::FindFocusAfter
Widget* fn_800F1DD0(Widget* self, Widget* from, int wrap) {
    Widget* found = 0;
    Widget* widget = !from ? self->children.first() : from->next;
    for (; !found && widget; widget = widget->next)
        if (widget->focusable()) found = widget;
    if (found) return found;
    if (wrap && from)
        for (ListIterator it(self->children.first()); !found && it.node; it.next())
            if (it.node->focusable()) found = it.node;
    return found;
}

// 0x800F1EDC CWidget::FindFocusBefore
Widget* fn_800F1EDC(Widget* self, Widget* from, int wrap) {
    Widget* found = 0;
    Widget* widget = !from ? self->children.last() : from->previous;
    for (; !found && widget; widget = widget->previous)
        if (widget->focusable()) found = widget;
    if (!found && wrap && from) {
        ListIterator it(self->children.last());
        for (; it.node && !found; it.previous())
            if (it.node->focusable()) found = it.node;
    }
    return found;
}

// 0x800F1FF4 CWidget::FindFocusRight
static inline float gap(float low, float size, float from, float to) {
    float high = low + size;
    if (low > to) return low - to;
    if (high < from) return from - high;
    return 0.0f;
}
Widget* fn_800F1FF4(Widget* self, float tolerance, int wrap, int player) {
    Layer* layer = self->layer;
    if (!self->finalized) self->call()->finalize();
    float from = self->y, size = self->height, to = from + size, edge = self->x;
    Widget *wrapped = 0, *found = 0;
    float nearest = 1e30f;
    for (DeepIterator it(*layer->actors); it != DeepIterator((Widget*)0); it.next()) {
        Widget* widget = asWidget(it.get());
        if (widget && widget != self && widget->focusable() && widget->accepts(player)) {
            if (!widget->finalized) widget->call()->finalize();
            if (gap(widget->y, widget->height, from, to) <= tolerance * size) {
                if (widget->x < edge) {
                    if (wrap && widget->x < nearest) { wrapped = widget; nearest = widget->x; }
                } else if (widget->x < nearest) found = widget;
            }
        }
    }
    return found ? found : wrapped;
}

// 0x800F2268 CWidget::FindFocusLeft
Widget* fn_800F2268(Widget* self, float tolerance, int wrap, int player) {
    Layer* layer = self->layer;
    if (!self->finalized) self->call()->finalize();
    float from = self->y, size = self->height, to = from + size, edge = self->x;
    Widget* wrapped = 0; float farthest = -1e30f; Widget* found = 0; float nearest = -1e30f;
    for (DeepIterator it(*layer->actors); it != DeepIterator((Widget*)0); it.next()) {
        Widget* widget = asWidget(it.get());
        if (widget && widget != self && widget->focusable() && widget->accepts(player)) {
            if (!widget->finalized) widget->call()->finalize();
            if (gap(widget->y, widget->height, from, to) <= tolerance * size) {
                if (widget->x > edge) {
                    if (wrap && widget->x > farthest) { wrapped = widget; farthest = widget->x; }
                } else if (widget->x > nearest) { found = widget; nearest = widget->x; }
            }
        }
    }
    return found ? found : wrapped;
}

// 0x800F24EC CWidget::FindFocusAbove
Widget* fn_800F24EC(Widget* self, float tolerance, int wrap, int player) {
    Layer* layer = self->layer;
    if (!self->finalized) self->call()->finalize();
    float from = self->x, size = self->width, to = from + size, edge = self->y;
    Widget* wrapped = 0; float farthest = -1e30f; Widget* found = 0; float nearest = -1e30f;
    for (DeepIterator it(*layer->actors); it != DeepIterator((Widget*)0); it.next()) {
        Widget* widget = asWidget(it.get());
        if (widget && widget != self && widget->focusable() && widget->accepts(player)) {
            if (!widget->finalized) widget->call()->finalize();
            if (gap(widget->x, widget->width, from, to) <= tolerance * size) {
                if (widget->y > edge) {
                    if (wrap && widget->y > farthest) { wrapped = widget; farthest = widget->y; }
                } else if (widget->y > nearest) { found = widget; nearest = widget->y; }
            }
        }
    }
    return found ? found : wrapped;
}

// 0x800F2770 CWidget::FindFocusBelow
Widget* fn_800F2770(Widget* self, float tolerance, int wrap, int player) {
    Layer* layer = self->layer;
    if (!self->finalized) self->call()->finalize();
    float from = self->x, size = self->width, to = from + size, edge = self->y;
    Widget* wrapped = 0; float farthest = 1e30f; Widget* found = 0; float nearest = 1e30f;
    for (DeepIterator it(*layer->actors); it != DeepIterator((Widget*)0); it.next()) {
        Widget* widget = asWidget(it.get());
        if (widget && widget != self && widget->focusable() && widget->accepts(player)) {
            if (!widget->finalized) widget->call()->finalize();
            if (gap(widget->x, widget->width, from, to) <= tolerance * size) {
                if (widget->y < edge) {
                    if (wrap && widget->y < farthest) { wrapped = widget; farthest = widget->y; }
                } else if (widget->y < nearest) { found = widget; nearest = widget->y; }
            }
        }
    }
    return found ? found : wrapped;
}

}
// 0x800F29F4 CWidget::ParseProperty
bool CWidget::ParseProperty(Parser* parser) {
    Widget* self = (Widget*)this;
    bool parsed = false;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8026A4B8)) {
        parsed = true;
        if (parser->is(lbl_8026A44C)) fn_800825F8(&self->text);
        else if (parser->is(lbl_8026A478)) {
            if (self->field27C & 1) self->state |= 1;
            else self->state &= ~1;
            if (self->field27C & 2) self->state |= 0x800000;
            else self->state &= ~0x800000;
        }
    } else if (fn_800C9194((Actor*)self, parser)) parsed = true;
    else if (fn_800827C4(&self->textId, parser, lbl_8026A5A8, lbl_8026A5B0)) parsed = true;
    else if (fn_80083B38(parser)) {
        if (fn_80083AB0(parser)) {
            Substitution* substitution = fn_80083A3C(__nw__FUi(16));
            fn_80245528(&self->substitutions, &substitution);
            fn_80083A60(self->substitutions.last[-1], parser);
        } else if (self->substitutions.filled()) fn_80083A60(self->substitutions.last[-1], parser);
        parsed = true;
    } else if (parser->is(lbl_8026A5B8)) {
        self->style = fn_80124384(GAME->fontManager, parser->value());
    } else if (parser->is(lbl_8026A5C0)) {
        parser->read(self->color);
        self->color.a = 255;
        parsed = true;
    } else if (parser->is(lbl_8026A5C8)) {
        parser->read(self->shade);
        self->shade.a = 255;
        parsed = true;
    } else if (parser->is(lbl_8026A5D0)) {
        parser->read(self->shadow);
        self->shadow.a = 255;
        parsed = true;
    } else if (parser->is(lbl_8026A5D8)) {
        unsigned char alpha = self->background.a;
        parser->read(self->background);
        self->background.a = alpha;
        parsed = true;
    } else if (parser->is(lbl_8026A5E0)) {
        float alpha;
        parser->read(&alpha);
        self->background.a = (int)(alpha * 255.99f);
        parsed = true;
    } else if (fn_80045EFC(&self->history, parser, lbl_8026A5E8, lbl_8026A5F0)) parsed = true;
    return parsed;
}
extern "C" {

// 0x800F2E98 CWidget::LoadSprite
static inline void setSprite(Widget* self, DeletableSprite* sprite) {
    if (self->sprite) self->sprite->destroy(3);
    self->sprite = sprite;
}
struct Text : String {
    Text(const Text&);
    Text(const String& other);
    Text(const char* other);
    ~Text() { destroy(); }
    String& operator+=(char c);
};
static inline void localize(void* language, String& name) {
    if (language) {
        unsigned slash = find_last_of__Q25x_std6stringCFPCcUi(&name, "\\/", npos__Q25x_std6string);
        if (slash != npos__Q25x_std6string) {
            insert__Q25x_std6stringFUiPCc(&name, slash, fn_80126BEC(language)->name);
            insert__Q25x_std6stringFUiUic(&name, slash, 1, '\\');
        }
    }
}
void fn_800F2E98(Widget* self) {
    setSprite(self, 0);
    if (self->spriteName.length()) {
        setSprite(self, (DeletableSprite*)fn_8012FF64(__nw__FUi(80), 1));
        int loaded = 0;
        if ((self->field27C & 4) && GAME->language) {
            Text name(self->spriteName);
            localize(GAME->language, name);
            Text file(DataFileName__5CGameCFPCc(_g_Game, name.data));
            file += 'x';
            if (_STDIO_FileExists(file.data)) loaded = self->sprite->load(0, name.data);
        }
        if (loaded || self->sprite->load(0, self->spriteName.data)) {
            self->sprite->image = 0;
            self->sprite->field14 = 0;
            self->sprite->field40 = 0;
            if (self->margins[0] != self->margins[2]) fn_801302F4(self->sprite, self->margins[0], self->margins[1], self->margins[2], self->margins[3]);
        }
    }
}

// 0x800F30F4 static initialization
}
typedef unsigned char Byte;
ByteColor lbl_8030A0A8(Byte(255), Byte(255), Byte(0), Byte(255));
ByteColor lbl_8030A0AC(Byte(255), Byte(255), Byte(255), Byte(255));
ByteColor lbl_8030A0B0(Byte(0), Byte(0), Byte(0), Byte(255));
extern "C" {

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
void fn_800F3618(Widget* self, Widget* target) {
    if (self->focus != target) {
        if (!target) {
            if (self->focus) {
                self->focus->call()->losingFocus();
                self->focus = target;
            }
        } else {
            Widget* child = target;
            while (child && child->parent != self) child = child->parent;
            if (self->focus && self->focus != child) {
                self->focus->call()->losingFocus();
                self->focus = 0;
            }
            self->focus = child;
            child->call()->gotFocus();
            if (child != target) fn_800F3618(child, target);
        }
    }
}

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
    for (ListIterator it(self->previous); !found && it.node; it.previous())
        if (it.node->active && !it.node->in(skip)) found = it.node;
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
void fn_800F388C(Widget* self) {
    while (self->substitutions.any()) {
        destroy(self->substitutions.back());
        self->substitutions.pop();
    }
}

// 0x800F392C static constructor of the three colors above

}
// 0x800F3958 CAlphaManager::CAlphaManager
AlphaObject::AlphaObject() : count(0), matrixCount(0), blinking(0), highest(0) {
    order = (int*)__nwa__FUiPCci(16384);
    scratch = (int*)__nwa__FUiPCci(8192);
    depths = (int*)__nwa__FUiPCci(65536);
    depth = 0;
    level = 0;
    savedCount[level] = count;
    savedMatrixCount[level] = matrixCount;
}
extern "C" {

// 0x800F3A08 fn_800F3A08
void fn_800F3A08(AlphaState* self, SortEntry* entries, int count) {
    int counts[8];
    int i, next, shift = 0;
    for (i = 0; i < count; ++i) ((SortEntry**)self->scratch)[i] = entries++;
    int digit;
    for (int pass = 0; pass <= 7; ++pass) {
        for (digit = 0; digit < 8; ++digit) counts[digit] = 0;
        for (i = 0; i < count; ++i) {
            SortEntry* entry = ((SortEntry**)self->scratch)[i];
            digit = (entry->depth >> shift) & 7;
            ((SortEntry**)self->depths)[digit * 2048 + counts[digit]] = entry;
            ++counts[digit];
        }
        next = 0;
        for (digit = 7; digit >= 0; --digit)
            for (i = 0; i < counts[digit]; ++i) ((SortEntry**)self->scratch)[next++] = ((SortEntry**)self->depths)[digit * 2048 + i];
        shift += 3;
    }
}

// 0x800F3B58 CAlphaManager::Sort
static inline void multiply(MatrixData& out, const MatrixData& a, const MatrixData& b) {
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            out.rows[i][j] = b.rows[0][j] * a.rows[i][0] + b.rows[1][j] * a.rows[i][1] + b.rows[2][j] * a.rows[i][2] + b.rows[3][j] * a.rows[i][3];
}
static inline void multiplyRows(MatrixData& out, const MatrixData& a, const MatrixData& b) {
    for (int i = 0; i < 4; ++i) {
        out.rows[i][0] = b.rows[0][0] * a.rows[i][0] + b.rows[1][0] * a.rows[i][1] + b.rows[2][0] * a.rows[i][2] + b.rows[3][0] * a.rows[i][3];
        out.rows[i][1] = b.rows[0][1] * a.rows[i][0] + b.rows[1][1] * a.rows[i][1] + b.rows[2][1] * a.rows[i][2] + b.rows[3][1] * a.rows[i][3];
        out.rows[i][2] = b.rows[0][2] * a.rows[i][0] + b.rows[1][2] * a.rows[i][1] + b.rows[2][2] * a.rows[i][2] + b.rows[3][2] * a.rows[i][3];
        out.rows[i][3] = b.rows[0][3] * a.rows[i][0] + b.rows[1][3] * a.rows[i][1] + b.rows[2][3] * a.rows[i][2] + b.rows[3][3] * a.rows[i][3];
    }
}
void fn_800F3B58(AlphaManager* self, const MatrixData& view) {
    SMEM_StackPushMarker__Fv();
    MatrixData* matrices = (MatrixData*)SMEM_StackAlloc__Fi(self->matrixCount * sizeof(MatrixData));
    for (int i = self->savedMatrixCount[self->level]; i < self->matrixCount; ++i) multiplyRows(matrices[i], self->matrices[i], view);
    for (int i = self->savedCount[self->level]; i < self->count; ++i) {
        ((DepthEntry*)self->order)[i - self->savedCount[self->level]].index = i;
        const Vector3& center = ((AlphaSource*)self->entries[i].tri)->center;
        const MatrixData& matrix = matrices[self->entries[i].fields[0]];
        ((DepthEntry*)self->order)[i - self->savedCount[self->level]].depth = (int)((matrix.rows[0][2] * center.x + matrix.rows[1][2] * center.y + matrix.rows[2][2] * center.z + matrix.rows[3][2]) * 10000.0f + 1.0e7f);
    }
    SMEM_StackPopToMarker__Fv();
    fn_800F3A08((AlphaState*)self, (SortEntry*)self->order, self->count - self->savedCount[self->level]);
}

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
void fn_800F413C(Skeleton* self, int flags) {
    destroyArray<Bone>(lbl_802A7E48, self->bones, self->count);
    destroyPointers(lbl_802A7E48, self->handles, self->streams);
    if (flags & 1) __builtin_delete(self);
}

// 0x800F4260 Anim::CSkeleton::GetBindMatrix
void fn_800F4260(const Skeleton* self, int bone, Matrix16& result) {
    const Bone* at = (const Bone*)lbl_802A7E48->resolve(self->bones);
    at += bone;
    result = at->getInverseBind();
    result.invert();
}

// 0x800F452C Anim::CSkeleton::Load
int fn_800F452C(Skeleton* self, IffChunk& file) {
    float version;
    seekForm__3IffFPCci(file, g_kSkelId__4Anim, 0);
    seekChunk__3IffFPCci(file, lbl_8026AA60, 0);
    exitChunk__3IffFv(file);
    seekChunk__3IffFPCci(file, lbl_8026AA68, 0);
    readF32_pointer(file, &version, 1);
    exitChunk__3IffFv(file);
    seekChunk__3IffFPCci(file, lbl_8026AA70, 0);
    exitChunk__3IffFv(file);
    seekChunk__3IffFPCci(file, lbl_8026AA78, 0);
    readS32_pointer(file, &self->count, 1);
    exitChunk__3IffFv(file);
    self->bones = createArray<Bone>(lbl_802A7E48, self->count, lbl_8026A7A4, 1682);
    Bone* bones = (Bone*)lbl_802A7E48->resolve(self->bones);
    seekChunk__3IffFPCci(file, g_kBonesId__4Anim, 0);
    for (int i = 0; i < self->count; ++i) {
        Vector3 position;
        Quaternion rotation;
        fn_800B402C(file, &bones[i].name, 1);
        readF32_pointer(file, &position.x, 3);
        readF32_pointer(file, &bones[i].offset.x, 3);
        readF32_pointer(file, &rotation.x, 4);
        bones[i].inverseBind.setRotation(rotation);
        bones[i].inverseBind.translate(position);
        fn_800B3FC0(file, &bones[i].parent, 1);
        fn_800B3FC0(file, &bones[i].flags, 1);
        fn_800B3FC0(file, &bones[i].sibling, 1);
        fn_800B3FC0(file, &bones[i].child, 1);
    }
    exitChunk__3IffFv(file);
    exitForm__3IffPointer(file);
    return 1;
}

// 0x800F4938 Anim::CSkeleton::BuildDummySkeleton
void fn_800F4938(Skeleton* self, const Quaternion& rotation) {
    self->count = 1;
    self->bones = createArray<Bone>(lbl_802A7E48, self->count, lbl_8026A7A4, 1763);
    Bone* bones = (Bone*)lbl_802A7E48->resolve(self->bones);
    bones->offset.clear();
    bones->inverseBind.setRotation(rotation);
}

// 0x800F4B08 Anim::CSkeleton::EvaluateLocalRoot
void fn_800F4B08() {}

// 0x800F5454 Anim::CSkeleton::Evaluate
void fn_800F5454() {}

// 0x800F6FA8 fn_800F6FA8
void fn_800F6FA8() {}

// 0x800F78C8 Anim::CSkeletonStream::LoadHeaderInformation
int fn_800F78C8(SkeletonStream* self, IffChunk& file) {
    float version;
    int format;
    ++lbl_802A6340;
    seekForm__3IffFPCci(file, lbl_8026AA58, 0);
    seekChunk__3IffFPCci(file, lbl_8026AA60, 0);
    exitChunk__3IffFv(file);
    seekChunk__3IffFPCci(file, lbl_8026AA68, 0);
    readF32_pointer(file, &version, 1);
    exitChunk__3IffFv(file);
    seekChunk__3IffFPCci(file, lbl_8026AA78, 0);
    readS32_pointer(file, &self->bones, 1);
    readF32_pointer(file, &self->duration, 1);
    readS32_pointer(file, &self->frames, 1);
    readS32_pointer(file, &self->rate, 1);
    readS32_pointer(file, &format, 1);
    self->format = format;
    exitChunk__3IffFv(file);
    self->tracks = new unsigned char[self->bones];
    switch (self->format) {
    case 0:
        if (!fn_800F7EE4(self, file)) return 0;
        break;
    case 1:
        if (!fn_800F7AF0(self, file)) return 0;
        break;
    default:
        fn_801FC040(lbl_8026A814, file.name, self->format);
        return 0;
    }
    self->duration = (float)(self->frames - 1) / (float)self->rate;
    int i;
    for (i = 1; i < self->bones; ++i)
        if (self->tracks[i] & 4) break;
    if (i == self->bones) self->flags |= 1;
    return 1;
}

// 0x800F7AF0 Anim::CSkeletonStream::LoadPackedDOF
static inline void indexTranslations(SkeletonStream* self) {
    self->translationIndex.allocate(self->bones);
    short* index = self->translationIndex.get();
    self->translated = 0;
    for (int i = 0; i < self->bones; ++i) {
        if (self->tracks[i] & 4) index[i] = self->translated++;
        else index[i] = -1;
    }
}
int fn_800F7AF0(SkeletonStream* self, IffChunk& file) {
    SMEM_StackPushMarker__Fv();
    int bits = self->bones * 3;
    int size = (bits + 7) >> 3;
    void* buffer = SMEM_StackAlloc__Fi(size);
    seekChunk__3IffFPCci(file, lbl_8026AA9C, 0);
    readU8_pointer(file, buffer, size);
    BitInStream stream;
    fn_8012D97C(&stream, buffer, bits);
    for (int i = 0; i < self->bones; ++i) self->tracks[i] = stream.read3();
    exitChunk__3IffFv(file);
    SMEM_StackPopToMarker__Fv();
    int count;
    seekChunk__3IffFPCci(file, g_kBlockByteIndex__4Anim, 0);
    readS32_pointer(file, &count, 1);
    if ((unsigned)count > 8192) {
        x_printf__FPCce(lbl_8026A858, file.name);
        return 0;
    }
    self->blockOffsets.allocate(count + 4);
    readS32_pointer(file, self->blockOffsets.get(), count);
    exitChunk__3IffFv(file);
    indexTranslations(self);
    return 1;
}

// 0x800F7EE4 Anim::CSkeletonStream::LoadUnpackedDOF
int fn_800F7EE4(SkeletonStream* self, IffChunk& file) {
    seekChunk__3IffFPCci(file, lbl_8026AA9C, 0);
    readU8_pointer(file, self->tracks, self->bones);
    exitChunk__3IffFv(file);
    indexTranslations(self);
    return 1;
}

// 0x800F807C Anim::CSkeletonStream::LoadUncompressed
int fn_800F807C(SkeletonStream* self, IffChunk& file) {
    seekChunk__3IffFPCci(file, lbl_8026AA8C, 0);
    int row = self->frames * sizeof(ShortQuaternion);
    int size = self->bones * row;
    self->rotations = fn_80143708(alignUp(size), 0, lbl_8026A8D4, 0);
    ShortQuaternion* rotations = new ShortQuaternion[self->bones * self->frames + 2];
    ShortQuaternion* rotation = rotations;
    for (int i = 0; i < self->frames; ++i) {
        readS32__3IffFPii(file, rotation, self->bones * sizeof(ShortQuaternion));
        rotation += self->bones;
    }
    fn_801439DC(rotations, self->rotations, alignUp(size), 0);
    delete[] rotations;
    size = self->frames * self->translated * sizeof(Vector3);
    self->translations = fn_80143708(alignUp(size), 0, lbl_8026A8D4, 0);
    Vector3* translations = new Vector3[self->frames * self->translated + 2];
    Vector3* translation = translations;
    for (int i = 0; i < self->bones; ++i) {
        if (self->tracks[i] & 4) {
            readS32__3IffFPii(file, translation, self->frames * sizeof(Vector3));
            translation += self->frames;
        }
    }
    fn_801439DC(translations, self->translations, alignUp(size), 0);
    delete[] translations;
    exitChunk__3IffFv(file);
    return 1;
}

// 0x800F8288 Anim::CSkeletonStream::LoadDeltaCompressed
int fn_800F8288(SkeletonStream* self, IffChunk& file) {
    seekChunk__3IffFPCci(file, lbl_8026AA8C, 0);
    fn_800B3FC0(file, &self->blockFrames, 1);
    fn_800B3FC0(file, &self->compressed, 1);
    readF32_pointer(file, &self->rotationScale, 1);
    readF32_pointer(file, &self->translationScale, 1);
    if (self->rotationScale <= 0.0f) {
        x_printf__FPCce(lbl_8026A8D8, file.name);
        return 0;
    }
    if (self->translationScale <= 0.0f) {
        x_printf__FPCce(lbl_8026A904, file.name);
        return 0;
    }
    readS32_pointer(file, &self->blockSize, 1);
    if (self->blockSize < 0) {
        x_printf__FPCce(lbl_8026A934, file.name);
        return 0;
    }
    SMEM_StackPushMarker__Fv();
    self->blocks = fn_80143708(alignUp(self->blockSize), 0, lbl_8026A8D4, 0);
    void* buffer = SMEM_StackAlloc__Fi(alignUp(self->blockSize));
    readU8_pointer(file, buffer, self->blockSize);
    fn_801439DC(buffer, self->blocks, alignUp(self->blockSize), 0);
    SMEM_StackPopToMarker__Fv();
    exitChunk__3IffFv(file);
    return 1;
}

// 0x800F8400 Anim::CSkeletonStream::UncompressBlock
void fn_800F8400(const SkeletonStream* self, int block, Quaternion* rotations, Vector3* translations) {
    const int* offsets = self->blockOffsets.get();
    int start = offsets[block];
    int frames = (block + 1) * self->blockFrames - 1 < self->frames ? self->blockFrames : self->frames - block * self->blockFrames;
    int size = offsets[block + 1] - offsets[block];
    SMEM_StackPushMarker__Fv();
    int bits = size * 8;
    const char* source = (const char*)self->blocks + start;
    const char* aligned = source;
    int offset = 0;
    if (source != alignUp(source)) aligned = (const char*)alignDown(source - 1);
    offset = source - aligned;
    int bytes = alignUp(size + offset);
    char* buffer = (char*)SMEM_StackAlloc__Fi(bytes);
    fn_80143AA4(buffer, aligned, bytes);
    BitInStream stream;
    fn_8012D97C(&stream, buffer + offset, bits);
    fn_800F9750(stream, self->bones, self->translated, frames, self->rotationScale, self->translationScale, self->tracks, rotations, translations);
    SMEM_StackPopToMarker__Fv();
}

// 0x800F8548 Anim::CSkeletonStream::UpdateTime
int fn_800F8548(const SkeletonStream* self, StreamData& data, float seconds) {
    int event = 0;
    if (self->frames > 1) {
        seconds *= data.speed;
        seconds *= data.rate;
        switch (data.mode) {
        case 0:
            data.time += seconds;
            if (data.time >= self->duration) {
                while (data.time >= self->duration) data.time -= self->duration;
                event = 1;
            }
            break;
        case 1: {
            data.time += seconds;
            float last = self->duration - 1.0f / (float)self->rate;
            if (data.time >= last) {
                data.time = last;
                event = 3;
            }
            break;
        }
        case 2:
            data.time -= seconds;
            if (data.time < 0.0f) {
                while (data.time < 0.0f) data.time += self->duration;
                event = 2;
            }
            break;
        case 3:
            data.time -= seconds;
            if (data.time <= 0.0f) {
                data.time = 0.0f;
                event = 4;
            }
            break;
        }
        float frame = data.time * (float)self->rate;
        int first = (int)frame;
        data.first = first;
        data.second = first + 1;
        data.fraction = frame - (float)first;
    } else {
        data.first = data.second = 0;
        data.fraction = 0.0f;
    }
    return event;
}

// 0x800F873C Anim::CSkeletonStream::GetRotateKey
void fn_800F873C(const SkeletonStream* self, int bone, int frame, Quaternion& result) {
    if (self->compressed) {
        UncompressedFrame keys;
        int frames = self->blockFrames;
        int block = frame / frames;
        int index = frame - block * frames;
        fn_800FD594(lbl_802A6348, fn_800F9428(self), block, index, self->bones, self->translated, fn_800F9300, self, keys);
        result = keys.rotations[bone];
    } else {
        const char* from = (const char*)self->rotations + (frame * self->bones * 8 + bone);
        ShortQuaternion key;
        const char* aligned = alignedSource(from);
        int offset = from - aligned;
        char* buffer = new char[alignUp(sizeof(key) + offset)];
        fn_80143AA4(buffer, aligned, 32);
        x_memcpy_pointer(&key, buffer + offset, sizeof(key));
        delete[] buffer;
        float x = key.x * 0.00003051851f, y = key.y * 0.00003051851f, z = key.z * 0.00003051851f, w = key.w * 0.00003051851f;
        Quaternion value; value.x = x; value.y = y; value.z = z; value.w = w;
        result = value;
    }
}

// 0x800F8950 Anim::CSkeletonStream::GetRotateKeysPtr
Quaternion* fn_800F8950(const SkeletonStream* self, int frame) {
    if (self->compressed) {
        UncompressedFrame keys;
        int frames = self->blockFrames;
        int block = frame / frames;
        int index = frame - block * frames;
        fn_800FD594(lbl_802A6348, fn_800F9428(self), block, index, self->bones, self->translated, fn_800F9300, self, keys);
        return keys.rotations;
    }
    SMEM_StackPushMarker__Fv();
    ShortQuaternion* keys = new ShortQuaternion[self->bones + 4];
    int bones = self->bones;
    int size = bones * 8;
    const char* source = (const char*)self->rotations + bones * frame * 8;
    const char* aligned = (const char*)alignDown(source - 1);
    char* buffer = (char*)alignUp(SMEM_StackAlloc__Fi((bones + 8) * 8));
    int offset = source - aligned;
    fn_80143AA4(buffer, aligned, alignUp(size + offset));
    x_memcpy_pointer(keys, buffer + offset, self->bones * 8);
    SMEM_StackPopToMarker__Fv();
    Quaternion* result = (Quaternion*)SMEM_StackAlloc__Fi(self->bones * sizeof(Quaternion));
    Quaternion* to = result;
    const ShortQuaternion* key = keys;
    for (int i = 0; i < self->bones; ++i) {
        const ShortQuaternion& from = *key++;
        Quaternion value;
        Quaternion& out = *to++;
        value.x = from.x * 0.00003051851f; value.y = from.y * 0.00003051851f; value.z = from.z * 0.00003051851f; value.w = from.w * 0.00003051851f;
        out = value;
    }
    delete[] keys;
    return result;
}

// 0x800F8BA8 Anim::CSkeletonStream::GetTranslateKey
void fn_800F8BA8(const SkeletonStream* self, int bone, int frame, Vector3& result) {
    if (self->compressed) {
        UncompressedFrame keys;
        int frames = self->blockFrames;
        int block = frame / frames;
        int index = frame - block * frames;
        fn_800FD594(lbl_802A6348, fn_800F9428(self), block, index, self->bones, self->translated, fn_800F9300, self, keys);
        const Vector3& key = keys.translations[*self->translationIndex.at(bone)];
        result = Vector3(key.x, key.y, key.z);
    } else {
        int index = (*self->translationIndex.at(bone) * self->frames + frame) * 12;
        readCompressed(&result, (const char*)self->translations + index, sizeof(Vector3));
    }
}

// 0x800F8DA0 Anim::CSkeletonStream::EvaluateRoot
void fn_800F8DA0(const SkeletonStream* self, Quaternion& rotation, Vector3& position, const StreamData& data) {
    Quaternion a, b;
    fn_800F873C(self, 0, data.first, a);
    fn_800F873C(self, 0, data.second, b);
    blend(rotation, a, b, data.fraction);
    rotation.normalize();
    AlignedVector3 from, to;
    fn_800F8BA8(self, 0, data.first, from);
    fn_800F8BA8(self, 0, data.second, to);
    AlignedVector3 between = lerp(from, to, data.fraction);
    position = Vector3(between.x, between.y, between.z);
}

// 0x800F8F8C Anim::CSkeleton::TransformByBindMatrix
Vector3 fn_800F8F8C(const Skeleton* self, int bone, const Vector3& position) {
    Matrix16 matrix;
    fn_800F4260(self, bone, matrix);
    return matrix.transform(position);
}

// 0x800F9048 Anim::CSkeletonStream::CSkeletonStream
SkeletonStream* fn_800F9048(SkeletonStream* self) {
    self->flags = 0;
    self->bones = 0;
    self->field8 = -1;
    self->frames = 0;
    self->rotations = 0;
    self->blocks = 0;
    self->ownsData = 1;
    self->translations = 0;
    fn_802458B4(&self->translationIndex);
    self->translated = 0;
    fn_80245974(&self->blockOffsets);
    self->tracks = 0;
    self->rotationScale = 0.0f;
    self->translationScale = 0.0f;
    self->blockFrames = 0;
    self->compressed = 0;
    self->blockSize = 0;
    self->id = 0;
    self->duration = 0.0f;
    self->rate = 0;
    self->format = 0;
    self->id = fn_800FDF5C(lbl_802A6348);
    return self;
}

// 0x800F90F4 Anim::CSkeletonStream::~CSkeletonStream
void fn_800F90F4(SkeletonStream* self, int flags) {
    if (self->tracks) __builtin_vec_delete(self->tracks);
    self->tracks = 0;
    if (self->ownsData == 1) {
        if (self->rotations) GCNFreeSPUMemory__FP6VAGMEM(self->rotations);
        if (self->translations) GCNFreeSPUMemory__FP6VAGMEM(self->translations);
        if (self->blocks) GCNFreeSPUMemory__FP6VAGMEM(self->blocks);
    }
    fn_80245988(&self->blockOffsets, 2);
    fn_802458C8(&self->translationIndex, 2);
    if (flags & 1) __builtin_delete(self);
}

// 0x800F919C Anim::CSkeletonStream::SetData
int fn_800F919C(SkeletonStream* self, char* data) {
    char* at = data;
    self->ownsData = 0;
    switch (self->format) {
    case 0:
        self->rotations = data;
        at += self->frames * self->bones * 8;
        self->translations = at;
        at += self->frames * self->translated * 12;
        break;
    case 1:
        SMEM_StackPushMarker__Fv();
        at = (char*)SMEM_StackAlloc__Fi(32);
        fn_80143AA4(at, data, 32);
        self->blockFrames = *(short*)at;
        at += 2;
        self->compressed = *(short*)at;
        at += 2;
        self->rotationScale = *(float*)at;
        at += 4;
        self->translationScale = *(float*)at;
        at += 4;
        self->blockSize = *(int*)at;
        at = data + 16;
        SMEM_StackPopToMarker__Fv();
        self->blocks = at;
        at += self->blockSize;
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
void fn_800F9320(SkeletonStream* self, int block, MemoryPool& pool, CacheMissInfo& info);
void fn_800F9300(SkeletonStream* self, int block, MemoryPool& pool, CacheMissInfo& info) { fn_800F9320(self, block, pool, info); }

// 0x800F9320 Anim::CSkeletonStream::UncompressedCacheMiss
void fn_800F9320(SkeletonStream* self, int block, MemoryPool& pool, CacheMissInfo& info) {
    int size = fn_800F9464(self, block);
    void* handle = pool.allocate(size, lbl_8026A7A4, 3307);
    info.rotations.handle = handle;
    info.rotations.size = size;
    Quaternion* rotations = (Quaternion*)pool.resolve(handle);
    Vector3* translations = 0;
    if (self->translated > 0) {
        int bytes = fn_800F9430(self, block);
        void* handle = pool.allocate(bytes, lbl_8026A7A4, 3323);
        info.translations.handle = handle;
        info.translations.size = bytes;
        translations = (Vector3*)pool.resolve(handle);
    }
    fn_800F8400(self, block, rotations, translations);
}

// 0x800F9428 fn_800F9428
int fn_800F9428(const SkeletonStream* self) { return self->id; }

// 0x800F9430 Anim::CSkeletonStream::GetBlockTranslationBufferSize
int fn_800F9430(const SkeletonStream* self, int block) {
    int frames = self->blockFrames;
    if ((block + 1) * frames - 1 >= self->frames) frames = self->frames - block * frames;
    int size = frames * 12;
    return self->translated * size;
}

// 0x800F9464 Anim::CSkeletonStream::GetBlockRotationBufferSize
int fn_800F9464(const SkeletonStream* self, int block) {
    int frames = (block + 1) * self->blockFrames - 1 < self->frames ? self->blockFrames : self->frames - block * self->blockFrames;
    int row = frames * sizeof(Quaternion);
    int size = self->bones;
    size *= row;
    return size;
}

// 0x800F94A4 AnimationCompressor::DecompressS16
int fn_800F94A4(BitInStream& stream, int count, short* out) {
    short value = fn_80245BF4(&stream, 16);
    short delta = 0;
    if ((stream.peek4() >> stream.position & 15) == 0) {
        stream.skip(4);
        if (count > 0) do {
            short change = fn_80245BF4(&stream, 16);
            delta = delta + change;
            value += delta;
            *out++ = value;
        } while (--count);
    } else {
        if (count > 0) do {
            short bits = stream.read4();
            unsigned short sign = 1 << (bits - 1);
            unsigned short low = ~(0xFFFF << (bits - 1));
            int mask = ~(-1 << bits);
            for (;;) {
                short change = stream.read(bits, mask);
                if (change & sign) {
                    if (change == sign) break;
                    change = -(low & change);
                }
                delta += change;
                --count;
                value += delta;
                *out++ = value;
            }
        } while (count != 0);
    }
    return 1;
}

// 0x800F9750 AnimationCompressor::DecompressBlock
int fn_800F9750(BitInStream& stream, int bones, int translated, int frames, float rotationScale, float translationScale, const unsigned char* tracks, Quaternion* rotations, Vector3* translations) {
    short x[64], y[64], z[64];
    short flags[64];
    int track = 0;
    for (int i = 0; i < bones; ++i) {
        short* to = flags;
        for (int j = 0; j < frames; ++j) *to++ = stream.read3();
        fn_800F94A4(stream, frames, x);
        fn_800F94A4(stream, frames, y);
        fn_800F94A4(stream, frames, z);
        Quaternion* q = &rotations[i];
        int j;
        for (j = 0; j < frames; ++j) {
            short flag = flags[j];
            switch (flags[j] & 3)
            {
            case 0:
                q->y = rotationScale * x[j];
                q->z = rotationScale * y[j];
                q->w = rotationScale * z[j];
                {
                    
                    float square = 1.0f - q->w * q->w - q->y * q->y - q->z * q->z;
                    if (flag & 4) q->x = -x_sqrt__Ff(square);
                    else q->x = x_sqrt__Ff(square);
                }
                break;
            case 1:
                q->x = rotationScale * x[j];
                q->z = rotationScale * y[j];
                q->w = rotationScale * z[j];
                {
                    
                    float square = 1.0f - q->w * q->w - q->x * q->x - q->z * q->z;
                    if (flag & 4) q->y = -x_sqrt__Ff(square);
                    else q->y = x_sqrt__Ff(square);
                }
                break;
            case 2:
                q->x = rotationScale * x[j];
                q->y = rotationScale * y[j];
                q->w = rotationScale * z[j];
                {
                    
                    float square = 1.0f - q->x * q->x - q->y * q->y - q->w * q->w;
                    if (flag & 4) q->z = -x_sqrt__Ff(square);
                    else q->z = x_sqrt__Ff(square);
                }
                break;
            case 3:
                q->x = rotationScale * x[j];
                q->y = rotationScale * y[j];
                q->z = rotationScale * z[j];
                {
                    
                    float square = 1.0f - q->x * q->x - q->y * q->y - q->z * q->z;
                    if (flag & 4) q->w = -x_sqrt__Ff(square);
                    else q->w = x_sqrt__Ff(square);
                }
                break;
            }
            q += bones;
        }
        if (*tracks & 4) {
            fn_800F94A4(stream, frames, x);
            fn_800F94A4(stream, frames, y);
            fn_800F94A4(stream, frames, z);
            const short *nextX = x, *nextY = y, *nextZ = z;
            Vector3* v = &translations[track];
            for (j = 0; j < frames; ++j) {
                v->x = *nextX * translationScale;
                v->y = *nextY * translationScale;
                v->z = *nextZ * translationScale;
                ++nextZ; ++nextY; ++nextX;
                v += translated;
            }
            ++track;
        }
        ++tracks;
    }
}

// 0x800F9D24 CAnimTimer::GetFrame
float fn_800F9D24(const AnimTimer* self, float seconds) {
    int flags = self->looping ? self->loopStart : self->frame;
    float time = seconds - self->field3C;
    if (self->field14 > 0.0f && time > self->field14) {
        if (self->next) {
            AnimTimer* next = fn_8013031C(self->next);
            if (next) {
                float frame = fn_800F9D24(next, time - self->field14);
                return frame;
            }
        }
        return 1.0f;
    }
    if (self->field30) return self->field34;
    if (flags & 8) return (float)x_rand__Fv() / 32767.0f;
    if (flags & 2) {
        if (flags & 4) time = x_fmod__Fff(time, 2.0f * self->duration);
        else time = x_fmod__Fff(time, self->duration);
    } else if (time > self->duration) {
        if (flags & 1) return 0.0f;
        return 1.0f;
    }
    float value = 0.0f;
    if (self->duration > lbl_8026AB04) {
        if ((flags & 4) && time > self->duration) value = (2.0f * self->duration - time) / self->duration;
        else value = time / self->duration;
        if (flags & 256) {
            if ((flags & 320) == 320) value = (x_sin__Ff(value * 3.1415927f + 1.5707964f) + 1.0f) * 0.5f;
            else if ((flags & 272) == 272) value *= value;
            else if ((flags & 288) == 288) value = x_sqrt__Ff(value);
            else return 0.0f;
        }
        if (flags & 1) value = 1.0f - value;
        value = larger(0.0f, value);
    }
    return value;
}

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
float fn_800FA2F0(const AnimTimer* self, float time) { return fn_800F9D24(self, time - self->time); }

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
        self->mesh = fn_801F7B18(self->file.get());
        if (self->actor) self->actor->geometryLoaded(self);
        const StreamNames* names = (const StreamNames*)self->streamFiles;
        if (names && names->size()) {
            self->mesh->loadAnimations(names);
            fn_800FB7F0((MeshState*)self->mesh, self);
        } else finish(self);
    } else finish(self);
}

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
void fn_800FAD28(Geometry* self, const AnimationData& data) {
    if (self->mesh) self->mesh->setAnimation(data);
    else self->animation = new AnimationData(data);
    if (self->multiplierMode) self->multiplier = 1.0f;
}

// 0x800FADD8 CGeometry::ReplaceMesh
void fn_800FADD8(Geometry* self, Mesh* mesh) { self->mesh = mesh; }

}
// 0x800FADE0 CMesh::CAnimations::Load
inline int MorphVector::size() const { return last - first; }
inline const MorphToken& MorphVector::back() const { return last[-1]; }
static inline int fileExists(const char* name) { return _STDIO_FileExists(name); }
static inline bool same(const StreamToken& a, const StreamToken& b) { return a.reference == b.reference && a.file == b.file; }
int fn_800FADE0(MeshAnimations* self, const StreamNames* names, MeshState* mesh) {
    if (names && names->size()) {
        self->count = names->size();
        fn_802291C0(&self->streams, self->count);
        fn_80245A34(&self->morphIndex, self->count);
        int i;
        for (i = 0; i < self->count; ++i) {}
        fn_802291C0(&self->streams, self->count);
        for (i = 0; i < self->count; ++i) {
            char path[264];
            const char* file = DataFileName__5CGameCFPCc(_g_Game, (*names)[i].skeleton);
            fn_8022A714(&self->streams, fn_802290EC(_gAnimResourceManager, file));
            bool found = false;
            for (unsigned j = 0; j < (unsigned)(self->streams.size() - 1); ++j) {
                if (same(self->streams[j], self->streams[self->streams.size() - 1])) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                AnimationRequest* request = new AnimationRequest(mesh, self->streams.last[-1]);
                fn_80245EBC(_gAnimResourceManager, self->streams.last[-1], fn_800FB650, request);
            }
            if ((*names)[i].hasMorph()) {
                const char* morph = DataFileName__5CGameCFPCc(_g_Game, (*names)[i].morphName());
                GetDataFileName__5CGameCFPCcPc(_g_Game, morph, path);
                if (fn_802461C4(lbl_802A6288, path) || fileExists(path)) {
                    fn_8022A79C(&self->morphs, fn_80229600(lbl_802A6288, path));
                    fn_80245CBC(&self->morphIndex, self->morphs.size() - 1);
                    MorphRequest* request = new MorphRequest(mesh, i);
                    fn_80245FC0(lbl_802A6288, self->morphs.back(), fn_800FB78C, request);
                } else {
                    LogWarning__5CGameFPCce(_g_Game, lbl_8026AC94, path, i);
                    fn_80245CBC(&self->morphIndex, -1);
                }
            } else fn_80245CBC(&self->morphIndex, -1);
        }
    }
    return 1;
}
extern "C" {

}
// 0x800FB14C CMesh::CMesh
MeshObject::MeshObject(const MeshResource* resource) {
    fn_800FB5E4((MeshState*)this);
    ((MeshState*)this)->field0 = resource->skeleton;
    unsigned count = resource->timers.size();
    list.reserve(count);
    for (unsigned i = 0; i < count; ++i) {
        AnimTimer* timer = resource->timers[i];
        if (timer) list.pushBack(fn_800F9FE8((AnimTimer*)__nw__19CGameClassAllocatorUi(64), timer));
        else list.pushBack((AnimTimer*)timer);
    }
}
extern "C" {

// 0x800FB240 fn_800FB240
static inline void clearAnimations(MeshState* self) {
    delete self->animations;
    self->animations = 0;
}
void fn_800FB240(MeshState* self, const StreamNames* streams) {
    clearAnimations(self);
    self->animations = new MeshAnimations;
    fn_800FADE0(self->animations, streams, self);
    if (self->animations && !self->animations->loaded()) self->ready = 0;
}

// 0x800FB380 CMesh::SetBounds
void fn_800FB380(MeshState* self, const Vector3* bounds) {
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
MeshObject::MeshObject() { fn_800FB5E4((MeshState*)this); }
extern "C" {

}
// 0x800FB4DC CMesh::~CMesh
MeshObject::~MeshObject() {
    clearAnimations((MeshState*)this);
    while (list.end() > list.begin()) {
        DestroyedTimer* timer = (DestroyedTimer*)list.back();
        if (timer) timer->destroy(3);
        list.popBack();
    }
    fn_800FB5E4((MeshState*)this);
}
extern "C" {

// 0x800FB5E4 CMesh::Initialize
void fn_800FB5E4(MeshState* self) {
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
