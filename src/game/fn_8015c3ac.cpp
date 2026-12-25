struct BaseData {
    char pad[0x4c];
};

struct IThing : public BaseData {
    virtual ~IThing();
};

extern void* lbl_802B2EA8[];
extern "C" void __dt__13CScreenSpriteFv(void*, int);

extern "C" void fn_8015C3AC(void* self, int flag) {
    IThing* sub2d8 = *(IThing**)((char*)self + 0x2d8);
    *(void***)((char*)self + 0x4c) = lbl_802B2EA8;
    if (sub2d8) {
        delete sub2d8;
    }
    IThing* sub98 = *(IThing**)((char*)self + 0x98);
    if (sub98) {
        delete sub98;
    }
    __dt__13CScreenSpriteFv(self, flag);
}
