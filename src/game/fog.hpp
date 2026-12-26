#ifndef GAME_FOG_HPP
#define GAME_FOG_HPP
// CFog: the fog of a level (52 bytes). Its functions are in fog.cpp, which has its own form with the color classes.
// Class and function names are from the PS2 build. INFERRED: the names of the fields.
class CFog {
public:
    CFog() __asm__("__ct__4CFogFv");
    int ParseProperty(class CTextFileParser& parser);

    unsigned int m_flags;           // 0
    float m_thickness;              // 4
    float m_nearest;                // 8
    float m_farthest;               // 12
    unsigned int m_packedColor;     // 16: one byte for each part
    float m_red, m_green, m_blue;   // 20
    float m_rate;                   // 32: how fast the values below are reached
    float m_desiredNearest;         // 36
    float m_desiredFarthest;        // 40
    float m_desiredThickness;       // 44
    unsigned int m_desiredColor;    // 48

    void SetFlags(unsigned int flags);
    void SetDesiredDistances(float nearest, float farthest);
    void SetDesiredThickness(float thickness);
    void SetDesiredColor(struct color color);
    void SetThickness(float thickness);
    void SetDistances(float nearest, float farthest);
    void SetNearest(float nearest) { SetDistances(nearest, m_farthest); }
    void SetFarthest(float farthest) { SetDistances(m_nearest, farthest); }
    void SetColor(float red, float green, float blue);
    void SetGray(float gray) { SetColor(gray, gray, gray); }
    float Gray() const { return m_red; }
    void SetRed(float red);
    void SetGreen(float green);
    void SetBlue(float blue);
};
#endif
