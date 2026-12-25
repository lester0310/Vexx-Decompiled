// Vexx (GJXP51) - Enemy that clings to the player: distances and properties
// Range: 0x801D5494 - 0x801D55D8 (324 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x80284E40-0x80284E50, so the constants must stay literals.
#include "game/enemies_goobeast.hpp"

extern "C" {
// 0x801D5494 (128 bytes)
void fn_801D5494(int start, unsigned short priority) {
    if (priority != 65535 || !start)
        return;
    lbl_8031EBFC = 0;
    lbl_8031EC00 = Square(4.0f);
    DISTANCE_SQRD_TO_EVADE__24_unnamed_HobbleTrod_cpp_ = Square(3.0f);
    MIN_SAFE_DISTANCE_SQRD__24_unnamed_HobbleTrod_cpp_ = Square(4.0f);
    DISTANCE_SQRD_TO_APPROACH__24_unnamed_HobbleTrod_cpp_ = Square(5.0f);
    lbl_8031EC10 = Square(10.0f);
}

// 0x801D5514 (12 bytes)
const void* ModeTable__11CHobbleTrodCFv() {
    return m_ModeTable__11CHobbleTrod;
}

// 0x801D5520 (80 bytes)
void __dt__11CHobbleTrodFv(ClingerTable* self, int mode) {
    self->table = __vt__11CHobbleTrod;
    destroyPointer(&self->joint, 2);
    destroyCreature(self, mode);
}

// 0x801D5570 (104 bytes)
int ParseProperty__11CHobbleTrodFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__11CHobbleTrod))
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser))
        parsed = 1;
    return parsed;
}
}
