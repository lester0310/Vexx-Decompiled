// Water actor, 0x800EF35C - 0x800EF804.
// INFERRED: the file name, from the class.
#include "game/actor.hpp"

// The method table goes on after the one of CMesh (0x802D1D80).
class CWaterMesh : public CMesh {
public:
    virtual void Slot48();
    virtual void SetProperties(const CActor* actor, int columns, int rows);  // 49
    virtual void SetMaterial(int material);                                  // 50
    virtual void Slot51();
    virtual void Slot52();
    virtual void PerturbSurface(const vector3& point, float strength);          // 53: starts a wave
};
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
#pragma implementation
#pragma interface
class CWaterActor : public CActor {
public:
    CWaterActor(const char* name, const char* className, const char* geometryFileName);
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    virtual const dynamic_cast_info_type* dynamic_cast_info() const;  // dynamic_cast_info__11CWaterActorCFv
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
extern CActor::dynamic_cast_info_type m_dynamic_cast_info__6CActor;
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CActor::dynamic_cast_info_type m_dynamic_cast_info__11CWaterActor __attribute__((aligned(8))) = {&m_dynamic_cast_info__6CActor};

// Strings of the inline functions in x_debug.hpp.
extern const char lbl_8026A1B8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026A1E4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026A200[] = "";
extern const char lbl_8026A204[] = "Filename not saved in release builds.";
extern const CProperty MemberProperties__11CWaterActor[] = {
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
            if (m_scale.z > m_scale.x) ((CWaterMesh*)water)->SetProperties(this, (int)(m_tesselation * m_scale.x / m_scale.z + 0.5f), m_tesselation);
            else ((CWaterMesh*)water)->SetProperties(this, m_tesselation, (int)(m_tesselation * m_scale.z / m_scale.x + 0.5f));
            m_originalMesh = Mesh();
            ((CWaterMesh*)water)->SetMaterial(m_originalMesh->GetMaterial(0));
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
        const vector3* from = &collision.m_contact.m_touchPoint;
        transform(matrix, from, &point, 1);
        ((CWaterMesh*)mesh)->PerturbSurface(point, m_perturbation);
    }
    return 0;
}

// CWaterActor::dynamic_cast_info__6CActorCFv, slot 1 of the method table. It stays a plain function: the compiler puts the method table into the
// unit that defines the first virtual function, and retail has the table in another place.
// Name INFERRED (not recovered): describes what the code does.
extern "C" const CActor::dynamic_cast_info_type* dynamic_cast_info__11CWaterActorCFv() { return &m_dynamic_cast_info__11CWaterActor; }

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
    return parser.GetProperty(this, MemberProperties__11CWaterActor) || CActor::ParseProperty(parser);
}
