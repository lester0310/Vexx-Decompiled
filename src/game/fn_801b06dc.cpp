// Vexx (GJXP51)
extern "C" {
void* Player__6CLevelCFi(void*, int);
void fn_801D3518(void*, void*);

void EnterSlamAttackLandMode__Q26Bosses6CMummyFv(char* self) {
    void* level = *(void**)(self + 0x58);
    self += 0x558;
    void* player = Player__6CLevelCFi(level, 0);
    fn_801D3518(self, player);
}
}
