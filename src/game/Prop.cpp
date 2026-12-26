// Prop, 0x800E80A4 - 0x800E8A5C.
struct CProperty { const char* name; int type; int offset; const float* scale; };
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} };
extern "C" void x_sincos__FfRfRf(float, float&, float&);
struct Matrix {
    float rows[4][4];
    void identity() {
        rows[0][1] = rows[0][2] = rows[0][3] = rows[1][0] = rows[1][2] = rows[1][3] = rows[2][0] = rows[2][1] = rows[2][3] = rows[3][0] = rows[3][1] = rows[3][2] = 0.0f;
        rows[0][0] = rows[1][1] = rows[2][2] = rows[3][3] = 1.0f;
    }
    void scale(const Vector3& v) {
        rows[0][0] *= v.x; rows[0][1] *= v.x; rows[0][2] *= v.x; rows[0][3] *= v.x;
        rows[1][0] *= v.y; rows[1][1] *= v.y; rows[1][2] *= v.y; rows[1][3] *= v.y;
        rows[2][0] *= v.z; rows[2][1] *= v.z; rows[2][2] *= v.z; rows[2][3] *= v.z;
    }
    void setEulerRotation(const Vector3& angles) {
        float sx, cx, sy, cy, sz, cz;
        x_sincos__FfRfRf(angles.x, sx, cx);
        x_sincos__FfRfRf(angles.y, sy, cy);
        x_sincos__FfRfRf(angles.z, sz, cz);
        identity();
        float sxsz = sx * sz;
        float sxcz = sx * cz;
        rows[0][0] = cy * cz + sy * sxsz;
        rows[0][1] = cx * sz;
        rows[0][2] = cy * sxsz - sy * cz;
        rows[1][0] = sy * sxcz - sz * cy;
        rows[1][1] = cx * cz;
        rows[1][2] = sy * sz + sxcz * cy;
        rows[2][0] = cx * sy;
        rows[2][1] = -sx;
        rows[2][2] = cx * cy;
    }
    void setTranslation(const Vector3& v) { rows[3][0] = v.x; rows[3][1] = v.y; rows[3][2] = v.z; }
};
struct Parser {
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual const char* value();
    virtual int is(const char* name);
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
    virtual int vector(const char* name, Vector3& value);
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual int number(const char* name, int* value);
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
};
struct PropMesh { char field0[88]; virtual void v1(); virtual void v2(); virtual void render(const Matrix& world, float alpha); };
struct ActorTypeInfo { int field0; PropMesh* mesh; char field8[168]; Vector3 scale; char fieldBC[36]; float radius; };
struct GameDetail { char field0[44]; float nearDistance, farDistance; };
struct Game { char field0[156]; GameDetail* detail; char fieldA0[28]; float alpha; };
struct PropCount { int count, peak; void clear() { count = 0; peak = 0; } void increment() { if (++count > peak) peak = count; } void decrement() { --count; } };
struct RenderLevel { char field0[40]; struct RenderOptimizer* optimizer; };
class CProp {
public:
    void Setup();
    void RemoveRenderPlacement(RenderLevel* level);
    void SetRenderPlacement(RenderLevel* level);
    char field0[12];
    float nearDistance, farDistance, radius;
    ActorTypeInfo* typeInfo;
    unsigned char field1C;
    Matrix world;
    int placement;
    const void* methods;
};
extern "C" {
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80269264[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80269290[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802692AC[] = "Filename not saved in release builds.";
extern const char lbl_802692D4[] = "";

const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
void AddReference__14CActorTypeInfoCFv(const ActorTypeInfo*);
void RemoveReference__14CActorTypeInfoCFv(const ActorTypeInfo*);
void LoadGeometry__14CActorTypeInfoFv(ActorTypeInfo*);
int AddProp__16CRenderOptimizerFR5CPropRPCv(struct RenderOptimizer*, CProp*, int*);
void RemoveProp__16CRenderOptimizerFR5CPropRPCv(struct RenderOptimizer*, CProp*, int*);
void __dl__19CGameClassAllocatorPv(void*);
void ENG_SetGlobalAlpha__Ff(float);
void __ml__FRC7matrix4RC7matrix4(Matrix*, const Matrix*);
int GetProperty__15CTextFileParserFPvPC9CProperty(Parser*, void*, const CProperty*);
extern Game* _g_Game;
extern PropCount m_TotalCount__5CProp;
extern const char __vt__5CProp[];
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
const void* lbl_802A6318 __attribute__((aligned(8))) = 0;  // the type information: it names no base class
}
inline const float& largest(const float& a, const float& b, const float& c) { return max__H1Zf_5x_stdRCX01T1_RCX01(max__H1Zf_5x_stdRCX01T1_RCX01(a, b), c); }
extern "C" {
CProp* __ct__5CPropFPC14CActorTypeInfo(CProp* self, ActorTypeInfo* typeInfo) {
    self->methods = __vt__5CProp;
    const GameDetail* detail = _g_Game->detail;
    self->typeInfo = typeInfo;
    self->nearDistance = detail->nearDistance * detail->nearDistance;
    self->farDistance = detail->farDistance * detail->farDistance;
    self->world.identity();
    self->field1C = 0;
    self->placement = 0;
    Vector3 scale = self->typeInfo->scale;
    float size = largest(scale.x, scale.y, scale.z);
    self->radius = self->typeInfo->radius * size;
    if (self->typeInfo) AddReference__14CActorTypeInfoCFv(self->typeInfo);
    m_TotalCount__5CProp.increment();
    return self;
}

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
void RenderProp__5CPropCFf(CProp* self, float distance) {
    Matrix unused;
    Vector3 unusedScale;
    if (distance <= self->nearDistance) {
        if (self->typeInfo->mesh) self->typeInfo->mesh->render(self->world, 0.0f);
        return;
    }
    float visible = 1.0f - (distance - self->nearDistance) / (self->farDistance - self->nearDistance);
    Game* game = _g_Game;
    float saved = game->alpha;
    if (visible >= 1.0f / 256.0f) {
        float alpha = visible * saved;
        game->alpha = alpha;
        ENG_SetGlobalAlpha__Ff(alpha);
        if (self->typeInfo->mesh) self->typeInfo->mesh->render(self->world, 0.0f);
        game->alpha = saved;
        ENG_SetGlobalAlpha__Ff(saved);
    }
}

extern const CProperty m_MemberProperties__5CProp[] = {
    {"p_nd", 13, 0xC, 0},
    {"p_md", 13, 0x10, 0},
    {"p_fl", 5, 0x1C, 0},
    {0, 0, 0, 0},
};

int ParseProperty__5CPropFR15CTextFileParser(CProp* self, Parser* parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, m_MemberProperties__5CProp)) {
        found = 1;
        if (parser->is("p_nd")) {
            if (self->nearDistance == 0.0f) self->nearDistance = _g_Game->detail->nearDistance;
            if (self->nearDistance < 0.0f) self->nearDistance = 1e28f;
            self->nearDistance *= self->nearDistance;
        } else if (parser->is("p_md")) {
            if (self->farDistance == 0.0f) self->farDistance = _g_Game->detail->farDistance;
            if (self->farDistance < 0.0f) self->farDistance = 1e28f;
            self->farDistance *= self->farDistance;
        }
        self->farDistance = max__H1Zf_5x_stdRCX01T1_RCX01(self->farDistance, self->nearDistance);
    } else if (parser->is("Pos")) {
        Vector3 position;
        found = 1;
        if (parser->vector("Pos", position)) self->world.setTranslation(position);
    } else if (parser->is("Rot")) {
        Matrix& world = self->world;
        Vector3 rotation;
        found = 1;
        parser->vector("Rot", rotation);
        Vector3 radians(rotation.x * 0.017453292f, rotation.y * 0.017453292f, rotation.z * 0.017453292f);
        Matrix matrix;
        matrix.setEulerRotation(radians);
        __ml__FRC7matrix4RC7matrix4(&world, &matrix);
    } else if (parser->is("Scale")) {
        Vector3 scale;
        found = 1;
        if (parser->vector("Scale", scale)) {
            self->world.scale(scale);
            self->radius *= largest(scale.x, scale.y, scale.z);
        }
    }
    return found;
}

static void fn_800E8754(int initialize, int priority) {
    if (priority == 65535 && initialize) m_TotalCount__5CProp.clear();
}

const void* dynamic_cast_info__5CPropCFv() { return &lbl_802A6318; }

void RemoveActorTypeInfo__5CPropFv(CProp* self);
void __dt__5CPropFv(CProp* self, int flags) {
    self->methods = __vt__5CProp;
    RemoveActorTypeInfo__5CPropFv(self);
    m_TotalCount__5CProp.decrement();
    if (flags & 1) __dl__19CGameClassAllocatorPv(self);
}
void LoadGeometry__5CPropFv(CProp* self);
}

