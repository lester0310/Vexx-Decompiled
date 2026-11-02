#include "audio_internal.hpp"

extern "C" {

int fn_8001A80C(u32 ch) {
    if (fn_80026198(ch, 0, 4) == 0) {
        return -3;
    }

    u32 cmd = 0x89000000;
    int err = (fn_80025644(ch, &cmd, 1, 1, 0) == 0);
    err |= (fn_80025A2C(ch) == 0);
    err |= (fn_800262C4(ch) == 0);

    return err ? -3 : 0;
}

}
