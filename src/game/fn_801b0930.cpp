// Vexx (GJXP51) - Span Area 1: fn_801b0930
// Address: 0x801B0930 - 0x801B09C0 (size 0x90)
// Symbol: Begin__Q26Bosses10CMummyBallFv (Begin__Q26Bosses10CMummyBallFv)

extern "C" {
extern const float lbl_80281628;

void Begin__9CCreatureFv(void*);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
void SetActive__6CActorFi(void*, int);

void Begin__Q26Bosses10CMummyBallFv(char* self) {
    Begin__9CCreatureFv(self);

    char* vtable = *(char**)(self + 608);
    void (*cb)(void*, float) = *(void (**)(void*, float))(vtable + 940);
    short disp = *(short*)(vtable + 936);
    float f = lbl_80281628;
    cb(self + disp, f);

    char* sp = *(char**)(self + 520);
    *(char*)(self + 943) = 0;
    void* actor = sp ? __opP6CActor__Ct8safe_ptr1Z6CActor(sp + 36) : 0;
    *(void**)(self + 1420) = actor;
    SetActive__6CActorFi(actor, 0);

    *(int*)(self + 548) |= 96;
}
}
