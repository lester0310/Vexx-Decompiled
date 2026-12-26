// Vexx (GJXP51) - CStarField: the stars of the night sky
// Range: 0x801AAA58 - 0x801AAB50 (248 bytes, 4 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x80280B50-0x80280BE8. No function reads it: it shows that the original had this file.
#include "game/backdrop.hpp"

struct CStarField : CBackdrop {};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80280B50[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80280B7C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80280B98[] = "Filename not saved in release builds.";
// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_80280BC0[] = "Blocking on an async load for CRC=%x.\n";

extern const char __vt__10CStarField[];
CStarField* __ct__10CStarFieldFPCcPCcPCc(CStarField* self, const char* name, const char* geometry, const char* parent);
void Initialize__10CStarFieldFv(CStarField* self);

// 0x801AAA58 (72 bytes)
CStarField* Make__10CStarFieldFPCcPCcPCc(const char* name, const char* geometry, const char* parent) {
    return __ct__10CStarFieldFPCcPCcPCc(static_cast<CStarField*>(__nw__FUi(sizeof(CStarField))), name, geometry, parent);
}

// 0x801AAAA0 (68 bytes)
CStarField* __ct__10CStarFieldFPCcPCcPCc(CStarField* self, const char* name, const char* geometry, const char* parent) {
    __ct__9CBackdropFPCcPCcPCc(self, name, geometry, parent);
    self->m_table = __vt__10CStarField;
    Initialize__10CStarFieldFv(self);
    return self;
}

// 0x801AAAE4 (72 bytes)
void __dt__10CStarFieldFv(CStarField* self, int mode) {
    self->m_table = __vt__10CStarField;
    Initialize__10CStarFieldFv(self);
    __dt__9CBackdropFv(self, mode);
}

// 0x801AAB2C (36 bytes)
void Initialize__10CStarFieldFv(CStarField* self) { SetRenderOrder__6CActorFSc(self, 1); }
}
