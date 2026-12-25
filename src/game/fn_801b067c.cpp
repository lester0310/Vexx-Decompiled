
extern "C" {
void ResetTargets__10CGeneralAiFv(void*);
void* Player__6CLevelCFi(void*, int);
void fn_801D3518(void*, void*);

void fn_801B067C(char* self) {
    char* target = self + 0x558;
    ResetTargets__10CGeneralAiFv(self);
    void* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    fn_801D3518(target, player);
}
}
