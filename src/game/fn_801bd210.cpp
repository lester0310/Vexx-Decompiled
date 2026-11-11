// Vexx (GJXP51)
extern "C" {
void* Player__6CLevelCFi(void* level, int idx);
void fn_801CF914(void* self, void* player);

void fn_801BD210(char* self) {
    void* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    fn_801CF914(self, player);
}
}
