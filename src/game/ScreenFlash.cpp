// Screen flash, 0x800EC998 - 0x800ECF78.
// INFERRED: the file name, from the class.
extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80269BB8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80269BE4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80269C00[] = "Filename not saved in release builds.";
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
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} void set(float a, float b, float c) { x = a; y = b; z = c; } void clear() { x = y = z = 0.0f; } void add(const Vector3& v, float s) { set(x + v.x * s, y + v.y * s, z + v.z * s); } void add(const Vector3& v) { set(x + v.x, y + v.y, z + v.z); } };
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
struct Material { char field0[20]; unsigned flags; };
struct MaterialManager { char field0[5136]; Material* materials[1]; Material* get(int i) const { return materials[i]; } void mark(int i, unsigned flag) { if (i >= 0) { Material* material = materials[i]; if (material) material->flags |= flag; } } };
extern "C" {
Actor* __ct__6CActorFv_800BA1C4(Actor*);
void __dt__6CActorFv(Actor*, int);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(Actor*, int);
extern MaterialManager* _g_pMaterialManager;
}
struct Widget;
struct WidgetChildren { Widget *firstChild, *lastChild; int count; Widget* first() const { return count ? firstChild : 0; } Widget* last() const { return count ? lastChild : 0; } };
struct ByteColor { unsigned char r, g, b, a; ByteColor() {} ByteColor(int x, int y, int z, int w) { a = w; r = x; g = y; b = z; } ByteColor(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { a = w; b = z; g = y; r = x; } void set(int x, int y, int z, int w) { a = w; r = x; g = y; b = z; } void setRgba(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { r = x; g = y; b = z; a = w; } void fromFloats(float x, float y, float z, float w) { r = (int)(x * 255.0f); g = (int)(y * 255.0f); b = (int)(z * 255.0f); a = (int)(w * 255.0f); } ByteColor(unsigned char x, unsigned char y, unsigned char z, unsigned char w, void*) { r = x; g = y; b = z; a = w; } };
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
struct MatrixData { float rows[4][4]; };
extern "C" {
void SetRenderOrder__6CActorFSc(Widget*, int);
}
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
extern "C" {
void Initialize__12CScreenFlashFffffffff(ScreenFlash*, float, float, float, float, float, float, float, float);
extern const char __vt__12CScreenFlash[], __vt__17CCommonSelectMenu[];
const MatrixData* Refresh__6CActorCFv(void*);
void DRAW_SetMode__FUi(int);
void DRAW_Rectangle__Ffffff5color5color5color5color(ByteColor, ByteColor, ByteColor, ByteColor, float, float, float, float, float);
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
extern "C" {
void GetViewport__C4viewRiN31(const void*, int&, int&, int&, int&);
void ENG_GetResolution__FRiRi(int&, int&);
}
inline void Actor::refreshMatrix() {
    if (matrixDirty) {
        ((ActorMethodsAt608*)this)->refresh(parent ? Refresh__6CActorCFv(parent) : 0);
        matrixDirty = 0;
    }
}
inline float distanceBetween(const Vector3& a, const Vector3& b) { Vector3 away(a.x - b.x, a.y - b.y, a.z - b.z); return away.x * away.x + away.y * away.y + away.z * away.z; }
extern "C" {

// 0x800EC998 Update__12CScreenFlashFf
void Update__12CScreenFlashFf(ScreenFlash* self, float seconds) {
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

// 0x800ECABC Render__12CScreenFlashFv
void Render__12CScreenFlashFv(ScreenFlash* self) {
    ActorCamera* camera = ((Actor*)self)->level->camera;
    if ((camera || !self->camera) && self->phase && (!self->camera || camera == self->camera)) {
        float level = self->level;
        if (self->field298 > 0.0f) {
            float range = self->field298 * self->field298;
            const Vector3& from = camera->position;
            const Vector3& to = ((Actor*)self)->position;
            float distance = distanceBetween(to, from);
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
        DRAW_SetMode__FUi(0x05553533);
        DRAW_Rectangle__Ffffff5color5color5color5color(color, color, color, color, left, top, depth, width, height);
        DRAW_SetMode__FUi(0x05335335);
    }
}

// String of the inline functions that wait for a resource.
extern const char lbl_80269C44[] = "Blocking on an async load for CRC=%x.\n";
// Constants that no function here reads: they belong to functions that the original linker removed.
extern const float lbl_80269C6C[] = {1.0f, 0.2f, 0.075f, 0.0f};

// 0x800ECDD8 CScreenFlash::CScreenFlash
ScreenFlash* __ct__12CScreenFlashFffffffffPC7CCamera(ScreenFlash* self, float red, float green, float blue, float strength, float hold, float fadeIn, float fadeOut, float h, const void* camera) {
    __ct__6CActorFv_800BA1C4((Actor*)self);
    self->methods = __vt__12CScreenFlash;
    Initialize__12CScreenFlashFffffffff(self, red, green, blue, strength, hold, fadeIn, fadeOut, h);
    self->camera = camera;
    return self;
}

// 0x800ECEA4 __dt__12CScreenFlashFv
void __dt__12CScreenFlashFv(ScreenFlash* self, int flags) {
    self->methods = __vt__12CScreenFlash;
    __dt__6CActorFv((Actor*)self, flags);
}

// 0x800ECED4 CScreenFlash::Initialize
void Initialize__12CScreenFlashFffffffff(ScreenFlash* self, float red, float green, float blue, float strength, float hold, float fadeIn, float fadeOut, float h) {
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
    SetRenderOrder__6CActorFSc((Widget*)self, 118);
    self->camera = 0;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType((Actor*)self, 0x80000);
}
}

// No code of the game reads these
extern "C" {
extern const float lbl_80269C80 = 0.0f;
extern const float lbl_80269C84 = 0.0f;
}
