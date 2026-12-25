// Vexx (GJXP51) - Span Area 1: fn_8015ab70
// Address: 0x8015AB70 - 0x8015ABE8 (size 0x78)
// Symbol: __ct__12CHealthMeterFv (__ct__12CHealthMeterFv)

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
void Initialize__12CHealthMeterFv(void*);
void LoadTextures__12CHealthMeterFv(void*);

void* __ct__12CHealthMeterFv(void* self) {
    __ct__13CScreenSpriteFi(self, 1);
    *(int*)((char*)self + 0x98) = 0;
    *(void**)((char*)self + 0x4C) = &lbl_802B2EA8;
    new ((char*)self + 0x9C) Dummy;
    *(int*)((char*)self + 0x2D8) = 0;
    Initialize__12CHealthMeterFv(self);
    LoadTextures__12CHealthMeterFv(self);
    return self;
}
}
