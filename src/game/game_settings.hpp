#ifndef GAME_GAME_SETTINGS_HPP
#define GAME_GAME_SETTINGS_HPP
// CGameSettings: the settings of the game with their first values. Only the types are known. GameSettings.cpp writes the class table.
#pragma interface

struct FloatRange {
    float low, high;
};

class CGameSettings {
public:
    float unknown0;
    int unknown4;
    int unknown8;
    int unknown12;
    unsigned char unknown16;
    int unknown20, unknown24, unknown28;
    float unknown32, unknown36, unknown40;
    FloatRange unknown44, unknown52;
    unsigned char unknown60;
    float unknown64, unknown68, unknown72;
    int values[8];                  // 76
    CGameSettings();
    // 108: table of virtual functions
    virtual ~CGameSettings();
    virtual int Value(int index) const;
private:
    void ResetFirstPart();
};

#endif
