// Vexx (GJXP51) - distance fog: CFog and the CFogManager base class
// INFERRED: the file name, from the class.
// Address: 0x80125B3C - 0x8012658C, 22 functions.
// Class, method and argument names come from the PS2 build's symbols.

// The CFogManager table is linked from the retail data section, not emitted here.
#pragma interface

// Strings of the inline functions in x_debug.hpp, emitted by this file.
extern const char kDebugStrings[76] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp\0OS HALTED in DebugHalt()\n";

class CTextFileParser;

enum { PROPERTY_END = 0, PROPERTY_FLAGS = 4, PROPERTY_FLOAT = 13 };

struct CProperty {
    const char* name;
    int type;
    int offset;
    int extra;
};

struct color {
    unsigned int value;

    color() {}
    color(unsigned int v) : value(v) {}
};

// Byte views of a color. Each constructor stores in the order that retail does.
struct clamped_color {
    unsigned char r, g, b, a;

    clamped_color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        r = red;
        a = alpha;
        g = green;
        b = blue;
    }
};

struct packed_color {
    unsigned char r, g, b, a;

    packed_color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        a = alpha;
        r = red;
        g = green;
        b = blue;
    }
};

// The parser returns a color with its bytes reversed.
struct reversed_color {
    unsigned char a, b, g, r;

    reversed_color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
};

struct color_arg {
    int value;

    color_arg(int v) : value(v) {}
    color_arg(const color_arg& other) : value(other.value) {}
};

struct vector3 {
    float x, y, z;

    vector3() {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

struct parser_vtable {
    char unused[368];
    short offset;
    short index;
    int (*GetColor)(void*, const char*, color*);
};

struct parser_view {
    parser_vtable* vtable;
};

extern "C" {
void fn_80231544(vector3*);
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser*, void*, const CProperty*);
vector3 color_to_rgb(const color_arg&) __asm__("fn_8022B8E0");
}

static inline float absolute(float value) {
    if (value < 0.0f) {
        value = -value;
    }
    return value;
}

static inline float clamp(float value, float low, float high) {
    return value <= low ? low : (value >= high ? high : value);
}

class CFog {
public:
    static const CProperty MemberProperties[];

    unsigned int m_Flags;
    float m_Thickness;
    float m_Start;
    float m_End;
    color m_Color;
    vector3 m_RGB;
    float m_Rate;
    float m_DesiredStart;
    float m_DesiredEnd;
    float m_DesiredThickness;
    color m_DesiredColor;

    clamped_color ColorFromRGB() const;
    int ParseProperty(CTextFileParser& parser);
    void ApplyDistanceFogSettings() const;
    void Update(float elapsed);
    CFog();
    ~CFog();
    void SetFlags(unsigned int flags);
    void SetThickness(float thickness);
    void SetDesiredThickness(float thickness);
    void SetDistances(float start, float end);
    void SetDesiredDistances(float start, float end);
    void SetColor(float r, float g, float b);
    void SetDesiredColor(color c);
    void SetRed(float r);
    void SetGreen(float g);
    void SetBlue(float b);
    void Apply() const;

private:
    void SetRGBFromColor() {
        m_RGB.Set((m_Color.value >> 24) / 255.0f, ((m_Color.value >> 16) & 0xff) / 255.0f,
                  ((m_Color.value >> 8) & 0xff) / 255.0f);
    }
    void SetColor(const color& c) {
        m_Color = c;
        m_DesiredColor = c;
        SetRGBFromColor();
    }
    // Takes the color back from m_RGB after a channel changed.
    void SetColorFromRGB() {
        fn_80231544(&m_RGB);
        clamped_color packed = ColorFromRGB();
        m_DesiredColor = m_Color = *(color*)&packed;
    }
    float AdjustedEndDistance(float thickness) const {
        float end = m_End;
        if (thickness > 0.01f) {
            end = m_Start + (end - m_Start) / thickness;
        }
        return end;
    }
    void ApplyColor() const;
    void ApplyFlags() const;
    static packed_color Pack(const vector3& v) {
        return packed_color((unsigned char)(int)(v.x * 255.99f), (unsigned char)(int)(v.y * 255.99f),
                            (unsigned char)(int)(v.z * 255.99f), 255);
    }
};

// Signed bytes: retail stores alpha 255 as -1.
struct fog_color {
    signed char r, g, b, a;

    void Set(int red, int green, int blue, int alpha) {
        a = alpha;
        r = red;
        g = green;
        b = blue;
    }
};

class CFogManager {
public:
    float m_Start;
    float m_End;
    float m_Density;
    float m_Scale;
    int m_10, m_14, m_18;
    fog_color m_Color;
    int m_Flag0, m_Flag1, m_Flag2;
    int m_2C;
    float m_30, m_34, m_38, m_3C;
    fog_color m_40;

