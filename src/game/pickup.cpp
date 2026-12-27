// Vexx (GJXP51) - CPickup: an actor that can be picked up
// Range: 0x800E24D8 - 0x800E25E4. Class and method names are from the PS2 build.
#pragma implementation "pickup.hpp"
#include "game/pickup.hpp"
#include "game/property_parser.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80268CB8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80268CE4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80268D00[] = "Filename not saved in release builds.";
extern const char lbl_80268D28[] = "";
}

CActor* CPickup::Make(const char* name, const char* className, const char* geometryFileName) { return new CPickup(name, className, geometryFileName); }

// Name INFERRED (not recovered): describes what the code does.
CPickup::CPickup(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) { Initialize(); }

// Name INFERRED (not recovered): describes what the code does.
void CPickup::Initialize() {
    m_kinds |= kCanBePickedUp;
    m_onlyTouches = kCanPickUp;
}

// The class has no properties of its own.
extern "C" const CProperty MemberProperties__7CPickup[] = {
    {0, 0, 0, 0},
};

// Name INFERRED (not recovered): describes what the code does.
int CPickup::ParseProperty(CTextFileParser& parser) {
    int isKnown = 0;
    if (parser.GetProperty(this, MemberProperties__7CPickup))
        isKnown = 1;
    else if (CActor::ParseProperty(parser))
        isKnown = 1;
    return isKnown;
}

// String of the inline functions that wait for a resource.
extern "C" const char lbl_80268D3C[] = "Blocking on an async load for CRC=%x.\n";
