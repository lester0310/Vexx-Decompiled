#ifndef GAME_JINXED_GAME_SETTINGS_HPP
#define GAME_JINXED_GAME_SETTINGS_HPP
// CJinxedGameSettings: the first values of the settings of Vexx. INFERRED: the name of the class. JinxedGame.cpp writes the class table; the destructor is
// in engine_audio_containers_suite.cpp. The file that includes this needs CGameSettings first.
#pragma interface

class CJinxedGameSettings : public CGameSettings {
public:
    CJinxedGameSettings();
    virtual ~CJinxedGameSettings();
    virtual int Value(int index) const;
};

// Retail has no separate copy of this function
#pragma interface "jinxed_game_settings_inlines"
inline CJinxedGameSettings::CJinxedGameSettings() {
    unknown4 = 25;
    unknown8 = 20;
    unknown12 = 8000;
    unknown16 = 64;
    unknown20 = 0x10000000;
    skipLoadingScreen = 0;
    unknown32 = 60.0f;
    unknown36 = 45.0f;
    unknown40 = 55.0f;
    unknown52 = 13.0f;
    unknown56 = 15.0f;
    unknown76 = 0;
    unknown80 = 0;
    unknown84 = 0;
    unknown88 = 1;
    unknown92 = 2;
    unknown96 = 0;
    unknown100 = 4;
    unknown104 = 3;
    rumbleIntensity = 1.0f;
}
#pragma interface

#endif
