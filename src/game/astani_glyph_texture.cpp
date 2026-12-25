extern "C" {
extern void* lbl_802B2B90;
void* __ct__4CHUDFPC7CCamera(void*);
void __t8safe_ptr1Z6CActor(void*);
void Initialize__8CGameHUD(void*);
void* __nw__FUi(unsigned int);
void* __ct__13CHeartCounterFv(void*);
void* __ct__16CFragmentCounterFv(void*);
void* __ct__13CShardCounterFv(void*);
void* __ct__12CHealthMeterFv(void*);
void* __ct__9CPowerBarFPCcPCc(void*, int, int);
}

class CHUD {
public:
    void AddSprite(void* sprite);
};

extern "C" {
void* __ct__8CGameHUDFPC7CCamera(void* self) {
    char* p = (char*)self;
    __ct__4CHUDFPC7CCamera(self);
    *(void**)(p + 0x260) = &lbl_802B2B90;
    __t8safe_ptr1Z6CActor(p + 0x298);
    Initialize__8CGameHUD(self);

    void* m1 = __nw__FUi(0x8C);
    *(void**)(p + 0x284) = __ct__13CHeartCounterFv(m1);

    void* m2 = __nw__FUi(0x8C);
    *(void**)(p + 0x288) = __ct__16CFragmentCounterFv(m2);

    void* m3 = __nw__FUi(0x8C);
    *(void**)(p + 0x28C) = __ct__13CShardCounterFv(m3);

    void* m4 = __nw__FUi(0x30C);
    *(void**)(p + 0x290) = __ct__12CHealthMeterFv(m4);

    void* m5 = __nw__FUi(0xD0);
    void* s5 = __ct__9CPowerBarFPCcPCc(m5, 0, 0);
    *(int*)(p + 0x280) = 0;
    *(void**)(p + 0x294) = s5;

    CHUD* hud = (CHUD*)self;
    hud->AddSprite(s5);
    hud->AddSprite(*(void**)(p + 0x284));
    hud->AddSprite(*(void**)(p + 0x288));
    hud->AddSprite(*(void**)(p + 0x28C));
    hud->AddSprite(*(void**)(p + 0x290));

    *(unsigned char*)(p + 0x73) = 2;
    return self;
}
}
