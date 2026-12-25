// Vexx (GJXP51) - Span Area 1: fn_8015ab70
// Address: 0x8015AB70 - 0x8015ABE8 (size 0x78)
// Symbol: fn_8015AB70 (fn_8015AB70)

inline void* operator new(unsigned int, void* p) { return p; }

struct Empty1 {
    Empty1() {}
};

struct Empty2 {
    Empty2() {}
};

struct Dummy {
    Empty1 e1[6];
    Empty2 e2[15];
};

extern "C" {
extern void* lbl_802B2EA8;
void* __ct__13CScreenSpriteFi(void*, int);
void fn_8015ABE8(void*);
void LoadTextures__12CHealthMeterFv(void*);

void* fn_8015AB70(void* self) {
    __ct__13CScreenSpriteFi(self, 1);
    *(int*)((char*)self + 0x98) = 0;
    *(void**)((char*)self + 0x4C) = &lbl_802B2EA8;
    new ((char*)self + 0x9C) Dummy;
    *(int*)((char*)self + 0x2D8) = 0;
    fn_8015ABE8(self);
    LoadTextures__12CHealthMeterFv(self);
    return self;
}
}
