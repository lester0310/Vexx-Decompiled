// Vexx (GJXP51) - CMascotInventory: the items that the player has
// Range: 0x801EB928 - 0x801EB9D8 (176 bytes, 3 functions)
// Built with -mps-float.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

extern "C" {
extern const int lbl_802D0B28[];
void fn_80102474(CMascotInventory*, int);
void fn_801024FC(CMascotInventory*, int);
void fn_8010254C(CMascotInventory*, int, int);
void fn_801EB9A0(CMascotInventory*);
void fn_801EF3EC(int, int);

// 0x801EB928 (72 bytes)
CMascotInventory* sym_ct__16CMascotInventoryFv(CMascotInventory* self) {
    fn_80102474(self, 1);
    self->table = lbl_802D0B28;
    fn_801EB9A0(self);
    return self;
}

// 0x801EB970 (48 bytes)
void fn_801EB970(CMascotInventory* self, int mode) {
    self->table = lbl_802D0B28;
    fn_801024FC(self, mode);
}

// 0x801EB9A0 (56 bytes)
void fn_801EB9A0(CMascotInventory* self) {
    fn_8010254C(self, 1, self->last - self->first >> 3);
}
}