    CFogManager();
    virtual ~CFogManager();
    virtual void Unknown1() = 0;
    virtual void Unknown2() = 0;
    virtual void Unknown3() = 0;
    virtual void Unknown4() = 0;
    virtual void Unknown5() = 0;
    virtual void Unknown6() = 0;
    virtual void SetRange(float start, float end, float density);
    virtual void SetColor(color c);
    virtual void Post();
};

extern CFogManager* fog_manager __asm__("_g_pFogManager");

// 0x80125B3C (220 bytes)
clamped_color CFog::ColorFromRGB() const {
    int r = (int)(m_RGB.x * 255.99f);
    int g = (int)(m_RGB.y * 255.99f);
    int b = (int)(m_RGB.z * 255.99f);
    return clamped_color(r < 0 ? 0 : r > 255 ? 255 : r,
                         g < 0 ? 0 : g > 255 ? 255 : g,
                         b < 0 ? 0 : b > 255 ? 255 : b, 255);
}

const CProperty CFog::MemberProperties[] = {
    { "f_f", PROPERTY_FLAGS, 0, 0 },
    { "f_t", PROPERTY_FLOAT, 4, 0 },
    { "f_bd", PROPERTY_FLOAT, 8, 0 },
    { "f_ed", PROPERTY_FLOAT, 12, 0 },
    { 0, PROPERTY_END, 0, 0 },
};

// 0x80125C18 (340 bytes)
int CFog::ParseProperty(CTextFileParser& parser) {
    int handled = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, this, MemberProperties) != 0) {
        m_DesiredStart = m_Start;
        m_DesiredEnd = m_End;
        m_DesiredThickness = m_Thickness;
        handled = 1;
    } else {
        color value;
        parser_view* view = (parser_view*)&parser;
        if (view->vtable->GetColor((char*)view + view->vtable->offset, "f_c", &value) != 0) {
            unsigned int bits = value.value;
            reversed_color packed(bits >> 24, bits >> 16, bits >> 8, bits);
            m_Color = *(color*)&packed;
            SetRGBFromColor();
            m_DesiredColor = m_Color;
            handled = 1;
        }
    }
    return handled;
}

// 0x80125D6C (232 bytes)
void CFog::ApplyDistanceFogSettings() const {
    CFogManager* manager = fog_manager;
    if (manager != 0) {
        float clamped = clamp(m_Thickness, 0.0f, 1.0f);
        float thickness = m_Thickness;
        if (clamped == 1.0f || clamped < 0.01f) {
            manager->SetRange(m_Start, m_End, clamped);
        } else {
            manager->SetRange(m_Start, AdjustedEndDistance(thickness), thickness);
        }
    }
}

// 0x80125E54 (796 bytes)
void CFog::Update(float elapsed) {
    const float kTolerance = 0.1f;
    if (m_Start != m_DesiredStart) {
        m_Start += (m_DesiredStart - m_Start) * m_Rate;
        if (absolute(m_Start - m_DesiredStart) <= kTolerance) {
            m_Start = m_DesiredStart;
        }
    }
    if (m_End != m_DesiredEnd) {
        m_End += (m_DesiredEnd - m_End) * m_Rate;
        if (absolute(m_End - m_DesiredEnd) <= kTolerance) {
            m_End = m_DesiredEnd;
        }
    }
    if (m_Thickness != m_DesiredThickness) {
        m_Thickness += (m_DesiredThickness - m_Thickness) * m_Rate;
        if (absolute(m_Thickness - m_DesiredThickness) <= kTolerance) {
            m_Thickness = m_DesiredThickness;
        }
    }
    if ((m_Color.value & ~255) != (m_DesiredColor.value & ~255)) {
        vector3 desired = color_to_rgb(color_arg(m_DesiredColor.value));
        const float kColorTolerance = 0.001f;
        vector3 rgb = m_RGB;
        rgb.x += (desired.x - rgb.x) * m_Rate;
        rgb.y += (desired.y - rgb.y) * m_Rate;
        rgb.z += (desired.z - rgb.z) * m_Rate;
        // Retail tests the red channel three times.
        if (absolute(rgb.x - desired.x) <= kColorTolerance &&
            absolute(rgb.x - desired.x) <= kColorTolerance &&
            absolute(rgb.x - desired.x) <= kColorTolerance) {
            SetColor(m_DesiredColor);
        } else {
            m_RGB = rgb;
            *(packed_color*)&m_Color = Pack(rgb);
        }
    }
}

