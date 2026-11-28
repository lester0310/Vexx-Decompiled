// Vexx (GJXP51) - Span Area 1: fn_8019fbc0
// Address: 0x8019FBC0 - 0x8019FE00 (size 0x240)
// Symbol: fn_8019FBC0

extern "C" {
extern const float lbl_8027DBBC;
extern const float lbl_8027DBC0;

void* Player__6CLevelCFi(void* level, int id);
void fn_802256C0(void*);
void link__t8safe_ptr1Z6CActorP6CActor(void* ptr, void* actor);

void fn_8019FBC0(char* self, void* level) {
    void* player = Player__6CLevelCFi(level, 0);
    fn_802256C0(self + 0x268);
    link__t8safe_ptr1Z6CActorP6CActor(self + 0x268, player);

    *(float*)(self + 0x27C) = lbl_8027DBBC;
    *(float*)(self + 0x280) = lbl_8027DBC0;
}
}
