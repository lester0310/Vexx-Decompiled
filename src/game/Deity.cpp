// Deity, 0x800DDBA4 - 0x800DDCA0.
// INFERRED: the file name, from the class.
#pragma implementation "deity.hpp"
#include "game/deity.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80268764[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80268790[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802687AC[] = "Filename not saved in release builds.";

void SetDeity__6CLevelFP6CDeity(CLevel*, CDeity*);
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__6CActor;
}

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CActor::dynamic_cast_info_type CDeity::m_dynamic_cast_info __attribute__((aligned(8))) = {&m_dynamic_cast_info__6CActor};

// Name INFERRED (not recovered): describes what the code does.
const CActor::dynamic_cast_info_type* CDeity::dynamic_cast_info() const { return &m_dynamic_cast_info; }

CDeity::CDeity(const char* name, const char* className) : CActor(name, className, 0) { SetRendered(0); }

int CDeity::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (m_properties.ParseProperty(parser) || CActor::ParseProperty(parser)) found = 1;
    return found;
}

void CDeity::HandleBeingAddedToLevel() {
    SetDeity__6CLevelFP6CDeity(m_level, this);
    AddPublicSetting(static_cast<PublicSettingType>(0x80000));
}

extern "C" {
// A constant that no function here reads: it belongs to a function that the original linker removed.
extern const float lbl_802687D4[] = {0.0f};
// String of the inline functions that wait for a resource.
extern const char lbl_802687D8[] = "Blocking on an async load for CRC=%x.\n";
}
