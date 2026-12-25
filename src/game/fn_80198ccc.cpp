

#include "game/player.hpp"

extern "C" {
extern const vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
extern const float fPLAYER_COLL_SPHERE_HEAD_RADIUS;

void fn_800D1EE8(void*, int);

}

void CPlayerObject::LedgeHangExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    char* p = (char*)self;
    *(vector3*)(p + 0x37E0) = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;

    int flags = *(int*)(p + 0x40);
    fn_800D1EE8(self, flags | 0x1C);

    *(int*)(p + 0xFBC) = 0;

    char* a = *(char**)(p + 0xA4);
    char* b = *(char**)(a + 0xC);
    char* c = *(char**)(b + 8);
    char* vtable = *(char**)(c + 0x34);
    short offset = *(short*)(vtable + 0x10);
    void (*method)(void*, float) = *(void(**)(void*, float))(vtable + 0x14);
    method(c + offset, fPLAYER_COLL_SPHERE_HEAD_RADIUS);
}
