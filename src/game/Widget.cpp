// Skeletal animation streams, animation timers, widgets and geometry, 0x800EC998 - 0x800FB89C.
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
struct Substitution;
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_8026A308[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026A334[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026A350[] = "Filename not saved in release builds.";
extern const char lbl_8026A378[] = "";
class CWidget { public: void AddTextSubstitution(Substitution*); void End(); bool ParseProperty(Parser*); };
extern "C" {
void __builtin_delete(void*);
const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
}
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} void set(float a, float b, float c) { x = a; y = b; z = c; } void clear() { x = y = z = 0.0f; } void add(const Vector3& v, float s) { set(x + v.x * s, y + v.y * s, z + v.z * s); } void add(const Vector3& v) { set(x + v.x, y + v.y, z + v.z); } };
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
extern "C" {
Actor* __ct__6CActorFv_800BA1C4(Actor*);
Actor* __ct__6CActorFPCcPCcPCc_800BA2D4(Actor*, const char*, const char*, const char*);
void __dt__6CActorFv(Actor*, int);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(Actor*, int);
void Setup__6CActorFv(Actor*);
int ParseProperty__6CActorFR15CTextFileParser(Actor*, Parser*);
int GetProperty__15CTextFileParserFPvPC9CProperty(Parser*, void*, const void*);
void* __nw__FUi(unsigned);
void __as__Q25x_std6stringFPCc(String*, const char*);
extern void* _g_Game;
}
struct Layer;
struct Widget;
struct WidgetChildren { Widget *firstChild, *lastChild; int count; Widget* first() const { return count ? firstChild : 0; } Widget* last() const { return count ? lastChild : 0; } 
    // The second loop of FindFocusAfter and FindFocusBefore needs this form (INFERRED: a second accessor or an iterator constructor).
    Widget* head() const { if (!count) return 0; return firstChild; } Widget* tail() const { if (!count) return 0; return lastChild; } };
