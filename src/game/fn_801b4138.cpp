// Vexx (GJXP51)
extern "C" {
extern const float lbl_80281EDC;

void ResetTargets__10CGeneralAiFv(void*);
void SetGravityEffect__6CActorf(void*, float);

void EnterLaughMode__Q26Bosses5CSumoFv(char* self) {
    ResetTargets__10CGeneralAiFv(self);
    *(int*)(self + 0x5D0) += 1;
    char* p = *(char**)(self + 0x144);
    bool present = p != 0;
    if (present)
        *(int*)(p + 0x24) = 1;
    SetGravityEffect__6CActorf(self, lbl_80281EDC);
}
}