// Constants of functions that the retail linker removed: CFog::SetRGBFromColor, the
// two color setters, CFog::AdjustedEndDistance and one that follows SetRange.
extern const double kStrippedBias0 = 4503599627370496.0;
extern const float kStrippedMax0 = 255.0f;

// 0x80126170 (164 bytes)
CFog::CFog() : m_Flags(0), m_Thickness(1.0f), m_Start(0.0f), m_End(100.0f) {
    m_DesiredStart = 0.0f;
    m_DesiredEnd = 0.0f;
    m_DesiredThickness = 0.0f;
    m_Rate = 0.06f;
    m_RGB.Set(1.0f, 1.0f, 1.0f);
    SetColorFromRGB();
}

// 0x80126214 (40 bytes)
CFog::~CFog() {}

// 0x8012623C (8 bytes)
void CFog::SetFlags(unsigned int flags) { m_Flags = flags; }

// 0x80126244 (12 bytes)
void CFog::SetThickness(float thickness) {
    m_Thickness = thickness;
    m_DesiredThickness = thickness;
}

// 0x80126250 (8 bytes)
void CFog::SetDesiredThickness(float thickness) { m_DesiredThickness = thickness; }

// 0x80126258 (20 bytes)
void CFog::SetDistances(float start, float end) {
    m_Start = start;
    m_End = end;
    m_DesiredStart = start;
    m_DesiredEnd = end;
}

// 0x8012626C (12 bytes)
void CFog::SetDesiredDistances(float start, float end) {
    m_DesiredStart = start;
    m_DesiredEnd = end;
}

// 0x80126278 (92 bytes)
void CFog::SetColor(float r, float g, float b) {
    m_RGB.Set(r, g, b);
    SetColorFromRGB();
}

extern const double kStrippedBias1 = 4503599627370496.0;
extern const float kStrippedMax1 = 255.0f;
extern const double kStrippedBias2 = 4503599627370496.0;
extern const float kStrippedMax2 = 255.0f;

// 0x801262D4 (12 bytes)
void CFog::SetDesiredColor(color c) { m_DesiredColor = c; }

// 0x801262E0 (100 bytes)
void CFog::SetRed(float r) {
    m_RGB.Set(r, m_RGB.y, m_RGB.z);
    SetColorFromRGB();
}

// 0x80126344 (92 bytes)
void CFog::SetGreen(float g) {
    m_RGB.Set(m_RGB.x, g, m_RGB.z);
    SetColorFromRGB();
}

// 0x801263A0 (92 bytes)
void CFog::SetBlue(float b) {
    m_RGB.Set(m_RGB.x, m_RGB.y, b);
    SetColorFromRGB();
}

inline void CFog::ApplyFlags() const {
    CFogManager* manager = fog_manager;
    if (manager != 0) {
        unsigned int flags = m_Flags;
        manager->m_Flag0 = flags & 1;
        manager->m_Flag1 = (flags >> 1) & 1;
        manager->m_Flag2 = (flags >> 2) & 1;
    }
}

inline void CFog::ApplyColor() const {
    CFogManager* manager = fog_manager;
    if (manager != 0) {
        manager->SetColor(m_Color);
    }
}

// 0x801263FC (140 bytes)
void CFog::Apply() const {
    ApplyFlags();
    ApplyDistanceFogSettings();
    ApplyColor();
}

extern const float kStrippedDistance[3] = { 0.01f, 0.0f, 1.0f };

// 0x80126488 (136 bytes)
CFogManager::CFogManager() {
    m_Start = 0.0f;
    m_End = 0.0f;
    m_Density = 0.0f;
    m_Scale = 0.0f;
    m_Color.Set(0, 0, 0, -1);
    m_Flag0 = 0;
    m_Flag1 = 0;
    m_Flag2 = 0;
    m_2C = 0;
    m_30 = 0.0f;
    m_34 = 0.0f;
    m_38 = 0.0f;
    m_3C = 0.0f;
    m_40.Set(0, 0, 0, -1);
    m_10 = 0;
    m_14 = 0;
    m_18 = 0;
}

// 0x80126510 (56 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CFogManager::SetRange(float start, float end, float density) {
    m_Start = start;
    m_End = end;
    m_Density = density;
    float scale = start != end ? 1.0f / (end - start) : 0.0f;
    m_Scale = scale;
}

extern const float kStrippedOne = 1.0f;

// 0x80126548 (12 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CFogManager::SetColor(color c) { *(color*)&m_Color = c; }

// 0x80126554 (4 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CFogManager::Post() {}

// 0x80126558 (52 bytes)
CFogManager::~CFogManager() {}
