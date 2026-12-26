// Vexx (GJXP51) - CMascotInventory: the items that the player has
// INFERRED: the file name, from the class.
// Range: 0x801EB928 - 0x801EB9D8 (176 bytes, 3 functions). Owns the method table at 0x802D0B28 (40 bytes), which the compiler makes.
// Built with -mps-float.
#include "game/history_types.hpp"

class CMascotInventory : public CInventory {
public:
    CMascotInventory();
    virtual ~CMascotInventory();
    void ClearInventory();
};

// 0x801EB928 (72 bytes)
CMascotInventory::CMascotInventory() : CInventory(1) {
    ClearInventory();
}

// 0x801EB970 (48 bytes)
CMascotInventory::~CMascotInventory() {}

// 0x801EB9A0 (56 bytes)
void CMascotInventory::ClearInventory() {
    Clear(1, NumberOfItems());
}
