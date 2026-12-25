// Vexx (GJXP51) - Span Area 1: fn_801b4d1c
// Address: 0x801B4D1C - 0x801B4DD0 (size 0xB4)
// Symbol: EnterPickupMode__Q26Bosses6CSumo1Fv (EnterPickupMode__Q26Bosses6CSumo1Fv)

extern "C" {
extern const float lbl_80281F00;

void ResetTargets__10CGeneralAiFv(void* self);
void* Player__6CLevelCFi(void* self, int index);
void fn_80195D54(void* player, void* self, int mode);

void EnterPickupMode__Q26Bosses6CSumo1Fv(void* self) {
    ResetTargets__10CGeneralAiFv(self);

    void* table = *(void**)((char*)self + 0x260);
    short offset = *(short*)((char*)table + 0x3A8);
    void (*method)(void*, float) =
        *(void (**)(void*, float))((char*)table + 0x3AC);
    method((char*)self + offset, lbl_80281F00);

    int* field = *(int**)((char*)self + 0x144);
    bool active = field != 0;
    if (active)
        field[9] = 1;

    void* level = *(void**)((char*)self + 0x58);
    void* player = Player__6CLevelCFi(level, 0);
    *(int*)((char*)player + 0xA5C) = 0;

    void* table2 = *(void**)((char*)player + 0x260);
    short offset2 = *(short*)((char*)table2 + 0x260);
    void (*method2)(void*, int) =
        *(void (**)(void*, int))((char*)table2 + 0x264);
    method2((char*)player + offset2, 154);

    fn_80195D54(player, self, 1);
}
}
