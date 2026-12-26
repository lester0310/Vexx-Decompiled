// Vexx (GJXP51) - CGameSettings: the settings that the level files and the host can change
// INFERRED: the file name, from the class.
// Range: 0x80044A4C - 0x80044B68.
#include "game/settings_and_files_types.hpp"

#pragma implementation "game_settings.hpp"
#include "game/game_settings.hpp"
extern "C" {
// Strings of the inline functions in the shared headers. The code that used them is gone, but retail keeps one copy for each source file.
extern const char lbl_80259A5C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80259A88[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80259AA4[] = "Filename not saved in release builds.";
}

#pragma interface "game_settings_inlines"
// INFERRED: the name and the split. Retail loads these constants late, as in an inline function.
inline void CGameSettings::ResetFirstPart() {
    unknown0 = 1.0f;
    unknown4 = 15;
    unknown8 = 0;
    unknown12 = 0;
    unknown16 = 0;
    unknown20 = 0;
    unknown24 = 0;
    unknown28 = 0;
    unknown32 = 1e28f;
    unknown36 = 1e28f;
    unknown40 = 1e28f;
    unknown44.low = 15.0f;
    unknown44.high = 25.0f;
    unknown52.low = 20.0f;
    unknown52.high = 25.0f;
}

#pragma interface

CGameSettings::CGameSettings() {
    ResetFirstPart();
    unknown60 = 0;
    unknown64 = 40.0f;
    unknown68 = 8.94f;
    unknown72 = 1.0f;
    fill_Pi_i___5x_stdFPiPiRCi(values, values + 8, 0);
}

extern "C" {
extern const char lbl_80259AE8[] = "Blocking on an async load for CRC=%x.\n";
// Constants that no function here reads: they belong to a function that the original linker removed.
extern const float lbl_80259B10[] = {1.0f, 15.0f, 25.0f, 20.0f, 25.0f, 1.0f};
}

CGameSettings::~CGameSettings() {}

// 0x80044B58. INFERRED: the name; it is still Value__13CGameSettingsCFiPCc in symbols.txt
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CGameSettings::Value(int index) const { return values[index]; }
