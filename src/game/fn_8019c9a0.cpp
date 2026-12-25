// Vexx (GJXP51) - Span Area 1: fn_8019c9a0
// Address: 0x8019C9A0 - 0x8019C9F8 (size 0x58)
// Symbol: Begin__Q28MiniGame20CFallAwayGameRefereeFv (Begin__Q28MiniGame20CFallAwayGameRefereeFv)



extern "C" {
void *__nw__FUi(unsigned int size);
void *__ct__Q38MiniGame20CFallAwayGameReferee14CFallAwayArenaFP6CLevel(void *storage, void *level);
void *Begin__Q28MiniGame16CMiniGameRefereeFv(void *object);

void *Begin__Q28MiniGame20CFallAwayGameRefereeFv(void *object) {
    void *storage = __nw__FUi(0x14);
    void *data = __ct__Q38MiniGame20CFallAwayGameReferee14CFallAwayArenaFP6CLevel(storage,
                             *(void **)((char *)object + 0x58));
    *(void **)((char *)object + 0x384) = data;

    void *inner = *(void **)((char *)data + 8);
    void *record = *(void **)inner;
    *(float *)((char *)object + 0x380) =
        *(float *)((char *)record + 0x4C);

    return Begin__Q28MiniGame16CMiniGameRefereeFv(object);
}
}
