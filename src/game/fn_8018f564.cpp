// NONMATCHING: 57/61 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: ### fn_8018f564 — BLOCKED (57/61, 244 B = 244 B)

#include "actor_list.hpp"

extern "C" {
extern const float lbl_8027C4E4;
extern const float lbl_8027C4E8;
extern const float lbl_8027C4EC;

void fn_80081A08(void*, int, float, float, int);

void fn_8018F564(char* self, int unused, int mode)
{
    typedef x_std::list<safe_ptr<CActor>, x_std::allocator<safe_ptr<CActor> > > ActorList;
    ActorList* list = (ActorList*)(self + 2756);
    if (list->empty() == 1)
        return;

    switch (mode)
    {
    case 1:
        fn_80081A08(*(void**)(self + 504), 1, lbl_8027C4E4, lbl_8027C4E8, 1);
        break;
    case 2:
        fn_80081A08(*(void**)(self + 504), 2, lbl_8027C4EC, lbl_8027C4E8, 1);
        break;
    case 3:
        fn_80081A08(*(void**)(self + 504), 3, lbl_8027C4E4, lbl_8027C4E8, 1);
        break;
    case 4:
        fn_80081A08(*(void**)(self + 504), 4, lbl_8027C4E4, lbl_8027C4E8, 1);
        break;
    case 5:
        fn_80081A08(*(void**)(self + 504), 5, lbl_8027C4E4, lbl_8027C4E8, 1);
        break;
    }
}
}
