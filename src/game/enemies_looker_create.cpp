// Vexx (GJXP51) - Enemy that turns its head: creation
// Range: 0x801DD5FC - 0x801DD6F4 (248 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80285C48-0x80285C60, so the constants must stay literals.
#include "game/enemies_stalkers.hpp"

extern "C" {
// 0x801DD5FC (248 bytes)
LookerTable* __ct__6CSharkFPCcPCcPCc(int type, int name, int file) {
    return ConstructLooker(static_cast<LookerTable*>(operator new(sizeof(LookerTable))), type, name, file);
}
}
