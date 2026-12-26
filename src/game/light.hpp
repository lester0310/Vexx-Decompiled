#ifndef GAME_LIGHT_HPP
#define GAME_LIGHT_HPP

// CLight: a light of a level, on the shared CActor. The functions are in light_manager.cpp, which has an older form of the class.
// Class and function names are from the PS2 build. Member names are descriptive, or from the property names in the level files.
#pragma interface

#include "game/actor.hpp"

struct fcolor3 {
    float r, g, b;
};

class CLight : public CActor {
public:
    // INFERRED: the names, from the functions that make the lights
    enum Flag { kStatic = 1, kDynamic = 2, kPoint = 4, kSun = 8, kAmbient = 32, kAccent = 64, kDirectional = 128 };

    CLight(const char* name, const char* className, const char* geometryFileName);
    virtual void Update(float time);                       // 2
    virtual int ParseProperty(CTextFileParser& parser);    // 46
    virtual float Strength() const;                        // 61
    virtual void SetStrength(float strength);              // 62
    virtual fcolor3 Color() const;                         // 63
    virtual void SetColor(const fcolor3& color);           // 64
    virtual ~CLight();                                     // 91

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
    float m_nearest[4];       // 672: the relative place and the square of the distance
    float m_shown[4];         // 688: the place and the square of the reach
    fcolor3 m_color;          // 704
    fcolor3 m_specular;       // 716
};

#endif
