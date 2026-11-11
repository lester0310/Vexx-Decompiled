// Vexx (GJXP51) - Span Area 1: fn_801b0930
// Address: 0x801B0930 - 0x801B09C0 (size 0x90)
// Symbol: fn_801B0930 (fn_801B0930)

extern "C" {
extern const float lbl_80281628;

void fn_801C42D0(void*);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
void SetActive__6CActorFi(void*, int);

void fn_801B0930(char* self) {
    fn_801C42D0(self);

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
