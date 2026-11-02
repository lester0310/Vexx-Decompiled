#include "audio_internal.hpp"

extern "C" {

void fn_80018944(void) {
    lbl_803202F0 = 0;
    lbl_8032030C = 0;

    u32* ptr = (u32*)&lbl_802EB2A0[0];
    for (int i = 0; i < (0x400 / 4); ++i) {
        ptr[i] = 0;
    }

    fn_80031814(&lbl_802EB2A0[0x500], 0x280);
    fn_80018880();
    fn_8014E46C((void*)fn_800187A8);
    fn_80017F34(&lbl_802EB2A0[0x500], &lbl_802EB2A0[0x280]);

    lbl_803202F4 = 1;
    lbl_80320300 = 0;

    fn_8014E4B0(&lbl_802EB2A0[lbl_803202F0 * 0x280]);
    fn_8014E538();
}

}
