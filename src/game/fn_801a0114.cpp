#include "game/view.hpp"

extern "C" {
extern const float lbl_8027DBF4;
int ContainsPoint__7CRegionCFRC7vector3(void*, const vector3*);

int fn_801A0114(char* self, char* other) {
    const vector3* pos = (const vector3*)(other + 0x48);
    if (pos->Y > lbl_8027DBF4) {
        int hasFlag;
        if ((*(int*)(other + 0x34) & 0x200) == 0) {
            hasFlag = 0;
        } else {
            hasFlag = 1;
        }
        if (!hasFlag) {
            return 0;
        }
        if (ContainsPoint__7CRegionCFRC7vector3(*(void**)(self + 0x354), pos)) {
            void* r2 = *(void**)(self + 0x3c8);
            if (r2 != 0) {
                if (!ContainsPoint__7CRegionCFRC7vector3(r2, pos)) {
                    return 0;
                }
            } else {
                return 0;
            }
        }
    }
    return 1;
}
}
