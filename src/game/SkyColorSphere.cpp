// Vexx (GJXP51) - CSkyColorSphere: the sphere with the colours of the sky; its picture moves with the time of the day
// Range: 0x801AA6D8 - 0x801AAA58 (896 bytes, 5 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x80280A38-0x80280B50, so the constants must stay literals.
#pragma implementation "sky_color_sphere.hpp"
#include "game/sky_color_sphere.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802806A8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802806D4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802806F0[] = "Filename not saved in release builds.";
extern const char lbl_80280718[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_80280740[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028076C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80280788[] = "Filename not saved in release builds.";
extern const char lbl_802807B0[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_802807D8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80280804[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80280820[] = "Filename not saved in release builds.";
extern const char lbl_80280848[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_80280870[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028089C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802808B8[] = "Filename not saved in release builds.";
extern const char lbl_802808E0[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_80280908[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80280934[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80280950[] = "Filename not saved in release builds.";
extern const char lbl_80280978[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_802809A0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802809CC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802809E8[] = "Filename not saved in release builds.";
extern const char lbl_80280A10[] = "Blocking on an async load for CRC=%x.\n";
}

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80280A38[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80280A64[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80280A80[] = "Filename not saved in release builds.";

}

struct GameTime {
    float m_second;
    int m_minute;
    int m_hour;
    int m_day;
};
// The part of the clock that this file uses
class CGeneralClock {
public:
    int m_hoursPerDay;
    int m_minutesPerHour;
    int m_secondsPerMinute;
    int unknown12;
    GameTime m_time;       // 16

    int SecondsPerDay() const { return m_secondsPerMinute * m_minutesPerHour * m_hoursPerDay; }
};
struct MaterialSlot {
    float value;
    int id;                // 4: the number of the material in the manager
    int unknown8[2];
};
struct MaterialSlots {
    int m_allocator;
    MaterialSlot* m_first;
    MaterialSlot* m_last;
    MaterialSlot* m_limit;

    unsigned int Count() const { return m_last - m_first; }
};
// The parts of a mesh without a skeleton that this file uses. static_mesh.hpp has the whole classes.
struct CStaticMeshResource {
    int m_names[4];
    MaterialSlots m_slots; // 16
};
class CStaticMeshBase : public CMesh {
public:
    CStaticMeshResource* m_resource;  // 92
};

struct CTextureStage {
    char unknown0[20];
    short m_hasTransform;  // 20. INFERRED
    short unknown22[5];
    float m_matrix[6];     // 32: two rows; the last value of each row moves the picture
};
struct CShader {
    char unknown0[68];
    float m_blend;         // 68. INFERRED
};
struct CRenderStage {
    char unknown0[8];
    short m_kind;          // 8
    CShader* m_shader;     // 12
};
class CMaterialManager {
public:
    char unknown0[12620];
    // 12620: table of virtual functions
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void OverrideShaderOnSkybox(int material);
};

extern "C" {
extern CMaterialManager* _g_pMaterialManager;
CTextureStage* GetBaseTextureStageFromMaterial__16CMaterialManagerCFiii(CMaterialManager*, int material, int stage, int number);
CRenderStage* GetBaseRenderStageFromMaterial__16CMaterialManagerCFii(CMaterialManager*, int material, int stage);
float x_ceil__Ff(float);
}

// 0x801AA6D8 (168 bytes)
void CSkyColorSphere::Setup() {
    CActor::Setup();
    CMesh* mesh = Mesh();
    if (mesh != 0) {
        mesh->SetShadowType(0);
        CStaticMeshResource* resource = static_cast<CStaticMeshBase*>(mesh)->m_resource;
        if (resource != 0) {
            MaterialSlots& slots = resource->m_slots;
            if (slots.Count() != 0)
                _g_pMaterialManager->OverrideShaderOnSkybox(slots.m_first->id);
        }
    }
    SetScale(195.0f, 195.0f, 195.0f);
}

// One value for each hour of the day
struct Curve { float samples[24]; };

extern "C" {
extern const Curve lbl_80280AAC = {{1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.2f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.2f, 0.5f, 1.0f, 1.0f}};

}

// 0x801AA780 (552 bytes): moves the picture of the sky, and blends the night in, with the time of the day.
void CSkyColorSphere::Update(float) {
    CMesh* mesh = Mesh();
    if (mesh == 0) return;
    if (Mesh()->m_kind != 1) return;

    MaterialSlots& slots = static_cast<CStaticMeshBase*>(mesh)->m_resource->m_slots;
    if (slots.Count() == 0) return;

    CGeneralClock* clock = m_level->m_clock;
    int material = slots.m_first->id;
    const GameTime& time = clock->m_time;
    float seconds = time.m_second;
    float passed = (float)(clock->m_secondsPerMinute * (time.m_minute + clock->m_minutesPerHour * time.m_hour));
    float phase = (seconds + passed) / (float)clock->SecondsPerDay();

    CTextureStage* texture = GetBaseTextureStageFromMaterial__16CMaterialManagerCFiii(_g_pMaterialManager, material, 0, 0);
    float offset = phase + 0.5f;
    texture->m_hasTransform = 1;
    texture->m_matrix[5] = 0.0f;
    texture->m_matrix[1] = 0.0f;
    texture->m_matrix[0] = 0.0f;
    texture->m_matrix[4] = offset;

    Curve curve = lbl_80280AAC;
    float sample = phase * 23.999f;
    float whole = x_ceil__Ff(sample);
    float part = sample - whole;
    int hour = (int)whole;
    if (hour > 23)
        hour = 23;
    float from = curve.samples[hour];
    float to = curve.samples[(hour + 1) % 24];
    float blend = part * (to - from) + from;

    CRenderStage* stage = GetBaseRenderStageFromMaterial__16CMaterialManagerCFii(_g_pMaterialManager, material, 0);
    if (stage->m_kind > 1) {
        CShader* shader = stage->m_shader;
        if (shader != 0)
            shader->m_blend = blend;
    }
}

// 0x801AA9A8 (72 bytes)
CActor* CSkyColorSphere::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CSkyColorSphere(name, className, geometryFileName);
}

// 0x801AA9F0 (68 bytes)
CSkyColorSphere::CSkyColorSphere(const char* name, const char* className, const char* geometryFileName) : CBackdrop(name, className, geometryFileName) {
    Initialize();
}

// 0x801AAA34 (36 bytes)
void CSkyColorSphere::Initialize() { SetRenderOrder(2); }

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_80280B24[] = "Blocking on an async load for CRC=%x.\n";
