// MATCHING: 61/61 instructions (244 B)
// Levers: the loop's float store reads the const extern lbl_8027D7D8 directly
// (loop.c hoists it, cse turns the hoisted load into a copy -> retail fmr f13,f0);
// the zero constant is a mutable extern read once after the int stores (lfs held
// behind them); separate float* temps for the 0x2D0/0x2DC vectors; store order
// found by hill-climb (sets sched1 order so ctr's reload reg reuses the 4).
extern "C" {
extern const float lbl_8027D7D8;
extern float lbl_8027D7DC;
extern char __vt__Q28MiniGame16CMiniGameReferee[];

void __ct__13CStateMachineFUi(void* self);

void* __ct__Q28MiniGame16CMiniGameRefereeFUi(void* selfv)
{
    char* self = static_cast<char*>(selfv);

    __ct__13CStateMachineFUi(self);

    const float initial = lbl_8027D7D8;

    *(float*)(self + 0x298) = initial;
    *(int*)(self + 0x29C) = 0;
    *(void**)(self + 0x260) = __vt__Q28MiniGame16CMiniGameReferee;
    *(int*)(self + 0x2A0) = 0;
    *(int*)(self + 0x2A4) = 4;
    *(int*)(self + 0x2AC) = 0;
    *(int*)(self + 0x2B0) = 0;
    *(int*)(self + 0x2C4) = 0;
    *(int*)(self + 0x2CC) = 0;
    *(int*)(self + 0x2A8) = 4;
    *(int*)(self + 0x2C8) = 1;
    float zero = lbl_8027D7DC;
    float* vec = reinterpret_cast<float*>(self + 0x2D0);
    vec[0] = zero;
    vec[1] = zero;
    vec[2] = zero;
    float* vec2 = reinterpret_cast<float*>(self + 0x2DC);
    vec2[0] = zero;
    vec2[1] = zero;
    vec2[2] = zero;
    *(int*)(self + 0x354) = 0;
    *(int*)(self + 0x358) = 0;
    *(float*)(self + 0x288) = zero;
    *(float*)(self + 0x28C) = zero;
    *(int*)(self + 0x35C) = 0;
    *(float*)(self + 0x290) = zero;
    *(float*)(self + 0x294) = zero;
    char* entry = self + 0x344;
    for (int i = 0; i < 4; i++) {
        *(int*)(entry - 0x30) = 0;
        *(int*)(entry - 0x20) = 0;
        *(float*)(entry - 0x40) = lbl_8027D7D8;
        *(int*)(entry - 0x50) = -1;
        *(int*)(entry - 0x10) = 0;
        *(int*)(entry - 0x90) = 0;
        *(int*)(entry) = 0;
        entry += 4;
    }

    return self;
}
}
