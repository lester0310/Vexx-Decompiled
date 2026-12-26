// Vexx (GJXP51) - CStarField: the stars of the night sky
// Range: 0x801AAA58 - 0x801AAB50 (248 bytes, 4 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x80280B50-0x80280BE8. No function reads it: it shows that the original had this file.
#pragma implementation "star_field.hpp"
#include "game/star_field.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80280B50[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80280B7C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80280B98[] = "Filename not saved in release builds.";
// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_80280BC0[] = "Blocking on an async load for CRC=%x.\n";

}

// 0x801AAA58 (72 bytes)
CActor* CStarField::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CStarField(name, className, geometryFileName);
}

// 0x801AAAA0 (68 bytes)
CStarField::CStarField(const char* name, const char* className, const char* geometryFileName) : CBackdrop(name, className, geometryFileName) {
    Initialize();
}

// 0x801AAAE4 (72 bytes)
CStarField::~CStarField() { Initialize(); }

// 0x801AAB2C (36 bytes)
void CStarField::Initialize() { SetRenderOrder(1); }
