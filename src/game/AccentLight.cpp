// Vexx (GJXP51) - CAccentLight: a light that stays at a place relative to the camera
// Range: 0x8015EFA4 - 0x8015F358 (948 bytes, 6 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80275940-0x80275A80, so the constants must stay literals.
// Class and function names are from the PS2 build. Member names are descriptive.
#include "game/light.hpp"
#include "game/level.hpp"

struct Color {
    unsigned char r, g, b, a;

    Color(unsigned char newR, unsigned char newG, unsigned char newB, unsigned char newA) {
        a = newA;
        r = newR;
        g = newG;
        b = newB;
    }
};

struct CProperty {
    const char* m_name;
    int m_kind;
    int m_offset;
    const float* m_scale;
};

class CTextFileParser {
public:
    int GetProperty(void* object, const CProperty* properties);
};

class CJinxedGame {
public:
    char unknown0[352];
    int m_showsLights;  // 352. INFERRED
};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80275940[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027596C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80275988[] = "Filename not saved in release builds.";
extern const char lbl_802759B0[] = "";

extern CJinxedGame* _g_JinxedGame;
void LogWarning__5CGameFPCce(CJinxedGame*, const char* format, ...);
float x_1oversqrt__Ff(float);
}

class CAccentLight : public CLight {
public:
    // INFERRED: the template. GCC would keep a separate copy of a plain inline constructor next to the method table, and retail has none. The PS2 build has the
    // ordinary constructor. A port should use that: CAccentLight(const char* name, const char* className, const char* geometryFileName).
    template <class Name>
    CAccentLight(Name name, Name className, Name geometryFileName) : CLight(name, className, geometryFileName) {
        fn_8015F238();
        m_flags = kStatic | kAccent;
    }
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Setup();
    virtual ~CAccentLight();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    void fn_8015F238();  // sets the members to 0

    static const CProperty MemberProperties[];

    vector3 m_direction;  // 728: from the camera; properties "CameraOffsetX" to "CameraOffsetZ"
    vector3 m_offset;     // 740: the same, far away
};

// 0x8015EFA4 (280 bytes)
void CAccentLight::Update(float time) {
    CActor* camera = m_level->Camera(0);
    if (camera == 0) return;

    vector3 position = camera->WorldDirection(m_offset);
    position += camera->m_position;
    SetPosition(position);

    if (_g_JinxedGame->m_showsLights) {
        // What drew this red line is not in the game any more.
        vector3 end = camera->WorldDirection(m_direction);
        end += camera->m_position;
        ::Color red(255, 0, 0, 255);
    }
    CLight::Update(time);
}

// Scales a very short vector up before the second try. Returns 0 when there is no direction.
static inline int Normalize(vector3& v, float square) {
    float scale;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v *= scale;
        return 1;
    }
    float bigX = v.x * 1e6f;
    float bigY = v.y * 1e6f;
    float bigZ = v.z * 1e6f;
    square = bigX * bigX + bigY * bigY + bigZ * bigZ;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v.Set(bigX * scale, bigY * scale, bigZ * scale);
        return 1;
    }
    return 0;
}

// 0x8015F0BC (380 bytes)
void CAccentLight::Setup() {
    if (m_direction.LengthSquared() < 0.001f)
        LogWarning__5CGameFPCce(_g_JinxedGame, "Accent light offset too small.");
    else
        Normalize(m_direction, m_direction.LengthSquared());
    m_offset = m_direction;
    m_offset *= 1000.0f;
    SetScale(1e6f, 1e6f, 1e6f);
    CActor::Setup();
}

const CProperty CAccentLight::MemberProperties[] = {
    {"CameraOffsetX", 13, 728, 0},
    {"CameraOffsetY", 13, 732, 0},
    {"CameraOffsetZ", 13, 736, 0},
    {0, 0, 0, 0},
};

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_80275A54[] = "Blocking on an async load for CRC=%x.\n";

// 0x8015F238 (28 bytes)
void CAccentLight::fn_8015F238() {
    vector3& direction = m_direction;
    direction.x = direction.y = direction.z = 0.0f;
}

// 0x8015F254 (48 bytes)
CAccentLight::~CAccentLight() {}

// 0x8015F284 (108 bytes)
CActor* CAccentLight::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CAccentLight(name, className, geometryFileName);
}

// 0x8015F2F0 (104 bytes)
int CAccentLight::ParseProperty(CTextFileParser& parser) {
    int isParsed = 0;
    if (parser.GetProperty(this, MemberProperties))
        isParsed = 1;
    else if (CLight::ParseProperty(parser))
        isParsed = 1;
    return isParsed;
}
