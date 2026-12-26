// CScreenProxy: retail 0x8008417C..0x800842C8.
#pragma implementation "screen_proxy.hpp"
#include "game/screen_proxy.hpp"
#include "game/property_parser.hpp"
#include "game/level.hpp"

// 0x8008417C
CActor* CScreenProxy::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CScreenProxy(name, className, geometryFileName);
}

// 0x800841C4
CScreenProxy::CScreenProxy(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) {
    Initialize();
}

// 0x80084208: 0x80000 updates it at any distance
void CScreenProxy::Initialize() { AddPublicSetting(static_cast<PublicSettingType>(0x80000)); }

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80262914[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80262940[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026295C[] = "Filename not saved in release builds.";
extern const float lbl_80262984 = 0.0f;  // INFERRED: probably only the space before the list
// The class has no properties of its own.
extern const CProperty MemberProperties__12CScreenProxy[] = {{0, 0, 0, 0}};
}

// 0x8008422C
int CScreenProxy::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__12CScreenProxy)) parsed = 1;
    else if (CActor::ParseProperty(parser)) parsed = 1;
    return parsed;
}

// 0x80084294
void CScreenProxy::Setup() {
    CActor::Setup();
    m_level->m_screenProxy = this;
}

extern "C" {
// String of the inline functions that wait for a resource.
extern const char lbl_80262998[] = "Blocking on an async load for CRC=%x.\n";
}
