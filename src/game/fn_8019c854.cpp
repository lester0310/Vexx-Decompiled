// Vexx (GJXP51)
extern "C" {
extern const float lbl_8027D698;
extern const float lbl_8027D69C;
extern void* __vt__Q28MiniGame20CFallAwayGameReferee;

void __ct__Q28MiniGame16CMiniGameRefereeFUi(void*, int);

char* __ct__Q28MiniGame20CFallAwayGameRefereeFv(char* self) {
    __ct__Q28MiniGame16CMiniGameRefereeFUi(self, 3);
    *(void**)(self + 0x260) = &__vt__Q28MiniGame20CFallAwayGameReferee;
    *(float*)(self + 0x380) = lbl_8027D698;
    *(int*)(self + 0x388) = *(int*)(self + 0x384) = 0;
    float* f = (float*)(self + 0x370);
    for (int i = 0; i < 4; i++) {
        ((int*)f)[i - 4] = -1;
        f[i] = lbl_8027D69C;
    }
    return self;
}
}
