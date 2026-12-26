// Vexx (GJXP51) - CHostInfo: the machine that the game runs on - its name, language and video signal
// INFERRED: the file name, from the class.
// Range: 0x80044B68 - 0x80044D24.
#include "game/settings_and_files_types.hpp"

#pragma interface

class CHostInfo {
public:
    int host;
    unsigned char hostMask;         // 4
    const char* hostName;           // 8
    x_std::string initialGameFile;  // 12
    int language;                   // 16
    CHostInfo();
    ~CHostInfo();
    const char* FileNameForInitialGameLoad();
    void DetermineHostName();
    void DetermineLanguage();
    static int HostBit(int host) { return host ? 1 << (host - 1) : 0; }
};

extern "C" {
int OSGetLanguage();                          // OSGetLanguage

extern const char lbl_80259B28[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80259B54[] = "OS HALTED in DebugHalt()\n";
}

CHostInfo::CHostInfo() {
    DetermineHostName();
    hostMask = HostBit(host);
    DetermineLanguage();
}

CHostInfo::~CHostInfo() {}

const char* CHostInfo::FileNameForInitialGameLoad() {
    initialGameFile = "Game.txt";
    return initialGameFile.c_str();
}

void CHostInfo::DetermineHostName() {
    host = 3;
    hostName = "GC";
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CHostInfo::DetermineLanguage() {
    language = 1;
    switch (OSGetLanguage()) {
    case 0: language = 1; break;
    case 1: language = 4; break;
    case 2: language = 3; break;
    case 3: language = 6; break;
    case 4: language = 7; break;
    case 5: language = 1; break;
    }
}

extern "C" int VideoSignal__9CHostInfoCFv() { return 1; }

extern "C" {
// A constant that no function here reads: it belongs to a function that the original linker removed.
extern const float lbl_80259B80 = 0.1f;
}
