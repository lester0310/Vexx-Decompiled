#include "audio_internal.hpp"

extern "C" {

int fn_8001B308(u8* p, int val) {
    int key = fn_80032A14();
    if (*(u32*)p != 0 || *(s32*)(p + 4) == -1) {
        *(s32*)(p + 4) = val;
    }
    fn_80032A3C(key);
    return val;
}

}
