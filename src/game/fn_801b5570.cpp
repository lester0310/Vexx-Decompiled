#include "game/safe_ptr.hpp"

extern "C" {
extern void* lbl_802BC4E8;
void fn_801CF850(void*, int);

void __dt__Q26Bosses6CSumo2Fv(char* self, int flags) {
    *(void**)(self + 0x260) = &lbl_802BC4E8;
    ((safe_ptr<CActor>*)(self + 0x5e4))->~safe_ptr();
    ((safe_ptr<CActor>*)(self + 0x580))->~safe_ptr();
    fn_801CF850(self, flags);
}
}
