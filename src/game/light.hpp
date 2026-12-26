#ifndef GAME_LIGHT_HPP
#define GAME_LIGHT_HPP

// CLight: a light of a level, on the shared CActor.
// Class and function names are from the PS2 build. Member names are descriptive, or from the property names in the level files.
#pragma interface  // Light.cpp writes the method table

#include "game/actor.hpp"
#include "game/property_parser.hpp"

// Their small functions are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "light_inlines"
struct fcolor3 {
    float r, g, b;

    fcolor3() {}
    fcolor3(float red, float green, float blue) : r(red), g(green), b(blue) {}
    void Set(float red, float green, float blue) {
        r = red;
        g = green;
        b = blue;
    }
    float Sum() const { return r + g + b; }
};

struct vector4 {
    float x, y, z, w;

    vector4() {}
    vector4(float newX, float newY, float newZ, float newW) : x(newX), y(newY), z(newZ), w(newW) {}
    vector4(const vector3& v, float newW) : x(v.x), y(v.y), z(v.z), w(newW) {}
    vector4(const vector3& v) : x(v.x), y(v.y), z(v.z), w(1.0f) {}
    vector4(const fcolor3& color) : x(color.r), y(color.g), z(color.b), w(1.0f) {}
    void Set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
    void Clear() { x = y = z = w = 0.0f; }
    void Assign(const vector3& v, float newW) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = newW;
    }
    void operator+=(const vector4& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        w += v.w;
    }
    void operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        w *= scale;
    }
    float LengthSquared() const { return x * x + y * y + z * z + w * w; }
};
#pragma interface

class CLight : public CActor {
public:
    // INFERRED: the names, from the functions that make the lights
    enum Flag { kStatic = 1, kDynamic = 2, kPoint = 4, kSun = 8, kAmbient = 32, kAccent = 64, kDirectional = 128, kDynamicOnly = 256 };

    CLight(const char* name, const char* className, const char* geometryFileName);
    virtual void Update(float time);                       // 2
    virtual int ParseProperty(CTextFileParser& parser);    // 46
    virtual float Strength() const;                        // 61
    virtual void SetStrength(float strength);              // 62
    virtual fcolor3 Color() const;                         // 63
    virtual void SetColor(const fcolor3& color);           // 64
    virtual ~CLight();                                     // 91

    static CLight* MakeStaticPointLight(const char* name, const char* className, const char* geometryFileName);
    static CLight* MakeAccentLight(const char* name, const char* className, const char* geometryFileName);
    static CLight* MakeAmbientLight(const char* name, const char* className, const char* geometryFileName);
    static CLight* MakeStaticSun(const char* name, const char* className, const char* geometryFileName);
    static CLight* MakeDynamicPointLight(const char* name, const char* className, const char* geometryFileName);
    static CLight* MakeDynamicDirectionalLight(const char* name, const char* className, const char* geometryFileName);
    void Initialize();
    void CalculateColors();  // INFERRED: the name

    static const CProperty MemberProperties[];

    int m_status;             // 616. INFERRED
    int m_flags;              // 620: Flag
    int m_sunType;            // 624
    fcolor3 m_shownColor;     // 628: the color times the intensity
    fcolor3 m_shownSpecular;  // 640
    float m_intensity;        // 652: property "LightIntensity"
    float m_distance;         // 656
    float m_lightRadius;      // 660
    float unknown664;
    int m_isDynamicOnly;      // 668
    vector4 m_nearest;        // 672: the relative place and the square of the distance
    vector4 m_shown;          // 688: the place and the square of the reach
    fcolor3 m_color;          // 704
    fcolor3 m_specular;       // 716
};

// Only used in place: the name keeps the compiler from writing a separate copy.
#pragma interface "light_inlines"
inline void CLight::CalculateColors() {
    float scale = m_intensity;
    m_shownColor.r = m_color.r * scale;
    m_shownColor.g = m_color.g * scale;
    m_shownColor.b = m_color.b * scale;
    m_shownSpecular.r = m_specular.r * scale;
    m_shownSpecular.g = m_specular.g * scale;
    m_shownSpecular.b = m_specular.b * scale;
}
#pragma interface

#endif