struct ByteColor { unsigned char r, g, b, a; ByteColor() {} ByteColor(int x, int y, int z, int w) { a = w; r = x; g = y; b = z; } ByteColor(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { a = w; b = z; g = y; r = x; } void set(int x, int y, int z, int w) { a = w; r = x; g = y; b = z; } void setRgba(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { r = x; g = y; b = z; a = w; } void fromFloats(float x, float y, float z, float w) { r = (int)(x * 255.0f); g = (int)(y * 255.0f); b = (int)(z * 255.0f); a = (int)(w * 255.0f); } ByteColor(unsigned char x, unsigned char y, unsigned char z, unsigned char w, void*) { r = x; g = y; b = z; a = w; } };
struct Vector2 { float x, y; Vector2() {} Vector2(float a, float b) { Set(a, b); } void Set(float a, float b); void copy(float a, float b) { x = a; y = b; } float& X() { return x; } float& Y() { return y; } };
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
    Substitution*& back() { return last[-1]; }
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
void __dt__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__Fv(void*, int);
int push_back__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__FRCP17CTextSubstitution(void*, Substitution* const*);
void pop_back__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__Fv(SubstitutionList*);
void SetRenderOrder__6CActorFSc(Widget*, int);
void End__6CActorFv(Widget*);
void ChangeFocus__7CWidgetFP7CWidget(Widget*, Widget*);
Widget* FindFocusAfter__7CWidgetFP7CWidgeti(Widget*, Widget*, int);
extern const char __vt__7CWidget[], __vt__13CAlphaManager[], lbl_8026A6D8[];
extern const char m_dynamic_cast_info__6CActor[];
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
int lbl_802A6338 __attribute__((aligned(8))) = 0;
const void* m_dynamic_cast_info__7CWidget = m_dynamic_cast_info__6CActor;  // the type information: the base class
}
// A color counts as unset while its red, green and blue are zero.
inline int unset(ByteColor color) { return color.r == 0 && color.g == 0 && color.b == 0; }
inline void SubstitutionList::pop() { pop_back__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__Fv(this); }
struct Layer { char field0[172]; WidgetChildren* actors; char fieldB0[256]; float brightness; char field1B4[8]; Widget* root; };
struct JoystickState { char field0[24]; unsigned held; char field1C[4]; unsigned pressed, released; char field28[44]; };
struct Joystick { int field0, index; Joystick() {} Joystick(int i) : index(i) {}
    unsigned held() const; unsigned pressed() const; unsigned released() const; };
extern "C" {
void* __ct__7CTextIdFv(void*);
void* __ct__12CHistoryItemFv(void*);
void* __ct__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__FRCQ25x_std31allocator_P17CTextSubstitution_(void*, const Allocator&);
void SetScale__6CActorFfff(void*, float, float, float);
void Begin__6CActorFv(void*);
void Update__6CActorFf(void*, float);
const Joystick& Joystick__6CActorFv(void*);
void UpdateInput__7CWidgetFf9CJoystick(Widget*, float, Joystick);
Widget* FindFocusBefore__7CWidgetFP7CWidgeti(Widget*, Widget*, int);
extern JoystickState m_joystick__13CInputManager[];
}
inline unsigned Joystick::held() const { return m_joystick__13CInputManager[index].held; }
inline unsigned Joystick::pressed() const { return m_joystick__13CInputManager[index].pressed; }
inline unsigned Joystick::released() const { return m_joystick__13CInputManager[index].released; }
static inline float larger(float a, float b) { return b >= a ? b : a; }
struct ActorPart { char field0[608];
    ActorPart() { __ct__6CActorFv_800BA1C4((Actor*)this); }
    ActorPart(const char* a, const char* b, const char* c) { __ct__6CActorFPCcPCcPCc_800BA2D4((Actor*)this, a, b, c); } };
struct OwnedString { const char* data; OwnedString() : data(m_EmptyData__Q25x_std6string) {} };
struct TextId { int fields[2]; TextId() { __ct__7CTextIdFv(this); } };
struct HistoryItem { int fields[2]; HistoryItem() { __ct__12CHistoryItemFv(this); } };
struct OwnedList { int fields[4]; OwnedList() { __ct__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__FRCQ25x_std31allocator_P17CTextSubstitution_(this, Allocator()); } };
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
struct FontMetrics { char field0[524]; float lineHeight; };
struct Font { char field0[16]; FontMetrics* metrics; };
struct FontManager { int field0; Font** fonts; Font*& get(int i) const { return fonts[i]; } inline Font* find(int i); };
struct LevelStack { int field0; Layer **first, **last; Layer* top() const { return last > first ? last[-1] : 0; }
    int isTop(const Layer* layer) const {
        return layer == top();
    } };
struct Game { char field0[8]; LevelStack levels; char field14[144]; FontManager* fontManager; char fieldA8[8]; void* histories; char fieldB4[16]; void* texts; char fieldC8[16]; void* language; };
struct TypeInfo { const TypeInfo* parent; };
struct DeepIterator { Widget* node; DeepIterator(Widget* widget) : node(widget) {} DeepIterator(const WidgetChildren& list) : node(list.first()) {}
    bool operator!=(const DeepIterator& other) const { return node != other.node; }
    bool more() const { return node != 0; } Widget* get() const { return node; }
    DeepIterator& operator++();
    void next(); };
struct ListIterator { Widget* node; ListIterator(Widget* widget) : node(widget) {} void next() { node = node->next; } void previous() { node = node->previous; } bool more() const { return node != 0; } Widget* get() const { return node; } };
extern "C" struct Font* fn_802454E8(FontManager*);
inline Font* FontManager::find(int i) { if (!i) return fn_802454E8(this); return get(i); }
#define GAME (*(Game**)&_g_Game)
class CGame { public: int ScreenWidth(); int ScreenHeight(); };
extern "C" {
char* x_strchr__FPCcc(const char*, int);
float Width__5CFontCFPCci(Font*, const char*, int);
float Width__5CFontCFPCc(Font*, const char*);
float Alpha__6CActorCFv(void*);
char* FinalText__7CWidgetCFv(const Widget*);
Vector2 ContentNaturalSize__7CWidgetCFi(const Widget*, int);
Widget* PreviousActiveSibling__7CWidgetFUi(const Widget*, unsigned);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const TypeInfo*, const TypeInfo*);
void __pp__Q210CActorTree18CConstDeepIteratorFv(DeepIterator*);
int Value__10CHistoriesFUi(void*, int);
char* Text__10CTextGroupCFUs(void*, unsigned);
char* Apply__17CTextSubstitutionFRCQ25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__PCc(const void*, const char*);
extern ByteColor lbl_8030A0A8, lbl_8030A0AC, lbl_8030A0B0;
}
inline void DeepIterator::next() { __pp__Q210CActorTree18CConstDeepIteratorFv(this); }
static inline int isWidget(Widget* actor) {
    int result = 0;
    const TypeInfo* own = (const TypeInfo*)actor->call()->type();
    const TypeInfo* type = (const TypeInfo*)&m_dynamic_cast_info__7CWidget;
    if (type == own || (own && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(type, own->parent))) result = 1;
    return result;
}
static inline Widget* asWidget(Widget* actor) { if (actor && isWidget(actor)) return actor; return 0; }
extern "C" {
void DRAW_SetMode__FUi(int);
void DRAW_Rectangle__Ffffff5color5color5color5color(ByteColor, ByteColor, ByteColor, ByteColor, float, float, float, float, float);
void RenderSprite__7CWidgetFi(Widget*, int);
void RenderText__7CWidgetFPCc5colorff5color(Widget*, const char*, ByteColor, float, float, ByteColor);
void RenderChildren__6CActorFv(Widget*);
void PrintString__5CFontCFffPCcffiiii(Font*, float, float, const char*, float, float, int, int, int, int);
void DrawTexture__13CScreenSpriteFf(DeletableSprite*, float);
void SetUV__13CScreenSpriteFffff(DeletableSprite*, float, float, float, float);
void* __ct__13CScreenSpriteFi(void*, int);
unsigned find_last_of__Q25x_std6stringCFPCcUi(const String*, const char*, unsigned);
void insert__Q25x_std6stringFUiPCc(String*, unsigned, const char*);
void insert__Q25x_std6stringFUiUic(String*, unsigned, unsigned, char);
extern unsigned npos__Q25x_std6string;
struct Language { char field0[8]; const char* name; };
const Language* Info__9LanguagesFQ29Languages12LanguageType(void*);
const char* DataFileName__5CGameCFPCc(void*, const char*);
extern int (*_STDIO_FileExists)(const char*);
extern int Show__13DebugSettings;
}
struct PrintParameters {
    int flags; float x, y; int count; ByteColor color; float scaleX, scaleY; int field1C[5]; const void* layer; ByteColor shade; int field38[2];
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
extern "C" {
void PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(Font*, const char*, const PrintParameters*);
void TranslateEscapeSequences__7CTextIdFRQ25x_std6string(String*);
int ParseProperty__7CTextIdFR15CTextFileParserPCcPCc(void*, Parser*, const char*, const char*);
int IsProperty__17CTextSubstitutionFRC15CTextFileParser(Parser*);
int IsStartedBy__17CTextSubstitutionFRC15CTextFileParser(Parser*);
Substitution* __ct__17CTextSubstitutionFv(void*);
void ParseProperty__17CTextSubstitutionFR15CTextFileParser(Substitution*, Parser*);
int Add__6CFontsFPCc(FontManager*, const char*);
int ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(void*, Parser*, const char*, const char*);
int x_strlen__FPCc(const char*);
}
// A color in one word, red in the low byte.
struct PackedColor : ByteColor {
    PackedColor(unsigned v) { unsigned char w = v >> 24, z = v >> 16, y = v >> 8, x = v; a = w; b = z; g = y; r = x; }
};
inline void Parser::read(ByteColor& color) {
    unsigned packed;
    read(&packed);
    color = PackedColor(packed);
}
extern "C" {
void fn_800F3494(Widget* self);
Widget* FinalFocus__7CWidgetFv(const Widget* self);
void ClearSubstitutions__7CWidgetFv(Widget* self);

// 0x800EF804 CWidget::Initialize
void SuppressParticles__6CActorFi(void*, int);
void Initialize__7CWidgetFv(Widget* self) {
    self->field268 = 0;
    self->finalized = 0;
    self->field270 = 0;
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
WidgetObject::WidgetObject(unsigned state, const char* text) : ActorPart(0, 0, 0), methods(__vt__7CWidget) {
    Widget* widget = self();
    Initialize__7CWidgetFv(widget);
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

// 0x800EFAD4 CWidget::CWidget
WidgetObject::WidgetObject(const char* a, const char* b, const char* c) : ActorPart(a, b, c), methods(__vt__7CWidget) {
    Initialize__7CWidgetFv(self());
}
extern "C" {

// 0x800EFB64 CWidget::HandleUp
int HandleUp__7CWidgetFv(Widget* self) {
    int handled = 0;
    if (self->in(1) && self->in(0xA000)) {
        if (self->focus) handled = self->focus->call()->up();
        if (!handled && self->finalized) {
            int wrap = self->in(0x8000);
            Widget* next = FindFocusBefore__7CWidgetFP7CWidgeti(self, self->focus, wrap);
            if (next) {
                handled = 1;
                ChangeFocus__7CWidgetFP7CWidget(self, next);
            }
        }
    } else if (self->focus) handled = self->focus->call()->up();
    return handled;
}

// 0x800EFC64 CWidget::HandleDown
int HandleDown__7CWidgetFv(Widget* self) {
    int handled = 0;
    if (self->in(1) && self->in(0xA000)) {
        if (self->focus) handled = self->focus->call()->down();
        if (!handled && self->finalized) {
            int wrap = self->in(0x8000);
            Widget* next = FindFocusAfter__7CWidgetFP7CWidgeti(self, self->focus, wrap);
            if (next) {
                handled = 1;
                ChangeFocus__7CWidgetFP7CWidget(self, next);
            }
        }
    } else if (self->focus) handled = self->focus->call()->down();
    return handled;
}

// 0x800EFD64 CWidget::HandleLeft
int HandleLeft__7CWidgetFv(Widget* self) {
    int handled = 0;
    if (self->in(0x14000)) {
        if (self->focus) handled = self->focus->call()->left();
        if (!handled && self->finalized) {
            int wrap = self->in(0x10000);
            Widget* next = FindFocusBefore__7CWidgetFP7CWidgeti(self, self->focus, wrap);
            if (next) {
                handled = 1;
                ChangeFocus__7CWidgetFP7CWidget(self, next);
            }
        }
    } else if (self->focus) handled = self->focus->call()->left();
    return handled;
}

// 0x800EFE54 HandleRight__7CWidgetFv
int HandleRight__7CWidgetFv(Widget* self) {
    int handled = 0;
    if (self->in(0x14000)) {
        if (self->focus) handled = self->focus->call()->right();
        if (!handled && self->finalized) {
            int wrap = self->in(0x10000);
            Widget* next = FindFocusAfter__7CWidgetFP7CWidgeti(self, self->focus, wrap);
            if (next) {
                handled = 1;
                ChangeFocus__7CWidgetFP7CWidget(self, next);
            }
        }
    } else if (self->focus) handled = self->focus->call()->right();
    return handled;
}

// 0x800EFF44 HandleButtonsJustPressed__7CWidgetFUiUi
static inline int test(unsigned value, unsigned mask) { if (!(value & mask)) return 0; return 1; }
int HandleButtonsJustPressed__7CWidgetFUiUi(Widget* self, unsigned pressed, unsigned held) {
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

// 0x800F00BC Begin__7CWidgetFv
void Begin__7CWidgetFv(Widget* self) {
    Widget* root = self->layer->root;
    if (self->isB(0x800000)) {
        self->size.copy(self->scaleX, self->scaleY);
        self->size.x /= 64.0f;
        self->size.y /= 48.0f;
        SetScale__6CActorFfff(self, 1.0f, 1.0f, 1.0f);
    } else if (root && !self->isB(0x400000)) {
        self->size.copy(self->scaleX, self->scaleY);
        self->size.x /= root->scaleX;
        self->size.y /= root->scaleY;
        SetScale__6CActorFfff(self, 1.0f, 1.0f, 1.0f);
    }
    Begin__6CActorFv(self);
}

// 0x800F01C4 CWidget::RenderBackgroundFill
static inline float clamp(float value, float low, float high) { return value <= low ? low : value >= high ? high : value; }
void RenderBackgroundFill__7CWidgetFv(Widget* self) {
    ByteColor color = self->background;
    color.a = (int)clamp((int)color.a * Alpha__6CActorCFv(self), 0.0f, 255.0f);
    if (color.a) {
        DRAW_SetMode__FUi(color.a == 255 ? 0x05555533 : 0x05553533);
        DRAW_Rectangle__Ffffff5color5color5color5color(color, color, color, color, self->x, self->y, 0.0f, self->width, self->height);
    }
}

// 0x800F02DC CWidget::Render
void Render__7CWidgetFv(Widget* self) {
    if (self->active) {
        if (!self->finalized) self->call()->finalize();
        if (self->background.a) RenderBackgroundFill__7CWidgetFv(self);
        char* text = FinalText__7CWidgetCFv(self);
        RenderSprite__7CWidgetFi(self, text != 0);
        if (self->shadowX != 0.0f || self->shadowY != 0.0f) RenderText__7CWidgetFPCc5colorff5color(self, text, self->shadow, self->shadowX, self->shadowY, lbl_8030A0B0);
        RenderText__7CWidgetFPCc5colorff5color(self, text, self->textColor, 0.0f, 0.0f, self->shadeColor);
        if (self->children.count) RenderChildren__6CActorFv(self);
        if (!self->parent && self->focus && GAME->levels.isTop(self->layer)) {
            Widget* leaf = FinalFocus__7CWidgetFv(self);
            if (leaf) {
                float x = leaf->x - leaf->scale.x * 10.0f;
                float y = leaf->y;
                PrintString__5CFontCFffPCcffiiii(GAME->fontManager->find(leaf->font), x, y, ">", leaf->scale.x, leaf->scale.y, 0, 0, 0, 0);
            }
        }
        if (Show__13DebugSettings && lbl_802A6338) {
            DRAW_SetMode__FUi(0x05555553);
            DRAW_Rectangle__Ffffff5color5color5color5color(lbl_8030A0A8, lbl_8030A0A8, lbl_8030A0A8, lbl_8030A0A8, self->x, self->y, 0.0f, self->width, self->height);
        }
    }
}

// 0x800F054C Update__7CWidgetFf
void Update__7CWidgetFf(Widget* self, float seconds) {
    if (self->active) {
        self->shown.x = self->scaleX;
        self->shown.y = self->scaleY;
        self->age += seconds;
        if (self->usesInput1() && !self->parent) UpdateInput__7CWidgetFf9CJoystick(self, seconds, Joystick__6CActorFv(self));
        else if (self->usesInput2() && !self->parent) {
            for (int i = 0; i <= 7; ++i) UpdateInput__7CWidgetFf9CJoystick(self, seconds, Joystick(i));
        }
        Update__6CActorFf(self, seconds);
        if (!self->parent) self->call()->finalize();
    }
}

// 0x800F0698 UpdateInput__7CWidgetFf9CJoystick
void RestartAutoRepeat__7CWidgetFv(Widget*);
void UpdateInput__7CWidgetFf9CJoystick(Widget* self, float seconds, Joystick joystick) {
    unsigned pressed = joystick.pressed();
    unsigned released = joystick.released();
    unsigned held = joystick.held();
    if (self->repeat) {
        if (self->repeat->count != held) {
            RestartAutoRepeat__7CWidgetFv(self);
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
static inline const char* findText(unsigned id, int history) {
    if (history) id = (id & 0xFFFF0000) | (((id & 0xFFFF) + Value__10CHistoriesFUi(GAME->histories, history)) & 0xFFFF);
    return Text__10CTextGroupCFUs(GAME->texts, id);
}
static inline const char* textOf(const Widget* self) {
    if (self->text.length()) return self->text.data;
    if (!self->textId) return 0;
    return findText(self->textId, self->history);
}
static inline const char* textOf3(const Widget* self) {
    if (self->text.length()) return self->text.data;
    if (self->textId) return findText(self->textId, self->history);
    return 0;
}
static inline const char* textOf4(const Widget* self) {
    if (self->text.length()) return self->text.data;
    const char* text = 0;
    if (self->textId) text = findText(self->textId, self->history);
    return text;
}
char* FinalText__7CWidgetCFv(const Widget* self) {
    const char* text = textOf(self);
    if (self->substitutions.filled()) text = Apply__17CTextSubstitutionFRCQ25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__PCc(&self->substitutions, text);
    return (char*)text;
}

// 0x800F08A0 CWidget::RenderText
static inline float textPositionX(float x, int align, const char* text, int count, float scale, float width, int font) {
    if (count < 0) count = x_strlen__FPCc(text);
    Font* face = GAME->fontManager->get(font);
    float position = x;
    if (face) {
        int extra = (int)(width - Width__5CFontCFPCci(face, text, count) * scale);
        switch (align) {
        case 0: break;
        case 1: position += extra / 2; break;
        case 2: break;
        case 3: position += extra; break;
        }
    }
    return position;
}
void RenderText__7CWidgetFPCc5colorff5color(Widget* self, const char* text, ByteColor color, float shiftX, float shiftY, ByteColor shade) {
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
        face.a = (int)(Alpha__6CActorCFv(self) * 255.99f);
        edge.a = (int)(Alpha__6CActorCFv(self) * 255.99f);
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
                PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(font, line, &parameters);
                y += step;
                line = end + 1;
                end = x_strchr__FPCcc(line, '\n');
            }
            
                float left = alignsX ? textPositionX(x, self->alignX, line, -1, scaleX, self->width, self->font) : x;
                parameters.x = left;

            parameters.y = y;
            parameters.flags &= ~2;
            PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(font, line, &parameters);
        } else {
            
                float left = alignsX ? textPositionX(x, self->alignX, text, -1, scaleX, self->width, self->font) : x;
                parameters.x = left;

            parameters.y = y;
            PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(font, text, &parameters);
        }
    }
}

// 0x800F0EC0 CWidget::RenderSprite
void RenderSprite__7CWidgetFi(Widget* self, int hasText) {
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
        DrawTexture__13CScreenSpriteFf(self->sprite, self->alpha);
    }
}

// 0x800F11B8 CWidget::FinalizeX
void FinalizeX__7CWidgetFv(Widget* self) {
    int screen = ((CGame*)_g_Game)->ScreenWidth();
    Widget* parent = self->parent;
    Widget* root = self->layer->root;
    if (self->in(0x800000)) {
        float dx = self->left + 32.0f;
        float dy = 24.0f - self->top;
        self->position.x = dx * 0.015625f;
        self->position.y = -0.5f;
        self->anchor.x = dy / 48.0f;
        self->anchor.y = -0.5f;
    } else if (root && !self->in(0x400000)) {
        float dx = self->left - root->left + root->Scale().x * 0.5f;
        float dy = -self->top - root->top + root->Scale().y * 0.5f;
        self->position.x = dx / root->Scale().x;
        self->position.y = -0.5f;
        self->anchor.x = dy / root->Scale().y;
        self->anchor.y = -0.5f;
    }
    self->width = 0.0f;
    bool fixed = self->size.x != 0.0f;
    Widget* sizeBase = self->in(0x100) ? PreviousActiveSibling__7CWidgetFUi(self, 0x1000) : parent;
    Widget* base = self->in(0x10) ? PreviousActiveSibling__7CWidgetFUi(self, 0x1000) : parent;
    float x = base ? base->x : 0.0f;
    if (self->in(0x40)) {
        x = self->position.x;
        self->x = x;
    } else if (!base && self->in(0x10) && parent) {
        x = ContentNaturalSize__7CWidgetCFi(parent, parent->font).x * parent->scale.x + parent->x;
    } else if (self->in(4)) {
        Widget* before = PreviousActiveSibling__7CWidgetFUi(self, 0x1000);
        if (before) x = before->x + before->width;
    }
    float extent = parent && !base ? 0.0f : !base ? (float)screen : base->width;
    if (!self->in(0x40)) self->x = self->width * self->position.y + (extent * self->position.x + x);
    if (fixed) {
        float size = self->size.x * (!sizeBase ? (float)screen : sizeBase->width);
        self->width = size * self->shown.x;
    }
    else {
        Vector2 textSize = ContentNaturalSize__7CWidgetCFi(self, self->font);
        float right = self->x + textSize.x;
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
void FinalizeY__7CWidgetFv(Widget* self) {
    int screen = ((CGame*)_g_Game)->ScreenHeight();
    Widget* parent = self->parent;
    self->height = 0.0f;
    bool fixed = self->size.y != 0.0f;
    Widget* sizeBase = self->in(0x200) ? PreviousActiveSibling__7CWidgetFUi(self, 0x1000) : parent;
    Widget* base = self->in(0x20) ? PreviousActiveSibling__7CWidgetFUi(self, 0x1000) : parent;
    float y = base ? base->y : 0.0f;
    if (self->in(0x80)) {
        y = self->anchor.x;
        self->y = y;
    } else if (!base && self->in(0x20) && parent) {
        y = ContentNaturalSize__7CWidgetCFi(parent, parent->font).y * parent->scale.y + parent->y;
    } else if (self->in(8)) {
        Widget* before = PreviousActiveSibling__7CWidgetFUi(self, 0x1000);
        if (before) y = before->y + before->height;
    }
    float extent = parent && !base ? 0.0f : !base ? (float)screen : base->height;
    if (!self->in(0x80)) self->y = self->height * self->anchor.y + (extent * self->anchor.x + y);
    if (fixed) {
        float size = self->size.y * (!sizeBase ? (float)screen : sizeBase->height);
        self->height = size * self->shown.y;
    }
    else {
        Vector2 textSize = ContentNaturalSize__7CWidgetCFi(self, self->font);
        float bottom = self->y + textSize.y;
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
void FinalizeMiscellaneous__7CWidgetFv(Widget* self) {
    Widget* parent = self->parent;
    self->scale = self->shown;
    self->font = self->style;
    self->alpha = Alpha__6CActorCFv(self);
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
Vector2 ContentNaturalSize__7CWidgetCFi(const Widget* self, int font) {
    Vector2 size;
    size.x = 0.0f;
    size.y = 0.0f;
    const char* text = FinalText__7CWidgetCFv(self);
    if (font && text && *text) {
        if (self->in(0x100000)) {
            Font* face = GAME->fontManager->get(font);
            const char* line = text;
            float width = 0.0f;
            for (const char* end = x_strchr__FPCcc(line, 10); end; end = x_strchr__FPCcc(line, 10)) {
                width = larger(Width__5CFontCFPCci(face, line, end - line), width);
                size.y += face->metrics->lineHeight;
                line = end + 1;
            }
            size.x = larger(Width__5CFontCFPCc(face, line), width);
            size.y += face->metrics->lineHeight;
        } else {
            Font* face = GAME->fontManager->get(font);
            size.x += Width__5CFontCFPCc(face, text);
            size.y += face->metrics->lineHeight;
        }
    }
    size.x *= self->letterX;
    size.y *= self->letterY;
    return size;
}

// 0x800F1DD0 CWidget::FindFocusAfter
Widget* FindFocusAfter__7CWidgetFP7CWidgeti(Widget* self, Widget* from, int wrap) {
    Widget* found = 0;
    Widget* widget = !from ? self->children.first() : from->next;
    for (; !found && widget; widget = widget->next)
        if (widget->focusable()) found = widget;
    if (found) return found;
    if (wrap && from)
        for (ListIterator it(self->children.head()); !found && it.node; it.next())
            if (it.node->focusable()) found = it.node;
    return found;
}

// 0x800F1EDC CWidget::FindFocusBefore
Widget* FindFocusBefore__7CWidgetFP7CWidgeti(Widget* self, Widget* from, int wrap) {
    Widget* found = 0;
    Widget* widget = !from ? self->children.last() : from->previous;
    for (; !found && widget; widget = widget->previous)
        if (widget->focusable()) found = widget;
    if (!found && wrap && from) {
        ListIterator it(self->children.tail());
        for (; !found && it.node; it.previous())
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
Widget* FindFocusRight__7CWidgetCFfii(Widget* self, float tolerance, int wrap, int player) {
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
Widget* FindFocusLeft__7CWidgetCFfii(Widget* self, float tolerance, int wrap, int player) {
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
Widget* FindFocusAbove__7CWidgetCFfii(Widget* self, float tolerance, int wrap, int player) {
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
Widget* FindFocusBelow__7CWidgetCFfii(Widget* self, float tolerance, int wrap, int player) {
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

// Names of the text file and the members they set.
struct CProperty { const char* name; int type; int offset; int field0C; };
extern const CProperty m_MemberProperties__7CWidget[] = {
    { "w_t", 15, 680, 0 },
    { "w_bm", 15, 828, 0 },
    { "w_xlay", 14, 644, 0 },
    { "w_ylay", 14, 648, 0 },
    { "w_fsx", 13, 720, 0 },
    { "w_fsy", 13, 724, 0 },
    { "w_sp", 4, 636, 0 },
    { "w_wc", 5, 640, 0 },
    { "w_dsx", 13, 728, 0 },
    { "w_dsy", 13, 732, 0 },
    { "w_u1", 13, 744, 0 },
    { "w_v1", 13, 748, 0 },
    { "w_u2", 13, 752, 0 },
    { "w_v2", 13, 756, 0 },
    { 0, 0, 0, 0 },
};

// 0x800F29F4 CWidget::ParseProperty
bool CWidget::ParseProperty(Parser* parser) {
    Widget* self = (Widget*)this;
    bool parsed = false;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, m_MemberProperties__7CWidget)) {
        parsed = true;
        if (parser->is("w_t")) TranslateEscapeSequences__7CTextIdFRQ25x_std6string(&self->text);
        else if (parser->is("w_sp")) {
            if (self->field27C & 1) self->state |= 1;
            else self->state &= ~1;
            if (self->field27C & 2) self->state |= 0x800000;
            else self->state &= ~0x800000;
        }
    } else if (ParseProperty__6CActorFR15CTextFileParser((Actor*)self, parser)) parsed = true;
    else if (ParseProperty__7CTextIdFR15CTextFileParserPCcPCc(&self->textId, parser, "w_tmf", "w_tmn")) parsed = true;
    else if (IsProperty__17CTextSubstitutionFRC15CTextFileParser(parser)) {
        if (IsStartedBy__17CTextSubstitutionFRC15CTextFileParser(parser)) {
            SubstitutionList& list = self->substitutions;
            Substitution* substitution = __ct__17CTextSubstitutionFv(__nw__FUi(16));
            push_back__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__FRCP17CTextSubstitution(&list, &substitution);
            ParseProperty__17CTextSubstitutionFR15CTextFileParser(list.back(), parser);
        } else { SubstitutionList& list = self->substitutions; if (list.any()) ParseProperty__17CTextSubstitutionFR15CTextFileParser(list.back(), parser); }
        parsed = true;
    } else if (parser->is("w_fon")) {
        self->style = Add__6CFontsFPCc(GAME->fontManager, parser->value());
    } else if (parser->is("w_fc")) {
        parser->read(self->color);
        self->color.a = 255;
        parsed = true;
    } else if (parser->is("w_fbc")) {
        parser->read(self->shade);
        self->shade.a = 255;
        parsed = true;
    } else if (parser->is("w_dsc")) {
        parser->read(self->shadow);
        self->shadow.a = 255;
        parsed = true;
    } else if (parser->is("w_bc")) {
        unsigned char alpha = self->background.a;
        parser->read(self->background);
        self->background.a = alpha;
        parsed = true;
    } else if (parser->is("w_ba")) {
        float alpha;
        parser->read(&alpha);
        self->background.a = (int)(alpha * 255.99f);
        parsed = true;
    } else if (ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(&self->history, parser, "w_thf", "w_thi")) parsed = true;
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
            insert__Q25x_std6stringFUiPCc(&name, slash, Info__9LanguagesFQ29Languages12LanguageType(language)->name);
            insert__Q25x_std6stringFUiUic(&name, slash, 1, '\\');
        }
    }
}
void LoadSprite__7CWidgetFv(Widget* self) {
    setSprite(self, 0);
    if (self->spriteName.length()) {
        setSprite(self, (DeletableSprite*)__ct__13CScreenSpriteFi(__nw__FUi(80), 1));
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
            if (self->margins[0] != self->margins[2]) SetUV__13CScreenSpriteFffff(self->sprite, self->margins[0], self->margins[1], self->margins[2], self->margins[3]);
        }
    }
}
}
typedef unsigned char Byte;
ByteColor lbl_8030A0A8(Byte(255), Byte(255), Byte(0), Byte(255));
ByteColor lbl_8030A0AC(Byte(255), Byte(255), Byte(255), Byte(255));
ByteColor lbl_8030A0B0(Byte(0), Byte(0), Byte(0), Byte(255));

// The inline functions after this point belong to this file: normal globals in .text after the static initializer, not linkonce copies.
#pragma implementation
#pragma interface

extern "C" {

// 0x800F3160 dynamic_cast_info__7CWidgetCFv
// Name INFERRED (not recovered): describes what the code does.
inline const void* dynamic_cast_info__7CWidgetCFv() { return &m_dynamic_cast_info__7CWidget; }

// 0x800F316C CWidget::Make
void* __ct__7CWidgetFPCcPCcPCc(void* self, const char* name, const char* a, const char* b);
inline void* Make__7CWidgetFPCcPCcPCc(const char* name, const char* a, const char* b) {
    return __ct__7CWidgetFPCcPCcPCc(__nw__FUi(832), name, a, b);
}

// 0x800F31B4 CWidget::~CWidget
inline void __dt__7CWidgetFv(Widget* self, int flags) {
    self->methods = __vt__7CWidget;
    __builtin_delete(self->repeat);
    self->repeat = 0;
    ClearSubstitutions__7CWidgetFv(self);
    self->spriteName.destroy();
    if (self->sprite) self->sprite->destroy(3);
    __dt__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__Fv(&self->substitutions, 2);
    self->text.destroy();
    __dt__6CActorFv((Actor*)self, flags);
}

// 0x800F3278 CWidget::Activate
inline int HandleAccept__7CWidgetFv(Widget* self) {
    int handled = 0;
    if (self->callback) self->callback(self);
    else if (self->focus) handled = self->focus->call()->activate();
    if (self->in(0x40000)) fn_800F3494(self);
    return handled;
}

// 0x800F330C HandleSelect__17CCommonSelectMenuFv
inline int HandleSelect__17CCommonSelectMenuFv(Widget* self) {
    int handled = 0;
    if (self->focus) handled = self->focus->call()->moveNext();
    return handled;
}

// 0x800F3350 HandleStart__7CWidgetFv
inline int HandleStart__7CWidgetFv(Widget* self) {
    int handled = 0;
    if (self->focus) handled = self->focus->call()->movePrevious();
    return handled;
}

// 0x800F3394 HandleCancel__17CCommonSelectMenuFv
inline int HandleCancel__17CCommonSelectMenuFv(Widget* self) {
    int handled = 0;
    if (self->focus) handled = self->focus->call()->accept();
    if (self->in(0x20000)) fn_800F3494(self);
    return handled;
}

// 0x800F3410 HandleQuit__7CWidgetFv
inline int HandleQuit__7CWidgetFv(Widget* self) {
    if (self->parent) self->parent->call()->cancel();
    if (self->in(0x80000)) self->call()->refresh();
    return 1;
}

// 0x800F3494 fn_800F3494
inline void fn_800F3494(Widget* self) { self->call()->cancel(); }

// 0x800F34C8 HandleButtonsJustReleased__7CWidgetFUiUi
inline int HandleButtonsJustReleased__7CWidgetFUiUi() { return 0; }

// 0x800F34D0 CWidget::HandleGotFocus
inline bool HandleGotFocus__7CWidgetFv(Widget* self) {
    bool handled = false;
    if (FindFocusAfter__7CWidgetFP7CWidgeti(self, 0, 0)) {
        ChangeFocus__7CWidgetFP7CWidget(self, FindFocusAfter__7CWidgetFP7CWidgeti(self, 0, 0));
        handled = true;
    }
    return handled;
}

// 0x800F3534 CWidget::HandleLosingFocus
inline int HandleLosingFocus__7CWidgetFv() { return 0; }

// 0x800F353C CWidget::Setup
inline void Setup__7CWidgetFv(Widget* self) {
    Setup__6CActorFv((Actor*)self);
    SetRenderOrder__6CActorFSc(self, 114);
    self->options |= 0x2000;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType((Actor*)self, 0x80000);
    self->state |= 0x100000;
    LoadSprite__7CWidgetFv(self);
}
}

// 0x800F35A0 CWidget::End
inline void CWidget::End() {
    Widget* self = (Widget*)this;
    if (self->parent && self->parent->focus == self) self->parent->focus = 0;
    End__6CActorFv(self);
}
extern "C" {

// 0x800F35E0 CWidget::FocusedLeaf
inline Widget* FinalFocus__7CWidgetFv(const Widget* self) {
    Widget* leaf = self->focus;
    while (leaf && leaf->focus) leaf = leaf->focus;
    return leaf;
}

// 0x800F3618 CWidget::ChangeFocus
inline void ChangeFocus__7CWidgetFP7CWidget(Widget* self, Widget* target) {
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
            if (child != target) ChangeFocus__7CWidgetFP7CWidget(child, target);
        }
    }
}

// 0x800F3708 CWidget::Finalize
inline void Finalize__7CWidgetFv(Widget* self) {
    if (self->active) {
        FinalizeMiscellaneous__7CWidgetFv(self);
        FinalizeX__7CWidgetFv(self);
        FinalizeY__7CWidgetFv(self);
        self->finalized = 1;
        for (Widget* child = self->first(); child; child = child->next) child->call()->finalize();
    }
}

// 0x800F3798 CWidget::PreviousActiveSibling
inline Widget* PreviousActiveSibling__7CWidgetFUi(const Widget* self, unsigned skip) {
    Widget* found = 0;
    for (ListIterator it(self->previous); !found && it.node; it.previous())
        if (it.node->active && !it.node->in(skip)) found = it.node;
    return found;
}

// 0x800F37F0 CWidget::RestartAutoRepeat
inline void RestartAutoRepeat__7CWidgetFv(Widget* self) {
    if (self->repeat) {
        self->repeat->count = 0;
        self->repeat->time = self->repeat->delay;
        self->repeat->next = self->repeat->time;
    }
}

// 0x800F3820 CWidget::SetSprite
inline void SetSprite__7CWidgetFPCc(Widget* self, const char* name) {
    __as__Q25x_std6stringFPCc(&self->spriteName, name);
    LoadSprite__7CWidgetFv(self);
}
}

// 0x800F3858 CWidget::AddTextSubstitution
inline void CWidget::AddTextSubstitution(Substitution* substitution) {
    if (substitution) push_back__Q25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__FRCP17CTextSubstitution(&((Widget*)this)->substitutions, &substitution);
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
inline void ClearSubstitutions__7CWidgetFv(Widget* self) {
    while (self->substitutions.any()) {
        destroy(self->substitutions.back());
        self->substitutions.pop();
    }
}
}

// No code of the game reads these
extern "C" {
extern const char lbl_8026A600[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_8026A628 = 0.0f;
extern const float lbl_8026A62C = 40.0f;
extern const float lbl_8026A630 = 400.0f;
extern const float lbl_8026A634 = 0.5f;
extern const float lbl_8026A638 = -0.5f;
extern const float lbl_8026A63C = 0.5f;
extern const float lbl_8026A640 = -0.5f;
extern const float lbl_8026A644 = 0.5f;
extern const float lbl_8026A648 = -0.5f;
extern const float lbl_8026A64C = 0.0f;
extern const float lbl_8026A650 = -1.0f;
extern const float lbl_8026A654 = 1.0f;
extern const float lbl_8026A658 = 0.0f;
extern const float lbl_8026A65C = 0.0f;
extern const float lbl_8026A660 = -1.0f;
extern const float lbl_8026A664 = 0.0f;
extern const float lbl_8026A668 = 1.0f;
extern const float lbl_8026A66C = 0.0f;
extern const float lbl_8026A670 = 1.0f;
extern const float lbl_8026A674 = -1.0f;
extern const float lbl_8026A678 = 0.0f;
extern const float lbl_8026A67C = 1.0f;
extern const float lbl_8026A680 = -1.0f;
extern const float lbl_8026A684 = 0.0f;
extern const float lbl_8026A688 = 0.0f;
extern const float lbl_8026A68C = 0.0f;
}
