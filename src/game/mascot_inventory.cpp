// Vexx (GJXP51) - CMascotInventory: the items that the player has
// Range: 0x801EB928 - 0x801EB9D8 (176 bytes, 3 functions)
// Built with -mps-float.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

extern "C" {
extern const int __vt__16CMascotInventory[];
void __ct__10CInventoryFi(CMascotInventory*, int);
void __dt__10CInventoryFv(CMascotInventory*, int);
void Clear__10CInventoryFii(CMascotInventory*, int, int);
void ClearInventory__16CMascotInventoryFv(CMascotInventory*);
void fn_801EF3EC(int, int);

// 0x801EB928 (72 bytes)
CMascotInventory* sym_ct__16CMascotInventoryFv(CMascotInventory* self) {
    __ct__10CInventoryFi(self, 1);
    self->table = __vt__16CMascotInventory;
    ClearInventory__16CMascotInventoryFv(self);
    return self;
}

// 0x801EB970 (48 bytes)
void __dt__16CMascotInventoryFv(CMascotInventory* self, int mode) {
    self->table = __vt__16CMascotInventory;
    __dt__10CInventoryFv(self, mode);
}

// 0x801EB9A0 (56 bytes)
void ClearInventory__16CMascotInventoryFv(CMascotInventory* self) {
    Clear__10CInventoryFii(self, 1, self->last - self->first >> 3);
}
}
