// Text message, 0x800EEB20 - 0x800EED68.
// INFERRED: the file name, from the class.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80269F90[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80269FBC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80269FD8[] = "Filename not saved in release builds.";
extern const char lbl_8026A000[] = "Blocking on an async load for CRC=%x.\n";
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
struct Layer;
struct Widget;
struct WidgetChildren { Widget *firstChild, *lastChild; int count; Widget* first() const { return count ? firstChild : 0; } Widget* last() const { return count ? lastChild : 0; } };
struct ByteColor { unsigned char r, g, b, a; ByteColor() {} ByteColor(int x, int y, int z, int w) { a = w; r = x; g = y; b = z; } ByteColor(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { a = w; b = z; g = y; r = x; } void set(int x, int y, int z, int w) { a = w; r = x; g = y; b = z; } void setRgba(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { r = x; g = y; b = z; a = w; } void fromFloats(float x, float y, float z, float w) { r = (int)(x * 255.0f); g = (int)(y * 255.0f); b = (int)(z * 255.0f); a = (int)(w * 255.0f); } ByteColor(unsigned char x, unsigned char y, unsigned char z, unsigned char w, void*) { r = x; g = y; b = z; a = w; } };
struct Vector2 { float x, y; Vector2() {} inline Vector2(float a, float b); void copy(float a, float b) { x = a; y = b; } float& X() { return x; } float& Y() { return y; } };
extern "C" {
int JoystickIsActive__6CActorCFv(void*);
int JoysticksAreActive__6CActorCFv(void*);
}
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
    int usesInput1() { int uses = 0; if (inputMode && JoystickIsActive__6CActorCFv(this)) uses = 1; return uses; }
    int usesInput2() { int uses = 0; if (inputMode && JoysticksAreActive__6CActorCFv(this)) uses = 1; return uses; }
    int accepts(int player) const { int r = 0; if (!player || !players || ((players >> (player - 1)) & 1)) r = 1; return r; }
    const Point3& Scale() const { return size3; }
    Widget* after() const { return next; }
    int hasSprite() const { int has = 1; if (!sprite) has = 0; return has; }
    Widget* before() const { return previous; }
    WidgetMethods* call() { return (WidgetMethods*)this; }
};
extern "C" {
void SetTimer__6CActorFf(Actor*, float);
extern const char __vt__12CScreenFlash[], __vt__17CCommonSelectMenu[];
}
struct TextMessageList { int allocator; Widget **first, **last, **capacity; };
extern "C" {
Widget** fn_80245260(Widget**, Widget**, Widget* const*);
void erase__Q25x_std48vector_P7CWidget_Q25x_std20allocator_P7CWidget__FPP7CWidget(void*, Widget**);
void __dt__Q25x_std48vector_P7CWidget_Q25x_std20allocator_P7CWidget__Fv(void*, int);
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
TextMessageList *lbl_802A6328 __attribute__((aligned(8))) = 0;
void __dt__7CWidgetFv(Widget* self, int flags);

// 0x800EEB20 CTextMessage::CTextMessage
void* __ct__7CWidgetFUiPCc(void*, unsigned, const char*);
Widget* __ct__12CTextMessageFPCcffiffii(Widget* self, const char* text, float seconds, float scale, int color, float x, int horizontal, float y, int vertical) {
    __ct__7CWidgetFUiPCc(self, 0x400000, text);
    self->methods = __vt__17CCommonSelectMenu;
    if (seconds >= 0.0f) SetTimer__6CActorFf((Actor*)self, seconds);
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

// Constants that no function here reads: they belong to functions that the original linker removed.
extern const float lbl_8026A034[] = {0.0f, -0.5f, -1.0f};

// 0x800EEC48 CTextMessage::~CTextMessage
void __dt__17CCommonSelectMenuFv(Widget* self, int flags) {
    self->methods = __vt__17CCommonSelectMenu;
    if (lbl_802A6328) {
        Widget* message = self;
        Widget** found = fn_80245260(lbl_802A6328->first, lbl_802A6328->last, &message);
        if (found != lbl_802A6328->last) erase__Q25x_std48vector_P7CWidget_Q25x_std20allocator_P7CWidget__FPP7CWidget(lbl_802A6328, found);
        if (lbl_802A6328->last <= lbl_802A6328->first) {
            if (lbl_802A6328) __dt__Q25x_std48vector_P7CWidget_Q25x_std20allocator_P7CWidget__Fv(lbl_802A6328, 3);
            lbl_802A6328 = 0;
        }
    }
    __dt__7CWidgetFv(self, flags);
}

// 0x800EECF4 HandleTimer__17CCommonSelectMenuFv
// Name INFERRED (not recovered): describes what the code does.
void HandleTimer__17CCommonSelectMenuFv(Widget* self) { self->call()->refresh(); }

// 0x800EED28 Update__17CCommonSelectMenuFf
void Update__7CWidgetFf(Widget* self, float seconds);
void Update__17CCommonSelectMenuFf(Widget* self, float seconds) { Update__7CWidgetFf(self, seconds); }

// 0x800EED48 Render__17CCommonSelectMenuFv
void Render__7CWidgetFv(Widget* self);
void Render__17CCommonSelectMenuFv(Widget* self) { Render__7CWidgetFv(self); }
}