void CProp::Setup() {
    LoadGeometry__5CPropFv(this);
    Vector3 scale = typeInfo->scale;
    world.scale(scale);
}

extern "C" {
// String of the inline functions that wait for a resource.
extern const char lbl_80269364[] = "Blocking on an async load for CRC=%x.\n";
// A constant that no function here reads: it belongs to a function that the original linker removed.
extern const float lbl_8026938C[] = {1e28f};

void LoadGeometry__5CPropFv(CProp* self) {
    ActorTypeInfo* typeInfo = self->typeInfo;
    if (!typeInfo->mesh) LoadGeometry__14CActorTypeInfoFv(typeInfo);
}

void RemoveActorTypeInfo__5CPropFv(CProp* self) {
    if (self->typeInfo) {
        RemoveReference__14CActorTypeInfoCFv(self->typeInfo);
        self->typeInfo = 0;
    }
}

void SetActorTypeInfo__5CPropFPC14CActorTypeInfo(CProp* self, ActorTypeInfo* typeInfo) {
    if (self->typeInfo) {
        RemoveReference__14CActorTypeInfoCFv(self->typeInfo);
        self->typeInfo = 0;
    }
    self->typeInfo = typeInfo;
    if (typeInfo) AddReference__14CActorTypeInfoCFv(typeInfo);
}
}

void CProp::RemoveRenderPlacement(RenderLevel* level) {
    if (placement) RemoveProp__16CRenderOptimizerFR5CPropRPCv(level->optimizer, this, &placement);
}

void CProp::SetRenderPlacement(RenderLevel* level) {
    AddProp__16CRenderOptimizerFR5CPropRPCv(level->optimizer, this, &placement);
}

extern "C" void fn_800E8A30() { fn_800E8754(1, 65535); }
