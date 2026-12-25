// Vexx (GJXP51) - Dolphin SDK: DVD error numbers
// Range: 0x80024324 - 0x800244BC
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dvd_types.hpp"

extern "C" {
u32 lbl_802A0F80[18] = {0x00000, 0x23A00, 0x62800, 0x30200, 0x31100, 0x52000, 0x52001, 0x52100, 0x52400,
                        0x52401, 0x52402, 0xB5A01, 0x56300, 0x20401, 0x20400, 0x40800, 0x100007, 0};

// 0x80024324
// Retail calls this from __DVDStoreErrorCode and does not inline it.
#pragma dont_inline on
// Name from the official library, identified by use; not in the PS2 symbols.
static u8 ErrorCode2Num(u32 error) {
    u32 i;
    for (i = 0; i < sizeof(lbl_802A0F80) / sizeof(lbl_802A0F80[0]); i++) {
        if (lbl_802A0F80[i] == error)
            return (u8)i;
    }
    if (error >= 0x100000 && error <= 0x100008)
        return 17;
    return 29;
}

#pragma dont_inline reset

// 0x80024440: keeps an error number in the console settings
// Name from the official library, identified by use; not in the PS2 symbols.
void __DVDStoreErrorCode(u32 error) {
    SettingsEx* settings;
    u32 status;
    u8 number;
    if (error == 0x1234567) {
        number = 255;
    } else if (error == 0x1234568) {
        number = 254;
    } else {
        status = (error & 0xFF000000) >> 24;
        number = ErrorCode2Num(error & 0x00FFFFFF);
        if (status >= 6)
            status = 6;
        number = (u8)(number + status * 30);
    }
    settings = __OSLockSramEx();
    settings->dvdError = number;
    __OSUnlockSramEx(1);
}
}
