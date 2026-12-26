// Video actor, 0x800EED68 - 0x800EF35C.
// INFERRED: the file name, from the class.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026A040[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026A06C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026A088[] = "Filename not saved in release builds.";
}
struct Matrix4;
struct AnimationData { int id, first, last; float speed; int mode; float blend; int flags; };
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
struct Parser;
class CVideoActor { public: void Initialize(); int ParseProperty(Parser*); void Render(); };
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} void set(float a, float b, float c) { x = a; y = b; z = c; } void clear() { x = y = z = 0.0f; } void add(const Vector3& v, float s) { set(x + v.x * s, y + v.y * s, z + v.z * s); } void add(const Vector3& v) { set(x + v.x, y + v.y, z + v.z); } };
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
struct VideoActor : Actor {
    int field264, priority;
    String fileName;
    int field270, field274;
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
Actor* __ct__6CActorFPCcPCcPCc_800BA2D4(Actor*, const char*, const char*, const char*);
void __dt__6CActorFv(Actor*, int);
void Setup__6CActorFv(Actor*);
int ParseProperty__6CActorFR15CTextFileParser(Actor*, Parser*);
void Render__6CActorFv(Actor*);
int GetProperty__15CTextFileParserFPvPC9CProperty(Parser*, void*, const void*);
void* __nw__FUi(unsigned);
void __as__Q25x_std6stringFPCc(String*, const char*);
int x_strncmp__FPCcT0i(const char*, const char*, int);
int Play__22CStreamingVideoManagerFPCcf(VideoPlayer*, const char*, float);
void LogWarning__5CGameFPCce(void*, const char*, ...);
extern void* _g_Game;
extern MaterialManager* _g_pMaterialManager;
extern VideoPlayer* g_pStreamingVideoManager;
extern const char __vt__12CScreenShake[], __vt__14CSpringManager[], __vt__11CVideoActor[], __vt__11CWaterActor[];
}
struct Widget;
struct ByteColor { unsigned char r, g, b, a; ByteColor() {} ByteColor(int x, int y, int z, int w) { a = w; r = x; g = y; b = z; } ByteColor(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { a = w; b = z; g = y; r = x; } void set(int x, int y, int z, int w) { a = w; r = x; g = y; b = z; } void setRgba(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { r = x; g = y; b = z; a = w; } void fromFloats(float x, float y, float z, float w) { r = (int)(x * 255.0f); g = (int)(y * 255.0f); b = (int)(z * 255.0f); a = (int)(w * 255.0f); } ByteColor(unsigned char x, unsigned char y, unsigned char z, unsigned char w, void*) { r = x; g = y; b = z; a = w; } };
struct LayerActor { char field0[860]; virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void finish(); };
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
extern "C" {
void SetRenderOrder__6CActorFSc(Widget*, int);
void Stop__22CStreamingVideoManagerFv(VideoPlayer*);
extern const char __vt__12CScreenFlash[], __vt__17CCommonSelectMenu[];
}
struct Parser {
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual const char* value(); virtual int is(const char* name);
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void read(float* value); virtual void read(unsigned* value);
    void read(ByteColor& color);
};
extern "C" {
const char* ClassName__6CActorCFv(const void*);
void GetDataFileName__5CGameCFPCcPc(void*, const char*, char*);
Actor* __ct__11CVideoActorFPCcPCcPCc(VideoActor* self, const char* name, const char* a, const char* b);
bool IsMyMoviePlaying__11CVideoActorCFv(const VideoActor* self);
}

extern const char lbl_8026A0B0[] = "";
struct CProperty { const char* name; int type; int offset; const float* scale; };
extern const CProperty m_memberProperties__11CVideoActor[] = {
    {"v_ord", 4, 0x268, 0},
    {"v_mov", 15, 0x26C, 0},
    {"v_rpt", 4, 0x270, 0},
    {"v_del", 8, 0x274, 0},
    {0, 0, 0, 0},
};

// 0x800EED68 CVideoActor::ParseProperty
int CVideoActor::ParseProperty(Parser* parser) {
    VideoActor* self = (VideoActor*)this;
    int parsed = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, m_memberProperties__11CVideoActor);
    if (!parsed) parsed = ParseProperty__6CActorFR15CTextFileParser(self, parser);
    else if (parser->is("v_ord")) {
        int priority = self->priority;
        if (priority < -128 || priority > 126) {
            if (priority < -128) self->priority = -128;
            else if (priority <= 126) self->priority = 127;
            LogWarning__5CGameFPCce(_g_Game, "DATA ERROR: actor: '%s'\r\n'%s'\r\n  render order changed from %d to %d\n", self->name, ClassName__6CActorCFv(self), priority, self->priority);
        }
        SetRenderOrder__6CActorFSc((Widget*)self, (signed char)self->priority);
    } else if (parser->is("v_mov")) {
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
void Setup__11CVideoActorFv(VideoActor* self) {
    Setup__6CActorFv(self);
    if (g_pStreamingVideoManager && _g_pMaterialManager && self->geometry && self->geometry->mesh) {
        ((PlayerMethods*)g_pStreamingVideoManager)->prepare(1);
        int index = self->geometry->mesh->materialIndex(0);
        _g_pMaterialManager->mark(index, 0x1000);
    }
}

extern const char lbl_8026A16C[] = "Could not play video: %s";

// 0x800EEF94 CVideoActor::Begin
void HandleEndOfVideoStream__11CVideoActorFPv(Actor*);
void HandleEndOfVideoStream__11CVideoActorFi(VideoActor* self, int stop) {
    if (IsMyMoviePlaying__11CVideoActorCFv(self) && g_pStreamingVideoManager) {
        if (!stop && (self->field270 == -1 || --self->field270 >= 0)) {
            Play__22CStreamingVideoManagerFPCcf(g_pStreamingVideoManager, self->fileName.data, 1.0f);
            g_pStreamingVideoManager->notify(self, HandleEndOfVideoStream__11CVideoActorFPv);
        } else {
            g_pStreamingVideoManager->notify(0, 0);
            Stop__22CStreamingVideoManagerFv(g_pStreamingVideoManager);
            LayerActor* target = ((LayerActor**)self)[22];
            if (target) target->finish();
            if (self->field274) ((WidgetMethods*)self)->refresh();
        }
    }
}

// 0x800EF094 CVideoActor::Make
Actor* Make__11CVideoActorFPCcPCcPCc(const char* name, const char* a, const char* b) {
    return __ct__11CVideoActorFPCcPCcPCc((VideoActor*)__nw__FUi(632), name, a, b);
}

// String of the inline functions that wait for a resource.
extern const char lbl_8026A18C[] = "Blocking on an async load for CRC=%x.\n";

// 0x800EF0DC CVideoActor::CVideoActor
Actor* __ct__11CVideoActorFPCcPCcPCc(VideoActor* self, const char* name, const char* a, const char* b) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, a, b);
    self->methods = __vt__11CVideoActor;
    self->fileName.data = m_EmptyData__Q25x_std6string;
    ((CVideoActor*)self)->Initialize();
    return self;
}

// 0x800EF12C CVideoActor::~CVideoActor
void HandleEndOfVideoStream__11CVideoActorFi(VideoActor* self, int flag);
void __dt__11CVideoActorFv(VideoActor* self, int flags) {
    self->methods = __vt__11CVideoActor;
    HandleEndOfVideoStream__11CVideoActorFi(self, 1);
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
    self->field270 = 0;
    self->field274 = 0;
}
extern "C" {

// 0x800EF1E4 CVideoActor::HandleEndOfVideoStream
void Begin__11CVideoActorFv(VideoActor* self) {
    if (self->fileName.length()) {
        if (g_pStreamingVideoManager && Play__22CStreamingVideoManagerFPCcf(g_pStreamingVideoManager, self->fileName.data, 1.0f)) {
            g_pStreamingVideoManager->finished = HandleEndOfVideoStream__11CVideoActorFPv;
            g_pStreamingVideoManager->owner = self;
        } else LogWarning__5CGameFPCce(_g_Game, lbl_8026A16C, self->fileName.data);
    }
}

// 0x800EF274 HandleEndOfVideoStream__11CVideoActorFPv
void HandleEndOfVideoStream__11CVideoActorFPv(Actor* self) {
    if (self) HandleEndOfVideoStream__11CVideoActorFi((VideoActor*)self, 0);
}

// 0x800EF2A0 IsMyMoviePlaying__11CVideoActorCFv
bool IsMyMoviePlaying__11CVideoActorCFv(const VideoActor* self) {
    bool playing = false;
    VideoPlayer* player = g_pStreamingVideoManager;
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
    if (g_pStreamingVideoManager && g_pStreamingVideoManager->state == 1 && (self->fileName.length() || g_pStreamingVideoManager->field10)) Render__6CActorFv(self);
}
