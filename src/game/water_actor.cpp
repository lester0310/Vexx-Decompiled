// Water actor, 0x800EF35C - 0x800EF804.
#include "game/actor.hpp"

struct Matrix4;
struct AnimationData { int id, first, last; float speed; int mode; float blend; int flags; };
struct Geometry;
// The method table of CMesh, as far as this file needs it
struct MeshMethods {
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
// Slots 49 and 50 of the method table of the water mesh. INFERRED: the names.
#define UNUSED16(a) UNUSED4(a##w) UNUSED4(a##x) UNUSED4(a##y) UNUSED4(a##z)
struct WaterMesh { char field0[88]; UNUSED16(a) UNUSED16(b) UNUSED16(c) virtual void create(CActor* owner, int columns, int rows); virtual void setMaterial(int material);
    virtual void c1(); virtual void c2(); virtual void disturb(const vector3& point, float strength); };
struct CProperty { const char* name; int type; int offset; const float* scale; };
class CTextFileParser {
public:
    int GetProperty(void* object, const CProperty* properties);
};
class CMeshLoader {
public:
    static CMesh* CreateWater();
    static void Unload(CMesh* mesh);
};

// A surface of water. Property names are from the property table below.
class CWaterActor : public CActor {
public:
    CWaterActor(const char* name, const char* className, const char* geometryFileName);
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    virtual const dynamic_cast_info_type* fn_800D221C() const;  // fn_800EF664
    virtual void Setup();
    virtual int HandleCollisionFromActor(CActor& other, const CCollision& collision);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual ~CWaterActor();

    CMesh* m_originalMesh;       // 616: the mesh that the water replaces
    float m_viscosity;           // 620
    float m_dampening;           // 624
    float m_perturbation;        // 628
    int m_initialRipple;         // 632
    unsigned int m_tesselation;  // 636
};

extern "C" {
extern const CActor::dynamic_cast_info_type lbl_802A6330;

// Strings of the inline functions in x_debug.hpp.
extern const char lbl_8026A1B8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026A1E4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026A200[] = "";
extern const char lbl_8026A204[] = "Filename not saved in release builds.";
extern const CProperty lbl_8026A270[] = {
    {"Tesselation", 4, 0x27C, 0},
    {"Viscosity", 13, 0x26C, 0},
    {"Dampening", 13, 0x270, 0},
    {"Perturbation", 13, 0x274, 0},
    {"InitialRipple", 4, 0x278, 0},
    {0, 0, 0, 0},
};

}

void CWaterActor::Setup() {
    CActor::Setup();
    if (Mesh()) {
        CMesh* water = CMeshLoader::CreateWater();
        if (water) {
            if (m_scale.z > m_scale.x) ((WaterMesh*)water)->create(this, (int)(m_tesselation * m_scale.x / m_scale.z + 0.5f), m_tesselation);
            else ((WaterMesh*)water)->create(this, m_tesselation, (int)(m_tesselation * m_scale.z / m_scale.x + 0.5f));
            m_originalMesh = Mesh();
            ((WaterMesh*)water)->setMaterial(((MeshMethods*)m_originalMesh)->materialIndex(0));
            m_geometry->ReplaceMesh(water);
        }
        SetCollides(0);
    } else SetCollides(0);
}

// String of the inline functions that wait for a resource.
extern "C" const char lbl_8026A2DC[] = "Blocking on an async load for CRC=%x.\n";

static inline void transform(const float* m, const vector3* from, vector3* to, int count) {
    float m00 = m[0], m10 = m[4], m20 = m[8], m30 = m[12];
    float m01 = m[1], m11 = m[5], m21 = m[9], m31 = m[13];
    float m02 = m[2], m12 = m[6], m22 = m[10], m32 = m[14];
    for (int i = 0; i < count; ++i) {
        const vector3& v = from[i];
        float x = v.x, y = v.y, z = v.z;
        float a = m00 * x + m10 * y + m20 * z + m30;
        float b = m01 * x + m11 * y + m21 * z + m31;
        float c = m02 * x + m12 * y + m22 * z + m32;
        to[i].Set(a, b, c);
    }
}

static inline const matrix4& WorldToObjectOf(const CActor* actor) {
    if (actor->m_oldParts) {
        actor->RecomputeMatrices(actor->m_parent ? actor->m_parent->Refresh() : 0);
        actor->m_oldParts = 0;
    }
    return actor->m_worldToObject;
}

int CWaterActor::HandleCollisionFromActor(CActor&, const CCollision& collision) {
    CMesh* mesh = Mesh();
    if (mesh && mesh->m_kind == 3) {
        vector3 point;
        const float* matrix = WorldToObjectOf(this).M[0];
        const vector3* from = &collision.m_touchPoint;
        transform(matrix, from, &point, 1);
        ((WaterMesh*)mesh)->disturb(point, m_perturbation);
    }
    return 0;
}

// CWaterActor::fn_800D221C, slot 1 of the method table. It stays a plain function: the compiler puts the method table into the
// unit that defines the first virtual function, and retail has the table in another place.
extern "C" const CActor::dynamic_cast_info_type* fn_800EF664() { return &lbl_802A6330; }

CActor* CWaterActor::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CWaterActor(name, className, geometryFileName);
}

CWaterActor::CWaterActor(const char* name, const char* className, const char* geometryFileName)
    : CActor(name, className, geometryFileName) {
    m_originalMesh = 0;
    m_tesselation = 0;
    m_viscosity = 0.0f;
    m_dampening = 0.0f;
    m_initialRipple = 0;
    m_perturbation = 0.0f;
    SetCollision(0.0f, 0);
    SetCollides(0);
}

CWaterActor::~CWaterActor() {
    if (m_originalMesh) {
        CMeshLoader::Unload(m_geometry->m_mesh);
        m_geometry->ReplaceMesh(m_originalMesh);
    }
}

int CWaterActor::ParseProperty(CTextFileParser& parser) {
    return parser.GetProperty(this, lbl_8026A270) || CActor::ParseProperty(parser);
}
