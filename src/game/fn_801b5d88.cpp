// Vexx (GJXP51) - Span Area 1: fn_801b5d88
// Address: 0x801B5D88 - 0x801B5FE0 (size 0x258)
// Symbol: fn_801B5D88

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const char* lbl_802A7C38;
extern const char* lbl_802A7C3C;
extern const char* lbl_802A7C40;
extern const char* lbl_802A7C44;
extern const char* lbl_802A7C48;
extern const char* lbl_802A7C4C;
extern const char* lbl_802A7C50;
extern void* lbl_8031EB48;

void fn_801C42D0(void*);
int x_strcmp__FPCcT0(const char*, const char*);
void SetPosition__6CActorFRC7vector3(void*, const vector3&);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void fn_802256C0(void*);

void fn_801B5D88(char* self) {
    fn_801C42D0(self);

    const char* str = *(const char**)(self + 0x74);
    if (x_strcmp__FPCcT0(str, lbl_802A7C38) == 0) {
        link__t8safe_ptr1Z6CActorP6CActor(self + 0x268, lbl_8031EB48);
    } else if (x_strcmp__FPCcT0(str, lbl_802A7C3C) == 0) {
        fn_802256C0(self + 0x268);
    }
}
}
