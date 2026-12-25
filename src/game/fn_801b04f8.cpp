
extern "C" {
extern const float lbl_802815F4;
void ResetTargets__10CGeneralAiFv(void*);

void EnterStunnedMode__Q26Bosses6CMummyFv(char* self) {
    const float* pf = &lbl_802815F4;
    int count = *(int*)(self + 0x58c);
    float* v = (float*)(self + 0x490);
    *(int*)(self + 0x58c) = count + 1;
    float f = *pf;
    v[1] = v[2] = f;
    *(float*)(self + 0x490) = f;
    ResetTargets__10CGeneralAiFv(self);
}
}
