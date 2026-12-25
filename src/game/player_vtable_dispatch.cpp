// Vexx (GJXP51) - Span Area 1: player_vtable_dispatch
// Address: 0x80168524 - 0x8016859C (size 0x78)
// Symbol: fn_80168524
// MATCHING: 30/30 instructions (0x78 bytes)

extern "C" {
extern const float lbl_80279ED4;
extern float fPLAYER_COLL_SPHERE_HEAD_RADIUS;

void fn_80168524(void* player, unsigned char b1, unsigned char b2)
{
    char* p = static_cast<char*>(player);
    char* limb = *reinterpret_cast<char**>(p + 0xA4);
    char** table = *reinterpret_cast<char***>(limb + 0x0C);

    char* obj0 = table[0];
    char* obj1 = table[1];
    char* obj2 = table[2];

    obj0[49] = 0;
    obj0[48] = 0;

    obj1[49] = 0;
    obj1[48] = 0;

    obj2[49] = b2;
    obj2[48] = b1;

    char* vtbl = *reinterpret_cast<char**>(obj2 + 52);
    short delta = *reinterpret_cast<short*>(vtbl + 16);
    typedef void (*Func)(void*, float);
    Func fn = *reinterpret_cast<Func*>(vtbl + 20);
    fn(obj2 + delta, fPLAYER_COLL_SPHERE_HEAD_RADIUS * lbl_80279ED4);
}
}
