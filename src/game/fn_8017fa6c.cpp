// Vexx (GJXP51) - Span Area 1: fn_8017fa6c
// Address: 0x8017FA6C - 0x8017FD6C (size 0x300)
// Symbol: fn_8017FA6C (fn_8017FA6C)

class CActor {
public:
    int HasAnyModeFlags(int flags) const;
};

extern "C" {
    void fn_8011D6C8(void* sub, int arg);
    void fn_80168524(void* actor, int a, int b);
    extern const float lbl_8027A7E8; // 1.75f
    extern const float lbl_802A7A28; // 0.3f

    void fn_8017FA6C(void* self);
}

extern "C" void fn_8017FA6C(void* self) {
    char* actor = (char*)self;
    void* animData = *(void**)(actor + 164);
    fn_8011D6C8(animData, 0);

    char* p324 = *(char**)(actor + 324);
    int state = (p324 != 0) ? *(int*)p324 : 0;

    char** subs = *(char***)((char*)animData + 12);

    if (state == 63 || state == 64) {
        subs[5][48] = 1;
        subs[5][49] = 1;
        subs[6][48] = 1;
        subs[6][49] = 1;
        subs[7][48] = 1;
        subs[7][49] = 1;

        char* s7 = subs[7];
        char* vtable = *(char**)(s7 + 52);
        short offset = *(short*)(vtable + 16);
        typedef void (*Func)(void*, float);
        Func fn = *(Func*)(vtable + 20);
        fn(s7 + offset, lbl_802A7A28);
    } else if ((state >= 65 && state <= 68) || (state >= 216 && state <= 219)) {
        subs[5][48] = 1;
        subs[5][49] = 1;
        subs[6][48] = 1;
        subs[6][49] = 1;
        subs[7][48] = 1;
        subs[7][49] = 1;

        char* s7 = subs[7];
        char* vtable = *(char**)(s7 + 52);
        short offset = *(short*)(vtable + 16);
        typedef void (*Func)(void*, float);
        Func fn = *(Func*)(vtable + 20);
        fn(s7 + offset, lbl_802A7A28 * lbl_8027A7E8);
    } else if ((state >= 42 && state <= 47) || state == 49 || (state >= 38 && state <= 40)) {
        fn_80168524(actor, 1, 1);
    } else if (state == 189) {
        subs[8][48] = 1;
        subs[8][49] = 1;
    } else if (state == 102 || state == 103) {
        subs[1][48] = 1;
        subs[1][49] = 1;
        subs[2][48] = 1;
        subs[2][49] = 1;
        subs[8][48] = 1;
        subs[8][49] = 1;
    } else if (state == 51) {
        subs[0][48] = 1;
        subs[0][49] = 1;
        subs[1][48] = 1;
        subs[1][49] = 1;
        subs[2][48] = 0;
        subs[2][49] = 0;
    } else if (state == 61) {
        subs[1][48] = 1;
        subs[1][49] = 1;
        subs[2][48] = 1;
        subs[2][49] = 1;
    } else if (state == 24 || state == 25 || state == 112) {
        subs[0][48] = 1;
        subs[0][49] = 1;
        subs[1][48] = 1;
        subs[1][49] = 1;
    } else {
        subs[0][48] = 1;
        subs[0][49] = 1;
        subs[1][48] = 1;
        subs[1][49] = 1;
        subs[2][48] = 1;
        subs[2][49] = 1;
    }

    animData = *(void**)(actor + 164);
    subs = *(char***)((char*)animData + 12);
    char* s3 = subs[3];
    s3[49] = 0;
    s3[48] = (char)((CActor*)actor)->HasAnyModeFlags(0x10000000);
}
