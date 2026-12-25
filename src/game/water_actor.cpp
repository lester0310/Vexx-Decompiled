// Water actor, 0x800EF35C - 0x800EF804.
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
void Unload__11CMeshLoaderFP5CMesh(Mesh*);
}
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} void set(float a, float b, float c) { x = a; y = b; z = c; } void clear() { x = y = z = 0.0f; } void add(const Vector3& v, float s) { set(x + v.x * s, y + v.y * s, z + v.z * s); } void add(const Vector3& v) { set(x + v.x, y + v.y, z + v.z); } };
struct Parser;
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
struct WaterActor : Actor {
    int field264;
    Mesh* mesh;
    float field26C, field270, field274;
    int field278;
    unsigned field27C;
};
extern "C" {
Actor* __ct__6CActorFPCcPCcPCc_800BA2D4(Actor*, const char*, const char*, const char*);
void __dt__6CActorFv(Actor*, int);
void SetCollision__6CActorFfi(Actor*, float, int);
void SetCollides__6CActorFi(Actor*, int);
void Setup__6CActorFv(Actor*);
int ParseProperty__6CActorFR15CTextFileParser(Actor*, Parser*);
int GetProperty__15CTextFileParserFPvPC9CProperty(Parser*, void*, const void*);
void* __nw__FUi(unsigned);
extern const char lbl_802AE000[], lbl_802AE318[], lbl_802AE9B8[], lbl_802AECD0[];
extern char lbl_802A6330[];
}
struct MatrixData { float rows[4][4]; };
extern "C" {
Mesh* Mesh__6CActorFv(void*);
Mesh* CreateWater__11CMeshLoaderFv();
void ReplaceMesh__9CGeometryFP5CMesh(Geometry*, Mesh*);
const MatrixData* Refresh__6CActorCFv(void*);
}
struct ActorMethodsAt608 {
    char field0[608];
#define UNUSED16(a) UNUSED4(a##w) UNUSED4(a##x) UNUSED4(a##y) UNUSED4(a##z)
    UNUSED16(a) UNUSED16(b) UNUSED16(c) UNUSED4(d) virtual void d4(); virtual void d5();
    virtual void finish();
    UNUSED16(e) UNUSED16(f) UNUSED4(g) UNUSED4(h) virtual void h4();
    virtual void refresh(const MatrixData* parent);
};
struct WaterMesh { char field0[88]; UNUSED16(a) UNUSED16(b) UNUSED16(c) virtual void create(Actor* owner, int columns, int rows); virtual void setMaterial(int material);
    virtual void c1(); virtual void c2(); virtual void disturb(const Vector3& point, float strength); };
struct Contact { char field0[24]; Vector3 point; };
inline void Actor::refreshMatrix() {
    if (matrixDirty) {
        ((ActorMethodsAt608*)this)->refresh(parent ? Refresh__6CActorCFv(parent) : 0);
        matrixDirty = 0;
    }
}
extern "C" {
Actor* __ct__11CWaterActorFPCcPCcPCc(WaterActor* self, const char* name, const char* a, const char* b);

// Strings of the inline functions in x_debug.hpp.
extern const char lbl_8026A1B8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026A1E4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026A200[] = "";
extern const char lbl_8026A204[] = "Filename not saved in release builds.";
struct CProperty { const char* name; int type; int offset; const float* scale; };
extern const CProperty lbl_8026A270[] = {
    {"Tesselation", 4, 0x27C, 0},
    {"Viscosity", 13, 0x26C, 0},
    {"Dampening", 13, 0x270, 0},
    {"Perturbation", 13, 0x274, 0},
    {"InitialRipple", 4, 0x278, 0},
    {0, 0, 0, 0},
};

// 0x800EF35C CWaterActor::Setup
void Setup__11CWaterActorFv(WaterActor* self) {
    Setup__6CActorFv(self);
    if (Mesh__6CActorFv(self)) {
        Mesh* water = CreateWater__11CMeshLoaderFv();
        if (water) {
            if (self->size.z > self->size.x) ((WaterMesh*)water)->create(self, (int)(self->field27C * self->size.x / self->size.z + 0.5f), self->field27C);
            else ((WaterMesh*)water)->create(self, self->field27C, (int)(self->field27C * self->size.z / self->size.x + 0.5f));
            self->mesh = Mesh__6CActorFv(self);
            ((WaterMesh*)water)->setMaterial(self->mesh->materialIndex(0));
            ReplaceMesh__9CGeometryFP5CMesh((Geometry*)self->geometry, water);
        }
        SetCollides__6CActorFi(self, 0);
    } else SetCollides__6CActorFi(self, 0);
}

// String of the inline functions that wait for a resource.
extern const char lbl_8026A2DC[] = "Blocking on an async load for CRC=%x.\n";

// 0x800EF4FC HandleCollisionFromActor__11CWaterActorFR6CActorRC10CCollision
static inline void transform(const float* m, const Vector3* from, Vector3* to, int count) {
    float m00 = m[0], m10 = m[4], m20 = m[8], m30 = m[12];
    float m01 = m[1], m11 = m[5], m21 = m[9], m31 = m[13];
    float m02 = m[2], m12 = m[6], m22 = m[10], m32 = m[14];
    for (int i = 0; i < count; ++i) {
        const Vector3& v = from[i];
        float x = v.x, y = v.y, z = v.z;
        float a = m00 * x + m10 * y + m20 * z + m30;
        float b = m01 * x + m11 * y + m21 * z + m31;
        float c = m02 * x + m12 * y + m22 * z + m32;
        to[i].set(a, b, c);
    }
}
int HandleCollisionFromActor__11CWaterActorFR6CActorRC10CCollision(WaterActor* self, int, const Contact* contact) {
    Mesh* mesh = Mesh__6CActorFv(self);
    if (mesh && *(int*)mesh->field0 == 3) {
        Vector3 point;
        self->refreshMatrix();
        const Vector3* from = &contact->point;
        transform(self->world, from, &point, 1);
        ((WaterMesh*)mesh)->disturb(point, self->field274);
    }
    return 0;
}

// 0x800EF664 fn_800EF664
char* fn_800EF664() { return lbl_802A6330; }

// 0x800EF670 CWaterActor::Make
Actor* Make__11CWaterActorFPCcPCcPCc(const char* name, const char* a, const char* b) {
    return __ct__11CWaterActorFPCcPCcPCc((WaterActor*)__nw__FUi(640), name, a, b);
}

// 0x800EF6B8 CWaterActor::CWaterActor
Actor* __ct__11CWaterActorFPCcPCcPCc(WaterActor* self, const char* name, const char* a, const char* b) {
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
void __dt__11CWaterActorFv(WaterActor* self, int flags) {
    self->methods = lbl_802AECD0;
    if (self->mesh) {
        Unload__11CMeshLoaderFP5CMesh(self->geometry->mesh);
        ReplaceMesh__9CGeometryFP5CMesh((Geometry*)self->geometry, self->mesh);
    }
    __dt__6CActorFv(self, flags);
}

// 0x800EF79C CWaterActor::ParseProperty
bool ParseProperty__11CWaterActorFR15CTextFileParser(WaterActor* self, Parser* parser) {
    return GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8026A270) || ParseProperty__6CActorFR15CTextFileParser(self, parser);
}
}
